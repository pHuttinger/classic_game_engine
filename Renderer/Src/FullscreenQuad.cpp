//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/FullscreenQuad.h"
#include "../Inc/Renderer.h"

namespace cge::render
{
constexpr const size_t PLANE_INDEX_COUNT           = 6U;
constexpr const char*  COMPOSER_VERTEX_SHADER_NAME = "VS_LightingPass";// TODO "VS_FullscreenQuad";

CFullscreenQuad::CFullscreenQuad(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CFullscreenQuad::Initialize()
{
  CGE_TRY(CreateVertexBuffer());
  CGE_TRY(CreateIndexBuffer());
  CGE_TRY(CreateVertexShader());
  CGE_TRY(CreateVertexDescriptor());
  CGE_TRY(CreateRasterizerState());

  return TResult::Okay();
}

void CFullscreenQuad::Bind()
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  pipeline.BindVertexDescriptor(m_renderResources.m_pVertexDescriptor.get());
  pipeline.BindVertexBuffer    (m_renderResources.m_pVertexBuffer    .get());
  pipeline.BindIndexBuffer     (m_renderResources.m_pIndexBuffer     .get());
  pipeline.BindVertexShader    (m_renderResources.m_pVertexShader    .get());
  pipeline.BindRasterizerState (m_renderResources.m_pRasterizerState .get());
}

void CFullscreenQuad::Draw()
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  pipeline.DrawIndexed(PLANE_INDEX_COUNT);
}

TResult CFullscreenQuad::CreateVertexBuffer()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  TFullscreenQuadVertex vertices[] =
  {
    TFullscreenQuadVertex(glm::vec2(-1.0f, -1.0f), glm::vec2(0.0f, 1.0f)),
    TFullscreenQuadVertex(glm::vec2(-1.0f,  1.0f), glm::vec2(0.0f, 0.0f)),
    TFullscreenQuadVertex(glm::vec2( 1.0f,  1.0f), glm::vec2(1.0f, 0.0f)),
    TFullscreenQuadVertex(glm::vec2( 1.0f, -1.0f), glm::vec2(1.0f, 1.0f)),
  };

  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::VertexBuffer,
    .m_size       = sizeof(vertices),
    .m_pData      = vertices,
    .m_stride     = sizeof(TFullscreenQuadVertex),
  };

  CGE_TRY(rhi.CreateBuffer(createInfo, m_renderResources.m_pVertexBuffer));

  return TResult::Okay();
}

TResult CFullscreenQuad::CreateIndexBuffer()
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

TResult CFullscreenQuad::CreateVertexShader()
{
  rhi::IInstance& rhi = m_renderer.GetBackend().GetInstance();

  rhi::TVertexShaderCreateInfo createInfo
  {
    .m_shaderName = COMPOSER_VERTEX_SHADER_NAME
  };

  CGE_TRY(rhi.CreateVertexShader(createInfo, m_renderResources.m_pVertexShader));

  return TResult::Okay();
}

TResult CFullscreenQuad::CreateVertexDescriptor()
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

TResult CFullscreenQuad::CreateRasterizerState()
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
}