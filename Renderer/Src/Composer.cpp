//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Composer.h"

namespace cge::render
{
constexpr const size_t PLANE_INDEX_COUNT           = 6U;
constexpr const size_t PS_CBUFFER_SLOT             = 0U;
constexpr const size_t PS_CHANNELS_SLOT            = 0U;
constexpr const size_t PS_TEXTURE_ENVIRONMENT_SLOT = 5U;
constexpr const char*  COMPOSER_VERTEX_SHADER_NAME = "VS_Composer";
constexpr const char*  COMPOSER_PIXEL_SHADER_NAME  = "PS_Composer";

CComposer::CComposer(CBackend& backend)
  : m_backend(backend)
{
}

TResult CComposer::Initialize(const TComposerCreateInfo& createInfo)
{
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

void CComposer::ComposeFrame(const TComposerInput& input)
{
  m_backend.GetSurface().SetAsRenderTarget();
  m_backend.GetSurface().SetDefaultViewport();

  m_backend.GetPipeline().BindPixelShaderResources (PS_CHANNELS_SLOT, input.m_channels);
  m_backend.GetPipeline().BindSamplers             (m_renderResources.m_samplers);
  m_backend.GetPipeline().BindVertexDescriptor     (m_renderResources.m_pVertexDescriptor.get());
  m_backend.GetPipeline().BindVertexBuffer         (m_renderResources.m_pVertexBuffer.get());
  m_backend.GetPipeline().BindIndexBuffer          (m_renderResources.m_pIndexBuffer.get());
  m_backend.GetPipeline().BindVertexShader         (m_renderResources.m_pVertexShader.get());
  m_backend.GetPipeline().BindPixelShader          (m_renderResources.m_pPixelShader.get());
  m_backend.GetPipeline().BindRasterizerState      (m_renderResources.m_pRasterizerState.get());
  m_backend.GetPipeline().BindPixelShaderResources (PS_CBUFFER_SLOT, m_renderResources.m_pPixelShaderBuffer.get());
  m_backend.GetPipeline().BindTextures             (PS_TEXTURE_ENVIRONMENT_SLOT, { m_renderResources.m_pTextureEnvironment.get() });

  UpdatePixelShaderData(*input.m_pPixelShaderData);

  m_backend.GetPipeline().DrawIndexed(PLANE_INDEX_COUNT);
}

TResult CComposer::CreateVertexShader()
{
  rhi::TVertexShaderCreateInfo createInfo
  {
    .m_shaderName = COMPOSER_VERTEX_SHADER_NAME
  };

  CGE_TRY(m_backend.GetInstance().CreateVertexShader(createInfo, m_renderResources.m_pVertexShader));
  return TResult::Okay();
}

TResult CComposer::CreatePixelShader()
{
  rhi::TPixelShaderCreateInfo createInfo
  {
    .m_shaderName = COMPOSER_PIXEL_SHADER_NAME
  };

  CGE_TRY(m_backend.GetInstance().CreatePixelShader(createInfo, m_renderResources.m_pPixelShader));
  return TResult::Okay();
}

TResult CComposer::CreateVertexDescriptor()
{
  rhi::TVertexDescriptorCreateInfo createInfo
  {
    .m_pVertexShader        = m_renderResources.m_pVertexShader.get(),
    .m_vertexAttributeInfos =
    {
      {EVertexAttributeUsage::Position, EVertexAttributeFormat::Float2},
      {EVertexAttributeUsage::Texcoord, EVertexAttributeFormat::Float2},
    }
  };

  CGE_TRY(m_backend.GetInstance().CreateVertexDescriptor(createInfo, m_renderResources.m_pVertexDescriptor));
  return TResult::Okay();
}

TResult CComposer::CreateVertexBuffer()
{
  TComposerVertex vertices[] =
  {
    TComposerVertex(glm::vec2(-1.0f, -1.0f), glm::vec2(0.0f, 1.0f)),
    TComposerVertex(glm::vec2(-1.0f,  1.0f), glm::vec2(0.0f, 0.0f)),
    TComposerVertex(glm::vec2( 1.0f,  1.0f), glm::vec2(1.0f, 0.0f)),
    TComposerVertex(glm::vec2( 1.0f, -1.0f), glm::vec2(1.0f, 1.0f)),
  };

  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::VertexBuffer,
    .m_size       = sizeof(vertices),
    .m_pData      = vertices,
    .m_stride     = sizeof(TComposerVertex),
  };

  CGE_TRY(m_backend.GetInstance().CreateBuffer(createInfo, m_renderResources.m_pVertexBuffer));
  return TResult::Okay();
}

TResult CComposer::CreateIndexBuffer()
{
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

  CGE_TRY(m_backend.GetInstance().CreateBuffer(indexBufferCreateInfo, m_renderResources.m_pIndexBuffer));
  return TResult::Okay();
}

TResult CComposer::CreateSamplerEnvironment()
{
  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter = rhi::ESamplerFilter::Anisotropic
  };

  CGE_TRY(m_backend.GetInstance().CreateSampler(createInfo, m_renderResources.m_pSamplerEnvironment));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerEnvironment.get());
  return TResult::Okay();
}

TResult CComposer::CreateSamplerShadowPass()
{
  rhi::TSamplerCreateInfo createInfo
  {
    .m_filter     = rhi::ESamplerFilter::Comparison,
    .m_comparison = rhi::EComparison::LessEqual,
  };

  CGE_TRY(m_backend.GetInstance().CreateSampler(createInfo, m_renderResources.m_pSamplerShadowPass));
  m_renderResources.m_samplers.push_back(m_renderResources.m_pSamplerShadowPass.get());
  return TResult::Okay();
}

TResult CComposer::CreateRasterizerState()
{
  rhi::TRasterizerStateCreateInfo createInfo
  {
    .m_fillMode  = rhi::EFillMode::Solid,
    .m_cullMode  = rhi::ECullMode::Back,
    .m_frontFace = rhi::EFrontFace::CounterClockwise
  };

  CGE_TRY(m_backend.GetInstance().CreateRasterizerState(createInfo, m_renderResources.m_pRasterizerState));
  return TResult::Okay();
}

TResult CComposer::CreatePixelShaderBuffer()
{
  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::ConstantBuffer,
    .m_size       = sizeof(TComposerPixelShaderData),
  };

  CGE_TRY(m_backend.GetInstance().CreateBuffer(createInfo, m_renderResources.m_pPixelShaderBuffer));
  return TResult::Okay();
}

TResult CComposer::CreateTextureEnvironment(const TComposerCreateInfo& createInfo)
{
  filesystem::CImageLoader imageLoader;
  filesystem::TImageData imageData;
  imageLoader.Load(createInfo.m_environmentMapFilename, imageData);

  rhi::TTextureCreateInfo textureCreateInfo
  {
    .m_textureName = createInfo.m_environmentMapFilename.string(),
    .m_imageData   = imageData,
  };

  CGE_TRY(m_backend.GetInstance().CreateTexture(textureCreateInfo, m_renderResources.m_pTextureEnvironment));
  imageData.Release();
  return TResult::Okay();
}

void CComposer::UpdatePixelShaderData(const TComposerPixelShaderData& data)
{
  rhi::TBufferUpdateInfo updateInfo
  {
    .m_pData = (void*)&data,
  };

  m_backend.GetPipeline().UpdateBuffer(m_renderResources.m_pPixelShaderBuffer.get(), updateInfo);
}
}