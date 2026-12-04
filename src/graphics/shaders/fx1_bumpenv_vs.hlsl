// FX1 Bump Environment Map Vertex Shaders (Track Specular Highlights)
// Recovered from rend_dxg.dll @ 0x100987b8 (dxg_effect_source_100987b8, 2138 bytes).
//
// Techniques:
//   - VS_EMBMLum_OnePass   (bump envmap with luminance channel)
//   - VS_EMBMNoLum_OnePass (bump envmap without luminance channel)
//
// Note: In the original D3D8 effect, both techniques share identical vertex
// math (sphere-map reflection UV -> oT1, bump-map UV from v7 -> oT0, oD0 = 0,
// view-space radial distance -> oFog). The luminance difference is handled in
// the pixel shader stage.

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float  v6       : COLOR1;     // v6 (scalar padding/legacy slot in decl)
    float2 uvBump   : TEXCOORD0;  // v7 (bump/dudv map coordinates)
    float2 uvAux    : TEXCOORD1;  // v9
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // oD0 = 0
    float2 uvBump   : TEXCOORD0;  // oT0 = v7
    float2 uvEnv    : TEXCOORD1;  // oT1 = sphere-map reflection UV
    float  fogDist  : TEXCOORD2;  // oFog
};

VSOutput ComputeBumpEnvVS(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    float3 worldPos = mul(float4(input.position, 1.0f), gMatWorld).xyz;
    float3 worldNormal = mul(input.normal, (float3x3)gMatWorld);

    float2 envUV;
    float unusedFade;
    ComputeEnvMapReflection(worldPos, worldNormal, 1.01f, 0.40f, envUV, unusedFade);

    output.diffuse = float4(0.0f, 0.0f, 0.0f, 0.0f);
    output.uvBump = input.uvBump;
    output.uvEnv = envUV;
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}

VSOutput VS_EMBMLum_OnePass(VSInput input) {
    return ComputeBumpEnvVS(input);
}

VSOutput VS_EMBMNoLum_OnePass(VSInput input) {
    return ComputeBumpEnvVS(input);
}
