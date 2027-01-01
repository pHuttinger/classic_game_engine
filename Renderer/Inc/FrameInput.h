//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "DrawItem.h"
#include "ShaderData.h"
#include "../Shader/Common/SharedResources.h"
#include "../Shader/LightingPass/LightingPassSharedResources.h"

namespace cge::render
{
//----------------------------------------------------
// TDrawCall
//----------------------------------------------------
struct TDrawCall final
{
  CDrawItem*                m_pDrawItem = nullptr;
  std::vector<CShaderData*> m_shaderData;
};

//----------------------------------------------------
// CFrameInput
//----------------------------------------------------
class CFrameInput final
{
friend class CRenderer;
friend class CGeometryPass;
friend class CShadowPass;
friend class CLightingPass;

public:

  CFrameInput();

  void Reset();
  void AddDrawCall(const TDrawCall& drawCall);
  void SetCameraPosition(const glm::vec3& position);
  void SetViewProjection(const glm::mat4& viewProjection);
  void SetSunViewProjection(const glm::mat4& viewProjection);
  void SetInvertedViewProjection(const glm::mat4& invViewProjection);
  void SetPointLights(const std::vector<TPointLight>& lights);
  void SetShadowTexelSize(const float texelSize);
  void SetFogDensity(const float fogDensity);
  void SetSkyColor(const glm::vec3& skyColor);
  void SetFogColor(const glm::vec3& fogColor);
  void SetAmbientLightIntensity(const float ambientLightIntensity);
  void SetSunIntensity(const float sunIntensity);

private:

  glm::vec4                       m_clearColor;
  TGeometryPassVertexShaderData   m_geometryPassVertexShaderData;
  TShadowPassVertexShaderData     m_shadowPassVertexShaderData;
  TLightingPassPixelShaderData    m_lightingPassPixelShaderData;
  std::vector<TDrawCall>          m_drawCalls;
};
}