//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Actor.h"
#include "Camera.h"
#include <Renderer/Shader/Common/SceneSharedResources.h>

namespace cge
{
//----------------------------------------------------
// TSceneCreateInfo
//----------------------------------------------------
struct TSceneCreateInfo final
{
  std::string m_name;
  glm::vec3 m_sunPosition = glm::vec3(0.0f);
};

//----------------------------------------------------
// CScene
//----------------------------------------------------
class CScene final
{
friend class CSceneManager;

public:

  CScene(const glm::vec2& viewportSize);

  TResult Initialize(CInstance& instance, const TSceneCreateInfo& createInfo);
  void AddActor(CActor* pActor);
  void RemoveActor(CActor* pActor);

  std::vector<CActor*>& GetActors() { return m_actors; }
  CCamera& GetCurrentCamera() { return m_camera; }
  const std::vector<TPointLight>& GetPointLights() { return m_pointLights; }

  void SetPointLights(const std::vector<TPointLight>& lights) { m_pointLights = lights; };

private:

  TResult InitializePixelShaderData(CInstance& instance, const TSceneCreateInfo& createInfo);

  std::vector<CActor*> m_actors;
  CCamera m_camera;
  std::shared_ptr<render::CShaderData> m_pPixelShaderData;
  std::vector<TPointLight> m_pointLights;
};
}
