//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Renderer.h"
#include "RenderPass.h"
#include <Backend/Inc/RenderTarget.h>
#include <Backend/Inc/DepthBuffer.h>

namespace cge::render
{
class CShadowPass final : public IRenderPass
{
public:

  CShadowPass(CRenderer& renderer);

  TResult Initialize();

  std::span<rhi::IShaderView*> Execute(const CFrameInput& input) override;

private:

  TResult CreateDepthBuffer();
  void CreateShaderViewFromDepthBuffer();
  TResult CreateVertexShaderData();
  void BindDepthBuffer();
  void SetVertexShaderData(const TShadowPassVertexShaderData& data);
  void SetViewport();
  void Draw(const TDrawCall& drawCall);
  void BindShaderData(const std::vector<CShaderData*>& shaderData);

  CRenderer&                                     m_renderer;
  std::unique_ptr<rhi::IDepthBuffer>             m_pDepthBuffer;
  std::unique_ptr<rhi::IBuffer>                  m_pVertexShaderData;
  std::vector<std::unique_ptr<rhi::IShaderView>> m_shaderViewsStorage;
  std::vector<rhi::IShaderView*>                 m_shaderViewsOutput;
  uint16_t                                       m_viewSize = 800U;
};
}