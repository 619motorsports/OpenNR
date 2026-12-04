// Universal Fixed-Function Pipeline Replacement — World / Track / Cockpit / Sky / Mirror PS
// Supports 0, 1, or 2 texture stages with configurable D3D9-style color/alpha
// stage operations, alpha testing (clip), and linear/exp/exp2 distance fog.

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uv0      : TEXCOORD0;
    float2 uv1      : TEXCOORD1;
    float  fogDist  : TEXCOORD2;
};

float3 EvalStageColorOp(uint op, float3 current, float3 texColor, float diffuseAlpha, float texAlpha) {
    if (op == FFP_OP_SELECTARG1)        return texColor;
    if (op == FFP_OP_SELECTARG2)        return current;
    if (op == FFP_OP_MODULATE)          return current * texColor;
    if (op == FFP_OP_MODULATE2X)        return saturate(current * texColor * 2.0f);
    if (op == FFP_OP_ADD)               return saturate(current + texColor);
    if (op == FFP_OP_BLENDDIFFUSEALPHA) return lerp(current, texColor, diffuseAlpha);
    if (op == FFP_OP_BLENDTEXTUREALPHA) return lerp(current, texColor, texAlpha);
    return current;
}

float EvalStageAlphaOp(uint op, float currentAlpha, float texAlpha) {
    if (op == FFP_OP_SELECTARG1) return texAlpha;
    if (op == FFP_OP_SELECTARG2) return currentAlpha;
    if (op == FFP_OP_MODULATE)   return currentAlpha * texAlpha;
    if (op == FFP_OP_MODULATE2X) return saturate(currentAlpha * texAlpha * 2.0f);
    if (op == FFP_OP_ADD)        return saturate(currentAlpha + texAlpha);
    return currentAlpha;
}

float4 PSMain(PSInput input) : SV_Target0 {
    float4 color = input.diffuse;

    // Stage 0: optional base texture
    //   gStageConfig.x == 1u : MODULATE (color *= tex0)
    //   gStageConfig.x == 2u : SELECTARG1 texture (color = tex0)
    //   gStageConfig.x == 3u : COLOR=DIFFUSE, ALPHA=TEXTURE (shadow-atlas silhouette mode 1)
    //   gStageConfig.x == 4u : COLOR=MODULATE(DIFFUSE, TEX0), ALPHA=MODULATE(TEX0, TFACTOR)
    //   gStageConfig.x == 5u : COLOR=MODULATE(DIFFUSE, TEX0), ALPHA=MODULATE2X(TEX0, TFACTOR) (windshield dirt)
    //   gStageConfig.x == 6u : COLOR=MODULATE(DIFFUSE, TEX0), ALPHA=TFACTOR
    if (gStageConfig.x == 1u) {
        float4 tex0 = gTex0.Sample(gSamp0, input.uv0);
        color *= tex0;
    } else if (gStageConfig.x == 2u) {
        color = gTex0.Sample(gSamp0, input.uv0);
    } else if (gStageConfig.x == 3u) {
        float4 tex0 = gTex0.Sample(gSamp0, input.uv0);
        color.a = tex0.a;
    } else if (gStageConfig.x == 4u) {
        float4 tex0 = gTex0.Sample(gSamp0, input.uv0);
        color.rgb *= tex0.rgb;
        color.a = tex0.a * gTextureFactor.a;
    } else if (gStageConfig.x == 5u) {
        float4 tex0 = gTex0.Sample(gSamp0, input.uv0);
        color.rgb *= tex0.rgb;
        color.a = saturate(tex0.a * gTextureFactor.a * 2.0f);
    } else if (gStageConfig.x == 6u) {
        float4 tex0 = gTex0.Sample(gSamp0, input.uv0);
        color.rgb *= tex0.rgb;
        color.a = gTextureFactor.a;
    }

    // Stage 1: optional detail / lightmap / overlay texture
    if (gStageConfig.y != 0u && gStageConfig.z != FFP_OP_DISABLE) {
        float4 tex1 = gTex1.Sample(gSamp1, input.uv1);
        color.rgb = EvalStageColorOp(gStageConfig.z, color.rgb, tex1.rgb, input.diffuse.a, tex1.a);
        color.a   = EvalStageAlphaOp(gStageConfig.w, color.a, tex1.a);
    }

    // Alpha test (gMaterialEmissive.a < 0 disables clip)
    if (gMaterialEmissive.a >= 0.0f) {
        clip(color.a - gMaterialEmissive.a);
    }

    // Distance fog
    color.rgb = ApplyFog(color.rgb, input.fogDist);
    return color;
}
