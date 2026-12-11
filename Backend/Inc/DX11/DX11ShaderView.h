//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../ShaderView.h"
#include "DX11Instance.h"

namespace cge::rhi::dx11
{
class CShaderView final : public IShaderView
{
friend class CDepthBuffer;
friend class CRenderTarget;

public:

  ID3D11ShaderResourceView* GetShaderResourceView() { return m_pShaderResourceView; }

private:

  ID3D11ShaderResourceView* m_pShaderResourceView = nullptr;
};
}