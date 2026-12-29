//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Blueprint.h>

namespace cge
{
class CActor;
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
friend class CActor;

public:

  CAnimator(CActor& actor);

  void Set(const std::string& name = "");
  void Play(const float deltaTime);
  void Reset();

private:

  glm::vec3 SearchCurrentPosition(const blueprint::TChannel& channel);
  glm::quat SearchCurrentRotation(const blueprint::TChannel& channel);
  glm::vec3 SearchCurrentScaling (const blueprint::TChannel& channel);

  void UpdateGlobals(const blueprint::TNode& node, const glm::mat4& parentTransform);

  void AddMesh(CSkinnedMesh* pMesh);

  CActor&                    m_actor;
  std::vector<CSkinnedMesh*> m_meshes;
  blueprint::TAnimation*     m_pCurrentAnimation = nullptr;
  TKeyframeIndexCache        m_keyframeIndexCache;
  float                      m_time              = 0.0f;

  std::unordered_map<std::string, glm::mat4>             m_locals;
  std::unordered_map<const blueprint::TBone*, glm::mat4> m_globals;
};
}
