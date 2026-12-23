//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Blueprint.h>

namespace cge
{
class CSkinnedMesh;

//---------------------------------------------------
// TKeyframeIndexCache
//---------------------------------------------------
struct TKeyframeIndexCache final
{
  size_t m_positionIndex = 0U;
  size_t m_rotationIndex = 0U;
  size_t m_scalingIndex  = 0U;
};

//---------------------------------------------------
// CAnimator
//---------------------------------------------------
class CAnimator final
{
public:

  CAnimator(CSkinnedMesh& skinnedMesh);

  void Set(const std::string& name = "");
  void Play(const float deltaTime);
  void Reset();

private:

  glm::vec3 SearchCurrentPosition(const blueprint::TChannel& channel);
  glm::quat SearchCurrentRotation(const blueprint::TChannel& channel);
  glm::vec3 SearchCurrentScaling(const blueprint::TChannel& channel);

  glm::vec3 GetCurrentPosition(const blueprint::TVec3Key& keyframe1, const blueprint::TVec3Key& keyframe2);
  glm::quat GetCurrentRotation(const blueprint::TQuatKey& keyframe1, const blueprint::TQuatKey& keyframe2);
  glm::vec3 GetCurrentScaling(const blueprint::TVec3Key& keyframe1, const blueprint::TVec3Key& keyframe2);

  void ApplyKeyframeTransforms(blueprint::TBone& boneNode, const glm::mat4& parentTransform);

  CSkinnedMesh&                      m_mesh;
  std::shared_ptr<blueprint::TActor> m_pActorBlueprint;
  blueprint::TAnimation*             m_pCurrentAnimation = nullptr;
  float                              m_time              = 0.0f;
  TKeyframeIndexCache                m_keyframeIndexCache;
};
}
