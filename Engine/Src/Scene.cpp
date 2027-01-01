//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/Scene.h"

namespace cge
{
TResult CScene::Create(const TSceneCreateInfo& createInfo)
{
  if (createInfo.m_pCamera == nullptr)
  {
    return TResult::Error("can't create scene without camera");
  }

  m_pCamera = createInfo.m_pCamera;
  m_pSun    = std::make_unique<CSun>(createInfo.m_sunCreateInfo);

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
}