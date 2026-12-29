//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/MeshBase.h"

namespace cge
{
TResult CMeshBase::Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo)
{
  CGE_TRY(renderer.GetDrawItemFactory().CreateDrawItem(createInfo, m_pDrawItem));
  return TResult::Okay();
}

TResult CMeshBase::GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_hash        = typeid(TMaterialPixelShaderData).hash_code(),
    .m_size        = sizeof(TMaterialPixelShaderData),
    .m_destination = render::EShaderDataDestination::Pixel,
  };

  CGE_TRY(pShaderData->Initialize(shaderDataCreateInfo));
  return TResult::Okay();
}

void CMeshBase::UpdateMaterialPixelShaderData(render::CShaderData* pShaderData)
{
  TDataHandle dataHandle
  {
    .m_size  = sizeof(TMaterialPixelShaderData),
    .m_pData = &m_materialPixelShaderData,
  };

  pShaderData->SetData(dataHandle);
}

TResult CMeshBase::SetRasterizerState(const ERasterizerState state)
{
  return m_pDrawItem->SetRasterizerState(state);
}

void CMeshBase::SetMaterial(const blueprint::TMaterial& material)
{
  m_materialPixelShaderData.m_baseColor = material.m_baseColor;
  m_materialPixelShaderData.m_roughness = material.m_roughness;
  m_materialPixelShaderData.m_metallic  = material.m_metallic;
  m_materialPixelShaderData.m_emissive  = material.m_emissive;
}
}
