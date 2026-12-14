//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "TestGame.h"
#include <Engine/Inc/PresetMeshes.h>
#include <Common/Inc/FileSystem/Assimp.h>

cge::TResult CTestGame::OnCreate(cge::CInstance& instance)
{
  cge::CSceneManager& sceneManager = instance.GetSceneManager();
  cge::CAssetManager& assetManager = instance.GetAssetManager();

  //--------------------------------------------------

  cge::filesystem::CAssimp assimp;

  //--------------------------------------------------

  cge::TActorModel man;
  if (cge::TResult result = assimp.LoadActorFromFile("models/lumberjack/lumberjack.glb", man); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(man, m_pMan); result.IsError())
  {
    return result;
  }
  m_pMan->GetTransform().GetScale() *= 2.0f;

  //--------------------------------------------------

  cge::TActorModel monkey;
  if (cge::TResult result = assimp.LoadActorFromFile("models/monkey/monkey.glb", monkey); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(monkey, m_pMonkey); result.IsError())
  {
    return result;
  }
  m_pMonkey->GetTransform().SetPosition(glm::vec3(2.0f, 3.0f, 5.0f));

  //--------------------------------------------------

  cge::TActorModel monkeyMetallic;
  if (cge::TResult result = assimp.LoadActorFromFile("models/monkey/monkey_metallic.glb", monkeyMetallic); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(monkeyMetallic, m_pMonkeyMetallic); result.IsError())
  {
    return result;
  }
  m_pMonkeyMetallic->GetTransform().SetPosition(glm::vec3(-3.5f, 4.0f, 2.0f));

  //--------------------------------------------------

  cge::TActorModel plane;
  if (cge::TResult result = assimp.LoadActorFromFile("models/plane/plane.glb", plane); result.IsError())
  {
    return result;
  }
  cge::CActor* pPlane = nullptr;
  if (cge::TResult result = assetManager.CreateActor(plane, pPlane); result.IsError())
  {
    return result;
  }
  pPlane->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, 10.0f));

  //--------------------------------------------------

  cge::TActorModel ball;
  if (cge::TResult result = assimp.LoadActorFromFile("models/ball/ball.glb", ball); result.IsError())
  {
    return result;
  }
  cge::CActor* pBall = nullptr;
  if (cge::TResult result = assetManager.CreateActor(ball, pBall); result.IsError())
  {
    return result;
  }
  pBall->GetTransform().SetPosition(glm::vec3(3.0f, 0.5f, 1.0f));

  //--------------------------------------------------

  cge::TActorModel tree;
  if (cge::TResult result = assimp.LoadActorFromFile("models/tree/old_tree.glb", tree); result.IsError())
  {
    return result;
  }
  cge::CActor* pTree = nullptr;
  if (cge::TResult result = assetManager.CreateActor(tree, pTree); result.IsError())
  {
    return result;
  }
  pTree->GetTransform().SetPosition(glm::vec3(-4.0f, 0.5f, 7.5f));
  pTree->GetTransform().GetScale() *= 5.0f;

  //--------------------------------------------------

  cge::CScene* pScene = sceneManager.CreateScene("TestScene");
  pScene->AddActor(m_pMan);
  pScene->AddActor(m_pMonkey);
  pScene->AddActor(m_pMonkeyMetallic);
  pScene->AddActor(pPlane);
  pScene->AddActor(pBall);
  pScene->AddActor(pTree);

  std::vector<TPointLight> pointLights;

  pointLights.push_back(
  {
    .m_position  = pBall->GetTransform().GetPosition(),
    .m_radius    = 20.0f,
    .m_color     = glm::vec3(0.0f, 0.0f, 1.0f),
    .m_intensity = 15.0f,
  });

  pointLights.push_back(
  {
    .m_position  = m_pMonkey->GetTransform().GetPosition(),
    .m_radius    = 20.0f,
    .m_color     = glm::vec3(1.0f, 0.0f, 0.0f),
    .m_intensity = 15.0f,
  });

  pointLights.push_back(
  {
    .m_position  = glm::vec3(0.0f, 3.0f, -3.0f),
    .m_radius    = 10.0f,
    .m_color     = glm::vec3(1.0f, 1.0f, 1.0),
    .m_intensity = 1.0f,
  });

  pScene->SetPointLights(pointLights);
  sceneManager.RefreshCurrentScene();

  //--------------------------------------------------

  cge::CCamera& camera = pScene->GetCurrentCamera();
  camera.GetTransform().GetPosition() = glm::vec3(0.0f, 4.0f, -5.0f);
  camera.GetTransform().GetRotation() = glm::rotate(camera.GetTransform().GetRotation(), glm::radians(15.0f), glm::vec3(1.0f, 0.0f, 0.0f));

  //--------------------------------------------------

  return cge::TResult::Okay();
}

void CTestGame::OnTick(const float deltaTime)
{
  if (cge::CKeyboard::IsKeyPressed('W'))
  {
    m_pMan->SetAnimation(0U, "Walk");
  }
  else if (cge::CKeyboard::IsKeyReleased('W'))
  {
    m_pMan->StopAnimation(0U);
  }
  if (cge::CKeyboard::IsKeyPressed('E'))
  {
    m_pMan->SetAnimation(0U, "Chop");
  }
  else if (cge::CKeyboard::IsKeyReleased('E'))
  {
    m_pMan->StopAnimation(0U);
  }
  m_pMan->Play(0U, deltaTime);

  //--------------------------------------------------

  static float manSpeed = 4.0f;
  if (cge::CKeyboard::IsKeyDown('W'))
  {
    auto& transform = m_pMan->GetTransform();
    const glm::vec3 forward = transform.GetRotation() * glm::vec3(0.0f, 0.0f, 1.0f);
    transform.GetPosition() += forward * manSpeed * deltaTime;
  }

  //--------------------------------------------------

  static float manRot = 200.0f;
  if (cge::CKeyboard::IsKeyDown('A'))
  {
    m_pMan->GetTransform().GetRotation() = glm::rotate(m_pMan->GetTransform().GetRotation(), glm::radians(manRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
  }
  else if (cge::CKeyboard::IsKeyDown('D'))
  {
    m_pMan->GetTransform().GetRotation() = glm::rotate(m_pMan->GetTransform().GetRotation(), glm::radians(manRot * deltaTime * -1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  }

  //--------------------------------------------------

  static float monkeyRot = 100.0f;
  m_pMonkey->GetTransform().GetRotation() = glm::rotate(m_pMonkey->GetTransform().GetRotation(), glm::radians(monkeyRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
  m_pMonkeyMetallic->GetTransform().GetRotation() = glm::rotate(m_pMonkeyMetallic->GetTransform().GetRotation(), glm::radians(monkeyRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
}