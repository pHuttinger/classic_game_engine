/////////////////////////////////////////////////////
// Copyright (C) BifrostDev 2026 - LPE game engine //
/////////////////////////////////////////////////////

#include "../Inc/RenderProxy.h"

namespace cge
{
CRenderProxy::CRenderProxy()
{
}

TResult CRenderProxy::Initialize(const render::TRendererCreateInfo& createInfo)
{
  CGE_TRY(m_renderer.Initialize(createInfo));

  return TResult::Okay();
}

void CRenderProxy::RenderFrame(const float /*engineTime*/)
{
  m_renderer.RenderFrame(m_frameInput);
  m_frameInput.Reset();
}
}