//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/DX11/DX11Pipeline.h"
#include "../../Inc/DX11/DX11RenderTarget.h"
#include "../../Inc/DX11/DX11DepthBuffer.h"
#include "../../Inc/DX11/DX11VertexShader.h"
#include "../../Inc/DX11/DX11PixelShader.h"
#include "../../Inc/DX11/DX11Sampler.h"
#include "../../Inc/DX11/DX11Buffer.h"
#include "../../Inc/DX11/DX11VertexDescriptor.h"
#include "../../Inc/DX11/DX11RasterizerState.h"
#include "../../Inc/DX11/DX11Texture.h"
#include "../../Inc/DX11/DX11ShaderView.h"

namespace cge::rhi::dx11
{
CPipeline::CPipeline(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

void CPipeline::Present()
{
  m_instance.GetSwapChain()->Present(0, 0);
}

void CPipeline::SetVertexTopology(EVertexTopology topology)
{
  D3D11_PRIMITIVE_TOPOLOGY dx11Topology;
  switch (topology)
  {
    case EVertexTopology::PointList    : dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_POINTLIST    ; break;
    case EVertexTopology::LineList     : dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST     ; break;
    case EVertexTopology::LineStrip    : dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP    ; break;
    case EVertexTopology::TriangleList : dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST ; break;
    case EVertexTopology::TriangleStrip: dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP; break;
    default                            : dx11Topology = D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED    ; break;
  }
  m_instance.GetDeviceContext()->IASetPrimitiveTopology(dx11Topology);
}

void CPipeline::SetViewport(const TViewport& viewport)
{
  D3D11_VIEWPORT dx11Viewport{};
  dx11Viewport.TopLeftX = viewport.m_offset.x;
  dx11Viewport.TopLeftY = viewport.m_offset.y;
  dx11Viewport.Width    = viewport.m_size.x;
  dx11Viewport.Height   = viewport.m_size.y;
  dx11Viewport.MinDepth = 0.0f;
  dx11Viewport.MaxDepth = 1.0f;

  m_instance.GetDeviceContext()->RSSetViewports(1U, &dx11Viewport);
}

void CPipeline::BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer)
{
  CDepthBuffer* pDepthBuffer = static_cast<CDepthBuffer*>(depthBuffer);
  std::vector<ID3D11RenderTargetView*> renderTargetViews;
  for (IRenderTarget* renderTarget : renderTargets)
  {
    renderTargetViews.push_back(static_cast<CRenderTarget*>(renderTarget)->GetRenderTargetView());
  }

  ID3D11DepthStencilView* pDepthStencilView = nullptr;
  if (depthBuffer != nullptr)
  {
    pDepthStencilView = pDepthBuffer->GetDepthStencilView();
  }

  m_instance.GetDeviceContext()->OMSetRenderTargets(renderTargets.size(), renderTargetViews.data(), pDepthStencilView);
}

void CPipeline::BindVertexShader(IVertexShader* vertexShader)
{
  if (m_bindCache.m_pVertexShader == vertexShader)
  {
    return;
  }

  CVertexShader* pVertexShader = static_cast<CVertexShader*>(vertexShader);
  m_instance.GetDeviceContext()->VSSetShader(pVertexShader->GetVertexShader(), nullptr, 0);

  m_bindCache.m_pVertexShader = vertexShader;
}

void CPipeline::BindPixelShader(IPixelShader* pixelShader)
{
  if (m_bindCache.m_pPixelShader == pixelShader)
  {
    return;
  }

  CPixelShader* pPixelShader = static_cast<CPixelShader*>(pixelShader);
  m_instance.GetDeviceContext()->PSSetShader(pPixelShader->GetPixelShader(), nullptr, 0);

  m_bindCache.m_pPixelShader = pixelShader;
}

void CPipeline::BindPixelShaderResources(size_t startSlot, const std::vector<IShaderView*>& shaderViews)
{
  std::vector<ID3D11ShaderResourceView*> shaderResourceViews;
  for (IShaderView* shaderView : shaderViews)
  {
    shaderResourceViews.push_back(static_cast<CShaderView*>(shaderView)->GetShaderResourceView());
  }

  m_instance.GetDeviceContext()->PSSetShaderResources(startSlot, shaderResourceViews.size(), shaderResourceViews.data());
}

void CPipeline::BindPixelShaderResources(size_t slot, IBuffer* pBuffer)
{
  if (m_bindCache.m_pixelShaderBufferSlot == slot && m_bindCache.m_pPixelShaderBuffer == pBuffer)
  {
    return;
  }

  ID3D11Buffer* buffer = static_cast<CBuffer*>(pBuffer)->GetBuffer();
  m_instance.GetDeviceContext()->PSSetConstantBuffers(slot, 1U, &buffer);

  m_bindCache.m_pixelShaderBufferSlot = slot;
  m_bindCache.m_pPixelShaderBuffer = pBuffer;
}

void CPipeline::BindVertexShaderResources(size_t slot, IBuffer* pBuffer)
{
  if (m_bindCache.m_vertexShaderBufferSlot == slot && m_bindCache.m_pVertexShaderBuffer == pBuffer)
  {
    return;
  }

  ID3D11Buffer* buffer = static_cast<CBuffer*>(pBuffer)->GetBuffer();
  m_instance.GetDeviceContext()->VSSetConstantBuffers(slot, 1U, &buffer);

  m_bindCache.m_vertexShaderBufferSlot = slot;
  m_bindCache.m_pVertexShaderBuffer = pBuffer;
}

void CPipeline::BindSampler(ISampler* sampler)
{
  if (m_bindCache.m_pSampler == sampler)
  {
    return;
  }

  CSampler* pSampler = static_cast<CSampler*>(sampler);
  ID3D11SamplerState* samplers[] = { pSampler->GetSamplerState() };
  m_instance.GetDeviceContext()->PSSetSamplers(0U, 1U, samplers);

  m_bindCache.m_pSampler = sampler;
}

void CPipeline::BindSamplers(const std::vector<ISampler*>& samplers)
{
  std::vector<ID3D11SamplerState*> dx11Samplers;
  dx11Samplers.reserve(samplers.size());
  for (auto* pSampler : samplers)
  {
    dx11Samplers.push_back(static_cast<CSampler*>(pSampler)->GetSamplerState());
  }
  m_instance.GetDeviceContext()->PSSetSamplers(0U, dx11Samplers.size(), dx11Samplers.data());

  m_bindCache.m_pSampler = nullptr;
}

void CPipeline::BindVertexDescriptor(IVertexDescriptor* vertexDescriptor)
{
  if (m_bindCache.m_pVertexDescriptor == vertexDescriptor)
  {
    return;
  }

  CVertexDescriptor* pVertexDescriptor = static_cast<CVertexDescriptor*>(vertexDescriptor);
  m_instance.GetDeviceContext()->IASetInputLayout(pVertexDescriptor->GetInputLayout());

  m_bindCache.m_pVertexDescriptor = vertexDescriptor;
}

void CPipeline::BindVertexBuffer(IBuffer* vertexBuffer)
{
  if (m_bindCache.m_pVertexBuffer == vertexBuffer)
  {
    return;
  }

  CBuffer* pBuffer = static_cast<CBuffer*>(vertexBuffer);
  UINT stride = pBuffer->GetCreateInfo().m_stride;
  UINT offset = 0;
  ID3D11Buffer* buffers[] = { pBuffer->GetBuffer() };
  m_instance.GetDeviceContext()->IASetVertexBuffers(0U, 1U, buffers, &stride, &offset);

  m_bindCache.m_pVertexBuffer = vertexBuffer;
}

void CPipeline::BindIndexBuffer(IBuffer* indexBuffer)
{
  if (m_bindCache.m_pIndexBuffer == indexBuffer)
  {
    return;
  }

  CBuffer* pBuffer = static_cast<CBuffer*>(indexBuffer);
  m_instance.GetDeviceContext()->IASetIndexBuffer(pBuffer->GetBuffer(), DXGI_FORMAT_R32_UINT, 0);

  m_bindCache.m_pIndexBuffer = indexBuffer;
}

void CPipeline::UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo)
{
  CBuffer* pBuffer = static_cast<CBuffer*>(buffer);
  m_instance.GetDeviceContext()->UpdateSubresource(pBuffer->GetBuffer(), 0U, nullptr, updateInfo.m_pData, 0U, 0U);
}

void CPipeline::BindRasterizerState(IRasterizerState* rasterizerState)
{
  if (m_bindCache.m_pRasterizerState == rasterizerState)
  {
    return;
  }

  CRasterizerState* pRasterizerState = static_cast<CRasterizerState*>(rasterizerState);
  m_instance.GetDeviceContext()->RSSetState(pRasterizerState->GetRasterizerState());

  m_bindCache.m_pRasterizerState = rasterizerState;
}

void CPipeline::BindTextures(size_t startSlot, const std::vector<ITexture*> textures)
{
  if (m_bindCache.m_texturesSlot == startSlot && m_bindCache.m_textures == textures)
  {
    return;
  }

  std::vector<ID3D11ShaderResourceView*> shaderResourceViews;
  for (auto& pTexture : textures)
  {
    shaderResourceViews.push_back(static_cast<CTexture*>(pTexture)->GetShaderResourceView());
  }

  m_instance.GetDeviceContext()->PSSetShaderResources(startSlot, shaderResourceViews.size(), shaderResourceViews.data());

  m_bindCache.m_texturesSlot = startSlot;
  m_bindCache.m_textures = textures;
}

void CPipeline::ResetPixelShader()
{
  if (m_bindCache.m_pPixelShader == nullptr)
  {
    return;
  }

  m_instance.GetDeviceContext()->PSSetShader(nullptr, nullptr, 0);

  m_bindCache.m_pPixelShader = nullptr;
}

void CPipeline::DrawIndexed(uint32_t indexCount)
{
  m_instance.GetDeviceContext()->DrawIndexed(indexCount, 0, 0);
}
}