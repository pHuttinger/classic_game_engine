//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Animator.h"
#include "../Inc/Transform.h"
#include "../Inc/SkinnedMesh.h"

namespace cge
{
CAnimator::CAnimator(CSkinnedMesh& skinnedMesh)
  : m_mesh(skinnedMesh)
{
}

void CAnimator::SetContext(std::shared_ptr<TAnimationContext> pContext)
{
  m_pContext = pContext;
}

void CAnimator::SetCurrentAnimation(const std::string& name)
{
  for (auto& animation : m_pContext->m_animations)
  {
    if (animation.m_name == name)
    {
      m_pCurrentAnimation = &animation;
      m_time = 0.0f;
      return;
    }
  }
}

void CAnimator::ResetAnimation()
{
  m_mesh.SetDefaultPose();
  m_pCurrentAnimation = nullptr;
  m_time = 0.0f;
}

void CAnimator::PlayAnimation(float deltaTime)
{
  if (m_pCurrentAnimation == nullptr)
  {
    return;
  }

  for (auto& channel : m_pCurrentAnimation->m_channels)
  {
    CTransform transform;
    transform.SetPosition(GetCurrentPosition(channel));
    transform.SetRotation(GetCurrentRotation(channel));
    transform.SetScale   (GetCurrentScaling (channel));

    if (m_pContext->m_boneMap.find(channel.m_nodeName) != m_pContext->m_boneMap.end())
    {
      TBoneModel& boneModel = m_pContext->m_boneMap[channel.m_nodeName];
      boneModel.m_localKeyframeTransform = transform.GetModelMatrix();
    }
  }

  ApplyKeyframeTransforms(*m_pContext->m_pRootBone, glm::mat4(1.0f));

  m_time += deltaTime * m_pCurrentAnimation->m_ticksPerSecond;
  m_time = std::fmod(m_time, m_pCurrentAnimation->m_duration);
}

glm::vec3 CAnimator::GetCurrentPosition(const TChannel& channel) const
{
  for (size_t i = 0; i < channel.m_positionKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_positionKeys[i];
    const auto& keyframe2 = channel.m_positionKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }
}

glm::quat CAnimator::GetCurrentRotation(const TChannel& channel) const
{
  for (size_t i = 0; i < channel.m_rotationKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_rotationKeys[i];
    const auto& keyframe2 = channel.m_rotationKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::slerp(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }
}

glm::vec3 CAnimator::GetCurrentScaling(const TChannel& channel) const
{
  for (size_t i = 0; i < channel.m_scalingKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_scalingKeys[i];
    const auto& keyframe2 = channel.m_scalingKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }
}

void CAnimator::ApplyKeyframeTransforms(TBoneModel& boneNode, const glm::mat4& parentTransform)
{
  const glm::mat4 globalInverse =
    m_pContext->m_globalInverseTransform;

  const glm::mat4 globalTransform     =
    parentTransform                   *
    boneNode.m_localKeyframeTransform ;

  const glm::mat4 finalTransform      =
    globalInverse                     *
    parentTransform                   *
    boneNode.m_localKeyframeTransform *
    boneNode.m_offsetMatrix           ;

  m_mesh.m_vertexShaderData.m_bones[boneNode.m_boneIndex] = finalTransform;

  for (auto* child : boneNode.m_children)
  {
    ApplyKeyframeTransforms(*child, globalTransform);
  }
}
}