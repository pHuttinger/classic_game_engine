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
  std::string name = createInfo.m_name;

  if (m_scenes.find(name) != m_scenes.end())
  {
    pScene = m_scenes[name].get();
    return TResult::Okay();
  }

  const glm::vec2& viewportSize
  {
    m_instance.m_window.GetWindowCreateInfo().m_width,
    m_instance.m_window.GetWindowCreateInfo().m_height,
  };

  m_scenes.emplace(name, std::make_unique<CScene>(viewportSize));

  CGE_TRY(m_scenes[name]->Initialize(m_instance, createInfo));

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
  render::CShaderData* pScenePixelShaderData    = m_pCurrentScene->m_pPixelShaderData.get();
  render::CShaderData* pVertexShaderData        = staticMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = staticMeshInstance.m_pPixelShaderData.get();

  staticMeshInstance.m_pStaticMesh->UpdateVertexShaderData(pVertexShaderData, camera, model);
  staticMeshInstance.m_pStaticMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = staticMeshInstance.m_pStaticMesh->GetDrawItem(),
    .m_shaderData =
    {
      pScenePixelShaderData,
      pVertexShaderData,
      pMaterialPixelShaderData
    }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}

void CSceneManager::EvaluateSkinnedMesh(CCamera& camera, const glm::mat4& model, const TSkinnedMeshInstance& skinnedMeshInstance)
{
  render::CShaderData* pScenePixelShaderData    = m_pCurrentScene->m_pPixelShaderData.get();
  render::CShaderData* pVertexShaderData        = skinnedMeshInstance.m_pVertexShaderData.get();
  render::CShaderData* pMaterialPixelShaderData = skinnedMeshInstance.m_pPixelShaderData.get();

  skinnedMeshInstance.m_pSkinnedMesh->UpdateVertexShaderData(pVertexShaderData, camera, model);
  skinnedMeshInstance.m_pSkinnedMesh->UpdateMaterialPixelShaderData(pMaterialPixelShaderData);

  render::TDrawCall drawCall
  {
    .m_pDrawItem  = skinnedMeshInstance.m_pSkinnedMesh->GetDrawItem(),
    .m_shaderData =
    {
      pScenePixelShaderData,
      pVertexShaderData,
      pMaterialPixelShaderData
    }
  };

  m_instance.GetRenderProxy().GetFrameInput().AddDrawCall(drawCall);
}

void CSceneManager::OnSceneChange()
{
  render::CFrameInput& frameInput = m_instance.GetRenderProxy().GetFrameInput();
  frameInput.SetPointLights(m_pCurrentScene->GetPointLights());
}
}