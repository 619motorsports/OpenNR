// Screen-Space 2D UI Vertex Shader
// Replaces D3D8/D3D9 D3DFVF_XYZRHW pre-transformed 2D draws:
//   - Menus, bitmap fonts, mouse cursor, HUD overlays, screen darkening quads.
//
// Converts pixel coordinates (x in [0, width], y in [0, height], z in [0, 1])
// to clip-space NDC (x in [-1, 1], y in [1, -1]) using gViewportParams.zw.

#include "common.hlsli"

struct VSInput {
    float4 positionRhw : POSITION0; // xy = pixel coords, z = depth [0..1], w = rhw
    float4 color       : COLOR0;
    float2 uv0         : TEXCOORD0;
};

struct VSOutput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;

    float2 ndc;
    ndc.x =  input.positionRhw.x * gViewportParams.z * 2.0f - 1.0f;
    ndc.y = -(input.positionRhw.y * gViewportParams.w * 2.0f - 1.0f);

    output.position = float4(ndc.x, ndc.y, saturate(input.positionRhw.z), 1.0f);
    output.color = input.color;
    output.uv0 = input.uv0;
    return output;
}
