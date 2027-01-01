//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Common/FullscreenQuad.hlsl"
#include "LightingPassSharedResources.h"
#include "../Common/GeometryPass.hlsl"

//----------------------------------------------------
// ConstantBuffer
//----------------------------------------------------
cbuffer PS_CBUFFER
{
	TLightingPassPixelShaderData data;
};

//----------------------------------------------------
// Samplers
//----------------------------------------------------
SamplerState           samplerEnvironment : register(s0);
SamplerComparisonState samplerShadow      : register(s1);

//----------------------------------------------------
// GeometryPass
//----------------------------------------------------
Texture2D textureDepth       : register(t0);
Texture2D textureAlbedo      : register(t1);
Texture2D textureNormal      : register(t2);
Texture2D textureMaterial    : register(t3);
//----------------------------------------------------
// ShadowPass
//----------------------------------------------------
Texture2D textureShadow      : register(t4);
//----------------------------------------------------
// LightingPass
//----------------------------------------------------
Texture2D textureEnvironment : register(t5);

//----------------------------------------------------

static const float PI = 3.14159265f;

//----------------------------------------------------
// TSurface
//----------------------------------------------------
struct TSurface
{
  float3 albedo;
  float  metallic;
  float  roughness;
	float  emissive;
  float3 N;
  float3 V;
};

//----------------------------------------------------
// ReconstructWorldPosition
//----------------------------------------------------
float3 ReconstructWorldPosition(float2 texcoord, float depth)
{
  float2 ndc   = texcoord * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f);
  float4 world = mul(float4(ndc, depth, 1.0f), data.m_invViewProj);
  return world.xyz / world.w;
}

//----------------------------------------------------
// DistributionGGX
//----------------------------------------------------
// GGX: Verteilung der Mikrofacetten
//----------------------------------------------------
float DistributionGGX(float NdotH, float roughness)
{
  float a  = roughness * roughness;
  float a2 = a * a;
  float d  = NdotH * NdotH * (a2 - 1.0f) + 1.0f;
  return a2 / (PI * d * d);
}

//----------------------------------------------------
// GeometrySmith
//----------------------------------------------------
// Smith / Schlick-GGX: Selbstverschattung der Mikrofacetten
//----------------------------------------------------
float GeometrySmith(float NdotV, float NdotL, float roughness)
{
  float k  = (roughness + 1.0f) * (roughness + 1.0f) / 8.0f;
  float gv = NdotV / (NdotV * (1.0f - k) + k);
  float gl = NdotL / (NdotL * (1.0f - k) + k);
  return gv * gl;
}

//----------------------------------------------------
// FresnelSchlick
//----------------------------------------------------
// Schlick: Reflexion nimmt bei flachem Blickwinkel zu
//----------------------------------------------------
float3 FresnelSchlick(float VdotH, float3 F0)
{
  return F0 + (1.0f - F0) * pow(1.0f - VdotH, 5.0f);
}

//----------------------------------------------------
// Shade
//----------------------------------------------------
// Cook-Torrance BRDF fuer eine Lichtquelle
//----------------------------------------------------
float3 Shade(TSurface surface, float3 L, float3 radiance)
{
  float3 H = normalize(L + surface.V);

  float NdotL = saturate(dot(surface.N, L));
  float NdotV = saturate(dot(surface.N, surface.V));
  float NdotH = saturate(dot(surface.N, H));
  float VdotH = saturate(dot(surface.V, H));

  float3 F0 = lerp(float3(0.04f, 0.04f, 0.04f), surface.albedo, surface.metallic);
  float3 F  = FresnelSchlick(VdotH, F0);
  float  D  = DistributionGGX(NdotH, surface.roughness);
  float  G  = GeometrySmith(NdotV, NdotL, surface.roughness);

  float3 specular = (D * G * F) / max(4.0f * NdotV * NdotL, 0.0001f);

  // Metalle haben keinen diffusen Anteil
  float3 diffuse = (1.0f - F) * (1.0f - surface.metallic) * surface.albedo / PI;

  return (diffuse + specular) * radiance * NdotL;
}

//----------------------------------------------------
// FogFactor
//----------------------------------------------------
float FogFactor(float dist, float density)
{
	float f = dist * density;
	return 1.0f - exp(-f * f);
}

//----------------------------------------------------
// SampleEnvironment
//----------------------------------------------------
// Environment Mapping
//----------------------------------------------------
float3 SampleEnvironment(float3 dir, float roughness)
{
	float2 uv = float2(atan2(dir.z, dir.x) / (2.0f * PI) + 0.5f,
                     acos(clamp(dir.y, -1.0f, 1.0f)) / PI);

	uint width, height, mips;
	textureEnvironment.GetDimensions(0, width, height, mips);

  // Rauer = kleinere Mip = unschärfer
	float3 color = textureEnvironment.SampleLevel(samplerEnvironment, uv, roughness * (mips - 1)).rgb;
	return pow(color, 2.2f);
}

//----------------------------------------------------
// SampleShadow
//----------------------------------------------------
// Liefert 1.0 = voll beleuchtet, 0.0 = im Schatten
//----------------------------------------------------
float SampleShadow(float3 worldPos)
{  
	float4 lightPos = mul(float4(worldPos, 1.0f), data.m_lightViewProj);
	float3 proj = lightPos.xyz / lightPos.w;

  // NDC -> Texturkoordinaten (y ist in D3D umgedreht)
	float2 uv = proj.xy * float2(0.5f, -0.5f) + 0.5f;
	float depth = proj.z - data.m_shadowBias;

  // ausserhalb der Shadow Map: kein Schatten
	if (any(uv < 0.0f) || any(uv > 1.0f) || proj.z > 1.0f)
		return 1.0f;

  // 3x3 PCF, die Hardware vergleicht dabei bilinear
	float lit = 0.0f;
	for (int y = -1; y <= 1; ++y)
	{
		for (int x = -1; x <= 1; ++x)
		{
			float2 offset = float2(x, y) * data.m_shadowTexelSize;
			lit += textureShadow.SampleCmpLevelZero(samplerShadow, uv + offset, depth);
		}
	}

	return lerp(1.0f, lit / 9.0f, data.m_shadowStrength);
}

//----------------------------------------------------
// PSMain
//----------------------------------------------------
float4 PSMain(PS_INPUT input) : SV_TARGET
{
  int3 pixel = int3(input.position.xy, 0);

  float depth = textureDepth.Load(pixel).r;
	clip(depth < 1.0f ? 1 : -1); // Hintergrund
  
  float3 position = ReconstructWorldPosition(input.texcoord, depth);
  float3 material = textureMaterial.Load(pixel).rgb;

  TSurface surface;
  surface.albedo    = pow(textureAlbedo.Load(pixel).rgb, 2.2f); // sRGB -> linear
  surface.metallic  = material.r;
  surface.roughness = max(material.g, 0.045f);
	surface.emissive  = material.b;
  surface.N         = DecodeNormal(textureNormal.Load(pixel).xyz);
  surface.V         = normalize(data.m_cameraPosition - position);

  // Ambient (einfacher Ersatz fuer Image Based Lighting)
	float NdotV = saturate(dot(surface.N, surface.V));
	float3 F0 = lerp(float3(0.04f, 0.04f, 0.04f), surface.albedo, surface.metallic);
	float3 F = F0 + (max(1.0f - surface.roughness, F0) - F0) * pow(1.0f - NdotV, 5.0f);

	float3 R = reflect(-surface.V, surface.N);
	float3 reflection = SampleEnvironment(R, surface.roughness) * F;
	float3 ambient = surface.albedo * (1.0f - surface.metallic) * data.m_ambient;

	float3 color = ambient + reflection;
  
	float shadow = SampleShadow(position);

  // Directional Light
  color += Shade(surface, normalize(data.m_lightDirection), data.m_lightColor * data.m_lightIntensity) * shadow;

  // Point Lights
  uint count = min(data.m_pointLightCount, CGE_MAX_POINT_LIGHTS);
  for (uint i = 0; i < count; ++i)
  {
    TPointLight light = data.m_pointLights[i];

    float3 toLight = light.m_position - position;
    float dist = length(toLight);
    if (dist >= light.m_radius)
		{
			continue;
		}

		float attenuation = 1.0f - dist / light.m_radius;
		attenuation *= attenuation;

		float3 L = toLight / max(dist, 0.0001f);
		color += Shade(surface, L, light.m_color * light.m_intensity * attenuation);
	}

	color += surface.albedo * surface.emissive;
  color = color / (color + 1.0f);   // Tone Mapping (Reinhard)
  color = pow(color, 1.0f / 2.2f);  // linear -> sRGB
  
  // Fog nach Tone Mapping, damit m_fogColor exakt so erscheint
	float viewDistance = length(data.m_cameraPosition - position);
	color = lerp(color, data.m_fogColor, FogFactor(viewDistance, data.m_fogDensity));

  return float4(color, 1.0f);
}
