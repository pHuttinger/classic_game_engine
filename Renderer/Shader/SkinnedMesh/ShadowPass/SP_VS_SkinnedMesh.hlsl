//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Common/GeometryPass.hlsl"
#include "../../Common/SharedResources.h"

cbuffer VS_CBUFFER_FRAME : register(b0)
{
	float4x4 viewProjection;
};

cbuffer VS_CBUFFER_ITEM : register(b1)
{
	TSkinnedMeshVertexShaderData itemData;
};

struct VS_INPUT
{
	float3 position    : POSITION;
	float3 normal      : NORMAL;
	float2 texcoord    : TEXCOORD;
	uint4  boneIndices : BLENDINDICES;
	float4 boneWeights : BLENDWEIGHT;
};

float4 VSMain(VS_INPUT input) : SV_POSITION
{
	float4x4 skin =
  itemData.m_bones[input.boneIndices.x] * input.boneWeights.x +
  itemData.m_bones[input.boneIndices.y] * input.boneWeights.y +
  itemData.m_bones[input.boneIndices.z] * input.boneWeights.z +
  itemData.m_bones[input.boneIndices.w] * input.boneWeights.w;

	float4 worldPos = mul(mul(float4(input.position, 1.0f), skin), itemData.m_model);
	return mul(worldPos, viewProjection);
}