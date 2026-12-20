//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Sun.h"

namespace cge
{
CSun::CSun(const TCameraCreateInfo& createInfo)
  : m_camera(createInfo)
{
}

glm::mat4 CSun::GetViewProjection() const
{
  return m_camera.GetOrthoProjectionMatrix() *
         m_camera.GetViewMatrix()            ;
}

uint16_t CSun::GetViewSize() const
{
  return m_camera.m_createInfo.m_viewportSize.y / 2;
}

float CSun::GetTexelSize() const
{
  return 1.0f / static_cast<float>(GetViewSize());
}
}