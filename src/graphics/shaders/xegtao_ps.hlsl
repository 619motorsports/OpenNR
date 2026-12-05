// XeGTAO (Ground Truth Ambient Occlusion) Pixel Shader
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0) : XeGTAOCB (shared with xegtao_denoise_ps.hlsl)
//   t0 (vk::binding 4) : gDepthTex (hardware scene depth buffer, D3D [0,1] LH)
//   s0 (vk::binding 8) : gPointClampSamp (point-clamp sampler)
//
// Reconstructs view-space position and best-derivative normal (4-tap) from depth
// to prevent dark halos at silhouette edges, then evaluates horizon-angle visibility
// integration across rotated slices with distance falloff and thin-occluder heuristic.
// Outputs scalar AO in RGB (A = 1.0), compatible with R8_UNORM or RGBA8_UNORM targets.

[[vk::binding(0, 0)]]
cbuffer XeGTAOCB : register(b0) {
    float4 gProjParams;      // x = 1/P00, y = 1/P11, z = P22, w = P32
    float4 gViewportParams;  // x = width, y = height, z = 1/width, w = 1/height
    float4 gAoParams;        // x = worldRadius, y = power, z = falloffRange, w = projScale (0.5 * height * P11)
    float4 gQualityParams;   // x = sliceCount (1..6), y = stepsPerSlice (1..6), z = thinOccluderComp (0..0.5), w = frameIndex
    float4 gDenoiseParams;   // x = blurBeta, y = depthSensitivity, z = aoStrength, w = maxFadeDist
};

[[vk::binding(4, 0)]] Texture2D<float> gDepthTex       : register(t0);
[[vk::binding(8, 0)]] SamplerState     gPointClampSamp : register(s0);

static const float XE_PI      = 3.14159265359f;
static const float XE_HALF_PI = 1.57079632679f;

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

float3 ReconstructViewPos(float2 uv, float rawDepth) {
    float viewZ = LinearizeDepth(rawDepth);
    float2 ndc = float2(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f);
    return float3(ndc.x * gProjParams.x * viewZ, ndc.y * gProjParams.y * viewZ, viewZ);
}

// 4-tap best-derivative view-space normal reconstruction to avoid silhouette halos.
float3 ReconstructViewNormal(float2 uv, float3 centerPos) {
    float2 dx = float2(gViewportParams.z, 0.0f);
    float2 dy = float2(0.0f, gViewportParams.w);

    float dL = gDepthTex.SampleLevel(gPointClampSamp, uv - dx, 0.0f);
    float dR = gDepthTex.SampleLevel(gPointClampSamp, uv + dx, 0.0f);
    float dT = gDepthTex.SampleLevel(gPointClampSamp, uv - dy, 0.0f);
    float dB = gDepthTex.SampleLevel(gPointClampSamp, uv + dy, 0.0f);

    float3 posL = ReconstructViewPos(uv - dx, dL);
    float3 posR = ReconstructViewPos(uv + dx, dR);
    float3 posT = ReconstructViewPos(uv - dy, dT);
    float3 posB = ReconstructViewPos(uv + dy, dB);

    float3 dPosX = (abs(posR.z - centerPos.z) < abs(centerPos.z - posL.z))
                 ? (posR - centerPos)
                 : (centerPos - posL);
    float3 dPosY = (abs(posT.z - centerPos.z) < abs(centerPos.z - posB.z))
                 ? (posT - centerPos)
                 : (centerPos - posB);

    // In LH view space (+X right, +Y up, +Z forward), cross(dPosX, dPosY) points toward -Z (camera).
    float3 n = cross(dPosX, dPosY);
    float lenSq = dot(n, n);
    if (lenSq < 1e-12f) {
        return float3(0.0f, 0.0f, -1.0f);
    }
    return n * rsqrt(lenSq);
}

// Fast spatiotemporal interleaved gradient noise + R2 low-discrepancy jitter.
float2 ComputeNoise(float2 pixelPos, float frameIndex) {
    float2 p = pixelPos + float2(frameIndex * 5.588238f, frameIndex * 3.141592f);
    float n0 = frac(52.9829189f * frac(dot(p, float2(0.06711056f, 0.00583715f))));
    float n1 = frac(dot(pixelPos, float2(0.7548776662f, 0.5698402909f)) + frameIndex * 0.6180339887f);
    return float2(n0, n1);
}

float FastAcos(float x) {
    float clamped = clamp(x, -1.0f, 1.0f);
    float res = -0.156583f * abs(clamped) + XE_HALF_PI;
    res *= sqrt(max(1.0f - abs(clamped), 0.0f));
    return (clamped >= 0.0f) ? res : (XE_PI - res);
}

float4 PSMain(PSInput input) : SV_Target0 {
    float centerDepth = gDepthTex.SampleLevel(gPointClampSamp, input.uv, 0.0f);

    // Skip skybox / far-plane pixels
    if (centerDepth >= 0.99995f || centerDepth <= 0.0f) {
        return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }

    float3 viewPos = ReconstructViewPos(input.uv, centerDepth);
    float maxFadeDist = max(gDenoiseParams.w, 10.0f);
    if (viewPos.z <= 0.01f || viewPos.z >= maxFadeDist) {
        return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }

    // Small bias toward camera to reduce self-occlusion on grazing surfaces
    float3 viewVec = normalize(-viewPos);
    float3 viewNormal = ReconstructViewNormal(input.uv, viewPos);
    if (dot(viewNormal, viewVec) < 0.0f) {
        viewNormal = -viewNormal;
    }

    float worldRadius = max(gAoParams.x, 0.05f);
    // Auto-adapt radius for cockpit depth pass (near=0.15, far=5.0) vs main 3D world pass
    float farDenom = 1.0f - gProjParams.z;
    if (abs(farDenom) > 1e-6f) {
        float estFar = gProjParams.w / farDenom;
        if (estFar > 0.5f && estFar < 25.0f) {
            worldRadius = min(worldRadius, 0.28f);
        }
    }
    float aoPower = max(gAoParams.y, 0.1f);
    float falloffRange = clamp(gAoParams.z, 0.05f, 1.0f);
    float projScale = max(gAoParams.w, 1.0f);

    // Slight view-space normal/depth offset prevents false self-occlusion on flat asphalt
    float3 biasedViewPos = viewPos + viewVec * (0.0015f * viewPos.z);

    float screenRadiusPx = (worldRadius * projScale) / max(viewPos.z, 0.1f);
    // Clamp pixel radius to prevent cache thrashing up close and skip sub-pixel radii
    screenRadiusPx = min(screenRadiusPx, 96.0f);
    if (screenRadiusPx < 1.25f) {
        return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }

    int sliceCount = clamp((int)(gQualityParams.x + 0.5f), 1, 6);
    int stepsPerSlice = clamp((int)(gQualityParams.y + 0.5f), 1, 6);
    float thinOccluderComp = clamp(gQualityParams.z, 0.0f, 0.5f);

    float2 noise = ComputeNoise(input.position.xy, gQualityParams.w);
    float falloffFrom = worldRadius * (1.0f - falloffRange);
    float falloffMul = -1.0f / max(worldRadius - falloffFrom, 1e-4f);
    float falloffAdd = falloffFrom / max(worldRadius - falloffFrom, 1e-4f) + 1.0f;

    float visibilitySum = 0.0f;

    [loop]
    for (int slice = 0; slice < sliceCount; ++slice) {
        float sliceK = ((float)slice + noise.x) / (float)sliceCount;
        float phi = sliceK * XE_PI;
        float cosPhi = cos(phi);
        float sinPhi = sin(phi);

        // Screen-space march direction (note Y is inverted between screen UV and view-space +Y)
        float2 omega = float2(cosPhi, -sinPhi);
        float3 directionVec = float3(cosPhi, sinPhi, 0.0f);

        // Project viewNormal onto the plane spanned by (directionVec, viewVec)
        float3 orthoDir = directionVec - dot(directionVec, viewVec) * viewVec;
        float3 axisVec = normalize(cross(orthoDir, viewVec));
        float3 projectedNormal = viewNormal - axisVec * dot(viewNormal, axisVec);
        float projNormalLen = length(projectedNormal);

        float signNorm = (dot(orthoDir, projectedNormal) >= 0.0f) ? 1.0f : -1.0f;
        float cosNorm = clamp(dot(projectedNormal, viewVec) / max(projNormalLen, 1e-5f), 0.0f, 1.0f);
        float n = signNorm * FastAcos(cosNorm);

        // Low-horizon baseline: hemisphere floor
        float lowHorizonCos0 = cos(n + XE_HALF_PI);
        float lowHorizonCos1 = cos(n - XE_HALF_PI);
        float horizonCos0 = lowHorizonCos0;
        float horizonCos1 = lowHorizonCos1;

        [loop]
        for (int step = 0; step < stepsPerSlice; ++step) {
            // Power-distributed step lengths concentrate taps near contact crevices
            float s = ((float)step + noise.y) / (float)stepsPerSlice;
            s = pow(max(s, 0.02f), 1.35f);
            float stepPx = max(s * screenRadiusPx, 1.0f + (float)step);
            float2 sampleOffsetUV = omega * stepPx * gViewportParams.zw;

            // Positive direction (+omega)
            float2 uv0 = input.uv + sampleOffsetUV;
            if (all(uv0 >= 0.0f) && all(uv0 <= 1.0f)) {
                float d0 = gDepthTex.SampleLevel(gPointClampSamp, uv0, 0.0f);
                if (d0 < 0.99995f && d0 > 0.0f) {
                    float3 samplePos0 = ReconstructViewPos(uv0, d0);
                    float3 delta0 = samplePos0 - biasedViewPos;
                    float dist0 = length(delta0);
                    if (dist0 > 1e-4f) {
                        float weight0 = saturate(dist0 * falloffMul + falloffAdd);
                        float shc0 = dot(delta0, viewVec) / dist0;
                        // Thin-occluder compensation relaxes horizon for distant thin geometry
                        float comp0 = lerp(shc0, lowHorizonCos0, thinOccluderComp * (1.0f - weight0));
                        horizonCos0 = max(horizonCos0, lerp(lowHorizonCos0, comp0, weight0));
                    }
                }
            }

            // Negative direction (-omega)
            float2 uv1 = input.uv - sampleOffsetUV;
            if (all(uv1 >= 0.0f) && all(uv1 <= 1.0f)) {
                float d1 = gDepthTex.SampleLevel(gPointClampSamp, uv1, 0.0f);
                if (d1 < 0.99995f && d1 > 0.0f) {
                    float3 samplePos1 = ReconstructViewPos(uv1, d1);
                    float3 delta1 = samplePos1 - biasedViewPos;
                    float dist1 = length(delta1);
                    if (dist1 > 1e-4f) {
                        float weight1 = saturate(dist1 * falloffMul + falloffAdd);
                        float shc1 = dot(delta1, viewVec) / dist1;
                        float comp1 = lerp(shc1, lowHorizonCos1, thinOccluderComp * (1.0f - weight1));
                        horizonCos1 = max(horizonCos1, lerp(lowHorizonCos1, comp1, weight1));
                    }
                }
            }
        }

        // Exact GTAO cosine-weighted hemisphere integral
        float h0 = -FastAcos(horizonCos1);
        float h1 =  FastAcos(horizonCos0);
        h0 = n + max(h0 - n, -XE_HALF_PI);
        h1 = n + min(h1 - n,  XE_HALF_PI);

        float iarc0 = (-cos(2.0f * h0 - n) + cosNorm + 2.0f * h0 * sin(n));
        float iarc1 = (-cos(2.0f * h1 - n) + cosNorm + 2.0f * h1 * sin(n));
        visibilitySum += 0.25f * (iarc0 + iarc1) * projNormalLen;
    }

    float visibility = saturate(visibilitySum / (float)sliceCount);
    visibility = pow(visibility, aoPower);

    // Smooth fade out toward maxFadeDist so distant track/sky has zero AO pop-in
    float distFade = saturate((maxFadeDist - viewPos.z) / max(maxFadeDist * 0.25f, 1.0f));
    visibility = lerp(1.0f, visibility, distFade);

    return float4(visibility, visibility, visibility, 1.0f);
}
