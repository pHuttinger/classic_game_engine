//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Scene.h"
#include "../Inc/Instance.h"

namespace cge
{
CScene::CScene(const glm::vec2& viewportSize)
  : m_camera(viewportSize)
{
}

TResult CScene::Initialize(CInstance& instance, const TSceneCreateInfo& createInfo)
{
  CGE_TRY(InitializePixelShaderData(instance, createInfo));
  return TResult::Okay();
}

void CScene::AddActor(CActor* pActor)
{
  m_actors.push_back(pActor);
}

void CScene::RemoveActor(CActor* pActor)
{
  m_actors.erase(std::remove(m_actors.begin(), m_actors.end(), pActor), m_actors.end());
}

TResult CScene::InitializePixelShaderData(CInstance& instance, const TSceneCreateInfo& createInfo)
{
  render::CRenderer& renderer = instance.GetRenderProxy().GetRenderer();

  m_pPixelShaderData = std::make_shared<render::CShaderData>(renderer);

  render::TShaderDataCreateInfo shaderDataCreateInfo
  {
    .m_size        = sizeof(TScenePixelShaderData),
    .m_destination = render::EShaderDataDestination::Pixel,
  };

  CGE_TRY(m_pPixelShaderData->Initialize(shaderDataCreateInfo));

  TScenePixelShaderData pixelShaderData
  {
    .m_sunPosition = createInfo.m_sunPosition,
  };

  TDataHandle data
  {
    .m_size  = sizeof(TScenePixelShaderData),
    .m_pData = &pixelShaderData,
  };

  m_pPixelShaderData->SetData(data);

  return TResult::Okay();
}
}