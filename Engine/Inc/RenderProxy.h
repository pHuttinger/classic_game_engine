////////////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Renderer/Inc/Renderer.h>
#include "StaticMesh.h"

namespace cge
{
class CRenderProxy final
{
public:

  CRenderProxy();

  TResult Initialize(const render::TRendererCreateInfo& createInfo);

  void RenderFrame(const float engineTime);
  render::CFrameInput& GetFrameInput() { return m_frameInput; }

  render::CRenderer& GetRenderer() { return m_renderer; }

private:

  render::CRenderer m_renderer;
  render::CFrameInput m_frameInput;
};
}