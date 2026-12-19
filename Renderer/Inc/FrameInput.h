//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "DrawItem.h"
#include "ShaderData.h"
#include "../Shader/Common/CommonSharedResources.h"
#include "../Shader/Composer/ComposerSharedResources.h"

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

public:

  CFrameInput();

  void Reset();
  void AddDrawCall(const TDrawCall& drawCall);
  void SetCameraPosition(const glm::vec3& position);
  void SetViewProjection(const glm::mat4& viewProjection);
  void SetInvertedViewProjection(const glm::mat4& invViewProjection);
  void SetPointLights(const std::vector<TPointLight>& lights);

private:

  glm::vec4                m_clearColor;
  TFrameVertexShaderData   m_frameVertexShaderData;
  TComposerPixelShaderData m_composerPixelShaderData;
  std::vector<TDrawCall>   m_drawCalls;
};
}