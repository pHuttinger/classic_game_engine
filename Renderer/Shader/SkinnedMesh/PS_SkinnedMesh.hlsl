//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "SkinnedMesh.hlsl"
#include "../Common/Material.hlsl"

SamplerState samplerState : register(s0);

Texture2D texture1 : register(t0);

PS_OUTPUT PSMain(PS_INPUT input)
{
  PS_OUTPUT output;
  
	float4 tex    = texture1.Sample(samplerState, input.texcoord);
	float4 albedo = lerp(tex, material.m_diffuseColor, material.m_diffuseColor.a);
  clip(albedo.a - 0.5f); // Alpha-Test: Deferred kann kein Alpha-Blending

  output.albedo   = float4(albedo.rgb, 1.0f);
  output.normal   = float4(EncodeNormal(input.normal), 1.0f);
  output.material = float4(material.m_metallic, material.m_roughness, material.m_emissive, 1.0f);

  return output;
}
