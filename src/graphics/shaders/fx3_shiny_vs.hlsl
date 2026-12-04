// FX3 Shiny / Non-Shiny Base Lit Vertex Shaders
// Recovered from rend_dxg.dll @ 0x10099608 (dxg_effect_source_10099608, 1417 bytes).
//
// Techniques:
//   - VS_WithShiny : selects base UV from v12 (TEXCOORD2)
//   - VS_NoShiny   : selects base UV from v10 (TEXCOORD1)
//
// Lighting formula (exact vs.1.0 translation):
//   worldNormal = mul(normal, (float3x3)matWorld)
//   ndotl       = max(dot(worldNormal, lightDir), 0.0)
//   oD0         = ndotl * vertexColor * lightDiffuse + lightAmbient
//   oFog        = view-space radial distance

#include "common.hlsli"

struct VSInputWithShiny {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v4
    float4 color    : COLOR0;     // v7
    float2 uv0      : TEXCOORD0;  // v8
    float2 uv1      : TEXCOORD1;  // v10
    float2 uvBase   : TEXCOORD2;  // v12
};

struct VSInputNoShiny {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v4
    float4 color    : COLOR0;     // v7
    float2 uv0      : TEXCOORD0;  // v8
    float2 uvBase   : TEXCOORD1;  // v10
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // oD0
    float2 uvBase   : TEXCOORD0;  // oT0
    float  fogDist  : TEXCOORD1;  // oFog
};

VSOutput ComputeShinyLit(float3 pos, float3 norm, float4 vtxColor, float2 uvBase) {
    VSOutput output;
    output.position = mul(float4(pos, 1.0f), gMatWorldViewProject);

    float3 worldNormal = mul(norm, (float3x3)gMatWorld);
    float ndotl = max(dot(worldNormal, gLightDir.xyz), 0.0f);
    output.diffuse = (ndotl * vtxColor) * gLightDiffuse + gLightAmbient;
    output.uvBase = uvBase;
    output.fogDist = ComputeViewDistance(pos);
    return output;
}

VSOutput VS_WithShiny(VSInputWithShiny input) {
    return ComputeShinyLit(input.position, input.normal, input.color, input.uvBase);
}

VSOutput VS_NoShiny(VSInputNoShiny input) {
    return ComputeShinyLit(input.position, input.normal, input.color, input.uvBase);
}
