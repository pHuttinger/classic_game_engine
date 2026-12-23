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
  CAnimator         m_animator = CAnimator(*m_pSkinnedMesh);
};

//----------------------------------------------------
// TStaticMeshInstance
//----------------------------------------------------
class CActor final
{
public:

  CActor(CInstance& instance);

  TResult AddStaticMesh(CStaticMesh* pStaticMesh);
  TResult AddSkinnedMesh(CSkinnedMesh* pSkinnedMesh);
  void AddChild(CActor* pChild);

  // Animation control functions for skinned meshes
  void SetAnimation(const size_t skinnedMeshIndex, const std::string& name);
  void Play(const size_t skinnedMeshIndex, const float deltaTime);
  void StopAnimation(const size_t skinnedMeshIndex);

  CTransform& GetTransform() { return m_transform; }
  const std::vector<TStaticMeshInstance>& GetStaticMeshes() const { return m_staticMeshes; }
  const std::vector<TSkinnedMeshInstance>& GetSkinnedMeshes() const { return m_skinnedMeshes; }
  const std::vector<CActor*> GetChilds() const { return m_childs; }

private:

  CInstance&                        m_instance;
  CTransform                        m_transform;
  std::vector<TStaticMeshInstance>  m_staticMeshes;
  std::vector<TSkinnedMeshInstance> m_skinnedMeshes;
  std::vector<CActor*>              m_childs;
};
}