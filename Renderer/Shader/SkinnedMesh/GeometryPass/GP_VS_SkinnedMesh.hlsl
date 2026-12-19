//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "GP_SkinnedMesh.hlsl"

PS_INPUT VSMain(VS_INPUT input)
{
	PS_INPUT output;

	float4 pos = float4(input.position, 1.0f);

  // Linear Blend Skinning
	float4x4 skin =
  itemData.m_bones[input.boneIndices.x] * input.boneWeights.x +
  itemData.m_bones[input.boneIndices.y] * input.boneWeights.y +
  itemData.m_bones[input.boneIndices.z] * input.boneWeights.z +
  itemData.m_bones[input.boneIndices.w] * input.boneWeights.w ;

	float4 skinnedPos    = mul(pos, skin);
	float3 skinnedNormal = mul(input.normal, (float3x3) skin);
	float4 worldPos      = mul(skinnedPos, itemData.m_model);

	output.position = mul(worldPos, frameData.m_viewProjection);
	output.normal   = mul(skinnedNormal, (float3x3) itemData.m_model);
	output.texcoord = input.texcoord;

	return output;
}