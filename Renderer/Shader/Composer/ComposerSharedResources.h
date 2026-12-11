//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Common/BeginSharedResources.h"

#define CGE_MAX_POINT_LIGHTS 16U

//----------------------------------------------------
// TPointLight
//----------------------------------------------------
struct TPointLight FINAL
{
  float3 m_position;  // Weltraum
  float  m_radius;
  float3 m_color;     // Farbe * Intensitaet
  PADDING(0)
};

//----------------------------------------------------
// TComposerPixelShaderData
//----------------------------------------------------
struct TComposerPixelShaderData FINAL
{
  float4x4 m_invViewProj;
  float3   m_lightDirection;
  float    m_ambient;
  float3   m_lightColor;
  PADDING(1)
  float3   m_cameraPosition;
  uint     m_pointLightCount;

  TPointLight m_pointLights[CGE_MAX_POINT_LIGHTS];
};

#include "../Common/EndSharedResources.h"
