// CarMegaShader Pixel Shader (PS_MAIN)
// Recovered from rend_dxg.dll @ 0x10096d50 (dxg_shader_source_10096d50, 480 bytes).
//
// Exact ps.1.1 combiners:
//   envStage  = (t1.rgb * v1.a) * t0.rgb
//   baseStage = t2.rgb * v0.rgb + envStage
//   dynStage  = baseStage * saturate(t3.rgb + v1.b)
//   out.a     = v0.a * t2.a
// Plus fixed-function fog application (applied post-PS in D3D9, explicit here for DX12/Vulkan).

#include "common.hlsli"

struct PSInput {
    float4 position : SV_Position;
    float4 diffuse  : COLOR0;     // v0
    float4 specular : COLOR1;     // v1 (b = dynlight fade, a = envmap fade)
    float2 uvEnv    : TEXCOORD0;  // t0
    float2 uvShiny  : TEXCOORD1;  // t1
    float2 uvBase   : TEXCOORD2;  // t2
    float2 uvDyn    : TEXCOORD3;  // t3
    float  fogDist  : TEXCOORD4;
};

float4 PSMain(PSInput input) : SV_Target0 {
    float4 envSample   = gTex0.Sample(gSamp0, input.uvEnv);
    float4 shinySample = gTex1.Sample(gSamp1, input.uvShiny);
    float4 baseSample  = gTex2.Sample(gSamp2, input.uvBase);
    float4 dynSample   = gTex3.Sample(gSamp3, input.uvDyn);

    // Stage 0+1: envmap = shiny * envFade * envmap
    float3 envStage = (shinySample.rgb * input.specular.a) * envSample.rgb;

    // Stage 2: base = baseTex * diffuse + envmap
    float3 baseStage = baseSample.rgb * input.diffuse.rgb + envStage;

    // Stage 3: dynlight = base * saturate(dynTex + dynFade)
    float3 dynMod = saturate(dynSample.rgb + input.specular.b);
    float3 finalRgb = baseStage * dynMod;

    // Apply scene distance fog
    finalRgb = ApplyFog(finalRgb, input.fogDist);

    float finalAlpha = input.diffuse.a * baseSample.a;
    return float4(finalRgb, finalAlpha);
}
