//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Actor.h"
#include "../Inc/Instance.h"

namespace cge
{
CActor::CActor(CInstance& instance)
  : m_instance(instance)
{
}

TResult CActor::AddStaticMesh(CStaticMesh* pStaticMesh)
{
  std::shared_ptr<render::CShaderData> pVertexShaderData;
  CGE_TRY(pStaticMesh->GetVertexShaderData(m_instance.GetRenderProxy().GetRenderer(), pVertexShaderData));

  std::shared_ptr<render::CShaderData> pPixelShaderData;
  CGE_TRY(pStaticMesh->GetMaterialPixelShaderData(m_instance.GetRenderProxy().GetRenderer(), pPixelShaderData));

  TStaticMeshInstance staticMeshContext
  {
    .m_pStaticMesh       = pStaticMesh,
    .m_pVertexShaderData = pVertexShaderData,
    .m_pPixelShaderData  = pPixelShaderData,
  };

  m_staticMeshes.push_back(staticMeshContext);
  return TResult::Okay();
}

TResult CActor::AddSkinnedMesh(CSkinnedMesh* pSkinnedMesh)
{
  std::shared_ptr<render::CShaderData> pVertexShaderData;
  CGE_TRY(pSkinnedMesh->GetVertexShaderData(m_instance.GetRenderProxy().GetRenderer(), pVertexShaderData));

  std::shared_ptr<render::CShaderData> pPixelShaderData;
  CGE_TRY(pSkinnedMesh->GetMaterialPixelShaderData(m_instance.GetRenderProxy().GetRenderer(), pPixelShaderData));

  TSkinnedMeshInstance skinnedMeshContext
  {
    .m_pSkinnedMesh      = pSkinnedMesh,
    .m_pVertexShaderData = pVertexShaderData,
    .m_pPixelShaderData  = pPixelShaderData,
  };

  m_skinnedMeshes.push_back(skinnedMeshContext);
  return TResult::Okay();
}

void CActor::AddChild(CActor* pChild)
{
  m_childs.push_back(pChild);
}

void CActor::SetAnimation(const size_t skinnedMeshIndex, const std::string& name)
{
  if (skinnedMeshIndex < m_skinnedMeshes.size())
  {
    m_skinnedMeshes[skinnedMeshIndex].m_animator.Set(name);
  }
}

void CActor::Play(const size_t skinnedMeshIndex, const float deltaTime)
{
  if (skinnedMeshIndex < m_skinnedMeshes.size())
  {
    m_skinnedMeshes[skinnedMeshIndex].m_animator.Play(deltaTime);
  }
}

void CActor::StopAnimation(const size_t skinnedMeshIndex)
{
  if (skinnedMeshIndex < m_skinnedMeshes.size())
  {
    m_skinnedMeshes[skinnedMeshIndex].m_animator.Reset();
  }
}
}