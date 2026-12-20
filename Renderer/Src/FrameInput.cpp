//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/FrameInput.h"

/*
glm::vec4(0.45f, 0.65f, 0.90f, 1.0f)  // klarer 90er-Himmel, passt zu Low-Poly
glm::vec4(0.98f, 0.65f, 0.45f, 1.0f)  // warmer Sonnenuntergang
glm::vec4(0.08f, 0.06f, 0.20f, 1.0f)  // Synthwave-Dämmerung, dunkles Violett
glm::vec4(0.04f, 0.08f, 0.14f, 1.0f)  // tiefe Nacht mit leichtem Blau
glm::vec4(0.55f, 0.62f, 0.70f, 1.0f)  // diesiges Blaugrau, ideal mit Fog
*/
constexpr glm::vec4 DEFAULT_CLEAR_COLOR = glm::vec4(0.08f, 0.06f, 0.20f, 1.0f);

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
}