//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Window.h>
#include <Common/Inc/Timer.h>
#include "RenderProxy.h"
#include "SceneManager.h"
#include "AssetManager.h"

namespace cge
{
class CInstance;

//---------------------------------------------------
// IGame
//---------------------------------------------------
class IGame
{
public:

  virtual ~IGame() = default;

  virtual TResult OnCreate(cge::CInstance& instance) = 0;
  virtual void OnTick(const float deltaTime) = 0;
};

//---------------------------------------------------
// TInstanceCreateInfo
//---------------------------------------------------
struct TInstanceCreateInfo final
{
  TWindowCreateInfo      m_windowCreateInfo;
  EBackend               m_backend = EBackend::DX11;
  std::unique_ptr<IGame> m_pGame;
  std::filesystem::path  m_environmentMapFilename;
};

//---------------------------------------------------
// CGameLoop
//---------------------------------------------------
class CGameLoop final : public IWindowLoopCallback
{
public:

  CGameLoop(CInstance& app);

  void OnTick() override;

private:

  CInstance& m_app;
};

//---------------------------------------------------
// CInstance
//---------------------------------------------------
class CInstance final
{
friend class CGameLoop;
friend class CSceneManager;
friend class CAssetManager;
friend class CActor;

public:

  CInstance();

  TResult Create(TInstanceCreateInfo& createInfo);
  void Run();
  glm::vec2 GetViewportSize() const;
  glm::vec2 GetInverseViewportSize() const;

  CSceneManager& GetSceneManager() { return m_sceneManager; }
  CAssetManager& GetAssetManager() { return m_assetManager; }

  static TResult CreateInfoFromIniFile(const std::filesystem::path& filename, TInstanceCreateInfo& createInfo);

private:

  TResult CreateRenderProxy(const TInstanceCreateInfo& createInfo);
  void OnTick();

  CRenderProxy& GetRenderProxy() { return m_renderProxy; }

  CWindow                m_window;
  CTimer                 m_timer;
  CGameLoop              m_gameLoop;
  CRenderProxy           m_renderProxy;
  CSceneManager          m_sceneManager;
  CAssetManager          m_assetManager;
  std::unique_ptr<IGame> m_pGame;
};
}