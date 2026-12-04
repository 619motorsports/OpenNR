// CarMegaShader Vertex Shader (VS_MAIN)
// Recovered from rend_dxg.dll @ 0x10095538 (dxg_shader_source_10095538, 6166 bytes).
//
// 4-stage single-pass car body shader:
//   Stage 0 (t0) : Sphere-mapped environment reflection + upward-facing fade (oD1.w)
//   Stage 1 (t1) : Shiny/gloss mask texture coordinates (from v8)
//   Stage 2 (t2) : Base car paint texture coordinates (from v9) + world N.L diffuse+ambient (oD0)
//   Stage 3 (t3) : Dynamic shadow-atlas lightmap projection + normal-facing fade (oD1.z)
//   Fog          : View-space radial distance

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float4 color    : COLOR0;     // v5
    float2 uvEnv    : TEXCOORD0;  // v7 (unused by VS; replaced by computed sphere-map UV)
    float2 uvShiny  : TEXCOORD1;  // v8
    float2 uvBase   : TEXCOORD2;  // v9
    float2 uvDyn    : TEXCOORD3;  // v10 (unused by VS; replaced by computed lightmap UV)
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // oD0: rgb = N.L * lightDiffuse + lightAmbient, a = 1.0
    float4 specular : COLOR1;     // oD1: b (z) = dynlight fade, a (w) = envmap fade
    float2 uvEnv    : TEXCOORD0;  // oT0
    float2 uvShiny  : TEXCOORD1;  // oT1
    float2 uvBase   : TEXCOORD2;  // oT2
    float2 uvDyn    : TEXCOORD3;  // oT3
    float  fogDist  : TEXCOORD4;  // oFog
};

VSOutput VSMain(VSInput input) {
    VSOutput output;

    // Clip-space position (m4x4 oPos, v0, c12)
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    // World-space position & normal (m4x4 r1, v0, c0; m3x3 r0, v3, c0)
    float3 worldPos = mul(float4(input.position, 1.0f), gMatWorld).xyz;
    float3 worldNormal = mul(input.normal, (float3x3)gMatWorld);

    // Range-based view distance for fog (m4x4 r2, v0, c4; length)
    output.fogDist = ComputeViewDistance(input.position);

    // Stage 0 & 1: Environment reflection UV + upward fade (c60.x=1.01, c61.x=0.4)
    float2 envUV;
    float envFade;
    ComputeEnvMapReflection(worldPos, worldNormal, 1.01f, 0.40f, envUV, envFade);
    output.uvEnv = envUV;
    output.uvShiny = input.uvShiny;

    // Stage 2: World-space directional N.L diffuse + ambient
    float ndotl = max(dot(worldNormal, gLightDir.xyz), 0.0f);
    output.diffuse = float4(ndotl * gLightDiffuse.rgb + gLightAmbient.rgb, 1.0f);
    output.uvBase = input.uvBase;

    // Stage 3: Dynamic shadow-atlas projection + normal fade
    float2 dynUV;
    float dynFade;
    ComputeDynLightProjection(input.position, input.normal, dynUV, dynFade);
    output.uvDyn = dynUV;

    output.specular = float4(0.0f, 0.0f, dynFade, envFade);
    return output;
}
