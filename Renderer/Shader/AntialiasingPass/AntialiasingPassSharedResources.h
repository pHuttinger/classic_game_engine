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
	float2 m_inverseScreenSize CPP_ONLY(= float2(1.0f / 1920.0f, 1.0f / 1080.0f)); // (1.0 / Bildschirmbreite, 1.0 / Bildschirmhöhe)
	float  m_subpixelQuality   CPP_ONLY(= 0.75);                                   // Standard: 0.75 (0.0 = aus, 1.0 = weicher)
	float  m_edgeThreshold     CPP_ONLY(= 0.166);                                  // Standard: 0.166 (kleiner = erkennt mehr Kanten)
	float  m_edgeThresholdMin  CPP_ONLY(= 0.0833);                                 // Standard: 0.0833 (filtert sehr dunkle Bereiche heraus)
	PADDING(0)
	PADDING(1)
	PADDING(2)
};

#include "../Common/EndSharedResources.h"
