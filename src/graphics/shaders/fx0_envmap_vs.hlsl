// FX0 Environment Map Vertex Shaders
// Recovered from rend_dxg.dll @ 0x10097e58 (dxg_effect_source_10097e58, 2392 bytes).
//
// Techniques:
//   - VS_EMOnly_OnePass        (wBias = 1.001f, uvScale = 0.49f; envmap only)
//   - VS_EMAndShinyMap_OnePass (wBias = 1.010f, uvScale = 0.40f; envmap + shiny map)

#include "common.hlsli"

struct VSInputEMOnly {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float4 color    : COLOR0;     // v5
};

struct VSInputEMShiny {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float4 specular : COLOR1;     // v6
    float2 uv0      : TEXCOORD0;  // v7
    float2 uvShiny  : TEXCOORD1;  // v9
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // oD0 = broadcast envmap upward fade
    float2 uvEnv    : TEXCOORD0;  // oT0
    float2 uvShiny  : TEXCOORD1;  // oT1 (used by EMAndShinyMap_OnePass)
    float  fogDist  : TEXCOORD2;  // oFog
};

VSOutput VS_EMOnly_OnePass(VSInputEMOnly input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    float3 worldPos = mul(float4(input.position, 1.0f), gMatWorld).xyz;
    float3 worldNormal = mul(input.normal, (float3x3)gMatWorld);

    float2 envUV;
    float envFade;
    ComputeEnvMapReflection(worldPos, worldNormal, 1.001f, 0.49f, envUV, envFade);

    output.diffuse = float4(envFade, envFade, envFade, envFade);
    output.uvEnv = envUV;
    output.uvShiny = float2(0.0f, 0.0f);
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}

VSOutput VS_EMAndShinyMap_OnePass(VSInputEMShiny input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    float3 worldPos = mul(float4(input.position, 1.0f), gMatWorld).xyz;
    float3 worldNormal = mul(input.normal, (float3x3)gMatWorld);

    float2 envUV;
    float envFade;
    ComputeEnvMapReflection(worldPos, worldNormal, 1.01f, 0.40f, envUV, envFade);

    output.diffuse = float4(envFade, envFade, envFade, envFade);
    output.uvEnv = envUV;
    output.uvShiny = input.uvShiny;
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}
