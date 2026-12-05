// Volumetric Smoke Billboard Vertex Shader
// Uses the EXACT same vertex input layout (POSITION0, COLOR0, TEXCOORD0) and
// FrameCB / LightMaterialCB bindings as particle_vs.hlsl so backends can swap
// ParticleVS/PS <-> VolumetricSmokeVS/PS with zero vertex buffer changes.

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
};

struct VSOutput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
    float3 worldPos : TEXCOORD2;
    float4 clipPos  : TEXCOORD3;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    float4 clipPos = mul(float4(input.position, 1.0f), gMatWorldViewProject);
    output.position = clipPos;
    output.color = input.color * gMaterialDiffuse;
    output.uv0 = input.uv0;
    output.fogDist = ComputeViewDistance(input.position);
    output.worldPos = mul(float4(input.position, 1.0f), gMatWorld).xyz;
    output.clipPos = clipPos;
    return output;
}
