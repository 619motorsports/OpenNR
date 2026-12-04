// FX3 Shiny / Non-Shiny Base Lit Pixel Shader
// Replaces D3D8/D3D9 fixed-function MODULATE + alpha test + fog for rend_dxg.dll @ 0x10099608.

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uvBase   : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
};

float4 PS_Shiny(PSInput input) : SV_Target0 {
    float4 baseSample = gTex0.Sample(gSamp0, input.uvBase);
    float alpha = baseSample.a * input.diffuse.a;
    if (gMaterialEmissive.a >= 0.0f) {
        clip(alpha - gMaterialEmissive.a);
    }

    float3 color = baseSample.rgb * input.diffuse.rgb;
    color = ApplyFog(color, input.fogDist);
    return float4(color, alpha);
}
