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

TNode* CActor::CreateNode(const std::string& name)
{
  if (m_nodeMap.find(name) == m_nodeMap.end())
  {
    m_nodeMap[name] = TNode();
  }

  TNode* pNode = &m_nodeMap[name];

  if (m_nodeMap.size() == 1U)
  {
    m_pRootNode = pNode;
  }

  return pNode;
}

void CActor::AttachNode(const std::string& parentNodeName, TNode* pNode)
{
  if (m_nodeMap.find(parentNodeName) == m_nodeMap.end())
  {
    return;
  }

  TNode& parentNode = m_nodeMap[parentNodeName];
  parentNode.m_childs.push_back(pNode);
}

TResult CActor::AttachStaticMeshToNode(const std::string& nodeName, CStaticMesh* pStaticMesh)
{
  if (m_nodeMap.find(nodeName) == m_nodeMap.end())
  {
    return TResult::Error("node '" + nodeName + "' not found");
  }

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

  m_nodeMap[nodeName].m_staticMeshes.push_back(staticMeshContext);

  return TResult::Okay();
}

TResult CActor::AttachSkinnedMeshToNode(const std::string& nodeName, CSkinnedMesh* pSkinnedMesh)
{
  if (m_nodeMap.find(nodeName) == m_nodeMap.end())
  {
    return TResult::Error("node '" + nodeName + "' not found");
  }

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

  m_nodeMap[nodeName].m_skinnedMeshes.push_back(skinnedMeshContext);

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