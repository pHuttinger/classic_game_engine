//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/SceneManager.h"
#include "../Inc/Instance.h"

namespace cge
{
CSceneManager::CSceneManager(CInstance& instance)
  : m_instance(instance)
{
}

TResult CSceneManager::CreateScene(const TSceneCreateInfo& createInfo, CScene*& pScene)
{
  const std::string& name = createInfo.m_name;
  if (m_scenes.find(name) != m_scenes.end())
  {
    pScene = m_scenes[name].get();
    return TResult::Okay();
  }

  auto scene = std::make_unique<CScene>();
  CGE_TRY(scene->Create(createInfo));
  m_scenes.emplace(name, std::move(scene));

  if (m_pCurrentScene == nullptr)
  {
    SetCurrentScene(name);
  }

  pScene = m_scenes[name].get();
  return TResult::Okay();
}

void CSceneManager::SetCurrentScene(const std::string& name)
{
  if (m_scenes.find(name) == m_scenes.end())
  {
    return;
  }

  m_pCurrentScene = m_scenes[name].get();

  RefreshScene();
}

void CSceneManager::RefreshScene()
{
  render::CFrameInput& frameInput = m_instance.GetRenderProxy().GetFrameInput();

  frameInput.SetPointLights          (m_pCurrentScene->GetPointLights());
  frameInput.SetShadowTexelSize      (m_pCurrentScene->GetSun().GetTexelSize());
  frameInput.SetFogDensity           (m_pCurrentScene->GetProperties().m_fogDensity);
  frameInput.SetSkyColor             (m_pCurrentScene->GetProperties().m_skyColor);
  frameInput.SetFogColor             (m_pCurrentScene->GetProperties().m_fogColor);
  frameInput.SetAmbientLightIntensity(m_pCurrentScene->GetProperties().m_ambientLightIntensity);
  frameInput.SetSunIntensity         (m_pCurrentScene->GetSun().GetIntensity());
}

void CSceneManager::EvaluateScene()
{
  if (m_pCurrentScene == nullptr || m_pCurrentScene->GetCurrentCamera() == nullptr)
  {
    return;
  }

  CCamera& camera = *m_pCurrentScene->GetCurrentCamera();
  render::CFrameInput& frameInput = m_instance.GetRenderProxy().GetFrameInput();

  frameInput.SetCameraPosition(camera.GetTransform().GetPosition());
  frameInput.SetViewProjection(camera.GetViewProjection());
  frameInput.SetInvertedViewProjection(camera.GetInvertedViewProjection());
  frameInput.SetSunViewProjection(m_pCurrentScene->GetSun().GetViewProjection());

  for (CActor* pActor : m_pCurrentScene->GetActors())
  {
    EvaluateActor(pActor, glm::mat4(1.0f));
  }
}

void CSceneManager::EvaluateActor(CActor* pActor, const glm::mat4& parentTransform)
{
  const glm::mat4 model = parentTransform * pActor->GetTransform().GetModelMatrix();

  ProcessNode(pActor->GetRootNode(), model, model);

  for (auto* pChild : pActor->GetChilds())
  {
    EvaluateActor(pChild, model);
  }
}

void CSceneManager::ProcessNode(TNode* pNode, const glm::mat4& actorModel, const glm::mat4& parentTransform)
{
  const glm::mat4 globalTransform = parentTransform * pNode->m_transform;

  for (auto& staticMesh : pNode->m_staticMeshes)
  {
    EvaluateStaticMesh(globalTransform, staticMesh);
  }

  // Die Node-Transforms stecken bereits in den Bone-Matrizen
  for (auto& skinnedMesh : pNode->m_skinnedMeshes)
  {
    EvaluateSkinnedMesh(actorModel, skinnedMesh);
  }

  for (auto* pChild : pNode->m_childs)
  {
    ProcessNode(pChild, actorModel, globalTransform);
  }
}

void CSceneManager::EvaluateStaticMesh(const glm::mat4& model, const TStaticMeshInstance& staticMeshInstance)
{
  render::CShaderData* pVertexShaderData = staticMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = staticMeshInstance.m_pPixelShaderData.get();

  staticMeshInstance.m_pStaticMesh->UpdateVertexShaderData(pVertexShaderData, model);
  staticMeshInstance.m_pStaticMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = staticMeshInstance.m_pStaticMesh->GetDrawItem(),
    .m_shaderData = { pVertexShaderData, pMaterialPixelShaderData }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}

void CSceneManager::EvaluateSkinnedMesh(const glm::mat4& model, const TSkinnedMeshInstance& skinnedMeshInstance)
{
  render::CShaderData* pVertexShaderData = skinnedMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = skinnedMeshInstance.m_pPixelShaderData.get();

  skinnedMeshInstance.m_pSkinnedMesh->UpdateVertexShaderData(pVertexShaderData, model);
  skinnedMeshInstance.m_pSkinnedMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = skinnedMeshInstance.m_pSkinnedMesh->GetDrawItem(),
    .m_shaderData = { pVertexShaderData, pMaterialPixelShaderData }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}
}