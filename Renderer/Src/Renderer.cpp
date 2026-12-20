/////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Renderer.h"

namespace cge::render
{
CRenderer::CRenderer()
  : m_renderGraph(*this)
  , m_resourceManager(m_backend)
  , m_drawItemFactory(*this)
{
}

TResult CRenderer::Initialize(const TRendererCreateInfo& createInfo)
{
  CGE_TRY(m_backend.Initialize(createInfo.m_backendCreateInfo));
  CGE_MILESTONE("backend created...");

  CGE_TRY(InitializeRenderGraph(createInfo));
  CGE_MILESTONE("renderGraph created...");

  return TResult::Okay();
}

TResult CRenderer::InitializeRenderGraph(const TRendererCreateInfo& createInfo)
{
  TRenderGraphCreateInfo renderGraphCreateInfo
  {
    .m_lightingPassCreateInfo = createInfo.m_lightingPassCreateInfo,
  };
  
  return m_renderGraph.Initialize(renderGraphCreateInfo);
}

void CRenderer::RenderFrame(const CFrameInput& input)
{
  m_backend.GetSurface().Clear(input.m_clearColor);
  m_renderGraph.Execute(input);
  m_backend.GetPipeline().Present();
}
}
