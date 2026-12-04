// FX2 Dynamic Lightmap Projection Vertex Shader (DynLight)
// Recovered from rend_dxg.dll @ 0x10099018 (dxg_effect_source_10099018, 1515 bytes).
//
// Projects model vertices into the dynamic shadow-atlas lightmap tile and
// computes normal-facing attenuation (oD0) plus view-space fog distance.

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float4 color    : COLOR0;     // v5
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // oD0 = broadcast dynlight normal fade
    float2 uvDyn    : TEXCOORD0;  // oT0 = shadow-atlas tile UV
    float  fogDist  : TEXCOORD1;  // oFog
};

VSOutput VS_DynLight(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    float2 dynUV;
    float dynFade;
    ComputeDynLightProjection(input.position, input.normal, dynUV, dynFade);

    output.uvDyn = dynUV;
    output.diffuse = float4(dynFade, dynFade, dynFade, dynFade);
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}
