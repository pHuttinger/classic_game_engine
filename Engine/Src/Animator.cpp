//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Animator.h"
#include "../Inc/Transform.h"
#include "../Inc/Actor.h"

namespace cge
{
CAnimator::CAnimator(CActor& actor)
  : m_actor(actor)
{
}

void CAnimator::Set(const std::string& name)
{
  blueprint::TActor& blueprint = *m_actor.GetBlueprint();

  for (auto& animation : blueprint.m_animations)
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
  m_pCurrentAnimation = nullptr;
  m_time              = 0.0f;

  for (auto& mesh : m_actor.GetSkinnedMeshes())
  {
    mesh.m_pSkinnedMesh->SetDefaultPose();
  }
}

void CAnimator::Play(float deltaTime)
{
  if (m_pCurrentAnimation == nullptr)
  {
    return;
  }

  blueprint::TActor& blueprint = *m_actor.GetBlueprint();

  for (auto& channel : m_pCurrentAnimation->m_channels)
  {
    CTransform transform;
    transform.SetPosition(SearchCurrentPosition(channel));
    transform.SetRotation(SearchCurrentRotation(channel));
    transform.SetScale   (SearchCurrentScaling (channel));

    if (blueprint.m_boneMap.find(channel.m_nodeName) != blueprint.m_boneMap.end())
    {
      blueprint::TBone& boneModel = blueprint.m_boneMap[channel.m_nodeName];
      boneModel.m_localKeyframeTransform = transform.GetModelMatrix();
    }
  }

  ApplyKeyframeTransforms(*blueprint.m_pRootNode, glm::mat4(1.0f));

  m_time += deltaTime * m_pCurrentAnimation->m_ticksPerSecond;
  m_time = std::fmod(m_time, m_pCurrentAnimation->m_duration);

  //TODO make it beautifil with method
  for (auto& mesh : m_actor.GetSkinnedMeshes())
  {
    CSkinnedMesh& skinnedMesh = *mesh.m_pSkinnedMesh;

    std::vector<glm::mat4> transforms;
    transforms.resize(skinnedMesh.m_pBlueprint->m_bones.size());

    for (auto* pBone : skinnedMesh.m_pBlueprint->m_bones)
    {
      glm::mat4 defaultTransform =
        glm::inverse(blueprint.m_transform) *
        pBone->m_parentTransform *
        pBone->m_localKeyframeTransform *
        pBone->m_offsetMatrix;

      transforms[pBone->m_boneIndex] = defaultTransform;
    }

    skinnedMesh.SetBoneTransforms(transforms);
  }
}

template <typename Keys, typename T, typename Lerp>
T SampleKeys(const Keys& keys, float time, size_t& cache, const T& fallback, Lerp lerp)
{
  if (keys.size() < 2)
  {
    return keys.empty() ? fallback : keys.front().m_value;
  }

  const size_t segments = keys.size() - 1;
  for (size_t n = 0; n < segments; ++n)
  {
    const size_t i = (cache + n) % segments;
    const auto& a = keys[i];
    const auto& b = keys[i + 1];

    if (time >= a.m_time && time <= b.m_time)
    {
      cache = i;
      const float factor = static_cast<float>((time - a.m_time) / (b.m_time - a.m_time));
      return lerp(a.m_value, b.m_value, factor);
    }
  }

  return fallback;
}

glm::vec3 CAnimator::SearchCurrentPosition(const blueprint::TChannel& channel)
{
  auto searchFunc = [](const glm::vec3& a, const glm::vec3& b, float f)
  {
    return glm::mix(a, b, f);
  };

  return SampleKeys(channel.m_positionKeys, m_time, m_keyframeIndexCache.m_positionIndex, glm::vec3(0.0f), searchFunc);
}

glm::quat CAnimator::SearchCurrentRotation(const blueprint::TChannel& channel)
{
  auto searchFunc = [](const glm::quat& a, const glm::quat& b, float f)
  {
    return glm::slerp(a, b, f);
  };

  return SampleKeys(channel.m_rotationKeys, m_time, m_keyframeIndexCache.m_rotationIndex, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), searchFunc);
}

glm::vec3 CAnimator::SearchCurrentScaling(const blueprint::TChannel& channel)
{
  auto searchFunc = [](const glm::vec3& a, const glm::vec3& b, float f)
  {
    return glm::mix(a, b, f);
  };

  return SampleKeys(channel.m_scalingKeys, m_time, m_keyframeIndexCache.m_scalingIndex, glm::vec3(1.0f), searchFunc);
}

void CAnimator::ApplyKeyframeTransforms(blueprint::TNode& node, const glm::mat4& parentTransform)
{
  if (node.m_pBone == nullptr)
  {
    for (auto* child : node.m_childs)
    {
      ApplyKeyframeTransforms(*child, node.m_parentTransform * node.m_localTransform);
    }
    return;
  }

  blueprint::TActor& blueprint = *m_actor.GetBlueprint();
  blueprint::TBone& bone = *node.m_pBone;

  const glm::mat4 globalInverse =
    glm::inverse(blueprint.m_transform);

  const glm::mat4 globalTransform =
    parentTransform               *
    bone.m_localKeyframeTransform ;
                                  
  const glm::mat4 finalTransform  =
    globalInverse                 *
    parentTransform               *
    bone.m_localKeyframeTransform *
    bone.m_offsetMatrix           ;

  //TODO: m_mesh.SetBoneTransform(bone.m_boneIndex, finalTransform);

  for (auto* child : node.m_childs)
  {
    ApplyKeyframeTransforms(*child, globalTransform);
  }
}
}