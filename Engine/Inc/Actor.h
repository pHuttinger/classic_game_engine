//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Transform.h"
#include "StaticMesh.h"
#include "SkinnedMesh.h"

namespace cge
{
class CInstance;

//----------------------------------------------------
// TShaderDataHandle
//----------------------------------------------------
using TShaderDataHandle = std::shared_ptr<render::CShaderData>;

//----------------------------------------------------
// TStaticMeshInstance
//----------------------------------------------------
struct TStaticMeshInstance final
{
  CStaticMesh*      m_pStaticMesh = nullptr;
  TShaderDataHandle m_pVertexShaderData;
  TShaderDataHandle m_pPixelShaderData;
};

//----------------------------------------------------
// TSkinnedMeshInstance
//----------------------------------------------------
struct TSkinnedMeshInstance final
{
  CSkinnedMesh*     m_pSkinnedMesh = nullptr;
  TShaderDataHandle m_pVertexShaderData;
  TShaderDataHandle m_pPixelShaderData;
};

//----------------------------------------------------
// TNode
//----------------------------------------------------
struct TNode final
{
  std::string                       m_name;
  glm::mat4                         m_transform = glm::mat4(1.0f);
  std::vector<TNode*>               m_childs;
  std::vector<TStaticMeshInstance>  m_staticMeshes;
  std::vector<TSkinnedMeshInstance> m_skinnedMeshes;
};

//----------------------------------------------------
// TStaticMeshInstance
//----------------------------------------------------
class CActor final
{
public:

  CActor(CInstance& instance);

  TNode* CreateNode(const std::string& name);
  void AttachNode(const std::string& parentNodeName, TNode* pNode);
  TResult AttachStaticMeshToNode(const std::string& nodeName, CStaticMesh* pStaticMesh);
  TResult AttachSkinnedMeshToNode(const std::string& nodeName, CSkinnedMesh* pSkinnedMesh);
  void AddChild(CActor* pChild);

  blueprint::TActor& GetBlueprint() { return *m_pBlueprint.get(); }
  CTransform& GetTransform() { return m_transform; }
  CAnimator& GetAnimator() { return m_animator; }
  TNode* GetRootNode() { return m_pRootNode; }
  std::vector<CSkinnedMesh*> GetSkinnedMeshes() { return m_skinnedMeshes; }
  std::vector<CActor*> GetChilds() { return m_childs; }

  void SetBlueprint(std::unique_ptr<blueprint::TActor> pBlueprint) { m_pBlueprint = std::move(pBlueprint); }

private:

  void AddSkinnedMeshForAnimator(CSkinnedMesh* pMesh);

  CInstance&                         m_instance;
  std::unique_ptr<blueprint::TActor> m_pBlueprint;
  CTransform                         m_transform;
  CAnimator                          m_animator;
  std::vector<CSkinnedMesh*>         m_skinnedMeshes;
  std::map<std::string, TNode>       m_nodeMap;
  TNode*                             m_pRootNode = nullptr;
  std::vector<CActor*>               m_childs;
};
}