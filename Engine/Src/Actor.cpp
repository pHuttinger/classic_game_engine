//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Actor.h"
#include "../Inc/Instance.h"

namespace cge
{
CActor::CActor(CInstance& instance)
  : m_instance(instance)
  , m_animator(*this)
{
}

TNode* CActor::CreateNode()
{
  m_nodeStore.emplace_back(std::make_unique<TNode>());

  TNode* pNode = m_nodeStore.back().get();

  if (m_nodeStore.size() == 1U)
  {
    m_pRootNode = pNode;
  }

  return pNode;
}

TResult CActor::AttachStaticMeshToNode(TNode* pNode, CStaticMesh* pStaticMesh)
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

  pNode->m_staticMeshes.push_back(staticMeshContext);

  return TResult::Okay();
}

TResult CActor::AttachSkinnedMeshToNode(TNode* pNode, CSkinnedMesh* pSkinnedMesh)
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

  pNode->m_skinnedMeshes.push_back(skinnedMeshContext);

  AddSkinnedMeshForAnimator(pSkinnedMesh);

  return TResult::Okay();
}

void CActor::AddChild(CActor* pChild)
{
  m_childs.push_back(pChild);
}

void CActor::AddSkinnedMeshForAnimator(CSkinnedMesh* pMesh)
{
  auto existsFunc = [pMesh](CSkinnedMesh* p)
  {
    return p == pMesh;
  };

  bool exists = std::any_of(m_skinnedMeshes.cbegin(),
                            m_skinnedMeshes.cend(),
                            existsFunc);

  if (!exists)
  {
    m_skinnedMeshes.push_back(pMesh);
  }
}
}