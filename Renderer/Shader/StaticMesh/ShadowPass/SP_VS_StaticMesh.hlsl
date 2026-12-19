//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Common/GeometryPass.hlsl"
#include "../../Common/SharedResources.h"

cbuffer VS_CBUFFER_FRAME : register(b0)
{
	TShadowPassVertexShaderData frameData;
};

cbuffer VS_CBUFFER_ITEM : register(b1)
{
	TStaticMeshVertexShaderData itemData;
};

struct VS_INPUT
{
	float3 position : POSITION;
	float3 normal   : NORMAL;
	float2 texcoord : TEXCOORD;
};

float4 VSMain(VS_INPUT input) : SV_POSITION
{
	return mul(mul(float4(input.position, 1.0f), itemData.m_model), frameData.m_viewProjection);
}