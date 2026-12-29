//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Animator.h"
#include "../Inc/Transform.h"
#include "../Inc/Actor.h"
#include "../Inc/SkinnedMesh.h"

namespace cge
{
//----------------------------------------------------
// Template-Function-Declaration: SampleKeys
//----------------------------------------------------
template <typename Keys, typename T, typename Lerp>
T SampleKeys(const Keys& keys, float time, size_t& cache, const T& fallback, Lerp lerp);

//----------------------------------------------------
// CAnimator
//----------------------------------------------------
CAnimator::CAnimator(CActor& actor)
  : m_actor(actor)
{
}

void CAnimator::Set(const std::string& name)
{
  blueprint::TActor& blueprint = m_actor.GetBlueprint();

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

  for (auto& mesh : m_meshes)
  {
    mesh->SetDefaultPose();
  }
}

void CAnimator::Play(float deltaTime)
{
  if (m_pCurrentAnimation == nullptr)
  {
    return;
  }

  blueprint::TActor& blueprint = m_actor.GetBlueprint();

  m_locals.clear();

  for (auto& channel : m_pCurrentAnimation->m_channels)
  {
    CTransform transform;
    transform.SetPosition(SearchCurrentPosition(channel));
    transform.SetRotation(SearchCurrentRotation(channel));
    transform.SetScale   (SearchCurrentScaling (channel));

    m_locals[channel.m_nodeName] = transform.GetModelMatrix();
  }

  UpdateGlobals(*blueprint.m_pRootNode, glm::mat4(1.0f));

  for (auto& mesh : m_meshes)
  {
    size_t i = 0;
    for (auto* pBone : mesh->m_pBlueprint->m_bones)
    {
      mesh->SetBoneTransform(i++, m_globals.at(pBone) * pBone->m_offsetMatrix);
    }
  }

  m_time += deltaTime * m_pCurrentAnimation->m_ticksPerSecond;
  m_time = std::fmod(m_time, m_pCurrentAnimation->m_duration);
}

glm::vec3 CAnimator::SearchCurrentPosition(const blueprint::TChannel& channel)
{
  auto lerpFunc = [](const glm::vec3& a, const glm::vec3& b, float f)
  {
    return glm::mix(a, b, f);
  };

  return SampleKeys(channel.m_positionKeys, m_time, m_keyframeIndexCache.m_positionIndex, glm::vec3(0.0f), lerpFunc);
}

glm::quat CAnimator::SearchCurrentRotation(const blueprint::TChannel& channel)
{
  auto lerpFunc = [](const glm::quat& a, const glm::quat& b, float f)
  {
    return glm::slerp(a, b, f);
  };

  return SampleKeys(channel.m_rotationKeys, m_time, m_keyframeIndexCache.m_rotationIndex, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), lerpFunc);
}

glm::vec3 CAnimator::SearchCurrentScaling(const blueprint::TChannel& channel)
{
  auto lerpFunc = [](const glm::vec3& a, const glm::vec3& b, float f)
  {
    return glm::mix(a, b, f);
  };

  return SampleKeys(channel.m_scalingKeys, m_time, m_keyframeIndexCache.m_scalingIndex, glm::vec3(1.0f), lerpFunc);
}

void CAnimator::UpdateGlobals(const blueprint::TNode& node, const glm::mat4& parentTransform)
{
  // Ohne Channel gilt die lokale Ruhepose
  const auto it = m_locals.find(node.m_name);

  const glm::mat4 localTransform  = (it != m_locals.end() ? it->second : node.m_localTransform);
  const glm::mat4 globalTransform = parentTransform * localTransform;

  if (node.m_pBone != nullptr)
  {
    m_globals[node.m_pBone] = globalTransform;
  }

  for (const auto* pChild : node.m_childs)
  {
    UpdateGlobals(*pChild, globalTransform);
  }
}

void CAnimator::AddMesh(CSkinnedMesh* pMesh)
{
  m_meshes.push_back(pMesh);
}

//----------------------------------------------------
// Template-Function: SampleKeys
//----------------------------------------------------
template <typename Keys, typename T, typename Lerp>
T SampleKeys(const Keys& keys, float time, size_t& cache, const T& fallback, Lerp lerp)
{
  if (keys.size() < 2)
  {
    return keys.empty() ? fallback : keys.front().m_value;
  }

  // Ausserhalb des Key-Bereichs auf den Rand klemmen
  if (time <= keys.front().m_time) return keys.front().m_value;
  if (time >= keys.back().m_time)  return keys.back().m_value;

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
}
