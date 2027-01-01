//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Sun.h"

namespace cge
{
CSun::CSun(const TSunCreateInfo& createInfo)
  : m_createInfo(createInfo)
  , m_camera(GetCameraCreateInfo(createInfo))
{
}

glm::mat4 CSun::GetViewProjection() const
{
  return m_camera.GetOrthoProjectionMatrix() *
         m_camera.GetViewMatrix()            ;
}

float CSun::GetTexelSize() const
{
  return 1.0f / static_cast<float>(SHADOW_MAP_SIZE);
}

float CSun::GetIntensity() const
{
  return m_createInfo.m_lightIntensity;
}

glm::vec3 CSun::GetColor() const
{
  return m_createInfo.m_lightColor;
}

TCameraCreateInfo CSun::GetCameraCreateInfo(const TSunCreateInfo& createInfo) const
{
  return TCameraCreateInfo
  {
    .m_viewportSize = glm::vec2(SHADOW_MAP_SIZE),
    .m_position     = createInfo.m_position,
    .m_rotation     = createInfo.m_rotation,
  };
}
}