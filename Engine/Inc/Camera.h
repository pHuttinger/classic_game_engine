//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Transform.h"

namespace cge
{
constexpr const float DEFAULT_FOV                    = 60.0f;
constexpr const float DEFAULT_NEAR_PLANE             = 0.1f;
constexpr const float DEFAULT_FAR_PLANE              = 1000.0f;
constexpr const float DEFAULT_FRUSTUM_CULLING_RADIUS = 10.0f;
constexpr const float DEFAULT_ORTHO_SIZE             = 20.0f;

//------------------------------------------------
// TCameraCreateInfo
//------------------------------------------------
struct TCameraCreateInfo final
{
  glm::vec2 m_viewportSize = glm::vec2(0.0f);
  glm::vec3 m_position     = glm::vec3(0.0f);
  glm::quat m_rotation     = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
  float     m_nearPlane    = DEFAULT_NEAR_PLANE;
  float     m_farPlane     = DEFAULT_FAR_PLANE;
  float     m_fov          = DEFAULT_FOV;
  float     m_orthoSize    = DEFAULT_ORTHO_SIZE;
};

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
// CCamera
//------------------------------------------------
class CCamera final
{
public:

  CCamera(const TCameraCreateInfo& createInfo);

  CTransform& GetTransform();

  const glm::mat4 GetViewMatrix() const;
  const glm::mat4 GetProjectionMatrix() const;
  const glm::mat4 GetOrthoProjectionMatrix() const;
  const glm::mat4 GetViewProjection() const;
  const glm::mat4 GetInvertedViewProjection() const;

  bool SphereInFrustum(const glm::vec3& center, float radius) const;

private:

  TFrustum ExtractFrustum() const;

  const TCameraCreateInfo m_createInfo;
  CTransform              m_transform;
};
}