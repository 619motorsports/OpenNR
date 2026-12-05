// Real-Time Reflection Map Prefilter Pixel Shader
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Builds a live 256x256 (or 512x512) upper-hemisphere stereographic environment
// reflection map in NR2003's exact ComputeEnvMapReflection() UV convention so
// CarMegaPS (t0) and Fx0EnvMapPS (t0) can bind it directly with zero changes!
//
// Inverse stereographic mapping (NR2003 Z-up world space):
//   Forward (common.hlsli): uv = 0.5 + uvScale * r.xy / (r.z + wBias)
//   Inverse (exact for wBias ~ 1):
//     q = (uv - 0.5) / uvScale
//     r.xy = 2*q / (1 + |q|^2),  r.z = (1 - |q|^2) / (1 + |q|^2)
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0) : RtReflectCB (shared with rt_reflect_blur_ps.hlsl)
//   t0 (vk::binding 4) : gSceneColorTex (live 3D rendered scene color buffer)
//   t1 (vk::binding 5) : gFallbackEnvTex (optional static NR2003 envmap texture)
//   s0 (vk::binding 8) : gLinearClampSamp (linear-clamp sampler)
//   s1 (vk::binding 9) : gFallbackSamp (linear-clamp sampler)

[[vk::binding(0, 0)]]
cbuffer RtReflectCB : register(b0) {
    row_major float4x4 gMatViewProject; // Active camera View*Projection matrix
    float4 gEyePosition;       // xyz = world camera pos, w = projection probe distance (e.g. 120.0)
    float4 gLightDir;          // xyz = normalized world sun direction, w = sun specular intensity
    float4 gSkyZenithColor;    // rgb = sky zenith color, a = uvScale (default 0.40 for CarMega)
    float4 gSkyHorizonColor;   // rgb = horizon / fog color, a = fallbackEnvWeight (0..1)
    float4 gGroundColor;       // rgb = track / asphalt bounce color, a = sceneReflectStrength (0..1)
    float4 gPrefilterParams;   // xy = invTargetSize (1/W, 1/H), z = sampleSpreadUV (e.g. 0.015), w = roughness (0..1)
    float4 gBlurDir;           // xy = separable blur step (used by rt_reflect_blur_ps), z = edgeFadeWidth (e.g. 0.15), w = unused
};

[[vk::binding(4, 0)]] Texture2D<float4> gSceneColorTex   : register(t0);
[[vk::binding(5, 0)]] Texture2D<float4> gFallbackEnvTex  : register(t1);
[[vk::binding(8, 0)]] SamplerState      gLinearClampSamp : register(s0);
[[vk::binding(9, 0)]] SamplerState      gFallbackSamp    : register(s1);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float3 UnprojectNR2003EnvUV(float2 uv, float uvScale) {
    float2 q = (uv - 0.5f) / max(uvScale, 0.1f);
    float q2 = dot(q, q);
    float invDenom = 1.0f / (1.0f + q2);
    float3 dir;
    dir.xy = (2.0f * q) * invDenom;
    dir.z  = (1.0f - q2) * invDenom;
    return normalize(dir);
}

float3 EvaluateProceduralSky(float3 reflDir) {
    // NR2003 world space is Z-up
    float up = reflDir.z;
    float3 baseColor;
    if (up >= 0.0f) {
        float skyT = pow(saturate(up), 0.55f);
        baseColor = lerp(gSkyHorizonColor.rgb, gSkyZenithColor.rgb, skyT);
    } else {
        float groundT = pow(saturate(-up), 0.45f);
        baseColor = lerp(gSkyHorizonColor.rgb, gGroundColor.rgb, groundT);
    }

    // Crisp sun specular highlight modulated by roughness
    float3 sunDir = normalize(gLightDir.xyz + float3(0.0f, 0.0f, 1e-5f));
    float sunDot = max(dot(reflDir, sunDir), 0.0f);
    float specExp = lerp(96.0f, 12.0f, saturate(gPrefilterParams.w));
    float sunSpec = pow(sunDot, specExp) * max(gLightDir.w, 0.0f);
    baseColor += float3(1.0f, 0.96f, 0.88f) * sunSpec;
    return baseColor;
}

float4 PSMain(PSInput input) : SV_Target0 {
    float uvScale = (gSkyZenithColor.a > 0.05f) ? gSkyZenithColor.a : 0.40f;
    float3 reflDir = UnprojectNR2003EnvUV(input.uv, uvScale);

    // Build sky + optional static envmap fallback for directions outside camera frustum
    float3 envColor = EvaluateProceduralSky(reflDir);
    float fallbackWeight = saturate(gSkyHorizonColor.a);
    if (fallbackWeight > 0.001f) {
        float3 staticEnv = gFallbackEnvTex.SampleLevel(gFallbackSamp, input.uv, 0.0f).rgb;
        envColor = lerp(envColor, staticEnv, fallbackWeight);
    }

    // Project distant reflection probe through camera ViewProjection into live scene buffer
    float probeDist = (gEyePosition.w > 1.0f) ? gEyePosition.w : 120.0f;
    float3 probeWorld = gEyePosition.xyz + reflDir * probeDist;
    float4 clipPos = mul(float4(probeWorld, 1.0f), gMatViewProject);

    float sceneStrength = saturate(gGroundColor.a);
    if (clipPos.w > 0.01f && sceneStrength > 0.001f) {
        float2 ndc = clipPos.xy / clipPos.w;
        float2 screenUV = float2(ndc.x * 0.5f + 0.5f, 0.5f - ndc.y * 0.5f);

        if (all(screenUV >= 0.0f) && all(screenUV <= 1.0f)) {
            // Smooth fade near screen borders to avoid hard reflection seams
            float edgeFadeWidth = max(gBlurDir.z, 0.05f);
            float2 edgeDist = min(screenUV, 1.0f - screenUV);
            float edgeFactor = saturate(min(edgeDist.x, edgeDist.y) / edgeFadeWidth);
            edgeFactor = edgeFactor * edgeFactor * (3.0f - 2.0f * edgeFactor);

            // 5-tap prefiltered glossy sample from live scene color
            float spread = max(gPrefilterParams.z, 0.004f) * (0.5f + gPrefilterParams.w);
            float3 sC = gSceneColorTex.SampleLevel(gLinearClampSamp, screenUV, 0.0f).rgb;
            float3 s0 = gSceneColorTex.SampleLevel(gLinearClampSamp, clamp(screenUV + float2( spread,  spread), 0.0f, 1.0f), 0.0f).rgb;
            float3 s1 = gSceneColorTex.SampleLevel(gLinearClampSamp, clamp(screenUV + float2(-spread,  spread), 0.0f, 1.0f), 0.0f).rgb;
            float3 s2 = gSceneColorTex.SampleLevel(gLinearClampSamp, clamp(screenUV + float2( spread, -spread), 0.0f, 1.0f), 0.0f).rgb;
            float3 s3 = gSceneColorTex.SampleLevel(gLinearClampSamp, clamp(screenUV + float2(-spread, -spread), 0.0f, 1.0f), 0.0f).rgb;
            float3 sceneSample = sC * 0.40f + (s0 + s1 + s2 + s3) * 0.15f;

            envColor = lerp(envColor, sceneSample, edgeFactor * sceneStrength);
        }
    }

    return float4(saturate(envColor), 1.0f);
}
