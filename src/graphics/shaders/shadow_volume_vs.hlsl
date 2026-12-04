// Shadow Volume Extrusion Vertex Shader (VS_AUX)
// Recovered from rend_dxg.dll @ 0x10099bb0 (dxg_shader_source_10099bb0, 662 bytes).
//
// Extrudes back-facing vertices (dot(normal, lightDir) < 0) away from the
// light along -lightDir by gEnvParams.y (default 30.0f = g_fMaxShadowVolumeDist).
// Front-facing vertices remain at their original model-space position.

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;  // v0
    float3 normal   : NORMAL0;    // v3
    float4 color    : COLOR0;     // v5
};

struct VSOutput {
    float4 position : SV_Position;
    float4 color    : COLOR0;     // oD0 = 0
};

VSOutput VSMain(VSInput input) {
    VSOutput output;

    // dp3 r0, v3, c4; slt r1, r0.x, 0.0; mul r2.x, r1.x, extrudeDist
    float ndotl = dot(input.normal, gLightDir.xyz);
    float extrudeMask = (ndotl < 0.0f) ? 1.0f : 0.0f;
    float extrudeDist = extrudeMask * gEnvParams.y; // 30.0f default

    // mad r3, -lightDir, extrudeDist, pos
    float3 extrudedPos = input.position - gLightDir.xyz * extrudeDist;
    output.position = mul(float4(extrudedPos, 1.0f), gMatWorldViewProject);
    output.color = float4(0.0f, 0.0f, 0.0f, 0.0f);
    return output;
}
