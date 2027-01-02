/////////////////////////////////////////////////////
// Copyright (C) BifrostDev 2026 - LPE game engine //
/////////////////////////////////////////////////////

#include "../Inc/Instance.h"
#include <Common/Inc/FileSystem/IniFile.h>

namespace cge
{
//---------------------------------------------------
// CInstance
//---------------------------------------------------
CInstance::CInstance()
  : m_gameLoop(*this)
  , m_window(m_gameLoop)
  , m_sceneManager(*this)
  , m_assetManager(*this)
{
}

TResult CInstance::Create(TInstanceCreateInfo& createInfo)
{
  CGE_INIT();

  CGE_TRY(m_window.Create(createInfo.m_windowCreateInfo));
  CGE_MILESTONE("window created...");

  CGE_TRY(CreateRenderProxy(createInfo));
  CGE_MILESTONE("renderProxy created...");

  m_pGame = std::move(createInfo.m_pGame);
  CGE_TRY(m_pGame->OnCreate(*this));
  CGE_MILESTONE("game created...");

  return TResult::Okay();
}

void CInstance::Run()
{
  CGE_INFO("start gameloop...");
  m_window.Show();
  m_window.StartLoop();
}

glm::vec2 CInstance::GetViewportSize() const
{
  return
  {
    m_window.GetWindowCreateInfo().m_width,
    m_window.GetWindowCreateInfo().m_height,
  };
}

glm::vec2 CInstance::GetInverseViewportSize() const
{
  const auto viewportSize = GetViewportSize();
  return glm::vec2(1.0f / viewportSize.x, 1.0f / viewportSize.y);
}

TResult CInstance::CreateRenderProxy(const TInstanceCreateInfo& createInfo)
{
  const TWindowData& windowData = m_window.GetWindowData();

  rhi::TCreateInfo backendCreateInfo
  {
    .m_backend    = createInfo.m_backend,
    .m_hwnd       = windowData.m_hwnd,
    .m_hinstance  = windowData.m_hinstance,
    .m_fullscreen = createInfo.m_windowCreateInfo.m_fullscreen,
    .m_width      = createInfo.m_windowCreateInfo.m_width,
    .m_height     = createInfo.m_windowCreateInfo.m_height, 
  };

  render::TLightingPassCreateInfo lightingPassCreateInfo
  {
    .m_environmentMapFilename = createInfo.m_environmentMapFilename
  };

  render::TAntialiasingPassCreateInfo antialiasingPassCreateInfo
  {
    .m_inverseScreenSize = GetInverseViewportSize(),
  };

  render::TRenderGraphCreateInfo renderGraphCreateInfo
  {
    .m_lightingPassCreateInfo     = lightingPassCreateInfo,
    .m_antialiasingPassCreateInfo = antialiasingPassCreateInfo,
  };

  render::TRendererCreateInfo rendererCreateInfo
  {
    .m_backendCreateInfo      = backendCreateInfo,
    .m_renderGraphCreateInfo  = renderGraphCreateInfo,
  };

  CGE_TRY(m_renderProxy.Initialize(rendererCreateInfo));

  return TResult::Okay();
}

void CInstance::OnTick()
{
  m_timer.Update();
  m_pGame->OnTick(m_timer.GetDeltaTime());
  m_sceneManager.EvaluateScene();
  m_renderProxy.RenderFrame(m_timer.GetEngineTime());
  CKeyboard::EndFrame();
}

//static
TResult CInstance::CreateInfoFromIniFile(const std::filesystem::path& filename, TInstanceCreateInfo& createInfo)
{
  constexpr const char* WINDOW_SECTION        = "WINDOW";
  constexpr const char* WINDOW_TITLE_KEY      = "title";
  constexpr const char* WINDOW_HEIGHT_KEY     = "height";
  constexpr const char* WINDOW_WIDTH_KEY      = "width";
  constexpr const char* WINDOW_FULLSCREEN_KEY = "fullscreen";

  constexpr const char* ENGINE_SECTION        = "ENGINE";
  constexpr const char* ENGINE_BACKEND_KEY    = "backend";
  constexpr const char* ENGINE_BACKEND_OPENGL = "OpenGL";

  constexpr const char* GAME_SECTION          = "GAME";
  constexpr const char* GAME_ENV_MAP_KEY      = "environmentMap";

  cge::filesystem::CIniFile iniFile;
  CGE_TRY(iniFile.Read(filename));

  cge::TWindowCreateInfo windowCreateInfo
  {
    .m_title      = iniFile.GetStringValue(WINDOW_TITLE_KEY, WINDOW_SECTION),
    .m_width      = static_cast<uint16_t>(iniFile.GetIntValue(WINDOW_WIDTH_KEY , WINDOW_SECTION)),
    .m_height     = static_cast<uint16_t>(iniFile.GetIntValue(WINDOW_HEIGHT_KEY, WINDOW_SECTION)),
    .m_fullscreen = iniFile.GetBoolValue(WINDOW_FULLSCREEN_KEY, WINDOW_SECTION),
  };

  cge::EBackend backend = cge::EBackend::DX11;
  const std::string backendStr = iniFile.GetStringValue(ENGINE_BACKEND_KEY, ENGINE_SECTION);
  if (backendStr == ENGINE_BACKEND_OPENGL)
  {
    backend = cge::EBackend::OpenGL;
  }
  else
  {
    backend = cge::EBackend::DX11;
  }

  createInfo =
  {
    .m_windowCreateInfo       = windowCreateInfo,
    .m_backend                = backend,
    .m_environmentMapFilename = iniFile.GetStringValue(GAME_ENV_MAP_KEY, GAME_SECTION),
  };

  return TResult::Okay();
}

//---------------------------------------------------
// CGameLoop
//---------------------------------------------------
CGameLoop::CGameLoop(CInstance& app)
  : m_app(app)
{
}

void CGameLoop::OnTick()
{
  m_app.OnTick();
}
}
