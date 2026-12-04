// FX1 Bump Environment Map Pixel Shaders (Track Specular Highlights)
// Replaces D3D8/D3D9 D3DTOP_BUMPENVMAPLUMINANCE & D3DTOP_BUMPENVMAP stages
// paired with rend_dxg.dll @ 0x100987b8.
//
// Texture slots:
//   gTex0 (t0) : Bump / DuDv(L) perturbation map (R = dU, G = dV, B = Luminance)
//                Expected signed [-1, 1] for SNORM formats (R8G8_SNORM / R8G8B8A8_SNORM)
//                or pre-decoded by the backend upload path.
//   gTex1 (t1) : Environment / track specular highlight map
//
// Constants (EffectCB):
//   gBumpEnvMat    : (m00, m01, m10, m11) = D3DTSS_BUMPENVMAT00..11
//   gBumpLumParams : (lumScale, lumOffset, _, _) = D3DTSS_BUMPENVLSCALE / OFFSET

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;
    float2 uvBump   : TEXCOORD0;
    float2 uvEnv    : TEXCOORD1;
    float  fogDist  : TEXCOORD2;
};

float2 PerturbEnvUV(float2 baseEnvUV, float2 dudv) {
    float2 offset;
    offset.x = dudv.x * gBumpEnvMat.x + dudv.y * gBumpEnvMat.z; // dU*m00 + dV*m10
    offset.y = dudv.x * gBumpEnvMat.y + dudv.y * gBumpEnvMat.w; // dU*m01 + dV*m11
    return baseEnvUV + offset;
}

float4 PS_EMBMLum_OnePass(PSInput input) : SV_Target0 {
    float4 bumpSample = gTex0.Sample(gSamp0, input.uvBump);
    float2 perturbedUV = PerturbEnvUV(input.uvEnv, bumpSample.rg);
    float4 envSample = gTex1.Sample(gSamp1, perturbedUV);

    float lum = saturate(bumpSample.b * gBumpLumParams.x + gBumpLumParams.y);
    float3 color = envSample.rgb * lum;
    color = ApplyFog(color, input.fogDist);
    return float4(color, envSample.a);
}

float4 PS_EMBMNoLum_OnePass(PSInput input) : SV_Target0 {
    float4 bumpSample = gTex0.Sample(gSamp0, input.uvBump);
    float2 perturbedUV = PerturbEnvUV(input.uvEnv, bumpSample.rg);
    float4 envSample = gTex1.Sample(gSamp1, perturbedUV);

    float3 color = ApplyFog(envSample.rgb, input.fogDist);
    return float4(color, envSample.a);
}
