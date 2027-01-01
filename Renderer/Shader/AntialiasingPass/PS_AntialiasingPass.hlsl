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
  const float2 uv = input.texcoord;
  const float2 pixelSize = data.m_inverseScreenSize;

  // ---------------------------------------------------------
  // 1. Initial Sampling
  // ---------------------------------------------------------

  float3 centerColor = textureLight.Sample(sampler1, uv).rgb;
  float lumaCenter = RgbToLuma(centerColor);

  float lumaDown  = RgbToLuma(textureLight.Sample(sampler1, uv + float2(0,  pixelSize.y)).rgb);
  float lumaUp    = RgbToLuma(textureLight.Sample(sampler1, uv + float2(0, -pixelSize.y)).rgb);
  float lumaLeft  = RgbToLuma(textureLight.Sample(sampler1, uv + float2(-pixelSize.x, 0)).rgb);
  float lumaRight = RgbToLuma(textureLight.Sample(sampler1, uv + float2( pixelSize.x, 0)).rgb);

  // ---------------------------------------------------------
  // 2. Contrast Detection
  // ---------------------------------------------------------

  float lumaMin = min(lumaCenter, min(min(lumaDown, lumaUp), min(lumaLeft, lumaRight)));
  float lumaMax = max(lumaCenter, max(max(lumaDown, lumaUp), max(lumaLeft, lumaRight)));

  float lumaRange = lumaMax - lumaMin;

  if (lumaRange < max(data.m_edgeThresholdMin, lumaMax * data.m_edgeThreshold))
    return float4(centerColor, 1.0);

  // ---------------------------------------------------------
  // 3. Diagonal Sampling
  // ---------------------------------------------------------

  float lumaDownLeft  = RgbToLuma(textureLight.Sample(sampler1, uv + float2(-pixelSize.x,  pixelSize.y)).rgb);
  float lumaDownRight = RgbToLuma(textureLight.Sample(sampler1, uv + float2( pixelSize.x,  pixelSize.y)).rgb);
  float lumaUpLeft    = RgbToLuma(textureLight.Sample(sampler1, uv + float2(-pixelSize.x, -pixelSize.y)).rgb);
  float lumaUpRight   = RgbToLuma(textureLight.Sample(sampler1, uv + float2( pixelSize.x, -pixelSize.y)).rgb);

  // ---------------------------------------------------------
  // 4. Edge Orientation
  // ---------------------------------------------------------

  float edgeHorizontal =
    abs(-2.0 * lumaLeft + lumaDownLeft + lumaUpLeft) +
    abs(-2.0 * lumaCenter + lumaDown + lumaUp) * 2.0 +
    abs(-2.0 * lumaRight + lumaDownRight + lumaUpRight);

  float edgeVertical =
    abs(-2.0 * lumaUp + lumaUpLeft + lumaUpRight) +
    abs(-2.0 * lumaCenter + lumaLeft + lumaRight) * 2.0 +
    abs(-2.0 * lumaDown + lumaDownLeft + lumaDownRight);

  bool isHorizontal = edgeHorizontal >= edgeVertical;

  // ---------------------------------------------------------
  // 5. Determine Edge Gradient
  // ---------------------------------------------------------

  float luma1 = isHorizontal ? lumaDown : lumaLeft;
  float luma2 = isHorizontal ? lumaUp : lumaRight;

  float gradient1 = luma1 - lumaCenter;
  float gradient2 = luma2 - lumaCenter;

  bool is1Steepest = abs(gradient1) >= abs(gradient2);

  float gradientScaled = 0.25 * max(abs(gradient1), abs(gradient2));

  float stepLength = isHorizontal ? pixelSize.y : pixelSize.x;

  float lumaLocalAverage;

  if (is1Steepest)
  {
    stepLength = -stepLength;
    lumaLocalAverage = 0.5 * (luma1 + lumaCenter);
  }
  else
  {
    lumaLocalAverage = 0.5 * (luma2 + lumaCenter);
  }

  // ---------------------------------------------------------
  // 6. Initial Edge Position
  // ---------------------------------------------------------

  float2 currentUv = uv;

  if (isHorizontal)
    currentUv.y += stepLength * 0.5;
  else
    currentUv.x += stepLength * 0.5;

  float2 edgeOffset = isHorizontal
    ? float2(pixelSize.x, 0.0)
    : float2(0.0, pixelSize.y);

  float2 uv1 = currentUv - edgeOffset;
  float2 uv2 = currentUv + edgeOffset;

  // ---------------------------------------------------------
  // 7. Adaptive Edge Search
  // ---------------------------------------------------------

  static const float searchSteps[10] =
  {
    1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.5, 2.0, 2.0, 4.0
  };

  float lumaEnd1 = RgbToLuma(textureLight.Sample(sampler1, uv1).rgb) - lumaLocalAverage;
  float lumaEnd2 = RgbToLuma(textureLight.Sample(sampler1, uv2).rgb) - lumaLocalAverage;

  bool reached1 = abs(lumaEnd1) >= gradientScaled;
  bool reached2 = abs(lumaEnd2) >= gradientScaled;

  [unroll]
  for (int i = 0; i < 10; ++i)
  {
    if (reached1 && reached2)
      break;

    float distance = searchSteps[i];

    if (!reached1)
    {
      uv1 -= edgeOffset * distance;

      lumaEnd1 = RgbToLuma(textureLight.Sample(sampler1, uv1).rgb) - lumaLocalAverage;
      reached1 = abs(lumaEnd1) >= gradientScaled;
    }

    if (!reached2)
    {
      uv2 += edgeOffset * distance;

      lumaEnd2 = RgbToLuma(textureLight.Sample(sampler1, uv2).rgb) - lumaLocalAverage;
      reached2 = abs(lumaEnd2) >= gradientScaled;
    }
  }

  // ---------------------------------------------------------
  // 8. Edge Distance
  // ---------------------------------------------------------

  float distance1 = isHorizontal ? uv.x - uv1.x : uv.y - uv1.y;
  float distance2 = isHorizontal ? uv2.x - uv.x : uv2.y - uv.y;

  float distanceFinal = min(distance1, distance2);
  float edgeThickness = distance1 + distance2;

  float pixelOffset = 0.0;

  if (edgeThickness > 0.000001)
    pixelOffset = 0.5 - distanceFinal / edgeThickness;

  bool isDirection1 = distance1 < distance2;

  float lumaEnd = isDirection1 ? lumaEnd1 : lumaEnd2;

  bool isLumaCenterSmaller = lumaCenter < lumaLocalAverage;

  bool correctVariation = (lumaEnd < 0.0) != isLumaCenterSmaller;

  float edgeOffsetFinal = correctVariation ? pixelOffset : 0.0;

  // ---------------------------------------------------------
  // 9. Subpixel Antialiasing
  // ---------------------------------------------------------

  float lumaAverage =
    (2.0 * (lumaDown + lumaUp + lumaLeft + lumaRight) +
    lumaDownLeft + lumaDownRight +
    lumaUpLeft + lumaUpRight) / 12.0;

  float subPixelOffset1 = saturate(abs(lumaAverage - lumaCenter) / max(lumaRange, 0.000001));

  float subPixelOffset2 =
    subPixelOffset1 * subPixelOffset1 *
    (3.0 - 2.0 * subPixelOffset1);

  float subPixelOffsetFinal =
    subPixelOffset2 * subPixelOffset2 * data.m_subpixelQuality;

  // ---------------------------------------------------------
  // 10. Final Offset
  // ---------------------------------------------------------

  float finalOffset = max(edgeOffsetFinal, subPixelOffsetFinal);

  float2 finalUv = uv;

  if (isHorizontal)
    finalUv.y += finalOffset * stepLength;
  else
    finalUv.x += finalOffset * stepLength;

  // ---------------------------------------------------------
  // 11. Final Sampling
  // ---------------------------------------------------------

  float3 finalColor = textureLight.Sample(sampler1, finalUv).rgb;

  return float4(finalColor, 1.0);
}
