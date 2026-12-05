// Volumetric Smoke Pixel Shader
// Paired with volumetric_smoke_vs.hlsl (VolumetricSmokeVS).
//
// Features:
//   1. Samples gTex0 (NR2003's smoke sprite texture) for authentic puff shape & alpha.
//   2. Soft-particle depth fade against scene depth buffer gTex1 (when gStageConfig.y != 0)
//      to eliminate hard ground/car intersection seams.
//   3. Procedural 3D raymarched FBM density + Beer-Lambert self-shadowing &
//      Henyey-Greenstein sun forward scattering modulated by input.color & gLightDir.
//
// Unified Single-Set Binding Layout (uses common.hlsli — zero new CBs required):
//   b0 (FrameCB)         : gEyePosition, gViewportParams, gFogParams, gFogColor
//   b1 (LightMaterialCB) : gLightDir, gLightAmbient, gLightDiffuse, gMaterialEmissive, gStageConfig
//   b2 (EffectCB)        : optional tuning in unused padding slots (safe defaults when 0):
//                          gEnvParams.z = softFadeDist (default 1.5 world units)
//                          gEnvParams.w = animTimeSeconds (optional billowing drift)
//                          gBumpLumParams.z = proj[2][2], gBumpLumParams.w = proj[3][2]
//                            (if proj[2][2] != 0, uses exact linear depth; otherwise clip.w approximation)
//   t0 / s0              : smoke sprite texture (sampled if gStageConfig.x != 0)
//   t1 / s1              : scene depth buffer (sampled if gStageConfig.y != 0, point-clamp)

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 color    : COLOR0;
    float2 uv0      : TEXCOORD0;
    float  fogDist  : TEXCOORD1;
    float3 worldPos : TEXCOORD2;
    float4 clipPos  : TEXCOORD3;
};

// Hash-based 3D value noise (free of sin() precision artifacts across GPUs)
float Hash31(float3 p) {
    p = frac(p * float3(0.1031f, 0.1030f, 0.0973f));
    p += dot(p, p.yxz + 33.33f);
    return frac((p.x + p.y) * p.z);
}

float ValueNoise3D(float3 p) {
    float3 i = floor(p);
    float3 f = frac(p);
    float3 u = f * f * (3.0f - 2.0f * f);

    float n000 = Hash31(i + float3(0.0f, 0.0f, 0.0f));
    float n100 = Hash31(i + float3(1.0f, 0.0f, 0.0f));
    float n010 = Hash31(i + float3(0.0f, 1.0f, 0.0f));
    float n110 = Hash31(i + float3(1.0f, 1.0f, 0.0f));
    float n001 = Hash31(i + float3(0.0f, 0.0f, 1.0f));
    float n101 = Hash31(i + float3(1.0f, 0.0f, 1.0f));
    float n011 = Hash31(i + float3(0.0f, 1.0f, 1.0f));
    float n111 = Hash31(i + float3(1.0f, 1.0f, 1.0f));

    float nx00 = lerp(n000, n100, u.x);
    float nx10 = lerp(n010, n110, u.x);
    float nx01 = lerp(n001, n101, u.x);
    float nx11 = lerp(n011, n111, u.x);
    float nxy0 = lerp(nx00, nx10, u.y);
    float nxy1 = lerp(nx01, nx11, u.y);
    return lerp(nxy0, nxy1, u.z);
}

// 3-octave 3D FBM for billowy smoke turbulence
float Fbm3D(float3 p) {
    float value = 0.0f;
    float amp = 0.55f;
    value += amp * ValueNoise3D(p);
    p = p * 2.07f + float3(17.1f, 31.7f, 11.3f);
    amp *= 0.5f;
    value += amp * ValueNoise3D(p);
    p = p * 2.03f + float3(9.2f, 23.4f, 41.9f);
    amp *= 0.5f;
    value += amp * ValueNoise3D(p);
    return value;
}

// Henyey-Greenstein phase function for sun forward/back scattering in smoke
float HenyeyGreenstein(float cosTheta, float g) {
    float g2 = g * g;
    float denom = max(1.0f + g2 - 2.0f * g * cosTheta, 1e-4f);
    return (1.0f - g2) / (4.0f * 3.14159265f * pow(denom, 1.5f));
}

float ComputeSoftParticleFade(PSInput input) {
    if (gStageConfig.y == 0u) {
        return 1.0f;
    }

    float2 screenUV = clamp(input.position.xy * gViewportParams.zw, 0.0f, 1.0f);
    float sceneDepth = gTex1.SampleLevel(gSamp1, screenUV, 0.0f).r;
    float particleDepth = input.clipPos.z / max(input.clipPos.w, 1e-5f);

    if (sceneDepth >= 0.99995f) {
        return 1.0f;
    }

    float softFadeDist = (gEnvParams.z > 0.01f) ? gEnvParams.z : 1.5f;
    float depthDelta = 0.0f;

    if (abs(gBumpLumParams.z) > 1e-5f && abs(gBumpLumParams.w) > 1e-5f) {
        // Exact linear view-space depth comparison using proj[2][2], proj[3][2]
        float sceneDenom = sceneDepth - gBumpLumParams.z;
        float partDenom  = particleDepth - gBumpLumParams.z;
        if (abs(sceneDenom) > 1e-7f && abs(partDenom) > 1e-7f) {
            float sceneZ = gBumpLumParams.w / sceneDenom;
            float partZ  = gBumpLumParams.w / partDenom;
            depthDelta = sceneZ - partZ;
        }
    } else {
        // Fallback perspective-scaled delta when proj params are not uploaded
        float w = max(input.clipPos.w, 0.25f);
        depthDelta = (sceneDepth - particleDepth) * (w * w * 2.0f);
    }

    return saturate(depthDelta / softFadeDist);
}

float4 PSMain(PSInput input) : SV_Target0 {
    float4 baseColor = input.color;

    if (gStageConfig.x != 0u) {
        float4 sprite = gTex0.Sample(gSamp0, input.uv0);
        baseColor *= sprite;
    }

    if (gMaterialEmissive.a >= 0.0f) {
        clip(baseColor.a - gMaterialEmissive.a);
    }
    if (baseColor.a < 0.004f) {
        return float4(0.0f, 0.0f, 0.0f, 0.0f);
    }

    // Soft-particle depth fade against scene geometry
    float softFade = ComputeSoftParticleFade(input);

    // Treat billboard UV [0,1]^2 as a spherical volumetric smoke puff
    float2 centeredUV = input.uv0 * 2.0f - 1.0f;
    float r2 = dot(centeredUV, centeredUV);
    float sphereMask = saturate(1.0f - r2);
    float halfChord = sqrt(sphereMask);

    float3 viewVec = normalize(input.worldPos - gEyePosition.xyz);
    float3 sunDir = normalize(gLightDir.xyz + float3(0.0f, 0.0f, 1e-5f));
    float cosTheta = dot(viewVec, sunDir);

    // Dual-lobe Henyey-Greenstein phase (strong forward silver-lining + soft back scatter)
    float phase = lerp(HenyeyGreenstein(cosTheta, 0.52f), HenyeyGreenstein(cosTheta, -0.18f), 0.30f);
    // Normalize phase energy into a pleasant [0.4, 2.2] artistic range
    float sunPhase = clamp(phase * 4.2f, 0.40f, 2.20f);

    float animTime = gEnvParams.w;
    float3 windDrift = float3(0.0f, 0.0f, -animTime * 0.35f);

    // 6-step raymarch through the spherical puff volume with Beer-Lambert extinction
    static const int kSteps = 6;
    float ds = (2.0f * max(halfChord, 0.15f)) / (float)kSteps;
    float transmittance = 1.0f;
    float3 scatteredLight = float3(0.0f, 0.0f, 0.0f);

    float3 sunColor = max(gLightDiffuse.rgb, float3(0.55f, 0.55f, 0.52f));
    float3 ambColor = max(gLightAmbient.rgb, float3(0.28f, 0.30f, 0.34f));

    [loop]
    for (int i = 0; i < kSteps; ++i) {
        float tNorm = (((float)i + 0.5f) / (float)kSteps) * 2.0f - 1.0f;
        float zLocal = tNorm * halfChord;
        float radial3D = saturate(1.0f - (r2 + zLocal * zLocal));

        float3 sampleWorld = input.worldPos + viewVec * (zLocal * 1.15f);
        float3 noiseCoord = sampleWorld * 0.55f + windDrift;
        float fbm = Fbm3D(noiseCoord);

        // Billowy density sculpted by 3D FBM and spherical puff falloff
        float localDensity = saturate((fbm - 0.18f) * 1.45f) * (0.45f + 0.55f * radial3D);
        float stepExtinction = localDensity * ds * 1.85f;

        // 1-tap directional self-shadowing toward sun (Beer-Lambert + powder effect)
        float shadowFbm = Fbm3D(noiseCoord + sunDir * 0.65f);
        float lightOpticalDepth = saturate((shadowFbm - 0.15f) * 1.5f) * 1.4f;
        float beerSun = exp(-lightOpticalDepth * 1.6f);
        float powder = 1.0f - 0.55f * exp(-localDensity * 3.5f);

        // Vertical ambient gradient (brighter sky bounce on top, darker asphalt bounce below)
        float heightBias = saturate(0.55f + 0.45f * (-centeredUV.y));
        float3 stepLit = sunColor * (beerSun * powder * sunPhase) + ambColor * (0.65f + 0.55f * heightBias);

        float stepTrans = exp(-stepExtinction);
        scatteredLight += transmittance * (1.0f - stepTrans) * stepLit;
        transmittance *= stepTrans;
    }

    // Blend volumetric lighting with NR2003's original particle tint/emission
    float volumetricOpacity = 1.0f - transmittance;
    float3 litSmoke = (volumetricOpacity > 1e-4f)
                    ? (scatteredLight / volumetricOpacity)
                    : (sunColor * 0.6f + ambColor);

    float3 finalRgb = baseColor.rgb * lerp(float3(1.0f, 1.0f, 1.0f), litSmoke, 0.78f);
    finalRgb = ApplyFog(finalRgb, input.fogDist);

    float finalAlpha = saturate(baseColor.a * lerp(0.80f, 1.15f, volumetricOpacity) * softFade);
    return float4(finalRgb, finalAlpha);
}
