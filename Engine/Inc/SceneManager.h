//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Scene.h"

namespace cge
{
using TSceneMap = std::unordered_map<std::string, std::unique_ptr<CScene>>;

//----------------------------------------------------
// CSceneManager
//----------------------------------------------------
class CSceneManager final
{
friend class CInstance;

public:

  CSceneManager(CInstance& instance);

  TResult CreateScene(const TSceneCreateInfo& createInfo, CScene*& pScene);
  void SetCurrentScene(const std::string& name);
  void RefreshCurrentScene();

private:

  void EvaluateCurrentScene();
  void EvaluateActor(CCamera& camera, CActor* pActor, const glm::mat4& parentMatrix);
  void EvaluateStaticMesh(CCamera& camera, const glm::mat4& model, const TStaticMeshInstance& staticMeshInstance);
  void EvaluateSkinnedMesh(CCamera& camera, const glm::mat4& model, const TSkinnedMeshInstance& skinnedMeshInstance);
  void OnSceneChange();

  CInstance&   m_instance;
  TSceneMap    m_scenes;
  CScene*      m_pCurrentScene = nullptr;
};
}