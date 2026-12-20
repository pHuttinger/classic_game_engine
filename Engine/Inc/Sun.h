//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Camera.h"

namespace cge
{
class CSun final
{
public:

  CSun(const TCameraCreateInfo& createInfo);

  glm::mat4 GetViewProjection() const;
  uint16_t GetViewSize() const;
  float GetTexelSize() const;

private:

  CCamera m_camera;
};
}