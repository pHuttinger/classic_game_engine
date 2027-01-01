//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "../Inc/RenderPasses/RenderPass.h"

namespace cge::render
{
class CRenderer;

//----------------------------------------------------
// TRenderGraphCreateInfo
//----------------------------------------------------
struct TRenderGraphCreateInfo final
{
  TLightingPassCreateInfo     m_lightingPassCreateInfo;
  TAntialiasingPassCreateInfo m_antialiasingPassCreateInfo;
};

//----------------------------------------------------
// CRenderGraph
//----------------------------------------------------
class CRenderGraph final
{
public:

  CRenderGraph(CRenderer& renderer);

  TResult Initialize(const TRenderGraphCreateInfo& createInfo);
  void Execute(const CFrameInput& input) const;

  CPassRegistration& GetPassRegistration() { return m_passRegistration; }

private:

  TResult CreateGeometryPass();
  TResult CreateShadowPass();
  TResult CreateLightingPass(const TLightingPassCreateInfo& createInfo);
  TResult CreateAntialiasingPass(const TAntialiasingPassCreateInfo& createInfo);

  CRenderer& m_renderer;
  std::vector<std::unique_ptr<IRenderPass>> m_renderPasses;
  CPassRegistration m_passRegistration;
};
}