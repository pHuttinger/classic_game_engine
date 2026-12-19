//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/DX11/DX11Sampler.h"

namespace cge::rhi::dx11
{
CSampler::CSampler(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

TResult CSampler::Initialize(const TSamplerCreateInfo& createInfo)
{
  D3D11_SAMPLER_DESC desc{};
  desc.Filter         = GetDX11Filter(createInfo.m_filter);
  desc.AddressU       = D3D11_TEXTURE_ADDRESS_WRAP;
  desc.AddressV       = D3D11_TEXTURE_ADDRESS_WRAP;
  desc.AddressW       = D3D11_TEXTURE_ADDRESS_WRAP;
  desc.MaxAnisotropy  = 16;
  desc.ComparisonFunc = GetDX11ComparisonFunc(createInfo.m_comparison);
  desc.MinLOD         = 0;
  desc.MaxLOD         = D3D11_FLOAT32_MAX;

  HRESULT hr = m_instance.GetDevice()->CreateSamplerState(&desc, &m_pSamplerState.Get());
  CGE_HRESULT_CHECK(hr, "Failed to create SamplerState");

  return TResult::Okay();
}

D3D11_FILTER CSampler::GetDX11Filter(const ESamplerFilter filter) const
{
  switch (filter)
  {
    case ESamplerFilter::Point      : return D3D11_FILTER_MIN_MAG_MIP_POINT;
    case ESamplerFilter::Anisotropic: return D3D11_FILTER_ANISOTROPIC;
    case ESamplerFilter::Linear     : return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    case ESamplerFilter::Comparison : return D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
  }

  return D3D11_FILTER_MIN_MAG_MIP_POINT;
}

D3D11_COMPARISON_FUNC CSampler::GetDX11ComparisonFunc(const EComparison func) const
{
  if (func == EComparison::LessEqual)
  {
    return D3D11_COMPARISON_LESS_EQUAL;
  }

  return D3D11_COMPARISON_ALWAYS;
}
}