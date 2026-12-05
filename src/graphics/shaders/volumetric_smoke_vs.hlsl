// Volumetric Smoke Billboard Vertex Shader
// Matches NR2003's actual smoke/dust particle stream (dxg_final_draw_sorted_10012830):
//   FVF 0x1C4 = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1
//   positionRhw.xy = screen pixel coords [0..rtW, 0..rtH]
//   positionRhw.z  = clip depth [0..1]
//   positionRhw.w  = rhw = 1 / viewZ
//
// Backends pack:
//   gViewportParams     = (rtW, rtH, 1/rtW, 1/rtH)
//   gMatWorld           = inverse view matrix (camera-to-world)
//   gMatWorldView[0][0] = 1 / P00, gMatWorldView[1][1] = 1 / P11

#include "common.hlsli"

struct VSInput {
    float4 positionRhw : POSITION0; // xy = screen px, z = depth [0..1], w = 1/viewZ
    float4 color       : COLOR0;
    float2 uv0         : TEXCOORD0;
};

struct VSOutput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
    float3 worldPos : TEXCOORD2;
    float4 clipPos  : TEXCOORD3;    // xy = ndc, z = depth [0..1], w = linear viewZ
};

VSOutput VSMain(VSInput input) {
    VSOutput output;

    float2 ndc;
    ndc.x =  input.positionRhw.x * gViewportParams.z * 2.0f - 1.0f;
    ndc.y = -(input.positionRhw.y * gViewportParams.w * 2.0f - 1.0f);
    float depth = saturate(input.positionRhw.z);

    output.position = float4(ndc.x, ndc.y, depth, 1.0f);
    output.color = input.color;
    output.uv0 = input.uv0;

    // Reconstruct exact linear view-space depth and 3D world-space position from RHW
    float viewZ = 1.0f / max(input.positionRhw.w, 1e-4f);
    float invP00 = (abs(gMatWorldView[0][0]) > 1e-5f) ? gMatWorldView[0][0] : 0.75f;
    float invP11 = (abs(gMatWorldView[1][1]) > 1e-5f) ? gMatWorldView[1][1] : 0.56f;
    float3 viewPos = float3(ndc.x * invP00 * viewZ, ndc.y * invP11 * viewZ, viewZ);

    output.fogDist = length(viewPos);
    output.worldPos = mul(float4(viewPos, 1.0f), gMatWorld).xyz;
    output.clipPos = float4(ndc.x, ndc.y, depth, viewZ);
    return output;
}
