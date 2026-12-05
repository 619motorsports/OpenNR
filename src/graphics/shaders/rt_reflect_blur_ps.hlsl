// Real-Time Reflection Map Separable Glossy Blur Pixel Shader
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Optional 9-tap separable Gaussian blur pass for smoothing the 256x256 real-time
// reflection map (horizontal pass with gBlurDir.xy = (1/W, 0), vertical pass with
// gBlurDir.xy = (0, 1/H)) to eliminate high-frequency specular aliasing on car bodies.
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0) : RtReflectCB (shared with rt_reflect_prefilter_ps.hlsl)
//   t0 (vk::binding 4) : gInputReflectTex (output of RtReflectPrefilterPS or H-blur pass)
//   s0 (vk::binding 8) : gLinearClampSamp (linear-clamp sampler)

[[vk::binding(0, 0)]]
cbuffer RtReflectCB : register(b0) {
    row_major float4x4 gMatViewProject;
    float4 gEyePosition;
    float4 gLightDir;
    float4 gSkyZenithColor;
    float4 gSkyHorizonColor;
    float4 gGroundColor;
    float4 gPrefilterParams;   // xy = invTargetSize, z = sampleSpreadUV, w = roughness
    float4 gBlurDir;           // xy = blur direction * invTargetSize, z = edgeFadeWidth, w = unused
};

[[vk::binding(4, 0)]] Texture2D<float4> gInputReflectTex : register(t0);
[[vk::binding(8, 0)]] SamplerState      gLinearClampSamp : register(s0);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float4 PSMain(PSInput input) : SV_Target0 {
    // 5-tap bilinear-optimized 9-tap Gaussian kernel
    static const float kOffsets[3] = { 0.0f, 1.3846153846f, 3.2307692308f };
    static const float kWeights[3] = { 0.2270270270f, 0.3162162162f, 0.0702702703f };

    float2 stepUV = gBlurDir.xy;
    float3 accum = gInputReflectTex.SampleLevel(gLinearClampSamp, input.uv, 0.0f).rgb * kWeights[0];

    [unroll]
    for (int i = 1; i < 3; ++i) {
        float2 off = stepUV * kOffsets[i];
        accum += gInputReflectTex.SampleLevel(gLinearClampSamp, clamp(input.uv + off, 0.0f, 1.0f), 0.0f).rgb * kWeights[i];
        accum += gInputReflectTex.SampleLevel(gLinearClampSamp, clamp(input.uv - off, 0.0f, 1.0f), 0.0f).rgb * kWeights[i];
    }

    return float4(saturate(accum), 1.0f);
}
