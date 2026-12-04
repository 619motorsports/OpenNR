// Screen-Space 2D UI Pixel Shader
// Supports textured UI / fonts / cursor (gStageConfig.x != 0) and untextured
// solid / darkening quads (gStageConfig.x == 0), plus optional alpha test.

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
};

float4 PSMain(PSInput input) : SV_Target0 {
    float4 color = input.color;

    if (gStageConfig.x != 0u) {
        float4 texSample = gTex0.Sample(gSamp0, input.uv0);
        color *= texSample;
    }

    if (gMaterialEmissive.a >= 0.0f) {
        clip(color.a - gMaterialEmissive.a);
    }

    return color;
}
