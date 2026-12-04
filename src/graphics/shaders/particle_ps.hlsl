// Billboard Particle Pixel Shader
// Samples particle sprite (gTex0), modulates by vertex color/alpha, applies
// optional alpha test, and blends scene distance fog.

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
};

float4 PSMain(PSInput input) : SV_Target0 {
    float4 color = input.color;

    if (gStageConfig.x != 0u) {
        float4 sprite = gTex0.Sample(gSamp0, input.uv0);
        color *= sprite;
    }

    if (gMaterialEmissive.a >= 0.0f) {
        clip(color.a - gMaterialEmissive.a);
    }

    color.rgb = ApplyFog(color.rgb, input.fogDist);
    return color;
}
