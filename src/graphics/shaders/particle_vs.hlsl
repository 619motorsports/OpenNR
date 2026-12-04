// Billboard Particle Vertex Shader
// Renders tire smoke, sparks, fire, dust, and debris quads with per-vertex
// color/alpha attenuation and view-space fog distance.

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
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);
    output.color = input.color * gMaterialDiffuse;
    output.uv0 = input.uv0;
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}
