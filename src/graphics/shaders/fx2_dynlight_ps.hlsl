// FX2 Dynamic Lightmap Projection Pixel Shader (DynLight)
// Replaces D3D8/D3D9 fixed-function ADD combiner for rend_dxg.dll @ 0x10099018:
//   result = saturate(dynLightMap.rgb + diffuseFade.rgb) + fog

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uvDyn    : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
};

float4 PS_DynLight(PSInput input) : SV_Target0 {
    float4 dynSample = gTex0.Sample(gSamp0, input.uvDyn);
    float3 color = saturate(dynSample.rgb + input.diffuse.rgb);
    color = ApplyFog(color, input.fogDist);
    return float4(color, dynSample.a);
}
