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
  m_pActorBlueprint = m_mesh.GetActorBlueprint();
}

void CAnimator::Set(const std::string& name)
{
  for (auto& animation : m_pActorBlueprint->m_animations)
  {
    if (animation.m_name == name)
    {
      m_pCurrentAnimation = &animation;
      m_time = 0.0f;
      return;
    }
  }
}

void CAnimator::Reset()
{
  m_mesh.SetDefaultPose();
  m_pCurrentAnimation = nullptr;
  m_time = 0.0f;
}

void CAnimator::Play(float deltaTime)
{
  //TODO
  //if (m_pCurrentAnimation == nullptr)
  //{
  //  return;
  //}

  //for (auto& channel : m_pCurrentAnimation->m_channels)
  //{
  //  CTransform transform;
  //  transform.SetPosition(SearchCurrentPosition(channel));
  //  transform.SetRotation(SearchCurrentRotation(channel));
  //  transform.SetScale   (SearchCurrentScaling (channel));

  //  if (m_pActorBlueprint->m_boneMap.find(channel.m_nodeName) != m_pContext->m_boneMap.end())
  //  {
  //    blueprint::TBone& boneModel = m_pContext->m_boneMap[channel.m_nodeName];
  //    boneModel.m_localKeyframeTransform = transform.GetModelMatrix();
  //  }
  //}

  //ApplyKeyframeTransforms(*m_pContext->m_pRootBone, glm::mat4(1.0f));

  //m_time += deltaTime * m_pCurrentAnimation->m_ticksPerSecond;
  //m_time = std::fmod(m_time, m_pCurrentAnimation->m_duration);
}

glm::vec3 CAnimator::SearchCurrentPosition(const blueprint::TChannel& channel)
{
  for (size_t i = m_keyframeIndexCache.m_positionIndex; i < channel.m_positionKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_positionKeys[i];
    const auto& keyframe2 = channel.m_positionKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_positionIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  for (size_t i = 0U; i < m_keyframeIndexCache.m_positionIndex; i++)
  {
    const auto& keyframe1 = channel.m_positionKeys[i];
    const auto& keyframe2 = channel.m_positionKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_positionIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  return glm::vec3(0.0f);
}

glm::quat CAnimator::SearchCurrentRotation(const blueprint::TChannel& channel)
{
  for (size_t i = m_keyframeIndexCache.m_rotationIndex; i < channel.m_rotationKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_rotationKeys[i];
    const auto& keyframe2 = channel.m_rotationKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_rotationIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::slerp(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  for (size_t i = 0U; i < m_keyframeIndexCache.m_rotationIndex; i++)
  {
    const auto& keyframe1 = channel.m_rotationKeys[i];
    const auto& keyframe2 = channel.m_rotationKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_rotationIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::slerp(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  return glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
}

glm::vec3 CAnimator::SearchCurrentScaling(const blueprint::TChannel& channel)
{
  for (size_t i = m_keyframeIndexCache.m_scalingIndex; i < channel.m_scalingKeys.size() - 1; i++)
  {
    const auto& keyframe1 = channel.m_scalingKeys[i];
    const auto& keyframe2 = channel.m_scalingKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_scalingIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  for (size_t i = 0U; i < m_keyframeIndexCache.m_scalingIndex; i++)
  {
    const auto& keyframe1 = channel.m_scalingKeys[i];
    const auto& keyframe2 = channel.m_scalingKeys[i + 1];
    if (m_time >= keyframe1.m_time && m_time <= keyframe2.m_time)
    {
      m_keyframeIndexCache.m_scalingIndex = i;
      float factor = (m_time - keyframe1.m_time) / (keyframe2.m_time - keyframe1.m_time);
      return glm::mix(keyframe1.m_value, keyframe2.m_value, factor);
    }
  }

  return glm::vec3(1.0f);
}

void CAnimator::ApplyKeyframeTransforms(blueprint::TBone& boneNode, const glm::mat4& parentTransform)
{
  const glm::mat4 globalInverse =
    glm::inverse(m_pActorBlueprint->m_transform);

  const glm::mat4 globalTransform     =
    parentTransform                   *
    boneNode.m_localKeyframeTransform ;

  const glm::mat4 finalTransform      =
    globalInverse                     *
    parentTransform                   *
    boneNode.m_localKeyframeTransform *
    boneNode.m_offsetMatrix           ;

  m_mesh.SetBoneTransform(boneNode.m_boneIndex, finalTransform);

  for (auto* child : boneNode.m_children)
  {
    ApplyKeyframeTransforms(*child, globalTransform);
  }
}
}