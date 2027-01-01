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


// Hilfsfunktion zur Berechnung der wahrgenommenen Helligkeit (Luminanz)
float RgbToLuma(float3 rgb)
{
	return dot(rgb, float3(0.299, 0.587, 0.114));
}

float4 PSMain(PS_INPUT input) : SV_TARGET
{
	float2 uv = input.texcoord;
	float3 centerColor = textureLight.Sample(sampler1, uv).rgb;

    // 1. Luminanz der direkten Nachbarn (Norden, Süden, Osten, Westen) auslesen
	float lumaCenter = RgbToLuma(centerColor);
	float lumaDown = RgbToLuma(textureLight.Sample(sampler1, uv, int2(0, 1)).rgb);
	float lumaUp = RgbToLuma(textureLight.Sample(sampler1, uv, int2(0, -1)).rgb);
	float lumaLeft = RgbToLuma(textureLight.Sample(sampler1, uv, int2(-1, 0)).rgb);
	float lumaRight = RgbToLuma(textureLight.Sample(sampler1, uv, int2(1, 0)).rgb);

    // 2. Kontrastprüfung & Early Exit
	float lumaMin = min(lumaCenter, min(min(lumaDown, lumaUp), min(lumaLeft, lumaRight)));
	float lumaMax = max(lumaCenter, max(max(lumaDown, lumaUp), max(lumaLeft, lumaRight)));
	float lumaRange = lumaMax - lumaMin;

    // Wenn der Kontrast zu gering ist, nichts tun (spart massiv Performance)
	if (lumaRange < max(data.m_edgeThresholdMin, lumaMax * data.m_edgeThreshold))
	{
		return float4(centerColor, 1.0);
	}

    // 3. Diagonale Nachbarn auslesen
	float lumaDownLeft = RgbToLuma(textureLight.Sample(sampler1, uv, int2(-1, 1)).rgb);
	float lumaUpRight = RgbToLuma(textureLight.Sample(sampler1, uv, int2(1, -1)).rgb);
	float lumaUpLeft = RgbToLuma(textureLight.Sample(sampler1, uv, int2(-1, -1)).rgb);
	float lumaDownRight = RgbToLuma(textureLight.Sample(sampler1, uv, int2(1, 1)).rgb);

    // Kanten-Ausrichtung (Horizontal vs. Vertikal) bestimmen
	float lumaDownUp = lumaDown + lumaUp;
	float lumaLeftRight = lumaLeft + lumaRight;
	float lumaLeftCorners = lumaDownLeft + lumaUpLeft;
	float lumaDownCorners = lumaDownLeft + lumaDownRight;
	float lumaRightCorners = lumaDownRight + lumaUpRight;
	float lumaUpCorners = lumaUpRight + lumaUpLeft;

	float edgeHorizontal = abs(-2.0 * lumaLeft + lumaLeftCorners) +
                           abs(-2.0 * lumaCenter + lumaDownUp) * 2.0 +
                           abs(-2.0 * lumaRight + lumaRightCorners);

	float edgeVertical = abs(-2.0 * lumaUp + lumaUpCorners) +
                           abs(-2.0 * lumaCenter + lumaLeftRight) * 2.0 +
                           abs(-2.0 * lumaDown + lumaDownCorners);

	bool isHorizontal = (edgeHorizontal >= edgeVertical);

    // 4. Kantenrichtung (welcher Nachbar hat den stärkeren Kontrast?)
	float luma1 = isHorizontal ? lumaDown : lumaLeft;
	float luma2 = isHorizontal ? lumaUp : lumaRight;
	float gradient1 = luma1 - lumaCenter;
	float gradient2 = luma2 - lumaCenter;

	bool is1Steepest = abs(gradient1) >= abs(gradient2);
	float gradientScaled = 0.25 * max(abs(gradient1), abs(gradient2));

	float stepLength = isHorizontal ? data.m_inverseScreenSize.y : data.m_inverseScreenSize.x;
	float lumaLocalAverage = 0.0;

	if (is1Steepest)
	{
		stepLength = -stepLength;
		lumaLocalAverage = 0.5 * (luma1 + lumaCenter);
	}
	else
	{
		lumaLocalAverage = 0.5 * (luma2 + lumaCenter);
	}

    // UV-Koordinate um einen halben Pixel in Richtung Kante verschieben
	float2 currentUv = uv;
	if (isHorizontal)
		currentUv.y += stepLength * 0.5;
	else
		currentUv.x += stepLength * 0.5;

    // 5. Entlang der Kante nach den Endpunkten suchen (max. 12 Schritte)
	float2 offset = isHorizontal ? float2(data.m_inverseScreenSize.x, 0.0) : float2(0.0, data.m_inverseScreenSize.y);
	float2 uv1 = currentUv - offset;
	float2 uv2 = currentUv + offset;

	float lumaEnd1 = RgbToLuma(textureLight.Sample(sampler1, uv1).rgb) - lumaLocalAverage;
	float lumaEnd2 = RgbToLuma(textureLight.Sample(sampler1, uv2).rgb) - lumaLocalAverage;

	bool reached1 = abs(lumaEnd1) >= gradientScaled;
	bool reached2 = abs(lumaEnd2) >= gradientScaled;
	bool reachedBoth = reached1 && reached2;

	if (!reached1)
		uv1 -= offset;
	if (!reached2)
		uv2 += offset;

	if (!reachedBoth)
	{
        [unroll]
		for (int i = 2; i < 12; i++)
		{
			if (!reached1)
			{
				lumaEnd1 = RgbToLuma(textureLight.Sample(sampler1, uv1).rgb) - lumaLocalAverage;
				reached1 = abs(lumaEnd1) >= gradientScaled;
			}
			if (!reached2)
			{
				lumaEnd2 = RgbToLuma(textureLight.Sample(sampler1, uv2).rgb) - lumaLocalAverage;
				reached2 = abs(lumaEnd2) >= gradientScaled;
			}
			reachedBoth = reached1 && reached2;
			if (reachedBoth)
				break;

			if (!reached1)
				uv1 -= offset * 1.5;
			if (!reached2)
				uv2 += offset * 1.5;
		}
	}

    // 6. Distanz zu den Endpunkten berechnen & Subpixel-Offset bestimmen
	float distance1 = isHorizontal ? (uv.x - uv1.x) : (uv.y - uv1.y);
	float distance2 = isHorizontal ? (uv2.x - uv.x) : (uv2.y - uv.y);

	bool isDirection1 = distance1 < distance2;
	float distanceFinal = min(distance1, distance2);
	float edgeThickness = (distance1 + distance2);

	float pixelOffset = -distanceFinal / edgeThickness + 0.5;

	bool isLumaCenterSmaller = lumaCenter < lumaLocalAverage;
	bool correctVariation = ((isDirection1 ? lumaEnd1 : lumaEnd2) < 0.0) != isLumaCenterSmaller;
	float finalOffset = correctVariation ? pixelOffset : 0.0;

    // 7. Subpixel-Antialiasing (für sehr feine Details/Pixel-Treppen)
	float lumaAverage = (1.0 / 12.0) * (2.0 * (lumaDownUp + lumaLeftRight) + lumaLeftCorners + lumaRightCorners);
	float subPixelOffset1 = clamp(abs(lumaAverage - lumaCenter) / lumaRange, 0.0, 1.0);
	float subPixelOffset2 = (-2.0 * subPixelOffset1 + 3.0) * subPixelOffset1 * subPixelOffset1;
	float subPixelOffsetFinal = subPixelOffset2 * subPixelOffset2 * data.m_subpixelQuality;

	finalOffset = max(finalOffset, subPixelOffsetFinal);

    // 8. Finales Sampling mit Hardware-Bilinear-Filterung
	float2 finalUv = uv;
	if (isHorizontal)
		finalUv.y += finalOffset * stepLength;
	else
		finalUv.x += finalOffset * stepLength;

	float3 finalColor = textureLight.Sample(sampler1, finalUv).rgb;
	return float4(finalColor, 1.0);
}