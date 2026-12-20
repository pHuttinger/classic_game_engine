//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/LightingPass.h"

namespace cge::render
{
constexpr const size_t PLANE_INDEX_COUNT           = 6U;
constexpr const size_t PS_CBUFFER_SLOT             = 0U;
constexpr const size_t PS_CHANNELS_SLOT            = 0U;
constexpr const size_t PS_TEXTURE_ENVIRONMENT_SLOT = 5U;
constexpr const char*  COMPOSER_VERTEX_SHADER_NAME = "VS_LightingPass";
constexpr const char*  COMPOSER_PIXEL_SHADER_NAME  = "PS_LightingPass";

CLightingPass::CLightingPass(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CLightingPass::Initialize(const TLightingPassCreateInfo& createInfo)
{
  CGE_TRY(InitializeShaderViews());
  CGE_TRY(CreateSamplerEnvironment());
  CGE_TRY(CreateSamplerShadowPass());
  CGE_TRY(CreateVertexBuffer());
  CGE_TRY(CreateIndexBuffer());
  CGE_TRY(CreateVertexShader());
  CGE_TRY(CreatePixelShader());
  CGE_TRY(CreateVertexDescriptor());
  CGE_TRY(CreateRasterizerState());
  CGE_TRY(CreatePixelShaderBuffer());
  CGE_TRY(CreateTextureEnvironment(createInfo));

  return TResult::Okay();
}

void CLightingPass::Execute(const CFrameInput& input)
{
  rhi::ISurface& surface = m_renderer.GetBackend().GetSurface();
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  surface.SetAsRenderTarget();
  surface.SetDefaultViewport();

  pipeline.BindPixelShaderResources (PS_CHANNELS_SLOT, m_shaderViews);
  pipeline.BindSamplers             (m_renderResources.m_samplers);
  pipeline.BindVertexDescriptor     (m_renderResources.m_pVertexDescriptor.get());
  pipeline.BindVertexBuffer         (m_renderResources.m_pVertexBuffer.get());
  pipeline.BindIndexBuffer          (m_renderResources.m_pIndexBuffer.get());
  pipeline.BindVertexShader         (m_renderResources.m_pVertexShader.get());
  pipeline.BindPixelShader          (m_renderResources.m_pPixelShader.get());
  pipeline.BindRasterizerState      (m_renderResources.m_pRasterizerState.get());
  pipeline.BindPixelShaderResources (PS_CBUFFER_SLOT, m_renderResources.m_pPixelShaderBuffer.get());
  pipeline.BindTextures             (PS_TEXTURE_ENVIRONMENT_SLOT, { m_renderResources.m_pTextureEnvironment.get() });

  UpdatePixelShaderData(input.m_lightingPassPixelShaderData);

  pipeline.DrawIndexed(PLANE_INDEX_COUNT);
}

TResult CLightingPass::InitializeShaderViews()
{
  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();

  rhi::IShaderView* pShaderView = nullptr;

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_DEPTH_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_ALBEDO_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_NORMAL_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_MATERIAL_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  CGE_TRY(passRegistration.GetShaderView(SHADER_VIEW_SHADOW_NAME, pShaderView));
  m_shaderViews.push_back(pShaderView);

  return TResult::Okay();
}

TResult CLightingPass::CreateVertexShader()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TVertexShaderCreateInfo createInfo
  {
    .m_shaderName = COMPOSER_VERTEX_SHADER_NAME
  };

  CGE_TRY(rhi.CreateVertexShader(createInfo, m_renderResources.m_pVertexShader));

  return TResult::Okay();
}

TResult CLightingPass::CreatePixelShader()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TPixelShaderCreateInfo createInfo
  {
    .m_shaderName = COMPOSER_PIXEL_SHADER_NAME
  };

  CGE_TRY(rhi.CreatePixelShader(createInfo, m_renderResources.m_pPixelShader));

  return TResult::Okay();
}

TResult CLightingPass::CreateVertexDescriptor()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TVertexDescriptorCreateInfo createInfo
  {
    .m_pVertexShader        = m_renderResources.m_pVertexShader.get(),
    .m_vertexAttributeInfos =
    {
      {EVertexAttributeUsage::Position, EVertexAttributeFormat::Float2},
      {EVertexAttributeUsage::Texcoord, EVertexAttributeFormat::Float2},
    }
  };

  CGE_TRY(rhi.CreateVertexDescriptor(createInfo, m_renderResources.m_pVertexDescriptor));

  return TResult::Okay();
}

TResult CLightingPass::CreateVertexBuffer()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  TLightingPassVertex vertices[] =
  {
    TLightingPassVertex(glm::vec2(-1.0f, -1.0f), glm::vec2(0.0f, 1.0f)),
    TLightingPassVertex(glm::vec2(-1.0f,  1.0f), glm::vec2(0.0f, 0.0f)),
    TLightingPassVertex(glm::vec2( 1.0f,  1.0f), glm::vec2(1.0f, 0.0f)),
    TLightingPassVertex(glm::vec2( 1.0f, -1.0f), glm::vec2(1.0f, 1.0f)),
  };

  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::VertexBuffer,
    .m_size       = sizeof(vertices),
    .m_pData      = vertices,
    .m_stride     = sizeof(TLightingPassVertex),
  };

  CGE_TRY(rhi.CreateBuffer(createInfo, m_renderResources.m_pVertexBuffer));

  return TResult::Okay();
}

TResult CLightingPass::CreateIndexBuffer()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  uint32_t indices[] =
  {
    0, 1, 2,
    0, 2, 3
  };

  rhi::TBufferCreateInfo indexBufferCreateInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::IndexBuffer,
    .m_size       = sizeof(indices),
    .m_pData      = indices,
  };

  CGE_TRY(rhi.CreateBuffer(indexBufferCreateInfo, m_renderResources.m_pIndexBuffer));

  return TResult::Okay();
}

TResult CLightingPass::CreateSamplerEnvironment()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter = rhi::ESamplerFilter::Anisotropic
  };

  CGE_TRY(rhi.CreateSampler(createInfo, m_renderResources.m_pSamplerEnvironment));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerEnvironment.get());

  return TResult::Okay();
}

TResult CLightingPass::CreateSamplerShadowPass()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter     = rhi::ESamplerFilter::Comparison,
    .m_comparison = rhi::EComparison::LessEqual,
  };

  CGE_TRY(rhi.CreateSampler(createInfo, m_renderResources.m_pSamplerShadowPass));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerShadowPass.get());

  return TResult::Okay();
}

TResult CLightingPass::CreateRasterizerState()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TRasterizerStateCreateInfo createInfo
  {
    .m_fillMode  = rhi::EFillMode::Solid,
    .m_cullMode  = rhi::ECullMode::Back,
    .m_frontFace = rhi::EFrontFace::CounterClockwise
  };

  CGE_TRY(rhi.CreateRasterizerState(createInfo, m_renderResources.m_pRasterizerState));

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