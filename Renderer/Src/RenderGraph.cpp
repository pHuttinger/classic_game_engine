//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/RenderGraph.h"
#include "../Inc/RenderPasses/GeometryPass.h"
#include "../Inc/RenderPasses/ShadowPass.h"
#include "../Inc/RenderPasses/LightingPass.h"
#include "../Inc/RenderPasses/AntialiasingPass.h"

namespace cge::render
{
CRenderGraph::CRenderGraph(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CRenderGraph::Initialize(const TRenderGraphCreateInfo& createInfo)
{
  CGE_TRY(CreateGeometryPass());
  CGE_TRY(CreateShadowPass());
  CGE_TRY(CreateLightingPass(createInfo.m_lightingPassCreateInfo));
  //CGE_TRY(CreateAntialiasingPass(createInfo.m_antialiasingPassCreateInfo));

  return TResult::Okay();
}

void CRenderGraph::Execute(const CFrameInput& input) const
{
  for (auto& renderPass : m_renderPasses)
  {
    renderPass->Execute(input);
  }
}

TResult CRenderGraph::CreateGeometryPass()
{
  auto pPass = std::make_unique<CGeometryPass>(m_renderer);
  CGE_TRY(pPass->Initialize());
  m_renderPasses.push_back(std::move(pPass));
  return TResult::Okay();
}

TResult CRenderGraph::CreateShadowPass()
{
  auto pPass = std::make_unique<CShadowPass>(m_renderer);
  CGE_TRY(pPass->Initialize());
  m_renderPasses.push_back(std::move(pPass));
  return TResult::Okay();
}

TResult CRenderGraph::CreateLightingPass(const TLightingPassCreateInfo& createInfo)
{
  auto pPass = std::make_unique<CLightingPass>(m_renderer);
  CGE_TRY(pPass->Initialize(createInfo));
  m_renderPasses.push_back(std::move(pPass));
  return TResult::Okay();
}

TResult CRenderGraph::CreateAntialiasingPass(const TAntialiasingPassCreateInfo& createInfo)
{
  auto pPass = std::make_unique<CAntialiasingPass>(m_renderer);
  CGE_TRY(pPass->Initialize(createInfo));
  m_renderPasses.push_back(std::move(pPass));
  return TResult::Okay();
}
}