//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/RenderPasses/LightingPass.h"

namespace cge::render
{
constexpr const size_t PS_CBUFFER_SLOT                 = 0U;
constexpr const size_t PS_CHANNELS_SLOT                = 0U;
constexpr const size_t PS_TEXTURE_ENVIRONMENT_SLOT     = 5U;
constexpr const char*  LIGHTINGPASS_PIXEL_SHADER_NAME  = "PS_LightingPass";

CLightingPass::CLightingPass(CRenderer& renderer)
  : m_renderer(renderer)
  , m_fullscreenQuad(renderer)
{
}

TResult CLightingPass::Initialize(const TLightingPassCreateInfo& createInfo)
{
  CGE_TRY(m_fullscreenQuad.Initialize())
  CGE_TRY(CreateRenderTarget());
  CGE_TRY(InitializeChannels());
  CGE_TRY(CreateSamplerEnvironment());
  CGE_TRY(CreateSamplerShadow());
  CGE_TRY(CreatePixelShader());
  CGE_TRY(CreatePixelShaderBuffer());
  CGE_TRY(CreateTextureEnvironment(createInfo));

  return TResult::Okay();
}

TResult CLightingPass::CreateRenderTarget()
{
  CBackend& backend = m_renderer.GetBackend();
  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();

  rhi::TSurfaceCreateInfo surfaceCreateInfo = backend.GetSurface().GetCreateInfo();
  rhi::TRenderTargetCreateInfo createInfo
  {
    .m_width  = surfaceCreateInfo.m_width,
    .m_height = surfaceCreateInfo.m_height
  };

  CGE_TRY(backend.GetInstance().CreateRenderTarget(createInfo, m_renderTarget.m_pRenderTarget));

  m_renderTarget.m_pShaderView = m_renderTarget.m_pRenderTarget->CreateShaderView();

  passRegistration.RegisterPass(SHADER_VIEW_LIGHTING_NAME, m_renderTarget.m_pShaderView.get());

  return TResult::Okay();
}

void CLightingPass::Execute(const CFrameInput& input)
{
  rhi::ISurface& surface   = m_renderer.GetBackend().GetSurface();
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  UpdatePixelShaderData(input.m_lightingPassPixelShaderData);

  m_fullscreenQuad.Bind();

  surface.SetDefaultViewport();

  pipeline.BindRenderTargets        ({ m_renderTarget.m_pRenderTarget.get() }, nullptr);
  pipeline.BindPixelShaderResources (PS_CHANNELS_SLOT, m_channels);
  pipeline.BindSamplers             (m_renderResources.m_samplers);
  pipeline.BindPixelShader          (m_renderResources.m_pPixelShader.get());
  pipeline.BindPixelShaderResources (PS_CBUFFER_SLOT, m_renderResources.m_pPixelShaderBuffer.get());
  pipeline.BindTextures             (PS_TEXTURE_ENVIRONMENT_SLOT, { m_renderResources.m_pTextureEnvironment.get() });

  m_fullscreenQuad.Present();
}

TResult CLightingPass::InitializeChannels()
{
  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();

  rhi::IShaderView* pShaderView = nullptr;

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_DEPTH_NAME, pShaderView));
  m_channels.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_ALBEDO_NAME, pShaderView));
  m_channels.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_NORMAL_NAME, pShaderView));
  m_channels.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_MATERIAL_NAME, pShaderView));
  m_channels.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_SHADOW_NAME, pShaderView));
  m_channels.push_back(pShaderView);

  return TResult::Okay();
}

TResult CLightingPass::CreatePixelShader()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TPixelShaderCreateInfo createInfo
  {
    .m_shaderName = LIGHTINGPASS_PIXEL_SHADER_NAME
  };

  CGE_TRY(rhi.CreatePixelShader(createInfo, m_renderResources.m_pPixelShader));

  return TResult::Okay();
}

TResult CLightingPass::CreateSamplerEnvironment()
{
  CResourceManager& resourceManager = m_renderer.GetResourceManager();

  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter = rhi::ESamplerFilter::Anisotropic
  };

  CGE_TRY(resourceManager.GetSampler(createInfo, m_renderResources.m_pSamplerEnvironment));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerEnvironment.get());

  return TResult::Okay();
}

TResult CLightingPass::CreateSamplerShadow()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter     = rhi::ESamplerFilter::Comparison,
    .m_comparison = rhi::EComparison::LessEqual,
  };

  CGE_TRY(rhi.CreateSampler(createInfo, m_renderResources.m_pSamplerShadow));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerShadow.get());

  return TResult::Okay();
}

TResult CLightingPass::CreatePixelShaderBuffer()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::ConstantBuffer,
    .m_size       = sizeof(TLightingPassPixelShaderData),
  };

  CGE_TRY(rhi.CreateBuffer(createInfo, m_renderResources.m_pPixelShaderBuffer));

  return TResult::Okay();
}

TResult CLightingPass::CreateTextureEnvironment(const TLightingPassCreateInfo& createInfo)
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  filesystem::CImageLoader imageLoader;
  filesystem::TImageData imageData;
  imageLoader.Load(createInfo.m_environmentMapFilename, imageData);

  rhi::TTextureCreateInfo textureCreateInfo
  {
    .m_textureName = createInfo.m_environmentMapFilename.string(),
    .m_imageData   = imageData,
  };

  CGE_TRY(rhi.CreateTexture(textureCreateInfo, m_renderResources.m_pTextureEnvironment));
  imageData.Release();

  return TResult::Okay();
}

void CLightingPass::UpdatePixelShaderData(const TLightingPassPixelShaderData& data)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  rhi::TBufferUpdateInfo updateInfo
  {
    .m_pData = (void*)&data,
  };

  pipeline.UpdateBuffer(m_renderResources.m_pPixelShaderBuffer.get(), updateInfo);
}
}