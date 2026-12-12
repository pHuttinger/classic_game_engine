//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "RenderTarget.h"
#include "DepthBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "Sampler.h"
#include "VertexDescriptor.h"
#include "Buffer.h"
#include "RasterizerState.h"
#include "Texture.h"
#include "ShaderView.h"

namespace cge::rhi
{
//----------------------------------------------------
// EVertexTopology
//----------------------------------------------------
enum class EVertexTopology
{
  Undefined,
  PointList,
  LineList,
  LineStrip,
  TriangleList,
  TriangleStrip
};

//----------------------------------------------------
// IPipeline
//----------------------------------------------------
class IPipeline
{
public:

  virtual ~IPipeline() = default;

  virtual void Present() = 0;
  virtual void SetVertexTopology(EVertexTopology topology) = 0;
  virtual void BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer) = 0;
  virtual void BindVertexShader(IVertexShader* vertexShader) = 0;
  virtual void BindPixelShader(IPixelShader* pixelShader) = 0;
  virtual void BindPixelShaderResources(size_t startSlot, const std::vector<IShaderView*>& shaderViews) = 0;
  virtual void BindPixelShaderResources(size_t slot, IBuffer* pBuffer) = 0;
  virtual void BindVertexShaderResources(size_t slot, IBuffer* pBuffer) = 0;
  virtual void BindSampler(ISampler* sampler) = 0;
  virtual void BindVertexDescriptor(IVertexDescriptor* vertexDescriptor) = 0;
  virtual void BindVertexBuffer(IBuffer* vertexBuffer) = 0;
  virtual void BindIndexBuffer(IBuffer* indexBuffer) = 0;
  virtual void UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo) = 0;
  virtual void BindRasterizerState(IRasterizerState* rasterizerState) = 0;
  virtual void BindTextures(size_t startSlot, const std::vector<ITexture*> textures) = 0;
  virtual void DrawIndexed(uint32_t indexCount) = 0;
};
}