// Shadow Volume Pixel Shader
// Paired with shadow_volume_vs.hlsl (VS_AUX @ rend_dxg.dll 0x10099bb0).
// During stencil-increment/decrement passes, color writes are masked off by
// pipeline state; during stencil-resolve or debug visualization, outputs
// gShadowColor.

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
};

float4 PSMain(PSInput input) : SV_Target0 {
    return gShadowColor;
}
