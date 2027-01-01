//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "RenderPass.h"
#include "../FullscreenQuad.h"
#include "../../Shader/LightingPass/LightingPassSharedResources.h"

namespace cge::render
{
//----------------------------------------------------
// TLightingPassRenderResources
//----------------------------------------------------
struct TLightingPassRenderResources final
{
  std::unique_ptr<rhi::IPixelShader>  m_pPixelShader;
  std::shared_ptr<rhi::ISampler>      m_pSamplerEnvironment;
  std::unique_ptr<rhi::ISampler>      m_pSamplerShadow;
  std::unique_ptr<rhi::IBuffer>       m_pPixelShaderBuffer;
  std::unique_ptr<rhi::ITexture>      m_pTextureEnvironment;

  std::vector<rhi::ISampler*> m_samplers;
};

//----------------------------------------------------
// TLightingPassRenderTarget
//----------------------------------------------------
struct TLightingPassRenderTarget final
{
  std::unique_ptr<rhi::IRenderTarget> m_pRenderTarget;
  std::unique_ptr<rhi::IShaderView>   m_pShaderView;
};

//----------------------------------------------------
// CLightingPass
//----------------------------------------------------
class CLightingPass final : public IRenderPass
{
public:

  CLightingPass(CRenderer& renderer);

  TResult Initialize(const TLightingPassCreateInfo& createInfo);
  void Execute(const CFrameInput& input) override;

private:

  TResult CreateRenderTarget();
  TResult InitializeChannels();
  TResult CreatePixelShader();
  TResult CreateSamplerEnvironment();
  TResult CreateSamplerShadow();
  TResult CreatePixelShaderBuffer();
  TResult CreateTextureEnvironment(const TLightingPassCreateInfo& createInfo);

  void UpdatePixelShaderData(const TLightingPassPixelShaderData& data);

  CRenderer&                     m_renderer;
  CFullscreenQuad                m_fullscreenQuad;
  TLightingPassRenderTarget      m_renderTarget;
  TLightingPassRenderResources   m_renderResources;
  std::vector<rhi::IShaderView*> m_channels;
};
}