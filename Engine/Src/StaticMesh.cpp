//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/StaticMesh.h"

namespace cge
{
CStaticMesh::CStaticMesh()
  : m_materialPixelShaderData
  {
    .m_metallic  = STATIC_MESH_DEFAULT_METALLIC,
    .m_roughness = STATIC_MESH_DEFAULT_ROUGHNESS,
  }
{
}

TResult CStaticMesh::Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo)
{
  CGE_TRY(renderer.GetDrawItemFactory().CreateDrawItem(createInfo, m_pDrawItem));
  return TResult::Okay();
}

TResult CStaticMesh::GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_size        = sizeof(TStaticMeshVertexShaderData),
    .m_destination = render::EShaderDataDestination::Vertex,
  };

  CGE_TRY(pShaderData->Initialize(shaderDataCreateInfo));

  return TResult::Okay();
}

TResult CStaticMesh::GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_size        = sizeof(TMaterialPixelShaderData),
    .m_destination = render::EShaderDataDestination::Pixel,
  };

  CGE_TRY(pShaderData->Initialize(shaderDataCreateInfo));

  return TResult::Okay();
}

//static
std::vector<TVertexAttribute> CStaticMesh::GetVertexAttributes()
{
  return
  {
     {EVertexAttributeUsage::Position, EVertexAttributeFormat::Float3},
     {EVertexAttributeUsage::Normal  , EVertexAttributeFormat::Float3},
     {EVertexAttributeUsage::Texcoord, EVertexAttributeFormat::Float2},
  };
}

void CStaticMesh::UpdateVertexShaderData(render::CShaderData* pShaderData, const CCamera& camera, const glm::mat4& modelMatrix)
{
  glm::mat4 projectionMatrix = camera.GetProjectionMatrix();
  glm::mat4 viewMatrix       = camera.GetViewMatrix();

  TStaticMeshVertexShaderData vertexShaderData{};
  vertexShaderData.m_mvp   = glm::transpose(projectionMatrix * viewMatrix * modelMatrix);
  vertexShaderData.m_model = glm::transpose(modelMatrix);

  TDataHandle dataHandle
  {
    .m_size  = sizeof(TStaticMeshVertexShaderData),
    .m_pData = &vertexShaderData,
  };

  pShaderData->SetData(dataHandle);
}

void CStaticMesh::UpdateMaterialPixelShaderData(render::CShaderData* pShaderData)
{
  TDataHandle dataHandle
  {
    .m_size  = sizeof(TMaterialPixelShaderData),
    .m_pData = &m_materialPixelShaderData,
  };

  pShaderData->SetData(dataHandle);
}

TResult CStaticMesh::SetRasterizerState(const ERasterizerState state)
{
  return m_pDrawItem->SetRasterizerState(state);
}
}
