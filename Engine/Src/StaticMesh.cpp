//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/StaticMesh.h"

namespace cge
{
TResult CStaticMesh::GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_hash        = typeid(TStaticMeshVertexShaderData).hash_code(),
    .m_size        = sizeof(TStaticMeshVertexShaderData),
    .m_destination = render::EShaderDataDestination::Vertex,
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

void CStaticMesh::UpdateVertexShaderData(render::CShaderData* pShaderData, const glm::mat4& model)
{
  TStaticMeshVertexShaderData vertexShaderData
  {
    .m_model = glm::transpose(model),
  };

  TDataHandle dataHandle
  {
    .m_size  = sizeof(TStaticMeshVertexShaderData),
    .m_pData = &vertexShaderData,
  };

  pShaderData->SetData(dataHandle);
}
}
