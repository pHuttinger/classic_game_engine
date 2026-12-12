//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/SkinnedMesh.h"

namespace cge
{
TResult CSkinnedMesh::Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo)
{
  CGE_TRY(renderer.GetDrawItemFactory().CreateDrawItem(createInfo, m_pDrawItem));
  return TResult::Okay();
}

TResult CSkinnedMesh::GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
{
  pShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_size        = sizeof(TSkinnedMeshVertexShaderData),
    .m_destination = render::EShaderDataDestination::Vertex,
  };

  CGE_TRY(pShaderData->Initialize(shaderDataCreateInfo));

  return TResult::Okay();
}

TResult CSkinnedMesh::GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData)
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

void CSkinnedMesh::SetBoneTransforms(const std::vector<glm::mat4>& transforms)
{
  for (size_t i = 0U; i < transforms.size() && i < CGE_MAX_BONES; i++)
  {
    m_vertexShaderData.m_bones[i] = transforms[i];
  }

  if (transforms.size() < CGE_MAX_BONES)
  {
    for (size_t i = transforms.size(); i < CGE_MAX_BONES; i++)
    {
      m_vertexShaderData.m_bones[i] = glm::mat4(1.0f);
    }
  }
}

void CSkinnedMesh::SetDefaultPose()
{
  std::vector<glm::mat4> transforms;

  auto& ctx = m_pAnimationContext;
  for (auto& kv : ctx->m_boneMap)
  {
    glm::mat4 defaultPoseMatrix     =
      ctx->m_globalInverseTransform *
      kv.second.m_parentTransform   *
      kv.second.m_localTransform    *
      kv.second.m_offsetMatrix      ;

    transforms.push_back(defaultPoseMatrix);
  }

  SetBoneTransforms(transforms);
}

void CSkinnedMesh::SetBoneTransform(const size_t boneIndex, const glm::mat4& transform)
{
  if (boneIndex < CGE_MAX_BONES)
  {
    m_vertexShaderData.m_bones[boneIndex] = transform;
  }
}

//static
std::vector<TVertexAttribute> CSkinnedMesh::GetVertexAttributes()
{
  return
  {
     {EVertexAttributeUsage::Position    , EVertexAttributeFormat::Float3},
     {EVertexAttributeUsage::Normal      , EVertexAttributeFormat::Float3},
     {EVertexAttributeUsage::Texcoord    , EVertexAttributeFormat::Float2},
     {EVertexAttributeUsage::BlendIndices, EVertexAttributeFormat::UInt4 },
     {EVertexAttributeUsage::BlendWeights, EVertexAttributeFormat::Float4},
  };
}

void CSkinnedMesh::UpdateVertexShaderData(render::CShaderData* pShaderData, const CCamera& camera, const glm::mat4& modelMatrix)
{
  glm::mat4 projectionMatrix = camera.GetProjectionMatrix();
  glm::mat4 viewMatrix       = camera.GetViewMatrix();

  m_vertexShaderData.m_mvp   = glm::transpose(projectionMatrix * viewMatrix * modelMatrix);
  m_vertexShaderData.m_model = glm::transpose(modelMatrix);

  TDataHandle dataHandle
  {
    .m_size  = sizeof(TSkinnedMeshVertexShaderData),
    .m_pData = &m_vertexShaderData,
  };

  pShaderData->SetData(dataHandle);
}

void CSkinnedMesh::UpdateMaterialPixelShaderData(render::CShaderData* pShaderData)
{
  TDataHandle dataHandle
  {
    .m_size  = sizeof(TMaterialPixelShaderData),
    .m_pData = &m_materialPixelShaderData,
  };

  pShaderData->SetData(dataHandle);
}

TResult CSkinnedMesh::SetRasterizerState(const ERasterizerState state)
{
  return m_pDrawItem->SetRasterizerState(state);
}

void CSkinnedMesh::SetMaterial(const TMaterial& material)
{
  m_materialPixelShaderData.m_baseColor = material.m_baseColor;
  m_materialPixelShaderData.m_roughness = material.m_roughness;
  m_materialPixelShaderData.m_metallic  = material.m_metallic;
  m_materialPixelShaderData.m_emissive  = material.m_emissive;
}

void CSkinnedMesh::SetAnimationContext(std::shared_ptr<TAnimationContext> pContext)
{
  m_pAnimationContext = pContext;
}
}
