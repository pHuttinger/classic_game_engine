//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../DepthBuffer.h"
#include "DX11Instance.h"

namespace cge::rhi::dx11
{
class CDepthBuffer final : public IDepthBuffer
{
public:

  CDepthBuffer(IInstance& instance);

  TResult Initialize(const TDepthBufferCreateInfo& createInfo) override;
  void Clear() override;
  std::unique_ptr<IShaderView> CreateShaderView() override;

  ID3D11DepthStencilView* GetDepthStencilView() { return m_pDepthStencilView.Get(); }
  ID3D11ShaderResourceView* GetShaderResourceView() { return m_pShaderResourceView.Get(); }

private:

  TResult CreateTexture2D(const TDepthBufferCreateInfo& createInfo);
  TResult CreateDepthStencilView(const TDepthBufferCreateInfo& createInfo);
  TResult CreateShaderResourceView(const TDepthBufferCreateInfo& createInfo);

  CInstance& m_instance;

  CComPtr<ID3D11Texture2D>          m_pDepthBuffer;
  CComPtr<ID3D11DepthStencilView>   m_pDepthStencilView;
  CComPtr<ID3D11ShaderResourceView> m_pShaderResourceView;
};
}