//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Common/BeginSharedResources.h"

#define CGE_MAX_POINT_LIGHTS 16U

CPP_ONLY(constexpr float3 DEFAULT_LIGHT_DIRECTION = glm::vec3(0.5f, 0.25f, 1.0f);)
CPP_ONLY(constexpr float3 DEFAULT_LIGHT_COLOR     = glm::vec3(1.0f, 0.78f, 1.0f);)
CPP_ONLY(constexpr float  DEFAULT_LIGHT_INTENSITY = 10.0f;)
CPP_ONLY(constexpr float  DEFAULT_AMBIENT         = 0.25f;)
CPP_ONLY(constexpr float  DEFAULT_FOG_DENSITY     = 0.025f;)
CPP_ONLY(constexpr float  DEFAULT_SHADOW_BIAS     = 0.0002f;)
CPP_ONLY(constexpr float  DEFAULT_SHADOW_STRENGTH = 1.0f;)

//----------------------------------------------------
// TPointLight
//----------------------------------------------------
struct TPointLight FINAL
{
  float3 m_position  CPP_ONLY(= float3(0.0f));
  float  m_radius    CPP_ONLY(= 0.0f);
  float3 m_color     CPP_ONLY(= float3(0.0f));
  float  m_intensity CPP_ONLY(= 0.0f);
};

//----------------------------------------------------
// TLightingPassPixelShaderData
//----------------------------------------------------
struct TLightingPassPixelShaderData FINAL
{
  float4x4 m_invViewProj     CPP_ONLY(= float4x4(1.0f));
  float4x4 m_lightViewProj   CPP_ONLY(= float4x4(1.0f));
  float3   m_lightDirection  CPP_ONLY(= DEFAULT_LIGHT_DIRECTION);
  float    m_ambient         CPP_ONLY(= DEFAULT_AMBIENT);
  float3   m_lightColor      CPP_ONLY(= DEFAULT_LIGHT_COLOR);
  float    m_fogDensity      CPP_ONLY(= DEFAULT_FOG_DENSITY);
  float3   m_cameraPosition  CPP_ONLY(= float3(0.0f));
  uint     m_pointLightCount CPP_ONLY(= 0U);
  float3   m_fogColor        CPP_ONLY(= float3(1.0f));
  float    m_lightIntensity  CPP_ONLY(= DEFAULT_LIGHT_INTENSITY);
  float    m_shadowBias      CPP_ONLY(= DEFAULT_SHADOW_BIAS);
  float    m_shadowStrength  CPP_ONLY(= DEFAULT_SHADOW_STRENGTH);
  float    m_shadowTexelSize CPP_ONLY(= 1.0f / 540.0f);
  PADDING(1)

  TPointLight m_pointLights[CGE_MAX_POINT_LIGHTS];
};

#include "../Common/EndSharedResources.h"
