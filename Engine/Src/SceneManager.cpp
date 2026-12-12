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

CScene* CSceneManager::CreateScene(const std::string& name)
{
  if (m_scenes.find(name) != m_scenes.end())
  {
    return m_scenes[name].get();
  }

  const glm::vec2& viewportSize
  {
    m_instance.m_window.GetWindowCreateInfo().m_width,
    m_instance.m_window.GetWindowCreateInfo().m_height,
  };

  m_scenes.emplace(name, std::make_unique<CScene>(viewportSize));

  if (m_pCurrentScene == nullptr)
  {
    SetCurrentScene(name);
  }

  return m_scenes[name].get();
}

void CSceneManager::SetCurrentScene(const std::string& name)
{
  if (m_scenes.find(name) == m_scenes.end())
  {
    return;
  }

  m_pCurrentScene = m_scenes[name].get();

  OnSceneChange();
}

void CSceneManager::RefreshCurrentScene()
{
  OnSceneChange();
}

void CSceneManager::EvaluateCurrentScene()
{
  if (m_pCurrentScene == nullptr)
  {
    return;
  }

  CCamera& camera = m_pCurrentScene->GetCurrentCamera();
  render::CFrameInput& frameInput = m_instance.GetRenderProxy().GetFrameInput();

  frameInput.SetCameraPosition(camera.GetTransform().GetPosition());
  frameInput.SetInvertedViewProjection(camera.GetInvertedViewProjection());

  for (CActor* pActor : m_pCurrentScene->GetActors())
  {
    EvaluateActor(camera, pActor, glm::mat4(1.0f));
  }
}

void CSceneManager::EvaluateActor(CCamera& camera, CActor* pActor, const glm::mat4& parentMatrix)
{
  glm::mat4 model = parentMatrix * pActor->GetTransform().GetModelMatrix();

  for (CActor* pChild : pActor->GetChilds())
  {
    EvaluateActor(camera, pChild, model);
  }

  for (const TStaticMeshInstance& staticMeshContext : pActor->GetStaticMeshes())
  {
    EvaluateStaticMesh(camera, model, staticMeshContext);
  }

  for (const TSkinnedMeshInstance& skinnedMeshContext : pActor->GetSkinnedMeshes())
  {
    EvaluateSkinnedMesh(camera, model, skinnedMeshContext);
  }
}

void CSceneManager::EvaluateStaticMesh(CCamera& camera, const glm::mat4& model, const TStaticMeshInstance& staticMeshInstance)
{
  CStaticMesh* pStaticMesh = staticMeshInstance.m_pStaticMesh;
  render::CShaderData* pVertexShaderData = staticMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = staticMeshInstance.m_pPixelShaderData.get();

  staticMeshInstance.m_pStaticMesh->UpdateVertexShaderData(pVertexShaderData, camera, model);
  staticMeshInstance.m_pStaticMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = pStaticMesh->GetDrawItem(),
    .m_shaderData = { pVertexShaderData, pMaterialPixelShaderData }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}

void CSceneManager::EvaluateSkinnedMesh(CCamera& camera, const glm::mat4& model, const TSkinnedMeshInstance& skinnedMeshInstance)
{
  CSkinnedMesh* pSkinnedMesh = skinnedMeshInstance.m_pSkinnedMesh;
  render::CShaderData* pVertexShaderData = skinnedMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = skinnedMeshInstance.m_pPixelShaderData.get();

  skinnedMeshInstance.m_pSkinnedMesh->UpdateVertexShaderData(pVertexShaderData, camera, model);
  skinnedMeshInstance.m_pSkinnedMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = pSkinnedMesh->GetDrawItem(),
    .m_shaderData = { pVertexShaderData, pMaterialPixelShaderData }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}

void CSceneManager::OnSceneChange()
{
  render::CFrameInput& frameInput = m_instance.GetRenderProxy().GetFrameInput();
  frameInput.SetPointLights(m_pCurrentScene->GetPointLights());
}
}