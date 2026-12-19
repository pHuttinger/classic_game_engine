//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "BeginSharedResources.h"

CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_METALLIC   = 0.5f;)
CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_ROUGHNESS  = 0.5f;)
CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_EMISSIVE   = 0.0f;)
CPP_ONLY(constexpr const float4 MATERIAL_DEFAULT_BASE_COLOR = float4(0.0f);)

//----------------------------------------------------
// TFrameVertexShaderData
//----------------------------------------------------
struct TFrameVertexShaderData FINAL
{
  float4x4 m_viewProjection CPP_ONLY(= float4x4(1.0f));
};

//----------------------------------------------------
// TMaterialPixelShaderData
//----------------------------------------------------
struct TMaterialPixelShaderData FINAL
{
  float4 m_baseColor CPP_ONLY(= MATERIAL_DEFAULT_BASE_COLOR);
  float  m_metallic  CPP_ONLY(= MATERIAL_DEFAULT_METALLIC);
  float  m_roughness CPP_ONLY(= MATERIAL_DEFAULT_ROUGHNESS);
  float  m_emissive  CPP_ONLY(= MATERIAL_DEFAULT_EMISSIVE);
  PADDING(1)
};

#include "EndSharedResources.h"
