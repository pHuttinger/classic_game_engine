//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/GeometryPass.h"

namespace cge::render
{
constexpr glm::vec4 CLEAR_COLOR_TRANSPARENT = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
constexpr size_t MESH_TEXTURES_SLOT = 0U;

CGeometryPass::CGeometryPass(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CGeometryPass::Initialize()
{
  CGE_TRY(CreateDepthBuffer());
  CGE_TRY(CreateRenderTarget(m_pRenderTarget_Albedo));
  CGE_TRY(CreateRenderTarget(m_pRenderTarget_Normal));
  CGE_TRY(CreateRenderTarget(m_pRenderTarget_Material));

  return TResult::Okay();
}

std::span<rhi::IShaderView*> CGeometryPass::Execute(const CFrameInput& input)
{
  m_pDepthBuffer->Clear();

  m_pRenderTarget_Albedo->Clear(CLEAR_COLOR_TRANSPARENT);
  m_pRenderTarget_Normal->Clear(CLEAR_COLOR_TRANSPARENT);
  m_pRenderTarget_Material->Clear(CLEAR_COLOR_TRANSPARENT);

  m_renderer.GetBackend().GetPipeline().BindRenderTargets(m_renderTargets, m_pDepthBuffer.get());

  for (const auto& drawCall : input.m_drawCalls)
  {
    Draw(drawCall);
  }

  return m_shaderViewsOutput;
}

TResult CGeometryPass::CreateRenderTarget(std::unique_ptr<rhi::IRenderTarget>& renderTarget)
{
  CBackend& backend = m_renderer.GetBackend();
  rhi::TSurfaceCreateInfo surfaceCreateInfo = backend.GetSurface().GetCreateInfo();
  rhi::TRenderTargetCreateInfo createInfo
  {
    .m_width  = surfaceCreateInfo.m_width,
    .m_height = surfaceCreateInfo.m_height  
  };

  CGE_TRY(backend.GetInstance().CreateRenderTarget(createInfo, renderTarget));
  m_renderTargets.push_back(renderTarget.get());

  m_shaderViewsStorage.push_back(renderTarget->CreateShaderView());
  m_shaderViewsOutput.push_back(m_shaderViewsStorage.back().get());

  return TResult::Okay();
}

TResult CGeometryPass::CreateDepthBuffer()
{
  CBackend& backend = m_renderer.GetBackend();
  rhi::TSurfaceCreateInfo surfaceCreateInfo = backend.GetSurface().GetCreateInfo();
  rhi::TDepthBufferCreateInfo createInfo
  {
    .m_width  = surfaceCreateInfo.m_width,
    .m_height = surfaceCreateInfo.m_height
  };

  CGE_TRY(backend.GetInstance().CreateDepthBuffer(createInfo, m_pDepthBuffer));

  CreateShaderViewFromDepthBuffer();

  return TResult::Okay();
}

void CGeometryPass::CreateShaderViewFromDepthBuffer()
{
  m_shaderViewsStorage.push_back(m_pDepthBuffer->CreateShaderView());
  m_shaderViewsOutput.push_back(m_shaderViewsStorage.back().get());
}

void CGeometryPass::Draw(const TDrawCall& drawCall)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  BindShaderData(drawCall.m_shaderData);

  pipeline.BindVertexDescriptor(drawCall.m_pDrawItem->GetSharedMeshResources().m_pVertexDescriptor.get());
  pipeline.BindVertexBuffer    (drawCall.m_pDrawItem->GetGeometryBuffer().m_pVertexBuffer.get());
  pipeline.BindIndexBuffer     (drawCall.m_pDrawItem->GetGeometryBuffer().m_pIndexBuffer.get());
  pipeline.BindVertexShader    (drawCall.m_pDrawItem->GetSharedMeshResources().m_pVertexShader.get());
  pipeline.BindPixelShader     (drawCall.m_pDrawItem->GetSharedMeshResources().m_pPixelShader.get());
  pipeline.BindSampler         (drawCall.m_pDrawItem->GetSharedMeshResources().m_pSampler.get());
  pipeline.BindTextures        (MESH_TEXTURES_SLOT, drawCall.m_pDrawItem->GetTextures());
  pipeline.BindRasterizerState (drawCall.m_pDrawItem->GetSharedMeshResources().m_pRasterizerState.get());

  pipeline.DrawIndexed(drawCall.m_pDrawItem->GetCreateInfo().m_indexCount);
}

void CGeometryPass::BindShaderData(const std::vector<CShaderData*>& shaderData)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  size_t vertexShaderIndex = 0U, pixelShaderIndex = 0U;
  for (auto* data : shaderData)
  {
    data->UpdateBuffer();

    if (data->GetCreateInfo().m_destination == EShaderDataDestination::Vertex)
    {
      pipeline.BindVertexShaderResources(vertexShaderIndex, data->GetBuffer());
      vertexShaderIndex++;
    }
    else //if (data->GetCreateInfo().m_destination == EShaderDataDestination::Pixel)
    {
      pipeline.BindPixelShaderResources(pixelShaderIndex, data->GetBuffer());
      pixelShaderIndex++;
    }
  }
}
}