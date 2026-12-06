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
      m_vertexShaderData.m_bones[i] = glm::transpose(glm::mat4(1.0f));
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

    transforms.push_back(glm::transpose(defaultPoseMatrix));
  }

  SetBoneTransforms(transforms);
}

void CSkinnedMesh::KeyframeTest()
{
  auto& anim = m_pAnimationContext->m_animations[0];

  for (auto& channel : anim.m_channels)
  {
    glm::vec3 pos   = channel.m_positionKeys[7];
    glm::vec3 scale = channel.m_scaleKeys   [7];
    glm::quat rot   = channel.m_rotationKeys[7];

    if (m_pAnimationContext->m_boneMap.find(channel.m_nodeName) != m_pAnimationContext->m_boneMap.end())
    {
      CTransform transform;
      transform.SetPosition(pos);
      transform.SetRotation(rot);
      transform.SetScale(scale);

      TBoneModel& boneModel = m_pAnimationContext->m_boneMap[channel.m_nodeName];
      boneModel.m_localKeyframeTransform = transform.GetModelMatrix();
    }
  }

  //-----------------------------------------------

  ApplyKeyframeTransforms(*m_pAnimationContext->m_pRootBone, glm::mat4(1.0f));

  //-----------------------------------------------

  std::vector<glm::mat4> transforms;
  for (auto& kv : m_pAnimationContext->m_boneMap)
  {
    transforms.push_back(kv.second.m_finalKeyframeTransform);
  }
  SetBoneTransforms(transforms);
}

void CSkinnedMesh::ApplyKeyframeTransforms(TBoneModel& boneNode, const glm::mat4& parentTransform)
{
  const glm::mat4 globalInverse =
    m_pAnimationContext->m_globalInverseTransform;

  const glm::mat4 globalTransform     =
    parentTransform                   *
    boneNode.m_localKeyframeTransform ;    

  const glm::mat4 finalTransform      =
    globalInverse                     *
    parentTransform                   *
    boneNode.m_localKeyframeTransform *
    boneNode.m_offsetMatrix           ;

  boneNode.m_finalKeyframeTransform = finalTransform;

  for (auto* child : boneNode.m_children)
  {
    ApplyKeyframeTransforms(*child, globalTransform);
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

TResult CSkinnedMesh::SetRasterizerState(const ERasterizerState state)
{
  return m_pDrawItem->SetRasterizerState(state);
}
}
