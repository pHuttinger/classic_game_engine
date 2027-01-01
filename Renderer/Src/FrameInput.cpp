//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/FrameInput.h"

constexpr glm::vec4 DEFAULT_CLEAR_COLOR = glm::vec4(0.0f);

namespace cge::render
{
CFrameInput::CFrameInput()
{
  m_clearColor = DEFAULT_CLEAR_COLOR;
  m_lightingPassPixelShaderData.m_fogColor = m_clearColor;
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
  m_lightingPassPixelShaderData.m_cameraPosition = position;
}

void CFrameInput::SetViewProjection(const glm::mat4& viewProjection)
{
  m_geometryPassVertexShaderData.m_viewProjection = glm::transpose(viewProjection);
}

void CFrameInput::SetSunViewProjection(const glm::mat4& viewProjection)
{
  m_lightingPassPixelShaderData.m_lightViewProj =
  m_shadowPassVertexShaderData.m_viewProjection =
  glm::transpose(viewProjection)                ;
}

void CFrameInput::SetInvertedViewProjection(const glm::mat4& invViewProjection)
{
  m_lightingPassPixelShaderData.m_invViewProj = glm::transpose(invViewProjection);
}

void CFrameInput::SetPointLights(const std::vector<TPointLight>& lights)
{
  size_t copySize = std::min(lights.size(), static_cast<size_t>(CGE_MAX_POINT_LIGHTS));
  memcpy(m_lightingPassPixelShaderData.m_pointLights, lights.data(), sizeof(TPointLight) * copySize);
  m_lightingPassPixelShaderData.m_pointLightCount = lights.size();
}

void CFrameInput::SetShadowTexelSize(const float texelSize)
{
  m_lightingPassPixelShaderData.m_shadowTexelSize = texelSize;
}

void CFrameInput::SetFogDensity(const float fogDensity)
{
  m_lightingPassPixelShaderData.m_fogDensity = fogDensity;
}

void CFrameInput::SetSkyColor(const glm::vec3& skyColor)
{
  m_clearColor = glm::vec4(skyColor, 1.0f);
}

void CFrameInput::SetFogColor(const glm::vec3& fogColor)
{
  m_lightingPassPixelShaderData.m_fogColor = fogColor;
}

void CFrameInput::SetAmbientLightIntensity(const float ambientLightIntensity)
{
  m_lightingPassPixelShaderData.m_ambient = ambientLightIntensity;
}

void CFrameInput::SetSunIntensity(const float sunIntensity)
{
  m_lightingPassPixelShaderData.m_lightIntensity = sunIntensity;
}
}