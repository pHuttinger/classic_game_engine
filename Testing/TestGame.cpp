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
  std::unique_ptr<cge::blueprint::TActor> pActorBlueprint;

  //--------------------------------------------------
  
  if (cge::TResult result = assimp.LoadActorFromFile("models/lumberjack/cj.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), m_pMan); result.IsError())
  {
    return result;
  }
  m_pMan->GetAnimator().Set("Idle");

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/lumberjack/spartan.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), m_pSpartan); result.IsError())
  {
    return result;
  }
  m_pSpartan->GetTransform().SetPosition(glm::vec3(4.0f, 0.0f, 3.0f));
  m_pSpartan->GetTransform().Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f));
  m_pSpartan->GetAnimator().Set("Take 001");

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/monkey/monkey.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), m_pMonkey); result.IsError())
  {
    return result;
  }
  m_pMonkey->GetTransform().SetPosition(glm::vec3(2.0f, 3.0f, 10.0f));

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/monkey/monkey_metallic.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), m_pMonkeyMetallic); result.IsError())
  {
    return result;
  }
  m_pMonkeyMetallic->GetTransform().SetPosition(glm::vec3(-3.5f, 2.0f, 4.0f));

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/plane/plane.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  cge::CActor* pPlane = nullptr;
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), pPlane); result.IsError())
  {
    return result;
  }
  pPlane->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, 10.0f));

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/tree/fantasy_tree.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  cge::CActor* pDeadTree1 = nullptr;
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), pDeadTree1); result.IsError())
  {
    return result;
  }
  pDeadTree1->GetTransform().SetPosition(glm::vec3(12.0f, 0.0f, 15.0f));
  pDeadTree1->GetTransform().GetScale() *= 0.33f;

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/fantasy_buildings/Archery_FirstAge_Level1.gltf", pActorBlueprint); result.IsError())
  {
    return result;
  }
  cge::CActor* pDeadTree2 = nullptr;
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), pDeadTree2); result.IsError())
  {
    return result;
  }
  pDeadTree2->GetTransform().SetPosition(glm::vec3(-5.0f, 0.0f, 10.0f));
  pDeadTree2->GetTransform().GetScale() *= 7.0f;
  pDeadTree2->GetTransform().Rotate(120, glm::vec3(0.0f, 1.0f, 0.0f));

  //--------------------------------------------------

  if (cge::TResult result = assimp.LoadActorFromFile("models/ball/ball.glb", pActorBlueprint); result.IsError())
  {
    return result;
  }
  cge::CActor* pBall = nullptr;
  if (cge::TResult result = assetManager.CreateActor(std::move(pActorBlueprint), pBall); result.IsError())
  {
    return result;
  }
  pBall->GetTransform().SetPosition(glm::vec3(-10.0f, 4.0f, 15.0f));

  //--------------------------------------------------
  
  cge::TCameraCreateInfo cameraCreateInfo
  {
    .m_viewportSize = instance.GetViewportSize(),
    .m_position     = glm::vec3(0.0f, 4.0f, -5.0f),
    .m_rotation     = glm::rotate(glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::radians(15.0f), glm::vec3(1.0f, 0.0f, 0.0f)),
  };

  cge::CCamera* pCamera = assetManager.CreateCamera(cameraCreateInfo);

  //--------------------------------------------------

  cge::TSunCreateInfo sunCreateInfo
  {
    .m_position = glm::vec3(0.0f, 40.0f, 40.0f),
    .m_rotation = glm::rotate(glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::radians(-50.0f), glm::vec3(1.0f, 0.0f, 0.0f)),
  };

  sunCreateInfo.m_rotation = glm::rotate(sunCreateInfo.m_rotation, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));

  //--------------------------------------------------

  cge::TSceneCreateInfo sceneCreateInfo
  {
    .m_name          = "TestScene",
    .m_sunCreateInfo = sunCreateInfo,
    .m_pCamera       = pCamera
  };

  cge::CScene* pScene = nullptr;
  if (cge::TResult result = sceneManager.CreateScene(sceneCreateInfo, pScene); result.IsError())
  {
    return result;
  }

  //--------------------------------------------------

  pScene->AddActor(m_pMan);
  pScene->AddActor(m_pSpartan);
  pScene->AddActor(m_pMonkey);
  pScene->AddActor(m_pMonkeyMetallic);
  pScene->AddActor(pPlane);
  pScene->AddActor(pDeadTree1);
  pScene->AddActor(pDeadTree2);
  pScene->AddActor(pBall);

  //--------------------------------------------------

  std::vector<TPointLight> pointLights =
  {
    {
      .m_position  = pBall->GetTransform().GetPosition(),
      .m_radius    = 20.0f,
      .m_color     = glm::vec3(0.0f, 0.0f, 1.0f),
      .m_intensity = 5.0f,
    },
    {
      .m_position  = m_pMonkey->GetTransform().GetPosition(),
      .m_radius    = 20.0f,
      .m_color     = glm::vec3(1.0f, 0.0f, 0.0f),
      .m_intensity = 5.0f,
    },
    {
      .m_position  = glm::vec3(0.0f, 3.0f, -3.0f),
      .m_radius    = 10.0f,
      .m_color     = glm::vec3(1.0f, 1.0f, 1.0),
      .m_intensity = 1.0f,
    },
    {
      .m_position  = glm::vec3(6.0f, 5.0f, 15.0f),
      .m_radius    = 10.0f,
      .m_color     = glm::vec3(1.0f, 1.0f, 1.0),
      .m_intensity = 5.0f,
    }
  };

  pScene->SetPointLights(pointLights);
  sceneManager.RefreshScene();

  //--------------------------------------------------

  return cge::TResult::Okay();
}

void CTestGame::OnTick(const float deltaTime)
{
  if (cge::CKeyboard::IsKeyPressed('W'))
  {
    m_pMan->GetAnimator().Set("Walking");
  }
  else if (cge::CKeyboard::IsKeyReleased('W'))
  {
    m_pMan->GetAnimator().Set("Idle");
  }
  if (!cge::CKeyboard::IsKeyDown('W'))
  {
    if (cge::CKeyboard::IsKeyPressed('E'))
    {
      m_pMan->GetAnimator().Set("Boxing_1");
    }
    else if (cge::CKeyboard::IsKeyReleased('E'))
    {
      m_pMan->GetAnimator().Set("Idle");
    }
  }
  m_pMan->GetAnimator().Play(deltaTime);

  //--------------------------------------------------

  m_pSpartan->GetAnimator().Play(deltaTime);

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
    m_pMan->GetTransform().Rotate(manRot * deltaTime, glm::vec3(0.0f, 1.0f, 0.0f));
  }
  else if (cge::CKeyboard::IsKeyDown('D'))
  {
    m_pMan->GetTransform().Rotate(manRot * deltaTime * -1.0f, glm::vec3(0.0f, 1.0f, 0.0f));
  }

  //--------------------------------------------------

  static float monkeyRot = 100.0f;
  m_pMonkey        ->GetTransform().Rotate(monkeyRot * deltaTime, glm::vec3(0.0f, 1.0f, 0.0f));
  m_pMonkeyMetallic->GetTransform().Rotate(monkeyRot * deltaTime, glm::vec3(0.0f, 1.0f, 0.0f));
}