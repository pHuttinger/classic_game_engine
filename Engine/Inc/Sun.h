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

  const glm::mat4 GetViewProjection() const;

private:

  CCamera m_camera;
};
}