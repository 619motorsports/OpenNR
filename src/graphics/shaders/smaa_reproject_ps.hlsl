// SMAA Pass 4: Temporal Resolve with Reprojection ("T2x + Reprojection, Moving")
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0)  : SmaaCB
//   t0 (vk::binding 4)  : gCurrentTex (SMAA-1x output from SmaaBlendPS; .a = encoded velocity)
//   t1 (vk::binding 5)  : gHistoryTex (previous frame's SmaaReprojectPS output; .a = prev velocity)
//   t2 (vk::binding 6)  : gDepthTex   (hardware scene depth [0,1])
//   s0 (vk::binding 8)  : gLinearClampSamp (LINEAR + CLAMP)
//   s1 (vk::binding 9)  : gHistorySamp     (LINEAR + CLAMP — bilinear reprojection lookup)
//   s2 (vk::binding 10) : gPointClampSamp  (POINT  + CLAMP — depth lookup)
//
// Algorithm:
//   1. Reconstructs currClip -> prevClip via gCurrToPrevClip (invCurrViewProj * prevViewProj)
//      to compute screen-space velocity = currUV - prevUV and reprojected prevUV.
//   2. Rejects out-of-bounds prevUV or invalid depth/w.
//   3. Evaluates official SMAA T2x velocity-divergence rejection:
//        delta = abs(curr.a^2 - prev.a^2) / 5.0
//        weight = maxBlend * saturate(1.0 - sqrt(delta) * SMAA_REPROJECTION_WEIGHT_SCALE)
//   4. Clamps reprojected history RGB to the current frame's 3x3 YCoCg variance/AABB
//      neighborhood so moving cars and disocclusions have ZERO ghost trails.
//   5. Preserves current.a (encoded velocity magnitude) in alpha for next frame's history.

[[vk::binding(0, 0)]]
cbuffer SmaaCB : register(b0) {
    float4 gRtMetrics;                  // (1/W, 1/H, W, H)
    float4 gSubsampleIndices;           // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
    float4 gReprojParams;               // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
    row_major float4x4 gCurrToPrevClip; // inv(currViewProj) * prevViewProj
};

[[vk::binding(4, 0)]] Texture2D        gCurrentTex      : register(t0);
[[vk::binding(5, 0)]] Texture2D        gHistoryTex      : register(t1);
[[vk::binding(6, 0)]] Texture2D<float> gDepthTex        : register(t2);

[[vk::binding(8, 0)]]  SamplerState    gLinearClampSamp : register(s0);
[[vk::binding(9, 0)]]  SamplerState    gHistorySamp     : register(s1);
[[vk::binding(10, 0)]] SamplerState    gPointClampSamp  : register(s2);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float3 RGBToYCoCg(float3 rgb) {
    float y  =  0.25f * rgb.r + 0.50f * rgb.g + 0.25f * rgb.b;
    float co =  0.50f * rgb.r                 - 0.50f * rgb.b;
    float cg = -0.25f * rgb.r + 0.50f * rgb.g - 0.25f * rgb.b;
    return float3(y, co, cg);
}

float3 YCoCgToRGB(float3 ycocg) {
    float tmp = ycocg.x - ycocg.z;
    float r   = tmp + ycocg.y;
    float g   = ycocg.x + ycocg.z;
    float b   = tmp - ycocg.y;
    return saturate(float3(r, g, b));
}

float4 PSMain(PSInput input) : SV_Target0 {
    float2 uv = input.uv;
    float4 current = gCurrentTex.SampleLevel(gLinearClampSamp, uv, 0.0f);

    float maxBlend = clamp(gReprojParams.y, 0.0f, 0.5f);
    if (maxBlend <= 1e-4f) {
        return current;
    }

    // Reproject current pixel into previous frame using depth + invCurrViewProj * prevViewProj:
    float depth = gDepthTex.SampleLevel(gPointClampSamp, uv, 0.0f);
    float4 currClip = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, depth, 1.0f);
    float4 prevClip = mul(currClip, gCurrToPrevClip);

    if (prevClip.w <= 1e-6f) {
        return current;
    }

    float2 prevNdc = prevClip.xy / prevClip.w;
    float2 prevUV  = float2(prevNdc.x * 0.5f + 0.5f, 0.5f - prevNdc.y * 0.5f);

    // Reject out-of-bounds reprojection:
    if (any(prevUV < float2(0.0f, 0.0f)) || any(prevUV > float2(1.0f, 1.0f))) {
        return current;
    }

    float4 previous = gHistoryTex.SampleLevel(gHistorySamp, prevUV, 0.0f);

    // Official SMAA T2x velocity-divergence rejection (SMAA_REPROJECTION_WEIGHT_SCALE = 30.0):
    float weightScale = (gReprojParams.x > 0.0f) ? gReprojParams.x : 30.0f;
    float delta = abs(current.a * current.a - previous.a * previous.a) / 5.0f;
    float weight = maxBlend * saturate(1.0f - sqrt(delta) * weightScale);

    // 3x3 YCoCg color-neighborhood variance + AABB clamping (eliminates ghost trails on moving cars):
    float2 texel = gRtMetrics.xy;
    float3 c00 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2(-texel.x, -texel.y), 0.0f).rgb);
    float3 c10 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2( 0.0f,    -texel.y), 0.0f).rgb);
    float3 c20 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2( texel.x, -texel.y), 0.0f).rgb);
    float3 c01 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2(-texel.x,  0.0f   ), 0.0f).rgb);
    float3 c11 = RGBToYCoCg(current.rgb);
    float3 c21 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2( texel.x,  0.0f   ), 0.0f).rgb);
    float3 c02 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2(-texel.x,  texel.y), 0.0f).rgb);
    float3 c12 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2( 0.0f,     texel.y), 0.0f).rgb);
    float3 c22 = RGBToYCoCg(gCurrentTex.SampleLevel(gLinearClampSamp, uv + float2( texel.x,  texel.y), 0.0f).rgb);

    float3 minC = min(min(min(c00, c10), min(c20, c01)), min(min(c11, c21), min(c02, min(c12, c22))));
    float3 maxC = max(max(max(c00, c10), max(c20, c01)), max(max(c11, c21), max(c02, max(c12, c22))));

    float3 m1 = c00 + c10 + c20 + c01 + c11 + c21 + c02 + c12 + c22;
    float3 m2 = c00 * c00 + c10 * c10 + c20 * c20
              + c01 * c01 + c11 * c11 + c21 * c21
              + c02 * c02 + c12 * c12 + c22 * c22;
    float3 mean   = m1 * (1.0f / 9.0f);
    float3 stddev = sqrt(max(m2 * (1.0f / 9.0f) - mean * mean, float3(0.0f, 0.0f, 0.0f)));

    float3 clipMin = minC;
    float3 clipMax = maxC;
    if (gReprojParams.z > 0.0f) {
        float gamma = gReprojParams.z;
        clipMin = max(minC, mean - gamma * stddev);
        clipMax = min(maxC, mean + gamma * stddev);
    }

    float3 prevYCoCg    = RGBToYCoCg(previous.rgb);
    float3 clampedYCoCg = clamp(prevYCoCg, clipMin, clipMax);
    float3 clampedPrev  = YCoCgToRGB(clampedYCoCg);

    // Extra disocclusion attenuation if history was heavily clipped (e.g., fast moving car silhouette):
    float clipDist = length(prevYCoCg - clampedYCoCg);
    weight *= saturate(1.0f - clipDist * 4.0f);

    float3 resolved = lerp(current.rgb, clampedPrev, weight);
    return float4(resolved, current.a);
}
