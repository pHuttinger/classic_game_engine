//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

// G-Buffer Layout (nur HLSL)
//   RT0   : Albedo.rgb
//   RT1   : Weltraum-Normale, von [-1,1] nach [0,1] gepackt
//   RT2   : R = Metallic, G = Roughness, B = Emissive
//   Depth : Tiefenpuffer, daraus wird die Weltposition rekonstruiert

#pragma once

struct PS_OUTPUT
{
  float4 albedo   : SV_Target0;
  float4 normal   : SV_Target1;
  float4 material : SV_Target2;
};

float3 EncodeNormal(float3 n)
{
  return normalize(n) * 0.5f + 0.5f;
}

float3 DecodeNormal(float3 n)
{
  return normalize(n * 2.0f - 1.0f);
}
