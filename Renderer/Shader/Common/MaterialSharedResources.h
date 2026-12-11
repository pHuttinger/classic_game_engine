//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "BeginSharedResources.h"

CPP_ONLY(constexpr const float MATERIAL_DEFAULT_METALLIC = 0.5f;)
CPP_ONLY(constexpr const float MATERIAL_DEFAULT_ROUGHNESS = 0.5f;)

//----------------------------------------------------
// TMaterialPixelShaderData
//----------------------------------------------------
struct TMaterialPixelShaderData FINAL
{
  float m_metallic CPP_ONLY( = MATERIAL_DEFAULT_METALLIC);
  float m_roughness CPP_ONLY( = MATERIAL_DEFAULT_ROUGHNESS);
  PADDING(0)
  PADDING(1)
};

#include "EndSharedResources.h"
