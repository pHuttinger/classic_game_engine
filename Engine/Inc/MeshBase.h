//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Renderer/Inc/Renderer.h>
#include <Common/Inc/Blueprint.h>
#include <Renderer/Shader/Common/SharedResources.h>

namespace cge
{
class CMeshBase
{
public:

  virtual ~CMeshBase() = default;

  TResult Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo);
  TResult SetRasterizerState(const ERasterizerState state);
  void SetMaterial(const blueprint::TMaterial& material);

protected:

  TResult GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void UpdateMaterialPixelShaderData(render::CShaderData* pShaderData);

  render::CDrawItem* GetDrawItem() const { return m_pDrawItem.get(); };

private:

  std::unique_ptr<render::CDrawItem> m_pDrawItem;
  TMaterialPixelShaderData           m_materialPixelShaderData;
};
}

