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
// TPipelineBindCache
//----------------------------------------------------
struct TPipelineBindCache final
{
  IVertexShader*         m_pVertexShader           = nullptr;
  IPixelShader*          m_pPixelShader            = nullptr;
  IBuffer*               m_pVertexShaderBuffer     = nullptr;
  size_t                 m_vertexShaderBufferSlot  = 0U;
  IBuffer*               m_pPixelShaderBuffer      = nullptr;
  size_t                 m_pixelShaderBufferSlot   = 0U;
  ISampler*              m_pSampler                = nullptr;
  IVertexDescriptor*     m_pVertexDescriptor       = nullptr;
  IBuffer*               m_pVertexBuffer           = nullptr;
  IBuffer*               m_pIndexBuffer            = nullptr;
  IRasterizerState*      m_pRasterizerState        = nullptr;
  std::vector<ITexture*> m_textures;
  size_t                 m_texturesSlot            = 0U;
};

//----------------------------------------------------
// TViewport
//----------------------------------------------------
struct TViewport final
{
  glm::vec2 m_offset = glm::vec2(0.0f);
  glm::vec2 m_size   = glm::vec2(0.0f);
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
  virtual void SetViewport(const TViewport& viewport) = 0;
  virtual void BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer) = 0;
  virtual void BindVertexShader(IVertexShader* vertexShader) = 0;
  virtual void BindPixelShader(IPixelShader* pixelShader) = 0;
  virtual void BindPixelShaderResources(size_t startSlot, const std::vector<IShaderView*>& shaderViews) = 0;
  virtual void BindPixelShaderResources(size_t slot, IBuffer* pBuffer) = 0;
  virtual void BindVertexShaderResources(size_t slot, IBuffer* pBuffer) = 0;
  virtual void BindSampler(ISampler* sampler) = 0;
  virtual void BindSamplers(const std::vector<ISampler*>& samplers) = 0;
  virtual void BindVertexDescriptor(IVertexDescriptor* vertexDescriptor) = 0;
  virtual void BindVertexBuffer(IBuffer* vertexBuffer) = 0;
  virtual void BindIndexBuffer(IBuffer* indexBuffer) = 0;
  virtual void UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo) = 0;
  virtual void BindRasterizerState(IRasterizerState* rasterizerState) = 0;
  virtual void BindTextures(size_t startSlot, const std::vector<ITexture*> textures) = 0;
  virtual void ResetPixelShader() = 0;
  virtual void DrawIndexed(uint32_t indexCount) = 0;
};
}