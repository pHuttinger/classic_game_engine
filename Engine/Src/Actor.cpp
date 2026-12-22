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

TResult CActor::SetStaticMesh(CStaticMesh* pStaticMesh)
{
  std::shared_ptr<render::CShaderData> pVertexShaderData;
  CGE_TRY(pStaticMesh->GetVertexShaderData(m_instance.GetRenderProxy().GetRenderer(), pVertexShaderData));

  std::shared_ptr<render::CShaderData> pPixelShaderData;
  CGE_TRY(pStaticMesh->GetMaterialPixelShaderData(m_instance.GetRenderProxy().GetRenderer(), pPixelShaderData));

  m_pStaticMeshInstance = std::make_unique<TStaticMeshInstance>();
  m_pStaticMeshInstance->m_pStaticMesh       = pStaticMesh;
  m_pStaticMeshInstance->m_pVertexShaderData = pVertexShaderData;
  m_pStaticMeshInstance->m_pPixelShaderData  = pPixelShaderData;

  return TResult::Okay();
}

TResult CActor::SetSkinnedMesh(CSkinnedMesh* pSkinnedMesh)
{
  std::shared_ptr<render::CShaderData> pVertexShaderData;
  CGE_TRY(pSkinnedMesh->GetVertexShaderData(m_instance.GetRenderProxy().GetRenderer(), pVertexShaderData));

  std::shared_ptr<render::CShaderData> pPixelShaderData;
  CGE_TRY(pSkinnedMesh->GetMaterialPixelShaderData(m_instance.GetRenderProxy().GetRenderer(), pPixelShaderData));

  m_pSkinnedMeshInstance = std::make_unique<TSkinnedMeshInstance>();
  m_pSkinnedMeshInstance->m_pSkinnedMesh      = pSkinnedMesh;
  m_pSkinnedMeshInstance->m_pVertexShaderData = pVertexShaderData;
  m_pSkinnedMeshInstance->m_pPixelShaderData  = pPixelShaderData;

  m_pSkinnedMeshInstance->m_pAnimator = std::make_unique<CAnimator>(*m_pSkinnedMeshInstance->m_pSkinnedMesh);

  return TResult::Okay();
}

void CActor::AddChild(CActor* pChild)
{
  m_childs.push_back(pChild);
}

void CActor::SetAnimation(const std::string& name)
{
  if (m_pSkinnedMeshInstance != nullptr)
  {
    m_pSkinnedMeshInstance->m_pAnimator->Set(name);
  }
}

void CActor::Play(const float deltaTime)
{
  if (m_pSkinnedMeshInstance != nullptr)
  {
    m_pSkinnedMeshInstance->m_pAnimator->Play(deltaTime);
  }
}

void CActor::StopAnimation()
{
  if (m_pSkinnedMeshInstance != nullptr)
  {
    m_pSkinnedMeshInstance->m_pAnimator->Reset();
  }
}
}