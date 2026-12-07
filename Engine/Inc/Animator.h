//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/ImportModel.h>

namespace cge
{
class CSkinnedMesh;

class CAnimator final
{
public:

  CAnimator(CSkinnedMesh& skinnedMesh);

  void SetContext(std::shared_ptr<TAnimationContext> pContext);
  void SetCurrentAnimation(const std::string& name = "");
  void PlayAnimation(const float deltaTime);
  void ResetAnimation();

private:

  glm::vec3 GetCurrentPosition(const TChannel& channel) const;
  glm::quat GetCurrentRotation(const TChannel& channel) const;
  glm::vec3 GetCurrentScaling(const TChannel& channel) const;

  void ApplyKeyframeTransforms(TBoneModel& boneNode, const glm::mat4& parentTransform);

  CSkinnedMesh&                      m_mesh;
  std::shared_ptr<TAnimationContext> m_pContext;
  TAnimation*                        m_pCurrentAnimation = nullptr;
  float                              m_time              = 0.0f;
};
}
