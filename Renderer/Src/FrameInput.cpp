//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/FrameInput.h"

constexpr glm::vec4 DEFAULT_CLEAR_COLOR     = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
constexpr glm::vec3 DEFAULT_LIGHT_DIRECTION = glm::vec3(0.5f, 0.25f, 1.0f);
constexpr glm::vec3 DEFAULT_LIGHT_COLOR     = glm::vec3(1.0f, 0.78f, 1.0f);
constexpr float     DEFAULT_AMBIENT         = 0.1f;

namespace cge::render
{
CFrameInput::CFrameInput()
{
  m_clearColor = DEFAULT_CLEAR_COLOR;

  m_composerPixelShaderData =
  {
    .m_lightDirection  = glm::normalize(DEFAULT_LIGHT_DIRECTION),
    .m_ambient         = DEFAULT_AMBIENT,
    .m_lightColor      = DEFAULT_LIGHT_COLOR,
    .m_pointLightCount = 3U,
  };

  auto& lights = m_composerPixelShaderData.m_pointLights;

  lights[0].m_position  = glm::vec3(0.0f, 5.0f, -5.0f);
  lights[0].m_radius    = 10.0f;
  lights[0].m_color     = glm::vec3(1.0f, 1.0f, 1.0f);
  lights[0].m_intensity = 1.0f;

  lights[1].m_position  = glm::vec3(-1.0f, 4.0f, 5.0f);
  lights[1].m_radius    = 20.0f;
  lights[1].m_color     = glm::vec3(1.0f, 0.0f, 0.0f);
  lights[1].m_intensity = 15.0f;

  lights[2].m_position  = glm::vec3(0.0f, 3.0f, -3.0f);
  lights[2].m_radius    = 10.0f;
  lights[2].m_color     = glm::vec3(1.0f, 0.65f, 1.0);
  lights[2].m_intensity = 1.0f;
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
}