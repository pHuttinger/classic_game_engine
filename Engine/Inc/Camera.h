//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Transform.h"

namespace cge
{
constexpr float DEFAULT_FRUSTUM_CULLING_RADIUS = 10.0f;

//------------------------------------------------
// TFrustumPlane
//------------------------------------------------
struct TFrustumPlane final
{
  glm::vec3 m_normal;
  float     m_distance = 0.0f;
};

//------------------------------------------------
// TFrustum
//------------------------------------------------
struct TFrustum final
{
  TFrustumPlane m_planes[6];
};

//------------------------------------------------
// TCameraCreateInfo
//------------------------------------------------
struct TCameraCreateInfo final
{
  glm::vec2 m_viewportSize = glm::vec2(0.0f);
  glm::vec3 m_position     = glm::vec3(0.0f);
  glm::quat m_rotation     = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
};

//------------------------------------------------
// CCamera
//------------------------------------------------
class CCamera final
{
public:

  CCamera(const TCameraCreateInfo& createInfo);

  CTransform& GetTransform();

  const glm::mat4 GetViewMatrix() const;
  const glm::mat4 GetProjectionMatrix() const;
  const glm::mat4 GetInvertedViewProjection() const;

  bool SphereInFrustum(const glm::vec3& center, float radius) const;

private:

  TFrustum ExtractFrustum() const;

  glm::vec2  m_viewportSize;
  CTransform m_transform;
};
}