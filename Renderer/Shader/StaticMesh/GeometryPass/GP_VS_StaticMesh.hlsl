//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "GP_StaticMesh.hlsl"

PS_INPUT VSMain(VS_INPUT input)
{
	PS_INPUT output;

	float4 model = mul(float4(input.position, 1.0f), itemData.m_model);
  
	output.position = mul(model, frameData.m_viewProjection);
	output.normal   = mul(input.normal, (float3x3) itemData.m_model);
	output.texcoord = input.texcoord;
	
	return output;
}