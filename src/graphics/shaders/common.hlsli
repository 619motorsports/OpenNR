// Common descriptor bindings, constant buffers, and helper functions for
// OpenNR2003 Shader Model 6.0 HLSL shaders.
//
// Cross-compiled with DXC to BOTH:
//   - SPIR-V (Vulkan 1.2 / SPIR-V 1.3) via -spirv -fspv-target-env=vulkan1.2
//   - DXIL   (Direct3D 12, SM 6.0)     via -T vs_6_0 / ps_6_0
//
// Unified Single-Set Binding Layout (Vulkan set = 0, DX12 root signature):
//   CBVs     : b0..b3 -> [[vk::binding(0..3, 0)]]
//   Textures : t0..t3 -> [[vk::binding(4..7, 0)]]
//   Samplers : s0..s3 -> [[vk::binding(8..11, 0)]]
//
// Matrix convention:
//   Original NR2003 D3D8/D3D9 vertex shaders use row-vector multiplication
//   (m4x4 dst, v, mat -> mul(v, mat)) with matrices uploaded in column-major
//   4-register blocks (c0..c3). To match HLSL mul(v, M) with row_major
//   matrices stored identically to C++ float[16] row-major arrays, all
//   matrices are declared row_major.

#ifndef NR2003_SHADERS_COMMON_HLSLI
#define NR2003_SHADERS_COMMON_HLSLI

// ---------------------------------------------------------------------------
// Constant Buffers (set = 0, bindings 0..3)
// ---------------------------------------------------------------------------

[[vk::binding(0, 0)]]
cbuffer FrameCB : register(b0) {
    row_major float4x4 gMatWorld;
    row_major float4x4 gMatWorldView;
    row_major float4x4 gMatViewProject;
    row_major float4x4 gMatWorldViewProject;
    float4 gEyePosition;       // xyz = world-space camera position, w = 1
    float4 gFogParams;         // x = start, y = end, z = density, w = mode (0=off,1=exp,2=exp2,3=linear)
    float4 gFogColor;          // rgb = fog color, a = unused
    float4 gViewportParams;    // xy = viewport width/height, zw = 1/width, 1/height
};

[[vk::binding(1, 0)]]
cbuffer LightMaterialCB : register(b1) {
    float4 gLightDir;          // xyz = normalized direction to light (world space), w = lighting enabled (0/1)
    float4 gLightAmbient;      // rgb = ambient color, a = alpha scale
    float4 gLightDiffuse;      // rgb = diffuse color, a = unused
    float4 gMaterialDiffuse;   // rgba = material diffuse tint
    float4 gMaterialEmissive;  // rgb = emissive color, a = alpha test ref (negative disables clip)
    uint4  gStageConfig;       // x = tex0 enable, y = tex1 enable, z = stage1 colorOp, w = stage1 alphaOp
    float4 gTextureFactor;     // rgba = D3DRS_TEXTUREFACTOR equivalent
};

[[vk::binding(2, 0)]]
cbuffer EffectCB : register(b2) {
    row_major float4x4 gEnvRotate; // 3x3 environment map roll rotation in upper-left
    float4 gEnvParams;             // x = fadeRange (default ~5.0f), y = shadowExtrudeDist (default 30.0f), zw = unused
    float4 gBumpEnvMat;            // x = m00, y = m01, z = m10, w = m11 (D3DTSS_BUMPENVMAT*)
    float4 gBumpLumParams;         // x = lumScale (D3DTSS_BUMPENVLSCALE), y = lumOffset (D3DTSS_BUMPENVLOFFSET), zw = unused
    float4 gShadowColor;           // rgba = stencil shadow resolve tint
};

[[vk::binding(3, 0)]]
cbuffer DynLightCB : register(b3) {
    row_major float4x4 gMatLightmapOrientationT; // transposed lightmap orientation matrix
    float4 gLightmapPos;        // xyz = lightmap origin offset, w = 0
    float4 gDynFadeParams;      // x = beginFadeVal, y = beginFadeValRecip, z = startU, w = startV
    float4 gDynScaleParams;     // x = invTexSizeU, y = invTexSizeV, z = invViewportSizeU, w = invViewportSizeV
};

// ---------------------------------------------------------------------------
// Textures & Samplers (set = 0, bindings 4..11)
// ---------------------------------------------------------------------------

[[vk::binding(4, 0)]] Texture2D gTex0 : register(t0);
[[vk::binding(5, 0)]] Texture2D gTex1 : register(t1);
[[vk::binding(6, 0)]] Texture2D gTex2 : register(t2);
[[vk::binding(7, 0)]] Texture2D gTex3 : register(t3);

[[vk::binding(8, 0)]]  SamplerState gSamp0 : register(s0);
[[vk::binding(9, 0)]]  SamplerState gSamp1 : register(s1);
[[vk::binding(10, 0)]] SamplerState gSamp2 : register(s2);
[[vk::binding(11, 0)]] SamplerState gSamp3 : register(s3);

// ---------------------------------------------------------------------------
// Shared Math Helpers
// ---------------------------------------------------------------------------

// View-space radial distance matching the original vs.1.0 sequence:
//   m4x4 r0, v0, matWorldView
//   dp3  r1.x, r0, r0
//   rsq  r0.x, r1.x
//   rcp  oFog.x, r0.x
float ComputeViewDistance(float3 localPos) {
    float3 viewPos = mul(float4(localPos, 1.0f), gMatWorldView).xyz;
    return length(viewPos);
}

// Evaluates D3D9 fog factor in [0, 1] where 1 = no fog, 0 = full fog.
float ComputeFogFactor(float viewDist) {
    float mode = gFogParams.w;
    if (mode < 0.5f) {
        return 1.0f; // Fog disabled
    } else if (mode < 1.5f) {
        // D3DFOG_EXP: 1 / exp(d * density)
        return saturate(exp(-viewDist * gFogParams.z));
    } else if (mode < 2.5f) {
        // D3DFOG_EXP2: 1 / exp((d * density)^2)
        float f = viewDist * gFogParams.z;
        return saturate(exp(-(f * f)));
    } else {
        // D3DFOG_LINEAR: (end - d) / (end - start)
        float denom = max(gFogParams.y - gFogParams.x, 1e-5f);
        return saturate((gFogParams.y - viewDist) / denom);
    }
}

float3 ApplyFog(float3 color, float viewDist) {
    float fogFactor = ComputeFogFactor(viewDist);
    return lerp(gFogColor.rgb, color, fogFactor);
}

// Sphere-map reflection UV + upward-facing fade shared by CarMega, FX0, FX1.
// Matches Papyrus shape.cpp / rend_dxg.dll vs.1.0 algorithm:
//   wBias   : 1.001f (EMOnly) or 1.01f (EMAndShiny / EMBM / CarMega)
//   uvScale : 0.49f  (EMOnly) or 0.40f (EMAndShiny / EMBM / CarMega)
void ComputeEnvMapReflection(
    float3 worldPos,
    float3 worldNormal,
    float wBias,
    float uvScale,
    out float2 outEnvUV,
    out float outFade)
{
    float3 viewVec = normalize(worldPos - gEyePosition.xyz);
    // reflect(I, N) = I - 2 * dot(N, I) * N
    float3 refl = viewVec - 2.0f * dot(worldNormal, viewVec) * worldNormal;
    float3 rRot = mul(refl, (float3x3)gEnvRotate);

    float invW = 1.0f / (rRot.z + wBias);
    float commonTerm = rRot.z * 0.5f + 0.5f;
    float2 uv = (uvScale * rRot.xy + commonTerm) * invW;
    outEnvUV = saturate(uv);

    // Upward fade: clamp(rRot.z + 1.0, 0, 1), then (val - 0.8) * fadeRange, clamp >= 0
    float zClamped = saturate(rRot.z + 1.0f);
    outFade = max((zClamped - 0.80f) * gEnvParams.x, 0.0f);
}

// Dynamic shadow-atlas UV + normal-facing fade shared by CarMega and FX2 DynLight.
void ComputeDynLightProjection(
    float3 localPos,
    float3 localNormal,
    out float2 outDynUV,
    out float outDynFade)
{
    float3 lmPos = mul(localPos + gLightmapPos.xyz, (float3x3)gMatLightmapOrientationT);
    float2 normUV = saturate(0.5f - float2(lmPos.y * gDynScaleParams.x, lmPos.z * gDynScaleParams.y));
    outDynUV = normUV * gDynScaleParams.zw + gDynFadeParams.zw;

    float3 lmNormal = mul(localNormal, (float3x3)gMatLightmapOrientationT);
    float facing = (lmNormal.x - gDynFadeParams.x < 0.0f) ? 1.0f : 0.0f;
    float fadeDeg = 1.0f - lmNormal.x * gDynFadeParams.y;
    outDynFade = min(facing * fadeDeg, 1.0f);
}

// Stage blend op constants for FFP replacement shader (gStageConfig.z / .w).
static const uint FFP_OP_DISABLE           = 0u;
static const uint FFP_OP_SELECTARG1        = 1u;
static const uint FFP_OP_SELECTARG2        = 2u;
static const uint FFP_OP_MODULATE          = 3u;
static const uint FFP_OP_MODULATE2X        = 4u;
static const uint FFP_OP_ADD               = 5u;
static const uint FFP_OP_BLENDDIFFUSEALPHA = 6u;
static const uint FFP_OP_BLENDTEXTUREALPHA = 7u;

#endif // NR2003_SHADERS_COMMON_HLSLI
