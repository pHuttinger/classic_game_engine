//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/FrameInput.h"

constexpr glm::vec4 DEFAULT_CLEAR_COLOR     = glm::vec4(0.45f, 0.65f, 0.90f, 1.0f);
constexpr glm::vec3 DEFAULT_LIGHT_DIRECTION = glm::vec3(0.5f, 0.25f, 1.0f);
constexpr glm::vec3 DEFAULT_LIGHT_COLOR     = glm::vec3(1.0f, 0.78f, 1.0f);
constexpr float     DEFAULT_LIGHT_INTENSITY = 5.0f;
constexpr float     DEFAULT_AMBIENT         = 0.25f;
constexpr float     DEFAULT_FOG_DENSITY     = 0.025f;

namespace cge::render
{
CFrameInput::CFrameInput()
{
  m_clearColor = DEFAULT_CLEAR_COLOR;

  m_composerPixelShaderData =
  {
    .m_lightDirection = glm::normalize(DEFAULT_LIGHT_DIRECTION),
    .m_ambient        = DEFAULT_AMBIENT,
    .m_lightColor     = DEFAULT_LIGHT_COLOR,
    .m_fogDensity     = DEFAULT_FOG_DENSITY,
    .m_fogColor       = m_clearColor,
    .m_lightIntensity = DEFAULT_LIGHT_INTENSITY,
  };
}

void CFrameInput::Reset()
{
  m_drawCalls.clear();
}

void CFrameInput::AddDrawCall(const TDrawCall& drawCall)
{
  m_drawCalls.push_back(drawCall);
}

void CFrameInput::SetCameraPosition(const glm::vec3& position)
{
  m_composerPixelShaderData.m_cameraPosition = position;
}

void CFrameInput::SetInvertedViewProjection(const glm::mat4& invViewProjection)
{
  m_composerPixelShaderData.m_invViewProj = glm::transpose(invViewProjection);
}

void CFrameInput::SetPointLights(const std::vector<TPointLight>& lights)
{
  size_t copySize = std::min(lights.size(), static_cast<size_t>(CGE_MAX_POINT_LIGHTS));
  memcpy(m_composerPixelShaderData.m_pointLights, lights.data(), sizeof(TPointLight) * copySize);
  m_composerPixelShaderData.m_pointLightCount = lights.size();
}
}