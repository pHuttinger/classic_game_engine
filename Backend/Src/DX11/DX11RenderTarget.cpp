//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/DX11/DX11RenderTarget.h"
#include "../../Inc/DX11/DX11ShaderView.h"

namespace cge::rhi::dx11
{
CRenderTarget::CRenderTarget(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

TResult CRenderTarget::Initialize(const TRenderTargetCreateInfo& createInfo)
{
  CGE_TRY(CreateTexture2D(createInfo));
  CGE_TRY(CreateRenderTargetView());
  CGE_TRY(CreateShaderResourceView());
  return TResult::Okay();
}

void CRenderTarget::Clear(const glm::vec4& color)
{
  m_instance.GetDeviceContext()->ClearRenderTargetView(m_pRenderTargetView.Get(), D3DXCOLOR(color.r, color.g, color.b, color.a));
}

std::unique_ptr<IShaderView> CRenderTarget::CreateShaderView()
{
  auto pShaderView = std::make_unique<CShaderView>();
  pShaderView->m_pShaderResourceView = m_pShaderResourceView.Get();
  return pShaderView;
} 

TResult CRenderTarget::CreateTexture2D(const TRenderTargetCreateInfo& createInfo)
{
  D3D11_TEXTURE2D_DESC desc{};
  desc.Width          = createInfo.m_width;
  desc.Height         = createInfo.m_height;
  desc.MipLevels      = 1;
  desc.ArraySize      = 1;
  desc.Format         = CGE_DEFAULT_DXGI_FORMAT;
  desc.SampleDesc     = { 1, 0 };
  desc.Usage          = D3D11_USAGE_DEFAULT;
  desc.BindFlags      = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
  desc.CPUAccessFlags = 0;
  desc.MiscFlags      = 0;

  HRESULT hr = m_instance.GetDevice()->CreateTexture2D(&desc, nullptr, &m_pTexture.Get());
  CGE_HRESULT_CHECK(hr, "Can't create Texture2D");

  return TResult::Okay();
}

TResult CRenderTarget::CreateRenderTargetView()
{
  HRESULT hr = m_instance.GetDevice()->CreateRenderTargetView(m_pTexture.Get(), nullptr, &m_pRenderTargetView.Get());
  CGE_HRESULT_CHECK(hr, "Can't create RenderTargetView");

  return TResult::Okay();
}

TResult CRenderTarget::CreateShaderResourceView()
{
  D3D11_SHADER_RESOURCE_VIEW_DESC desc{};
  desc.Format                    = CGE_DEFAULT_DXGI_FORMAT;
  desc.ViewDimension             = D3D11_SRV_DIMENSION_TEXTURE2D;
  desc.Texture2D.MipLevels       = 1;
  desc.Texture2D.MostDetailedMip = 0;

  HRESULT hr = m_instance.GetDevice()->CreateShaderResourceView(m_pTexture.Get(), &desc, &m_pShaderResourceView.Get());
  CGE_HRESULT_CHECK(hr, "Can't create ShaderResourceView");

  return TResult::Okay();
}
}