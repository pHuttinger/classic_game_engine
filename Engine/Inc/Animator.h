//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/ImportModel.h>

namespace cge
{
class CSkinnedMesh;

//---------------------------------------------------
// CAnimator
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

  glm::vec3 SearchCurrentPosition(const TChannel& channel);
  glm::quat SearchCurrentRotation(const TChannel& channel);
  glm::vec3 SearchCurrentScaling(const TChannel& channel);

  glm::vec3 GetCurrentPosition(const TVec3Key& keyframe1, const TVec3Key& keyframe2);
  glm::quat GetCurrentRotation(const TQuatKey& keyframe1, const TQuatKey& keyframe2);
  glm::vec3 GetCurrentScaling(const TVec3Key& keyframe1, const TVec3Key& keyframe2);

  void ApplyKeyframeTransforms(TBoneModel& boneNode, const glm::mat4& parentTransform);

  CSkinnedMesh&                      m_mesh;
  std::shared_ptr<TAnimationContext> m_pContext;
  TAnimation*                        m_pCurrentAnimation = nullptr;
  float                              m_time              = 0.0f;
  TKeyframeIndexCache                m_keyframeIndexCache;
};
}
