//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/ShadowPass.h"
#include "../Shader/Common/SharedResources.h"

namespace cge::render
{
constexpr size_t FRAME_VS_BUFFER_START_SLOT = 0U;
constexpr size_t ITEM_VS_BUFFER_START_SLOT  = 1U;

CShadowPass::CShadowPass(CRenderer& renderer)
  : m_renderer(renderer)
{
  m_viewSize = m_renderer.GetBackend().GetSurface().GetCreateInfo().m_height / 2;
}

TResult CShadowPass::Initialize()
{
  CGE_TRY(CreateDepthBuffer());
  CGE_TRY(CreateVertexShaderData());

  return TResult::Okay();
}

void CShadowPass::Execute(const CFrameInput& input)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  m_pDepthBuffer->Clear();

  SetViewport();
  BindDepthBuffer();
  SetVertexShaderData(input.m_shadowPassVertexShaderData);
  pipeline.ResetPixelShader();

  for (const auto& drawCall : input.m_drawCalls)
  {
    Draw(drawCall);
  }
}

TResult CShadowPass::CreateDepthBuffer()
{
  CBackend& backend = m_renderer.GetBackend();
  rhi::TDepthBufferCreateInfo createInfo
  {
    .m_width  = m_viewSize,
    .m_height = m_viewSize,
  };

  CGE_TRY(backend.GetInstance().CreateDepthBuffer(createInfo, m_pDepthBuffer));

  CreateShaderViewFromDepthBuffer();

  return TResult::Okay();
}

void CShadowPass::CreateShaderViewFromDepthBuffer()
{
  m_pShaderView = m_pDepthBuffer->CreateShaderView();

  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();
  passRegistration.RegisterPass(SHADER_VIEW_SHADOW_NAME, m_pShaderView.get());
}

TResult CShadowPass::CreateVertexShaderData()
{
  rhi::TBufferCreateInfo createInfo
  {
    .m_usage      = rhi::EBufferUsage::Default,
    .m_bufferType = rhi::EBufferType::ConstantBuffer,
    .m_size       = sizeof(TGeometryPassVertexShaderData),
  };

  rhi::IInstance& instance = m_renderer.GetBackend().GetInstance();

  CGE_TRY(instance.CreateBuffer(createInfo, m_pVertexShaderData));
  return TResult::Okay();
}

void CShadowPass::BindDepthBuffer()
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();
  const std::vector<rhi::IRenderTarget*> noRenderTargets;
  pipeline.BindRenderTargets(noRenderTargets, m_pDepthBuffer.get());
}

void CShadowPass::SetViewport()
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();
  rhi::TViewport viewport
  {
    .m_size = glm::vec2(m_viewSize),
  };
  pipeline.SetViewport(viewport);
}

void CShadowPass::SetVertexShaderData(const TShadowPassVertexShaderData& data)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  rhi::TBufferUpdateInfo updateInfo
  {
    .m_pData = (void*)&data
  };

  pipeline.UpdateBuffer(m_pVertexShaderData.get(), updateInfo);
  pipeline.BindVertexShaderResources(FRAME_VS_BUFFER_START_SLOT, m_pVertexShaderData.get());
}

void CShadowPass::Draw(const TDrawCall& drawCall)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  BindShaderData(drawCall.m_shaderData);

  pipeline.BindVertexDescriptor(drawCall.m_pDrawItem->GetSharedMeshResources().m_pVertexDescriptor      .get());
  pipeline.BindVertexBuffer    (drawCall.m_pDrawItem->GetGeometryBuffer     ().m_pVertexBuffer          .get());
  pipeline.BindIndexBuffer     (drawCall.m_pDrawItem->GetGeometryBuffer     ().m_pIndexBuffer           .get());
  pipeline.BindVertexShader    (drawCall.m_pDrawItem->GetSharedMeshResources().m_pShadowPassVertexShader.get());
  pipeline.BindRasterizerState (drawCall.m_pDrawItem->GetSharedMeshResources().m_pRasterizerState       .get());

  pipeline.DrawIndexed(drawCall.m_pDrawItem->GetCreateInfo().m_indexCount);
}

void CShadowPass::BindShaderData(const std::vector<CShaderData*>& shaderData)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  size_t vertexShaderIndex = ITEM_VS_BUFFER_START_SLOT;

  for (auto* data : shaderData)
  {
    data->UpdateBuffer();

    if (data->GetCreateInfo().m_destination == EShaderDataDestination::Vertex)
    {
      pipeline.BindVertexShaderResources(vertexShaderIndex++, data->GetBuffer());
    }
  }
}
}