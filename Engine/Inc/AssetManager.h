//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Actor.h"
#include "Camera.h"
#include <Common/Inc/Blueprint.h>

namespace cge
{
class CInstance;

//----------------------------------------------------
// TAssetStore
//----------------------------------------------------
struct TAssetStore final
{
  std::vector<std::unique_ptr<CCamera>>      m_cameras;
  std::vector<std::unique_ptr<CActor>>       m_actors;
  std::vector<std::unique_ptr<CStaticMesh>>  m_staticMeshes;
  std::vector<std::unique_ptr<CSkinnedMesh>> m_skinnedMeshes;
};

//----------------------------------------------------
// CAssetManager
//----------------------------------------------------
class CAssetManager final
{
public:

  CAssetManager(CInstance& instance);

  //Camera
  CCamera* CreateCamera(const TCameraCreateInfo& createInfo);
  void DestroyCamera(CCamera* pCamera);

  //Actor
  CActor* CreateEmptyActor();
  TResult CreateActor(std::unique_ptr<blueprint::TActor> pBlueprint, CActor*& pActor);
  TResult BuildNodeTree(CActor& actor);
  TResult ProcessNode(blueprint::TNode& blueprintNode, CActor& actor, TNode*& pNode);
  TResult CreateNodeMeshes(const std::vector<blueprint::TMesh*>& meshes, TNode* pNode, CActor& actor);
  void DestroyActor(CActor* pActor);

  //StaticMesh
  TResult CreateStaticMesh(TStaticMeshCreateInfo& createInfo, CStaticMesh*& pStaticMesh);
  TResult CreateStaticMesh(blueprint::TMesh& blueprint, CStaticMesh*& pStaticMesh);
  void DestroyStaticMesh(CStaticMesh* pStaticMesh);

  //SkinnedMesh
  TResult CreateSkinnedMesh(TSkinnedMeshCreateInfo& createInfo, CSkinnedMesh*& pSkinnedMesh);
  TResult CreateSkinnedMesh(blueprint::TMesh& blueprint, CSkinnedMesh*& pSkinnedMesh);
  void DestroySkinnedMesh(CSkinnedMesh* pSkinnedMesh);

private:

  //CreateInfo - mappers
  TStaticMeshCreateInfo StaticMeshCreateInfoFromMeshModel(blueprint::TMesh& blueprint) const;
  TSkinnedMeshCreateInfo SkinnedMeshCreateInfoFromMeshModel(blueprint::TMesh& blueprint) const;

  CInstance& m_instance;
  TAssetStore m_assetStore;
};
}