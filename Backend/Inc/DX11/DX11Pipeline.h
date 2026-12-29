//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Pipeline.h"
#include "DX11Instance.h"

namespace cge::rhi::dx11
{
//----------------------------------------------------
// CPipeline
//----------------------------------------------------
class CPipeline final : public IPipeline
{
public:

  CPipeline(IInstance& instance);

  void Present() override;
  void SetVertexTopology(EVertexTopology topology) override;
  void SetViewport(const TViewport& viewport) override;
  void BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer) override;
  void BindVertexShader(IVertexShader* vertexShader) override;
  void BindPixelShader(IPixelShader* pixelShader) override;
  void BindPixelShaderResources(size_t startSlot, const std::vector<IShaderView*>& shaderViews) override;
  void BindPixelShaderResources(size_t slot, IBuffer* pBuffer) override;
  void BindVertexShaderResources(size_t slot, IBuffer* pBuffer) override;
  void BindSampler(ISampler* sampler) override;
  void BindSamplers(const std::vector<ISampler*>& samplers) override;
  void BindVertexDescriptor(IVertexDescriptor* vertexDescriptor) override;
  void BindVertexBuffer(IBuffer* vertexBuffer) override;
  void BindIndexBuffer(IBuffer* indexBuffer) override;
  void UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo) override;
  void BindRasterizerState(IRasterizerState* rasterizerState) override;
  void BindTextures(size_t startSlot, const std::vector<ITexture*> textures) override;
  void ResetPixelShader() override;
  void DrawIndexed(uint32_t indexCount) override;

private:

  CInstance& m_instance;
  TPipelineBindCache m_bindCache;
};
}