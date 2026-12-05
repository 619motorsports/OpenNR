// XeGTAO Depth-Aware Bilateral Denoise & Multiplicative Composite Pixel Shader
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0) : XeGTAOCB (shared with xegtao_ps.hlsl)
//   t0 (vk::binding 4) : gDepthTex (hardware scene depth buffer)
//   t1 (vk::binding 5) : gAoTex (raw XeGTAO pass output)
//   s0 (vk::binding 8) : gPointClampSamp (point-clamp sampler)
//   s1 (vk::binding 9) : gLinearClampSamp (linear-clamp sampler)
//
// Designed to composite directly onto the scene backbuffer before 2D UI using
// multiplicative blending (SrcBlend = DEST_COLOR, DestBlend = ZERO, or
// SrcBlend = ZERO, DestBlend = SRC_COLOR) — zero full-screen scene color copy needed.

[[vk::binding(0, 0)]]
cbuffer XeGTAOCB : register(b0) {
    float4 gProjParams;      // x = 1/P00, y = 1/P11, z = P22, w = P32
    float4 gViewportParams;  // x = width, y = height, z = 1/width, w = 1/height
    float4 gAoParams;        // x = worldRadius, y = power, z = falloffRange, w = projScale
    float4 gQualityParams;   // x = sliceCount, y = stepsPerSlice, z = thinOccluderComp, w = frameIndex
    float4 gDenoiseParams;   // x = blurBeta, y = depthSensitivity, z = aoStrength, w = maxFadeDist
};

[[vk::binding(4, 0)]] Texture2D<float>  gDepthTex        : register(t0);
[[vk::binding(5, 0)]] Texture2D<float4> gAoTex           : register(t1);
[[vk::binding(8, 0)]] SamplerState      gPointClampSamp  : register(s0);
[[vk::binding(9, 0)]] SamplerState      gLinearClampSamp : register(s1);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float LinearizeDepth(float rawDepth) {
    float denom = rawDepth - gProjParams.z;
    if (abs(denom) < 1e-7f) {
        return 1e6f;
    }
    return gProjParams.w / denom;
}

float4 PSMain(PSInput input) : SV_Target0 {
    float centerDepth = gDepthTex.SampleLevel(gPointClampSamp, input.uv, 0.0f);
    if (centerDepth >= 0.99995f || centerDepth <= 0.0f) {
        return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }

    float centerZ = LinearizeDepth(centerDepth);
    float blurBeta = max(gDenoiseParams.x, 0.25f);
    float depthSens = max(gDenoiseParams.y, 0.005f);
    float aoStrength = saturate(gDenoiseParams.z);

    float depthScale = 1.0f / max(centerZ * depthSens, 0.02f);
    float2 texelSize = gViewportParams.zw;

    float aoAccum = 0.0f;
    float weightAccum = 0.0f;

    // 3x3 edge-preserving depth-aware bilateral filter
    [unroll]
    for (int y = -1; y <= 1; ++y) {
        [unroll]
        for (int x = -1; x <= 1; ++x) {
            float2 sampleUV = clamp(input.uv + float2((float)x, (float)y) * texelSize, 0.0f, 1.0f);
            float sampleDepth = gDepthTex.SampleLevel(gPointClampSamp, sampleUV, 0.0f);
            float sampleAo = gAoTex.SampleLevel(gLinearClampSamp, sampleUV, 0.0f).r;

            float spatialDist2 = (float)(x * x + y * y);
            float spatialW = exp(-spatialDist2 / (2.0f * blurBeta * blurBeta));

            float sampleZ = LinearizeDepth(sampleDepth);
            float depthDiff = abs(sampleZ - centerZ) * depthScale;
            float depthW = exp(-depthDiff * depthDiff);

            float w = spatialW * depthW;
            aoAccum += sampleAo * w;
            weightAccum += w;
        }
    }

    float denoisedAo = (weightAccum > 1e-5f) ? (aoAccum / weightAccum) : 1.0f;
    float finalAo = lerp(1.0f, saturate(denoisedAo), aoStrength);
    return float4(finalAo, finalAo, finalAo, 1.0f);
}
