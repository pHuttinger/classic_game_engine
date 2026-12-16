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

const glm::mat4 CSun::GetViewProjection() const
{
  return m_camera.GetOrthoProjectionMatrix() *
         m_camera.GetViewMatrix()            ;
}
}