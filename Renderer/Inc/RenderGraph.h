//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "RenderPass.h"

namespace cge::render
{
class CRenderer;

class CRenderGraph final
{
public:

  CRenderGraph(CRenderer& renderer);

  TResult Initialize();

  std::vector<rhi::IShaderView*> Execute(const CFrameInput& input) const;

private:

  template <typename PASSTYPE> TResult CreatePass()
  {
    auto renderPass = std::make_unique<PASSTYPE>(m_renderer);
    CGE_TRY(renderPass->Initialize());
    m_renderPasses.push_back(std::move(renderPass));
    return TResult::Okay();
  }

  CRenderer& m_renderer;
  std::vector<std::unique_ptr<IRenderPass>> m_renderPasses;
};
}