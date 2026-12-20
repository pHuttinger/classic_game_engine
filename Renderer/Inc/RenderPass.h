//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "FrameInput.h"

namespace cge::render
{
constexpr const char* SHADER_VIEW_ALBEDO_NAME   = "albedo";
constexpr const char* SHADER_VIEW_NORMAL_NAME   = "normal";
constexpr const char* SHADER_VIEW_MATERIAL_NAME = "material";
constexpr const char* SHADER_VIEW_DEPTH_NAME    = "depth";
constexpr const char* SHADER_VIEW_SHADOW_NAME   = "shadow";

//----------------------------------------------------
// IRenderPass
//----------------------------------------------------
class IRenderPass
{
public:

  virtual ~IRenderPass() = default;

  virtual void Execute(const CFrameInput& input) = 0;
};

//----------------------------------------------------
// TLightingPassCreateInfo
//----------------------------------------------------
struct TLightingPassCreateInfo final
{
  std::filesystem::path m_environmentMapFilename;
};

//----------------------------------------------------
// CPassRegistration
//----------------------------------------------------
class CPassRegistration final
{
public:

  void RegisterPass(const std::string& name, rhi::IShaderView* pShaderView);
  TResult GetShaderView(const std::string& name, rhi::IShaderView*& pShaderView);

private:

  std::vector<std::string>       m_shaderViewNames;
  std::vector<rhi::IShaderView*> m_shaderViews;
};
}