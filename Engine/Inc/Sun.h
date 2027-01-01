//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Camera.h"

namespace cge
{
constexpr float     DEFAULT_SUNLIGHT_INTENSITY = 10.0f;
constexpr glm::vec3 DEFAULT_SUNLIGHT_COLOR     = glm::vec3(1.0f);

//------------------------------------------------
// TSunCreateInfo
//------------------------------------------------
struct TSunCreateInfo final
{
  float     m_lightIntensity = DEFAULT_SUNLIGHT_INTENSITY;
  glm::vec3 m_lightColor     = DEFAULT_SUNLIGHT_COLOR;
  glm::vec3 m_position       = glm::vec3(0.0f);
  glm::quat m_rotation       = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
};

//------------------------------------------------
// CSun
//------------------------------------------------
class CSun final
{
public:

  CSun(const TSunCreateInfo& createInfo);

  glm::mat4 GetViewProjection() const;
  float GetTexelSize() const;
  float GetIntensity() const;
  glm::vec3 GetColor() const;

private:

  TCameraCreateInfo GetCameraCreateInfo(const TSunCreateInfo& createInfo) const;

  TSunCreateInfo m_createInfo;
  CCamera m_camera;
};
}