//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "BeginSharedResources.h"

#define CGE_MAX_BONES 96U

CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_METALLIC   = 0.5f;)
CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_ROUGHNESS  = 0.5f;)
CPP_ONLY(constexpr const float  MATERIAL_DEFAULT_EMISSIVE   = 0.0f;)
CPP_ONLY(constexpr const float4 MATERIAL_DEFAULT_BASE_COLOR = float4(0.0f);)

//----------------------------------------------------
// TGeometryPassVertexShaderData
//----------------------------------------------------
struct TGeometryPassVertexShaderData FINAL
{
  float4x4 m_viewProjection CPP_ONLY(= float4x4(1.0f));
};

//----------------------------------------------------
// TShadowPassVertexShaderData
//----------------------------------------------------
struct TShadowPassVertexShaderData FINAL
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

//----------------------------------------------------
// TSkinnedMeshVertexShaderData
//----------------------------------------------------
struct TSkinnedMeshVertexShaderData FINAL
{
  float4x4 m_model;
  float4x4 m_bones[CGE_MAX_BONES];
};

//----------------------------------------------------
// TStaticMeshVertexShaderData
//----------------------------------------------------
struct TStaticMeshVertexShaderData FINAL
{
  float4x4 m_model;
};

#include "EndSharedResources.h"
