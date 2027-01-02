//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

SamplerState samplerState : register(s0);

Texture2D texture1 : register(t0);

struct PS_INPUT
{
	float4 position : SV_POSITION;
	float2 texcoord : TEXCOORD0;
};

void PSMain(PS_INPUT input)
{
  // Alpha-Wert aus der Textur lesen (alternativ .r bei einer reinen Graustufen-/BC4-Textur)
	float alpha = texture1.Sample(samplerState, input.texcoord).a;

  // Verwifft das Pixel (und verhindert das Schreiben in den Depth-Buffer),
	clip(alpha - 0.5f);
}
