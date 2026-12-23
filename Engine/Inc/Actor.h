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
// local definitions
//----------------------------------------------------
struct TStaticMeshInstance;
struct TSkinnedMeshInstance;

//----------------------------------------------------

using TShaderDataHandle  = std::shared_ptr<render::CShaderData>;
using TAnimatorHandle    = std::unique_ptr<CAnimator>;
using TStaticMeshHandle  = std::unique_ptr<TStaticMeshInstance>;
using TSkinnedMeshHandle = std::unique_ptr<TSkinnedMeshInstance>;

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
  TAnimatorHandle   m_pAnimator;
};

//----------------------------------------------------
// CActor
//----------------------------------------------------
class CActor final
{
public:

  CActor(CInstance& instance);

  TResult SetStaticMesh(CStaticMesh* pStaticMesh);
  TResult SetSkinnedMesh(CSkinnedMesh* pSkinnedMesh);
  void AddChild(CActor* pChild);

  // Animation control functions for skinned meshes
  void SetAnimation(const std::string& name);
  void Play(const float deltaTime);
  void StopAnimation();

  CTransform& GetTransform() { return m_transform; }
  const TStaticMeshInstance* GetStaticMeshInstance() const { return m_pStaticMeshInstance.get(); }
  const TSkinnedMeshInstance* GetSkinnedMeshInstance() const { return m_pSkinnedMeshInstance.get(); }
  const std::vector<CActor*> GetChilds() const { return m_childs; }

private:

  CInstance&           m_instance;
  CTransform           m_transform;
  TStaticMeshHandle    m_pStaticMeshInstance;
  TSkinnedMeshHandle   m_pSkinnedMeshInstance;
  std::vector<CActor*> m_childs;
};
}
