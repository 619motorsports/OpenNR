// Universal Fixed-Function Pipeline Replacement — World / Track / Cockpit / Sky / Mirror VS
// Replaces D3D8/D3D9 FFP vertex transformation, optional directional+ambient
// lighting, dual texture coordinates, and range-based fog distance for DX12 & Vulkan.

#include "common.hlsli"

struct VSInput {
    float3 position : POSITION0;
    float3 normal   : NORMAL0;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
    float2 uv1      : TEXCOORD1;
};

struct VSOutput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uv0      : TEXCOORD0;
    float2 uv1      : TEXCOORD1;
    float  fogDist  : TEXCOORD2;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), gMatWorldViewProject);

    float4 vertColor = input.color * gMaterialDiffuse;
    if (gLightDir.w > 0.5f) {
        // Directional + ambient lighting in world space
        float3 worldNormal = normalize(mul(input.normal, (float3x3)gMatWorld));
        float ndotl = max(dot(worldNormal, gLightDir.xyz), 0.0f);
        float3 litRgb = (ndotl * gLightDiffuse.rgb + gLightAmbient.rgb) * vertColor.rgb
                        + gMaterialEmissive.rgb;
        output.diffuse = float4(saturate(litRgb), vertColor.a);
    } else {
        output.diffuse = vertColor;
    }

    output.uv0 = input.uv0;
    output.uv1 = input.uv1;
    output.fogDist = ComputeViewDistance(input.position);
    return output;
}
