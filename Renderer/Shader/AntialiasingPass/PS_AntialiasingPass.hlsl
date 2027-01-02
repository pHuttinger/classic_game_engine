
//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#define FXAA_PC 1
#define FXAA_HLSL_5 1
#define FXAA_QUALITY__PRESET 12
#define FXAA_GREEN_AS_LUMA 1
#define FXAA_GATHER4_ALPHA 0

#include "Fxaa3_11.h"

//----------------------------------------------------

#include "../Common/FullscreenQuad.hlsl"
#include "AntialiasingPassSharedResources.h"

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
// Textures
//----------------------------------------------------

Texture2D textureLight : register(t0);

//----------------------------------------------------
// FXAA Pixel Shader
//----------------------------------------------------

float4 PSMain(PS_INPUT input) : SV_TARGET
{
	FxaaTex fxaaTex;

	fxaaTex.tex  = textureLight;
	fxaaTex.smpl = sampler1;

	return FxaaPixelShader(
    // Pixel position
    input.texcoord,

    // Console position
    float4(0.0, 0.0, 0.0, 0.0),

    // Input textures
    fxaaTex, // tex
    fxaaTex, // texLuma
    fxaaTex, // console360TexExpBiasNegOne
    fxaaTex, // console360TexExpBiasNegTwo

    // Quality parameters
    data.m_inverseScreenSize,

    // Console parameters
    float4(0.0, 0.0, 0.0, 0.0),
    float4(0.0, 0.0, 0.0, 0.0),
    float4(0.0, 0.0, 0.0, 0.0),

    // FXAA Quality
    data.m_subpixelQuality,
    data.m_edgeThreshold,
    data.m_edgeThresholdMin,

    // Console quality (unused on PC)
    0.0,
    0.0,
    0.0,

    // Console 360 direction (unused on PC)
    float4(0.0, 0.0, 0.0, 0.0)
  );
}
