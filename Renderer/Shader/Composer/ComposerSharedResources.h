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
  float3 m_position;
  float  m_radius;
  float3 m_color;
  float  m_intensity;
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
  float    m_fogDensity;
  float3   m_cameraPosition;
  uint     m_pointLightCount;
  float3   m_fogColor;
  float    m_lightIntensity;

  TPointLight m_pointLights[CGE_MAX_POINT_LIGHTS];
};

#include "../Common/EndSharedResources.h"
