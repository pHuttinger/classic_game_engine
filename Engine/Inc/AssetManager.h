//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Actor.h"
#include "Camera.h"
#include <Common/Inc/ImportModel.h>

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
  TResult CreateActor(TActorModel& model, CActor*& pActor);
  void DestroyActor(CActor* pActor);

  //StaticMesh
  TResult CreateStaticMesh(TStaticMeshCreateInfo& createInfo, CStaticMesh*& pStaticMesh);
  TResult CreateStaticMesh(TMeshModel& model, CStaticMesh*& pStaticMesh);
  void DestroyStaticMesh(CStaticMesh* pStaticMesh);

  //SkinnedMesh
  TResult CreateSkinnedMesh(TSkinnedMeshCreateInfo& createInfo, CSkinnedMesh*& pSkinnedMesh);
  TResult CreateSkinnedMesh(TActorModel& actorModel, TMeshModel& model, CSkinnedMesh*& pSkinnedMesh);
  void DestroySkinnedMesh(CSkinnedMesh* pSkinnedMesh);

private:

  TResult CreateActorsMeshes(TActorModel& model, CActor* pActor);

  //CreateInfo - mappers
  TStaticMeshCreateInfo StaticMeshCreateInfoFromMeshModel(TMeshModel& meshModel) const;
  TSkinnedMeshCreateInfo SkinnedMeshCreateInfoFromMeshModel(TActorModel& actorModel, TMeshModel& meshModel) const;

  CInstance& m_instance;
  TAssetStore m_assetStore;
};
}