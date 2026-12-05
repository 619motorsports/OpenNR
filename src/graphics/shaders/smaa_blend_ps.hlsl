// SMAA Pass 3: Neighborhood Blending + Encoded Velocity Magnitude (for T2x Reprojection)
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0)  : SmaaCB
//   t0 (vk::binding 4)  : gColorTex (scene color)
//   t1 (vk::binding 5)  : gBlendTex (output of SmaaWeightPS)
//   t2 (vk::binding 6)  : gDepthTex (hardware scene depth [0,1], used for velocity reconstruction)
//   s0 (vk::binding 8)  : gLinearClampSamp (LINEAR + CLAMP — required for subpixel blending!)
//   s1 (vk::binding 9)  : gBlendSamp       (LINEAR + CLAMP or POINT + CLAMP)
//   s2 (vk::binding 10) : gPointClampSamp  (POINT  + CLAMP — for depth sampling)
//
// Output:
//   RGB = SMAA-1x antialiased color
//   A   = sqrt(5.0 * length(velocity)) encoded velocity magnitude for SmaaReprojectPS

[[vk::binding(0, 0)]]
cbuffer SmaaCB : register(b0) {
    float4 gRtMetrics;                  // (1/W, 1/H, W, H)
    float4 gSubsampleIndices;           // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
    float4 gReprojParams;               // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
    row_major float4x4 gCurrToPrevClip; // inv(currViewProj) * prevViewProj
};

[[vk::binding(4, 0)]] Texture2D        gColorTex        : register(t0);
[[vk::binding(5, 0)]] Texture2D        gBlendTex        : register(t1);
[[vk::binding(6, 0)]] Texture2D<float> gDepthTex        : register(t2);

[[vk::binding(8, 0)]]  SamplerState    gLinearClampSamp : register(s0);
[[vk::binding(9, 0)]]  SamplerState    gBlendSamp       : register(s1);
[[vk::binding(10, 0)]] SamplerState    gPointClampSamp  : register(s2);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

void SmaaMovc2(bool2 cond, inout float2 variable, float2 value) {
    [flatten] if (cond.x) variable.x = value.x;
    [flatten] if (cond.y) variable.y = value.y;
}

void SmaaMovc4(bool4 cond, inout float4 variable, float4 value) {
    SmaaMovc2(cond.xy, variable.xy, value.xy);
    SmaaMovc2(cond.zw, variable.zw, value.zw);
}

// Reconstruct screen-space UV velocity (currUV - prevUV) from hardware depth + gCurrToPrevClip.
float2 ComputeReprojVelocity(float2 uv) {
    float depth = gDepthTex.SampleLevel(gPointClampSamp, uv, 0.0f);
    float4 currClip = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, depth, 1.0f);
    float4 prevClip = mul(currClip, gCurrToPrevClip);
    if (prevClip.w <= 1e-6f) {
        return float2(1.0f, 1.0f);
    }
    float2 prevNdc = prevClip.xy / prevClip.w;
    float2 prevUV  = float2(prevNdc.x * 0.5f + 0.5f, 0.5f - prevNdc.y * 0.5f);
    return uv - prevUV;
}

float4 PSMain(PSInput input) : SV_Target0 {
    float2 texcoord = input.uv;
    float4 offset = mad(gRtMetrics.xyxy, float4(1.0f, 0.0f, 0.0f, 1.0f), texcoord.xyxy);

    // Fetch blending weights for current pixel:
    float4 a;
    a.x  = gBlendTex.SampleLevel(gBlendSamp, offset.xy, 0.0f).a; // Right
    a.y  = gBlendTex.SampleLevel(gBlendSamp, offset.zw, 0.0f).g; // Top
    a.wz = gBlendTex.SampleLevel(gBlendSamp, texcoord,  0.0f).xz; // Bottom / Left

    [branch]
    if (dot(a, float4(1.0f, 1.0f, 1.0f, 1.0f)) < 1e-5f) {
        float4 color = gColorTex.SampleLevel(gLinearClampSamp, texcoord, 0.0f);
        float2 velocity = ComputeReprojVelocity(texcoord);
        color.a = saturate(sqrt(5.0f * length(velocity)));
        return color;
    } else {
        bool h = max(a.x, a.z) > max(a.y, a.w); // max(horizontal) > max(vertical)

        float4 blendingOffset = float4(0.0f, a.y, 0.0f, a.w);
        float2 blendingWeight = a.yw;
        SmaaMovc4(bool4(h, h, h, h), blendingOffset, float4(a.x, 0.0f, a.z, 0.0f));
        SmaaMovc2(bool2(h, h), blendingWeight, a.xz);
        blendingWeight /= dot(blendingWeight, float2(1.0f, 1.0f));

        float4 blendingCoord = mad(blendingOffset, float4(gRtMetrics.xy, -gRtMetrics.xy), texcoord.xyxy);

        float4 color = blendingWeight.x * gColorTex.SampleLevel(gLinearClampSamp, blendingCoord.xy, 0.0f);
        color       += blendingWeight.y * gColorTex.SampleLevel(gLinearClampSamp, blendingCoord.zw, 0.0f);

        // Antialias velocity along the same blend direction for proper T2x reprojection:
        float2 velocity = blendingWeight.x * ComputeReprojVelocity(blendingCoord.xy)
                        + blendingWeight.y * ComputeReprojVelocity(blendingCoord.zw);
        color.a = saturate(sqrt(5.0f * length(velocity)));
        return color;
    }
}
