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
class CGeometryPass final : public IRenderPass
{
public:

  CGeometryPass(CRenderer& renderer);

  TResult Initialize();

  std::span<rhi::IShaderView*> Execute(const CFrameInput& input) override;

private:

  TResult CreateRenderTarget(std::unique_ptr<rhi::IRenderTarget>& renderTarget);
  TResult CreateDepthBuffer();
  void CreateShaderViewFromDepthBuffer();
  TResult CreateFrameVertexShaderData();
  void SetFrameVertexShaderData(const TFrameVertexShaderData& data);
  void Draw(const TDrawCall& drawCall);
  void BindShaderData(const std::vector<CShaderData*>& shaderData);

  CRenderer& m_renderer;

  std::unique_ptr<rhi::IDepthBuffer>  m_pDepthBuffer;

  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Albedo;
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Normal;
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Material;
  std::vector<rhi::IRenderTarget*>    m_renderTargets;

  std::unique_ptr<rhi::IBuffer> m_pFrameVertexShaderData;

  std::vector<std::unique_ptr<rhi::IShaderView>> m_shaderViewsStorage;
  std::vector<rhi::IShaderView*>                 m_shaderViewsOutput;
};
}