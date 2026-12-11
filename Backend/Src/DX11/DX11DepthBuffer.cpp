//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/DX11/DX11DepthBuffer.h"
#include "../../Inc/DX11/DX11ShaderView.h"

namespace cge::rhi::dx11
{
CDepthBuffer::CDepthBuffer(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

TResult CDepthBuffer::Initialize(const TDepthBufferCreateInfo& createInfo)
{
  CGE_TRY(CreateTexture2D(createInfo));
  CGE_TRY(CreateDepthStencilView(createInfo));
  CGE_TRY(CreateShaderResourceView(createInfo));
  return TResult::Okay();
}

void CDepthBuffer::Clear()
{
  m_instance.GetDeviceContext()->ClearDepthStencilView(m_pDepthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

std::unique_ptr<IShaderView> CDepthBuffer::CreateShaderView()
{
  auto pShaderView = std::make_unique<CShaderView>();
  pShaderView->m_pShaderResourceView = m_pShaderResourceView.Get();
  return pShaderView;
}

TResult CDepthBuffer::CreateTexture2D(const TDepthBufferCreateInfo& createInfo)
{
  D3D11_TEXTURE2D_DESC desc{};
  desc.Width            = createInfo.m_width;
  desc.Height           = createInfo.m_height;
  desc.MipLevels        = 1;
  desc.ArraySize        = 1;
  desc.Format           = DXGI_FORMAT_R24G8_TYPELESS;
  desc.SampleDesc.Count = 1;
  desc.Usage            = D3D11_USAGE_DEFAULT;
  desc.BindFlags        = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;

  HRESULT hr = m_instance.GetDevice()->CreateTexture2D(&desc, nullptr, &m_pDepthBuffer.Get());
  CGE_HRESULT_CHECK(hr, "failed to create depthBuffer");

  return TResult::Okay();
}

TResult CDepthBuffer::CreateDepthStencilView(const TDepthBufferCreateInfo& createInfo)
{
  D3D11_DEPTH_STENCIL_VIEW_DESC desc{};
  desc.Format        = DXGI_FORMAT_D24_UNORM_S8_UINT;
  desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;

  HRESULT hr = m_instance.GetDevice()->CreateDepthStencilView(m_pDepthBuffer.Get(), &desc, &m_pDepthStencilView.Get());
  CGE_HRESULT_CHECK(hr, "failed to create depthStencilView");

  return TResult::Okay();
}

TResult CDepthBuffer::CreateShaderResourceView(const TDepthBufferCreateInfo& createInfo)
{
  D3D11_SHADER_RESOURCE_VIEW_DESC desc{};
  desc.Format              = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
  desc.ViewDimension       = D3D11_SRV_DIMENSION_TEXTURE2D;
  desc.Texture2D.MipLevels = 1;

  HRESULT hr = m_instance.GetDevice()->CreateShaderResourceView(m_pDepthBuffer.Get(), &desc, &m_pShaderResourceView.Get());
  CGE_HRESULT_CHECK(hr, "failed to create depth shaderResourceView");

  return TResult::Okay();
}
}