//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "RenderPass.h"
#include "../FullscreenQuad.h"
#include "../../Shader/AntialiasingPass/AntialiasingPassSharedResources.h"

namespace cge::render
{
//----------------------------------------------------
// TAntialiasingPassRenderResources
//----------------------------------------------------
struct TAntialiasingPassRenderResources final
{
  std::unique_ptr<rhi::IPixelShader>  m_pPixelShader;
  std::shared_ptr<rhi::ISampler>      m_pSampler;
  std::unique_ptr<rhi::IBuffer>       m_pPixelShaderBuffer;

  std::vector<rhi::ISampler*> m_samplers;
};

//----------------------------------------------------
// TAntialiasingPassInput
//----------------------------------------------------
struct TAntialiasingPassInput final
{
  std::vector<rhi::IShaderView*>    m_channels;
  TAntialiasingPassPixelShaderData* m_pPixelShaderData = nullptr;
};

//----------------------------------------------------
// CAntialiasingPass
//----------------------------------------------------
class CAntialiasingPass final : public IRenderPass
{
public:

  CAntialiasingPass(CRenderer& renderer);

  TResult Initialize(const TAntialiasingPassCreateInfo& createInfo);
  void Execute(const CFrameInput& input) override;

private:

  TResult InitializeShaderViews();
  TResult CreatePixelShader();
  TResult CreateSampler();
  TResult CreatePixelShaderBuffer();

  void UpdatePixelShaderData(const TAntialiasingPassPixelShaderData& data);

  CRenderer&                       m_renderer;
  CFullscreenQuad                  m_fullscreenQuad;
  TAntialiasingPassRenderResources m_renderResources;
  std::vector<rhi::IShaderView*>   m_shaderViews;
};
}