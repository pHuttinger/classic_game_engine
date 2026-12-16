//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "SkinnedMeshSharedResources.h"
#include "../Common/GBuffer.hlsl"
#include "../Common/MaterialSharedResources.h"

cbuffer VS_CBUFFER : register(b0)
{
	TSkinnedMeshVertexShaderData data;
};

cbuffer PS_CBUFFER : register(b0)
{
	TMaterialPixelShaderData material;
};

struct VS_INPUT
{
  float3 position    : POSITION;
  float3 normal      : NORMAL;
  float2 texcoord    : TEXCOORD;
	uint4  boneIndices : BLENDINDICES;
	float4 boneWeights : BLENDWEIGHT;
};

struct PS_INPUT
{
  float4 position : SV_POSITION;
  float3 normal   : NORMAL;
  float2 texcoord : TEXCOORD;
};
