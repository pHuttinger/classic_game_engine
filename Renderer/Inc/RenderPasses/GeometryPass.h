//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Renderer.h"
#include "RenderPass.h"
#include <Backend/Inc/RenderTarget.h>
#include <Backend/Inc/DepthBuffer.h>

namespace cge::render
{
//----------------------------------------------------
// TGBuffer - for private use as RenderTargets
//----------------------------------------------------
struct TGBuffer final
{
  std::unique_ptr<rhi::IDepthBuffer>  m_pDepthBuffer;
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Albedo;
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Normal;
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget_Material;
};

//----------------------------------------------------
// TGBufferShare - for public use in RenderGraph
//----------------------------------------------------
struct TGBufferShare final
{
  std::unique_ptr<rhi::IShaderView> m_pShaderView_Albedo;
  std::unique_ptr<rhi::IShaderView> m_pShaderView_Normal;
  std::unique_ptr<rhi::IShaderView> m_pShaderView_Material;
  std::unique_ptr<rhi::IShaderView> m_pShaderView_Depth;
};

//----------------------------------------------------
// CGeometryPass
//----------------------------------------------------
class CGeometryPass final : public IRenderPass
{
public:

  CGeometryPass(CRenderer& renderer);

  TResult Initialize();
  void Execute(const CFrameInput& input) override;

private:

  TResult CreateRenderTarget(std::unique_ptr<rhi::IRenderTarget>& renderTarget, std::unique_ptr<rhi::IShaderView>& shaderView);
  TResult CreateDepthBuffer();
  void CreateShaderViewFromDepthBuffer();
  void RegisterShaderViews();
  TResult CreateVertexShaderData();
  void SetVertexShaderData(const TGeometryPassVertexShaderData& data);
  void Draw(const TDrawCall& drawCall);
  void BindShaderData(const std::vector<CShaderData*>& shaderData);

  CRenderer&                    m_renderer;
  TGBuffer                      m_GBuffer;
  TGBufferShare                 m_GBufferShare;
  std::unique_ptr<rhi::IBuffer> m_pVertexShaderData;
};
}