//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "Composer.hlsl"
#include "../Common/GBuffer.hlsl"

Texture2D textureAlbedo   : register(t0);
Texture2D textureNormal   : register(t1);
Texture2D textureMaterial : register(t2);
Texture2D textureDepth    : register(t3);

static const float PI = 3.14159265f;

struct TSurface
{
  float3 albedo;    // linear
  float  metallic;
  float  roughness;
	float  emissive;
  float3 N;
  float3 V;
};

float3 ReconstructWorldPosition(float2 texcoord, float depth)
{
  float2 ndc = texcoord * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f);
  float4 world = mul(float4(ndc, depth, 1.0f), data.m_invViewProj);
  return world.xyz / world.w;
}

// GGX: Verteilung der Mikrofacetten
float DistributionGGX(float NdotH, float roughness)
{
  float a = roughness * roughness;
  float a2 = a * a;
  float d = NdotH * NdotH * (a2 - 1.0f) + 1.0f;
  return a2 / (PI * d * d);
}

// Smith / Schlick-GGX: Selbstverschattung der Mikrofacetten
float GeometrySmith(float NdotV, float NdotL, float roughness)
{
  float k = (roughness + 1.0f) * (roughness + 1.0f) / 8.0f;
  float gv = NdotV / (NdotV * (1.0f - k) + k);
  float gl = NdotL / (NdotL * (1.0f - k) + k);
  return gv * gl;
}

// Schlick: Reflexion nimmt bei flachem Blickwinkel zu
float3 FresnelSchlick(float VdotH, float3 F0)
{
  return F0 + (1.0f - F0) * pow(1.0f - VdotH, 5.0f);
}

// Cook-Torrance BRDF fuer eine Lichtquelle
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
  float3 color = surface.albedo * data.m_ambient;

  // Directional Light
  color += Shade(surface, normalize(data.m_lightDirection), data.m_lightColor);

  // Point Lights
  uint count = min(data.m_pointLightCount, CGE_MAX_POINT_LIGHTS);
  for (uint i = 0; i < count; ++i)
  {
    TPointLight light = data.m_pointLights[i];

    float3 toLight = light.m_position - position;
    float dist = length(toLight);
    if (dist >= light.m_radius)
      continue;

    float attenuation = 1.0f - dist / light.m_radius;
    attenuation *= attenuation;

    float3 L = toLight / max(dist, 0.0001f);
		color += Shade(surface, L, light.m_color * light.m_intensity * attenuation);
	}

	color += surface.albedo * surface.emissive;
  color = color / (color + 1.0f);   // Tone Mapping (Reinhard)
  color = pow(color, 1.0f / 2.2f);  // linear -> sRGB

  return float4(color, 1.0f);
}
