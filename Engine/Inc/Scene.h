//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Actor.h"
#include "Camera.h"
#include "Sun.h"

namespace cge
{
constexpr float     DEFAULT_SCENE_AMBIENT_LIGHT_INTENSITY = 0.25f;
constexpr float     DEFAULT_SCENE_FOG_DENSITY             = 0.025f;
constexpr glm::vec3 DEFAULT_SCENE_SKY_COLOR               = glm::vec3(0.1f, 0.125f, 0.175f);
constexpr glm::vec3 DEFAULT_SCENE_FOG_COLOR               = DEFAULT_SCENE_SKY_COLOR;

//----------------------------------------------------
// TSceneCreateInfo
//----------------------------------------------------
struct TSceneCreateInfo final
{
  std::string    m_name;
  TSunCreateInfo m_sunCreateInfo;
  CCamera*       m_pCamera = nullptr;
};

//----------------------------------------------------
// TSceneProperties
//----------------------------------------------------
struct TSceneProperties final
{
  float     m_ambientLightIntensity = DEFAULT_SCENE_AMBIENT_LIGHT_INTENSITY;
  float     m_fogDensity            = DEFAULT_SCENE_FOG_DENSITY;
  glm::vec3 m_skyColor              = DEFAULT_SCENE_SKY_COLOR;
  glm::vec3 m_fogColor              = DEFAULT_SCENE_FOG_COLOR;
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

  TSceneProperties& GetProperties() { return m_properties; }
  std::vector<CActor*>& GetActors() { return m_actors; }
  CCamera* GetCurrentCamera() { return m_pCamera; }
  const std::vector<TPointLight>& GetPointLights() { return m_pointLights; }
  CSun& GetSun() { return *m_pSun; }

  void SetPointLights(const std::vector<TPointLight>& lights) { m_pointLights = lights; };

private:

  TSceneProperties         m_properties;
  CCamera*                 m_pCamera = nullptr;
  std::vector<CActor*>     m_actors;
  std::vector<TPointLight> m_pointLights;
  std::unique_ptr<CSun>    m_pSun;
};
}
