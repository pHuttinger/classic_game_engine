// Ressourcen & Sampler (DirectX 11 / HLSL 5.0)
Texture2D<float4> InputTexture : register(t0);
SamplerState LinearSampler : register(s0); // Wichtig: Muss ein linearer Sampler sein!

cbuffer FxaaParams : register(b0)
{
	float2 InverseScreenSize; // (1.0 / Bildschirmbreite, 1.0 / Bildschirmhöhe)
	float SubpixelQuality; // Standard: 0.75 (0.0 = aus, 1.0 = weicher)
	float EdgeThreshold; // Standard: 0.166 (kleiner = erkennt mehr Kanten)
	float EdgeThresholdMin; // Standard: 0.0833 (filtert sehr dunkle Bereiche heraus)
};

struct PSInput
{
	float4 Position : SV_POSITION;
	float2 TexCoord : TEXCOORD0;
};

// Hilfsfunktion zur Berechnung der wahrgenommenen Helligkeit (Luminanz)
float RgbToLuma(float3 rgb)
{
	return dot(rgb, float3(0.299, 0.587, 0.114));
}

float4 PSMain(PSInput input) : SV_TARGET
{
	float2 uv = input.TexCoord;
	float3 centerColor = InputTexture.Sample(LinearSampler, uv).rgb;

    // 1. Luminanz der direkten Nachbarn (Norden, Süden, Osten, Westen) auslesen
	float lumaCenter = RgbToLuma(centerColor);
	float lumaDown = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(0, 1)).rgb);
	float lumaUp = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(0, -1)).rgb);
	float lumaLeft = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(-1, 0)).rgb);
	float lumaRight = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(1, 0)).rgb);

    // 2. Kontrastprüfung & Early Exit
	float lumaMin = min(lumaCenter, min(min(lumaDown, lumaUp), min(lumaLeft, lumaRight)));
	float lumaMax = max(lumaCenter, max(max(lumaDown, lumaUp), max(lumaLeft, lumaRight)));
	float lumaRange = lumaMax - lumaMin;

    // Wenn der Kontrast zu gering ist, nichts tun (spart massiv Performance)
	if (lumaRange < max(EdgeThresholdMin, lumaMax * EdgeThreshold))
	{
		return float4(centerColor, 1.0);
	}

    // 3. Diagonale Nachbarn auslesen
	float lumaDownLeft = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(-1, 1)).rgb);
	float lumaUpRight = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(1, -1)).rgb);
	float lumaUpLeft = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(-1, -1)).rgb);
	float lumaDownRight = RgbToLuma(InputTexture.Sample(LinearSampler, uv, int2(1, 1)).rgb);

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

	float stepLength = isHorizontal ? InverseScreenSize.y : InverseScreenSize.x;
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
	float2 offset = isHorizontal ? float2(InverseScreenSize.x, 0.0) : float2(0.0, InverseScreenSize.y);
	float2 uv1 = currentUv - offset;
	float2 uv2 = currentUv + offset;

	float lumaEnd1 = RgbToLuma(InputTexture.Sample(LinearSampler, uv1).rgb) - lumaLocalAverage;
	float lumaEnd2 = RgbToLuma(InputTexture.Sample(LinearSampler, uv2).rgb) - lumaLocalAverage;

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
				lumaEnd1 = RgbToLuma(InputTexture.Sample(LinearSampler, uv1).rgb) - lumaLocalAverage;
				reached1 = abs(lumaEnd1) >= gradientScaled;
			}
			if (!reached2)
			{
				lumaEnd2 = RgbToLuma(InputTexture.Sample(LinearSampler, uv2).rgb) - lumaLocalAverage;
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
	float subPixelOffsetFinal = subPixelOffset2 * subPixelOffset2 * SubpixelQuality;

	finalOffset = max(finalOffset, subPixelOffsetFinal);

    // 8. Finales Sampling mit Hardware-Bilinear-Filterung
	float2 finalUv = uv;
	if (isHorizontal)
		finalUv.y += finalOffset * stepLength;
	else
		finalUv.x += finalOffset * stepLength;

	float3 finalColor = InputTexture.Sample(LinearSampler, finalUv).rgb;
	return float4(finalColor, 1.0);
}