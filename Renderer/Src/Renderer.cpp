/////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Renderer.h"

namespace cge::render
{
CRenderer::CRenderer()
  : m_renderGraph(*this)
  , m_composer(m_backend)
  , m_resourceManager(m_backend)
  , m_drawItemFactory(*this)
{
}

TResult CRenderer::Initialize(const TRendererCreateInfo& createInfo)
{
  CGE_TRY(m_backend.Initialize(createInfo.m_backendCreateInfo));
  CGE_MILESTONE("backend created...");

  CGE_TRY(m_renderGraph.Initialize());
  CGE_MILESTONE("renderGraph created...");

  CGE_TRY(m_composer.Initialize(createInfo.m_composerCreateInfo));
  CGE_MILESTONE("composer created...");

  return TResult::Okay();
}

void CRenderer::RenderFrame(const CFrameInput& input)
{
  m_backend.GetSurface().Clear(input.m_clearColor);

  TLightingPassInput composerInput
  {
    .m_channels         = m_renderGraph.Execute(input),
    .m_pPixelShaderData = &const_cast<CFrameInput&>(input).m_composerPixelShaderData,
  };

  m_composer.ComposeFrame(composerInput);

  m_backend.GetPipeline().Present();
}
}
