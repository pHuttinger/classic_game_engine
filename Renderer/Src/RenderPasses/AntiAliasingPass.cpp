//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/RenderPasses/AntialiasingPass.h"

namespace cge::render
{
constexpr const size_t PS_CBUFFER_SLOT = 0U;
constexpr const size_t PS_CHANNELS_SLOT = 0U;
constexpr const size_t PS_TEXTURE_ENVIRONMENT_SLOT = 5U;
constexpr const char* LIGHTINGPASS_PIXEL_SHADER_NAME = "PS_AntialiasingPass";

CAntialiasingPass::CAntialiasingPass(CRenderer& renderer)
  : m_renderer(renderer)
  , m_fullscreenQuad(renderer)
{
}

TResult CAntialiasingPass::Initialize(const TAntialiasingPassCreateInfo& createInfo)
{
  CGE_TRY(m_fullscreenQuad.Initialize())
  CGE_TRY(InitializeShaderViews());
  CGE_TRY(CreatePixelShader());
  CGE_TRY(CreatePixelShaderBuffer());

  return TResult::Okay();
}

void CAntialiasingPass::Execute(const CFrameInput& input)
{
  rhi::ISurface& surface = m_renderer.GetBackend().GetSurface();
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  //UpdatePixelShaderData(input.m_lightingPassPixelShaderData);

  m_fullscreenQuad.Bind();

  surface.SetAsRenderTarget();
  surface.SetDefaultViewport();

  pipeline.BindPixelShaderResources(PS_CHANNELS_SLOT, m_shaderViews);
  pipeline.BindSamplers            (m_renderResources.m_samplers);
  pipeline.BindPixelShader         (m_renderResources.m_pPixelShader.get());
  pipeline.BindPixelShaderResources(PS_CBUFFER_SLOT, m_renderResources.m_pPixelShaderBuffer.get());

  m_fullscreenQuad.Draw();
}

TResult CAntialiasingPass::InitializeShaderViews()
{
  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();

  rhi::IShaderView* pShaderView = nullptr;

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_LIGHTING_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  return TResult::Okay();
}

TResult CAntialiasingPass::CreatePixelShader()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TPixelShaderCreateInfo createInfo
  {
    .m_shaderName = LIGHTINGPASS_PIXEL_SHADER_NAME
  };

  CGE_TRY(rhi.CreatePixelShader(createInfo, m_renderResources.m_pPixelShader));

  return TResult::Okay();
}

TResult CAntialiasingPass::CreateSampler()
{
  CResourceManager& resourceManager = m_renderer.GetResourceManager();

  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter = rhi::ESamplerFilter::Anisotropic
  };

  CGE_TRY(resourceManager.GetSampler(createInfo, m_renderResources.m_pSampler));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSampler.get());

  return TResult::Okay();
}

TResult CAntialiasingPass::CreatePixelShaderBuffer()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::ConstantBuffer,
    .m_size       = sizeof(TAntialiasingPassPixelShaderData),
  };

  CGE_TRY(rhi.CreateBuffer(createInfo, m_renderResources.m_pPixelShaderBuffer));

  return TResult::Okay();
}

void CAntialiasingPass::UpdatePixelShaderData(const TAntialiasingPassPixelShaderData& data)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  rhi::TBufferUpdateInfo updateInfo
  {
    .m_pData = (void*)&data,
  };

  pipeline.UpdateBuffer(m_renderResources.m_pPixelShaderBuffer.get(), updateInfo);
}
}