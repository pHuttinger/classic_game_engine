//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Common/BeginSharedResources.h"

//----------------------------------------------------
// TAntialiasingPassPixelShaderData
//----------------------------------------------------
struct TAntialiasingPassPixelShaderData FINAL
{
	float2 m_inverseScreenSize CPP_ONLY(= float2(1.0f / 1920.0f, 1.0f / 1080.0f));
	float  m_subpixelQuality   CPP_ONLY(= 0.75);
	float  m_edgeThreshold     CPP_ONLY(= 0.01);
	float  m_edgeThresholdMin  CPP_ONLY(= 0.0833);
	PADDING(0)
	PADDING(1)
	PADDING(2)
};

#include "../Common/EndSharedResources.h"
