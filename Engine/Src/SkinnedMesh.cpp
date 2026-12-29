//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/SkinnedMesh.h"

namespace cge
{
TResult CSkinnedMesh::GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_hash        = typeid(TSkinnedMeshVertexShaderData).hash_code(),
    .m_size        = sizeof(TSkinnedMeshVertexShaderData),
    .m_destination = render::EShaderDataDestination::Vertex,
  };

  CGE_TRY(pShaderData->Initialize(shaderDataCreateInfo));

  return TResult::Okay();
}

void CSkinnedMesh::SetBoneTransforms(const std::vector<glm::mat4>& transforms)
{
  for (size_t i = 0U; i < CGE_MAX_BONES; i++)
  {
    SetBoneTransform(i, i < transforms.size() ? transforms[i] : glm::mat4(1.0f));
  }
}

void CSkinnedMesh::SetDefaultPose()
{
  std::vector<glm::mat4> transforms;
  transforms.reserve(m_pBlueprint->m_bones.size());

  for (size_t i = 0U; i < m_pBlueprint->m_bones.size(); i++)
  {
    const blueprint::TBone* pBone = m_pBlueprint->m_bones[i];

    const glm::mat4 transform                 =
      pBone->m_parentTransform                *
      pBone->m_localTransform                 *
      m_pBlueprint->m_bones[i]->m_offsetMatrix;

    transforms.push_back(transform);
  }

  SetBoneTransforms(transforms);
}

//TODO resort methods
void CSkinnedMesh::SetBoneTransform(const size_t boneIndex, const glm::mat4& transform)
{
  if (boneIndex < CGE_MAX_BONES)
  {
    m_vertexShaderData.m_bones[boneIndex] = glm::transpose(transform);
  }
}

//static
std::vector<TVertexAttribute> CSkinnedMesh::GetVertexAttributes()
{
  return
  {
     { EVertexAttributeUsage::Position    , EVertexAttributeFormat::Float3 },
     { EVertexAttributeUsage::Normal      , EVertexAttributeFormat::Float3 },
     { EVertexAttributeUsage::Texcoord    , EVertexAttributeFormat::Float2 },
     { EVertexAttributeUsage::BlendIndices, EVertexAttributeFormat::UInt4 },
     { EVertexAttributeUsage::BlendWeights, EVertexAttributeFormat::Float4 },
  };
}

void CSkinnedMesh::UpdateVertexShaderData(render::CShaderData* pShaderData, const glm::mat4& model)
{
  m_vertexShaderData.m_model = glm::transpose(model);

  TDataHandle dataHandle
  {
    .m_size = sizeof(TSkinnedMeshVertexShaderData),
    .m_pData = &m_vertexShaderData,
  };

  pShaderData->SetData(dataHandle);
}
}
