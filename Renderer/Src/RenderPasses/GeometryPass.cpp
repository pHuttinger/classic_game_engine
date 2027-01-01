//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/RenderPasses/GeometryPass.h"
#include "../../Shader/Common/SharedResources.h"

namespace cge::render
{
constexpr glm::vec4 CLEAR_COLOR_TRANSPARENT    = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
constexpr size_t    MESH_TEXTURES_SLOT         = 0U;
constexpr size_t    FRAME_VS_BUFFER_START_SLOT = 0U;
constexpr size_t    ITEM_VS_BUFFER_START_SLOT  = 1U;
constexpr size_t    ITEM_PS_BUFFER_START_SLOT  = 0U;

CGeometryPass::CGeometryPass(CRenderer& renderer)
  : m_renderer(renderer)
{
}

TResult CGeometryPass::Initialize()
{
  CGE_TRY(CreateDepthBuffer());
  CGE_TRY(CreateRenderTarget(m_GBuffer.m_pRenderTarget_Albedo  , m_GBufferShare.m_pShaderView_Albedo));
  CGE_TRY(CreateRenderTarget(m_GBuffer.m_pRenderTarget_Normal  , m_GBufferShare.m_pShaderView_Normal));
  CGE_TRY(CreateRenderTarget(m_GBuffer.m_pRenderTarget_Material, m_GBufferShare.m_pShaderView_Material));
  CGE_TRY(CreateVertexShaderData());

  RegisterShaderViews();

  return TResult::Okay();
}

void CGeometryPass::Execute(const CFrameInput& input)
{
  rhi::ISurface& surface   = m_renderer.GetBackend().GetSurface();
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  m_GBuffer.m_pDepthBuffer          ->Clear();
  m_GBuffer.m_pRenderTarget_Albedo  ->Clear(CLEAR_COLOR_TRANSPARENT);
  m_GBuffer.m_pRenderTarget_Normal  ->Clear(CLEAR_COLOR_TRANSPARENT);
  m_GBuffer.m_pRenderTarget_Material->Clear(CLEAR_COLOR_TRANSPARENT);

  std::vector<rhi::IRenderTarget*> renderTargets =
  {
    m_GBuffer.m_pRenderTarget_Albedo  .get(),
    m_GBuffer.m_pRenderTarget_Normal  .get(),
    m_GBuffer.m_pRenderTarget_Material.get(),
  };

  pipeline.BindRenderTargets(renderTargets, m_GBuffer.m_pDepthBuffer.get());
  SetVertexShaderData(input.m_geometryPassVertexShaderData);
  surface.SetDefaultViewport();

  for (const auto& drawCall : input.m_drawCalls)
  {
    Draw(drawCall);
  }
}

TResult CGeometryPass::CreateRenderTarget(std::unique_ptr<rhi::IRenderTarget>& renderTarget, std::unique_ptr<rhi::IShaderView>& shaderView)
{
  CBackend& backend = m_renderer.GetBackend();

  rhi::TSurfaceCreateInfo surfaceCreateInfo = backend.GetSurface().GetCreateInfo();
  rhi::TRenderTargetCreateInfo createInfo
  {
    .m_width  = surfaceCreateInfo.m_width,
    .m_height = surfaceCreateInfo.m_height  
  };

  CGE_TRY(backend.GetInstance().CreateRenderTarget(createInfo, renderTarget));

  shaderView = renderTarget->CreateShaderView();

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

  CGE_TRY(backend.GetInstance().CreateDepthBuffer(createInfo, m_GBuffer.m_pDepthBuffer));

  CreateShaderViewFromDepthBuffer();

  return TResult::Okay();
}

void CGeometryPass::CreateShaderViewFromDepthBuffer()
{
  m_GBufferShare.m_pShaderView_Depth = m_GBuffer.m_pDepthBuffer->CreateShaderView();
}

void CGeometryPass::RegisterShaderViews()
{
  CPassRegistration& passRegistration = m_renderer.GetRenderGraph().GetPassRegistration();

  passRegistration.RegisterPass(SHADER_VIEW_DEPTH_NAME   , m_GBufferShare.m_pShaderView_Depth   .get());
  passRegistration.RegisterPass(SHADER_VIEW_ALBEDO_NAME  , m_GBufferShare.m_pShaderView_Albedo  .get());
  passRegistration.RegisterPass(SHADER_VIEW_NORMAL_NAME  , m_GBufferShare.m_pShaderView_Normal  .get());
  passRegistration.RegisterPass(SHADER_VIEW_MATERIAL_NAME, m_GBufferShare.m_pShaderView_Material.get());
}

TResult CGeometryPass::CreateVertexShaderData()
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

void CGeometryPass::SetVertexShaderData(const TGeometryPassVertexShaderData& data)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  rhi::TBufferUpdateInfo updateInfo
  {
    .m_pData = (void*)&data
  };

  pipeline.UpdateBuffer(m_pVertexShaderData.get(), updateInfo);
  pipeline.BindVertexShaderResources(FRAME_VS_BUFFER_START_SLOT, m_pVertexShaderData.get());
}

void CGeometryPass::Draw(const TDrawCall& drawCall)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  BindShaderData(drawCall.m_shaderData);

  pipeline.BindVertexDescriptor(drawCall.m_pDrawItem->GetSharedMeshResources().m_pVertexDescriptor.get());
  pipeline.BindVertexBuffer    (drawCall.m_pDrawItem->GetGeometryBuffer().m_pVertexBuffer.get());
  pipeline.BindIndexBuffer     (drawCall.m_pDrawItem->GetGeometryBuffer().m_pIndexBuffer.get());
  pipeline.BindVertexShader    (drawCall.m_pDrawItem->GetSharedMeshResources().m_pGeometryPassVertexShader.get());
  pipeline.BindPixelShader     (drawCall.m_pDrawItem->GetSharedMeshResources().m_pGeometryPassPixelShader.get());
  pipeline.BindSampler         (drawCall.m_pDrawItem->GetSharedMeshResources().m_pSampler.get());
  pipeline.BindTextures        (MESH_TEXTURES_SLOT, drawCall.m_pDrawItem->GetTextures());
  pipeline.BindRasterizerState (drawCall.m_pDrawItem->GetSharedMeshResources().m_pRasterizerState.get());

  pipeline.DrawIndexed(drawCall.m_pDrawItem->GetCreateInfo().m_indexCount);
}

void CGeometryPass::BindShaderData(const std::vector<CShaderData*>& shaderData)
{
  rhi::IPipeline& pipeline = m_renderer.GetBackend().GetPipeline();

  size_t vertexShaderIndex = ITEM_VS_BUFFER_START_SLOT;
  size_t pixelShaderIndex  = ITEM_PS_BUFFER_START_SLOT;

  for (auto* data : shaderData)
  {
    data->UpdateBuffer();

    if (data->GetCreateInfo().m_destination == EShaderDataDestination::Vertex)
    {
      pipeline.BindVertexShaderResources(vertexShaderIndex++, data->GetBuffer());
    }
    else if (data->GetCreateInfo().m_destination == EShaderDataDestination::Pixel)
    {
      pipeline.BindPixelShaderResources(pixelShaderIndex++, data->GetBuffer());
    }
  }
}
}