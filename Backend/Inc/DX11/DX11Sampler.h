//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Sampler.h"
#include "DX11Instance.h"

namespace cge::rhi::dx11
{
class CSampler final : public ISampler
{
public:

  CSampler(IInstance& instance);

  TResult Initialize(const TSamplerCreateInfo& createInfo) override;

  ID3D11SamplerState* GetSamplerState() { return m_pSamplerState.Get(); }

private:

  D3D11_FILTER GetDX11Filter(const ESamplerFilter filter) const;
  D3D11_COMPARISON_FUNC GetDX11ComparisonFunc(const EComparison func) const;

  CInstance& m_instance;

  CComPtr<ID3D11SamplerState> m_pSamplerState;
};
}