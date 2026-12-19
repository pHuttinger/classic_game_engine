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
  CGE_TRY(CreateGeometryPass());
  CGE_TRY(CreateShadowPass());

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

TResult CRenderGraph::CreateGeometryPass()
{
  auto geometryPass = std::make_unique<CGeometryPass>(m_renderer);

  CGE_TRY(geometryPass->Initialize());

  m_renderPasses.push_back(std::move(geometryPass));

  return TResult::Okay();
}

TResult CRenderGraph::CreateShadowPass()
{
  auto shadowPass = std::make_unique<CShadowPass>(m_renderer);

  CGE_TRY(shadowPass->Initialize());

  m_renderPasses.push_back(std::move(shadowPass));

  return TResult::Okay();
}
}