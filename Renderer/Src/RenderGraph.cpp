//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/RenderGraph.h"
#include "../Inc/GeometryPass.h"
#include "../Inc/ShadowPass.h"

namespace cge::render
{
CRenderGraph::CRenderGraph(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CRenderGraph::Initialize()
{
  CGE_TRY(CreatePass<CGeometryPass>());
  CGE_TRY(CreatePass<CShadowPass>());

  return TResult::Okay();
}

std::vector<rhi::IShaderView*> CRenderGraph::Execute(const CFrameInput& input) const
{
  std::vector<rhi::IShaderView*> output;
  for (auto& renderPass : m_renderPasses)
  {
    std::span<rhi::IShaderView*> renderPassOutput = renderPass->Execute(input);
    output.insert(output.end(), renderPassOutput.begin(), renderPassOutput.end());
  }

  return output;
}
}