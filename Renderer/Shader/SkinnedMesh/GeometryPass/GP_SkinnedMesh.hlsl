//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "SkinnedMeshSharedResources.h"
#include "../../Common/GeometryPass.hlsl"
#include "../../Common/CommonSharedResources.h"

cbuffer VS_CBUFFER_FRAME : register(b0)
{
	TFrameVertexShaderData frameData;
};

cbuffer VS_CBUFFER_ITEM : register(b1)
{
	TSkinnedMeshVertexShaderData itemData;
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
