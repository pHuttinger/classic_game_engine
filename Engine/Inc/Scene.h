//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Actor.h"
#include "Camera.h"

namespace cge
{
//----------------------------------------------------
// TSceneCreateInfo
//----------------------------------------------------
struct TSceneCreateInfo final
{
  std::string m_name;
  glm::vec3   m_sunPosition = glm::vec3(0.0f);
  CCamera*    m_pCamera     = nullptr;
};

//----------------------------------------------------
// CScene
//----------------------------------------------------
class CScene final
{
public:

  TResult Create(const TSceneCreateInfo& createInfo);

  void AddActor(CActor* pActor);
  void RemoveActor(CActor* pActor);

  std::vector<CActor*>& GetActors() { return m_actors; }
  CCamera* GetCurrentCamera() { return m_pCamera; }
  const std::vector<TPointLight>& GetPointLights() { return m_pointLights; }

  void SetPointLights(const std::vector<TPointLight>& lights) { m_pointLights = lights; };

private:

  CCamera*                 m_pCamera = nullptr;
  std::vector<CActor*>     m_actors;
  std::vector<TPointLight> m_pointLights;
};
}
