//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Common/FullscreenQuad.hlsl"
#include "AntialiasingPassSharedResources.h"
#include "../Common/GeometryPass.hlsl"

//----------------------------------------------------
// ConstantBuffer
//----------------------------------------------------
cbuffer PS_CBUFFER
{
	TAntialiasingPassPixelShaderData data;
};

//----------------------------------------------------
// Samplers
//----------------------------------------------------
SamplerState sampler1 : register(s0);

//----------------------------------------------------
// LightingPass
//----------------------------------------------------
Texture2D textureLight : register(t0);

//----------------------------------------------------
// PSMain
//----------------------------------------------------
float4 PSMain(PS_INPUT input) : SV_TARGET
{
	int3 pixel = int3(input.position.xy, 0);

	float4 color = textureLight.Load(pixel);
	
	return color;
}
