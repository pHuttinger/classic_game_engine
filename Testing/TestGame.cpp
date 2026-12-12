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

  cge::filesystem::CAssimp assimp;

  //--------------------------------------------------

  cge::TActorModel man;
  assimp.LoadActorFromFile("models/running/running.glb", man);
  if (cge::TResult result = assetManager.CreateActor(man, m_pMan); result.IsError())
  {
    return result;
  }
  m_pMan->GetTransform().GetScale() *= 0.5f;

  //--------------------------------------------------

  cge::TActorModel monkey;
  assimp.LoadActorFromFile("models/monkey/monkey.glb", monkey);
  if (cge::TResult result = assetManager.CreateActor(monkey, m_pMonkey); result.IsError())
  {
    return result;
  }
  m_pMonkey->GetTransform().SetPosition(glm::vec3(-3.0f, 1.0f, 2.0f));

  //--------------------------------------------------

  cge::TActorModel monkeyMetallic;
  assimp.LoadActorFromFile("models/monkey/monkey_metallic.glb", monkeyMetallic);
  if (cge::TResult result = assetManager.CreateActor(monkeyMetallic, m_pMonkeyMetallic); result.IsError())
  {
    return result;
  }
  m_pMonkeyMetallic->GetTransform().SetPosition(glm::vec3(-2.0f, 3.0f, 6.0f));

  //--------------------------------------------------

  cge::CScene* pScene = sceneManager.CreateScene("TestScene");
  pScene->AddActor(m_pMan);
  pScene->AddActor(m_pMonkey);
  pScene->AddActor(m_pMonkeyMetallic);

  cge::CCamera& camera = pScene->GetCurrentCamera();
  camera.GetTransform().GetPosition() = glm::vec3(0.0f, 2.0f, -5.0f);

  return cge::TResult::Okay();
}

void CTestGame::OnTick(const float deltaTime)
{
  if (cge::CKeyboard::IsKeyPressed('W'))
  {
    m_pMan->SetAnimation(0U, "ArmatureAction");
  }
  else if (cge::CKeyboard::IsKeyReleased('W'))
  {
    m_pMan->StopAnimation(0U);
  }

  static float manSpeed = 4.0f;
  if (cge::CKeyboard::IsKeyDown('W'))
  {
    auto& transform = m_pMan->GetTransform();
    const glm::vec3 forward = transform.GetRotation() * glm::vec3(0.0f, 0.0f, 1.0f);
    transform.GetPosition() += forward * manSpeed * deltaTime;
  }

  static float manRot = 200.0f;
  if (cge::CKeyboard::IsKeyDown('A'))
  {
    m_pMan->GetTransform().GetRotation() = glm::rotate(m_pMan->GetTransform().GetRotation(), glm::radians(manRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
  }
  else if (cge::CKeyboard::IsKeyDown('D'))
  {
    m_pMan->GetTransform().GetRotation() = glm::rotate(m_pMan->GetTransform().GetRotation(), glm::radians(manRot * deltaTime * -1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  }

  m_pMan->Play(0U, deltaTime);

  //--------------------------------------------------

  static float monkeyRot = 100.0f;
  m_pMonkey->GetTransform().GetRotation() = glm::rotate(m_pMonkey->GetTransform().GetRotation(), glm::radians(monkeyRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
  m_pMonkeyMetallic->GetTransform().GetRotation() = glm::rotate(m_pMonkeyMetallic->GetTransform().GetRotation(), glm::radians(monkeyRot * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
}