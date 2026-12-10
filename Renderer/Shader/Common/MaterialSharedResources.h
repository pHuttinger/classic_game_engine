//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "BeginSharedResources.h"

//----------------------------------------------------
// TMaterialPixelShaderData
//----------------------------------------------------
struct TMaterialPixelShaderData FINAL
{
  float m_metallic;    // 0 = Nichtleiter, 1 = Metall
  float m_roughness;   // 0 = spiegelglatt, 1 = matt
  PADDING(0)
  PADDING(1)
};

#include "EndSharedResources.h"
