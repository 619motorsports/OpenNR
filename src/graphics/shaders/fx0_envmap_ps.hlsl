// FX0 Environment Map Pixel Shaders
// Replaces D3D8/D3D9 fixed-function texture stages for rend_dxg.dll @ 0x10097e58:
//   - PS_EMOnly_OnePass        : envmap * diffuseFade + fog
//   - PS_EMAndShinyMap_OnePass : envmap * shinyMap * diffuseFade + fog

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uvEnv    : TEXCOORD0;
    float2 uvShiny  : TEXCOORD1;
    float  fogDist  : TEXCOORD2;
};

float4 PS_EMOnly_OnePass(PSInput input) : SV_Target0 {
    float4 envSample = gTex0.Sample(gSamp0, input.uvEnv);
    float3 color = envSample.rgb * input.diffuse.rgb;
    color = ApplyFog(color, input.fogDist);
    return float4(color, envSample.a * input.diffuse.a);
}

float4 PS_EMAndShinyMap_OnePass(PSInput input) : SV_Target0 {
    float4 envSample   = gTex0.Sample(gSamp0, input.uvEnv);
    float4 shinySample = gTex1.Sample(gSamp1, input.uvShiny);
    float3 color = envSample.rgb * shinySample.rgb * input.diffuse.rgb;
    color = ApplyFog(color, input.fogDist);
    return float4(color, envSample.a * shinySample.a * input.diffuse.a);
}
