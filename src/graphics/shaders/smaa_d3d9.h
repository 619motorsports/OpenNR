#pragma once
// SMAA T2x + Reprojection (Moving) D3D9 Shader Model 3.0 HLSL Suite for rend_dxg.dll.
// Compilable at runtime via D3DCompile (d3dcompiler_47.dll) with profiles vs_3_0 / ps_3_0.
//
// Unified Pixel Shader Constant Register Layout (matches SmaaCB in DX12 / Vulkan):
//   c0     : gRtMetrics        = (1/W, 1/H, W, H)
//   c1     : gSubsampleIndices = T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
//   c2     : gReprojParams     = (weightScale=30, maxBlend=0.5, clampGamma=1.25, 0)
//   c3..c6 : gCurrToPrevClip   = row_major float4x4 (invCurrViewProj * prevViewProj)
// Upload all 7 float4s with one SetPixelShaderConstantF(0, &smaaCb, 7) call!
//
// Vertex Shader (kFullscreenVS, vs_3_0):
//   c0     : gRtMetrics        = (1/W, 1/H, W, H)
//   Input  : POSITION (clip-space fullscreen triangle or quad), TEXCOORD0 (uv in [0,1])
//   Automatically applies D3D9's half-texel screen-space offset (-1/W, +1/H) so texel
//   centers align 1:1 with pixels.
//
// AreaTex / SearchTex D3D9 format notes:
//   - AreaTex (160x560): upload smaa_luts.h kAreaTexBytes as D3DFMT_A8L8 (byte0 -> L, byte1 -> A).
//     kWeightPS selects .ra by default (matching official SMAA_HLSL_3).
//     If you expand AreaTex to D3DFMT_A8R8G8B8, pass D3D_SHADER_MACRO { "SMAA_D3D9_AREATEX_RGBA", "1" }
//     to D3DCompile so kWeightPS selects .rg.
//   - SearchTex (64x16): upload kSearchTexBytes as D3DFMT_L8 (kWeightPS selects .r).

namespace nr::graphics::smaa::d3d9 {

inline constexpr const char* kFullscreenVS = R"HLSL(
float4 gRtMetrics : register(c0); // (1/W, 1/H, W, H)

struct VSInput {
    float4 position : POSITION;
    float2 uv       : TEXCOORD0;
};

struct VSOutput {
    float4 position : POSITION;
    float2 uv       : TEXCOORD0;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    // Apply D3D9 half-texel alignment in clip space:
    output.position = float4(input.position.x - gRtMetrics.x,
                             input.position.y + gRtMetrics.y,
                             0.0f,
                             1.0f);
    output.uv = input.uv;
    return output;
}
)HLSL";

inline constexpr const char* kEdgePS = R"HLSL(
float4 gRtMetrics : register(c0); // (1/W, 1/H, W, H)

sampler2D gColorTex : register(s0);

static const float SMAA_THRESHOLD = 0.1f;
static const float SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR = 2.0f;

float4 PSMain(float2 texcoord : TEXCOORD0) : COLOR0 {
    float4 offset0 = gRtMetrics.xyxy * float4(-1.0f, 0.0f, 0.0f, -1.0f) + texcoord.xyxy;
    float4 offset1 = gRtMetrics.xyxy * float4( 1.0f, 0.0f, 0.0f,  1.0f) + texcoord.xyxy;
    float4 offset2 = gRtMetrics.xyxy * float4(-2.0f, 0.0f, 0.0f, -2.0f) + texcoord.xyxy;

    float2 threshold = float2(SMAA_THRESHOLD, SMAA_THRESHOLD);

    float4 delta;
    float3 C = tex2Dlod(gColorTex, float4(texcoord, 0.0f, 0.0f)).rgb;

    float3 Cleft = tex2Dlod(gColorTex, float4(offset0.xy, 0.0f, 0.0f)).rgb;
    float3 t = abs(C - Cleft);
    delta.x = max(max(t.r, t.g), t.b);

    float3 Ctop = tex2Dlod(gColorTex, float4(offset0.zw, 0.0f, 0.0f)).rgb;
    t = abs(C - Ctop);
    delta.y = max(max(t.r, t.g), t.b);

    float2 edges = step(threshold, delta.xy);
    if (dot(edges, float2(1.0f, 1.0f)) == 0.0f) {
        discard;
    }

    float3 Cright = tex2Dlod(gColorTex, float4(offset1.xy, 0.0f, 0.0f)).rgb;
    t = abs(C - Cright);
    delta.z = max(max(t.r, t.g), t.b);

    float3 Cbottom = tex2Dlod(gColorTex, float4(offset1.zw, 0.0f, 0.0f)).rgb;
    t = abs(C - Cbottom);
    delta.w = max(max(t.r, t.g), t.b);

    float2 maxDelta = max(delta.xy, delta.zw);

    float3 Cleftleft = tex2Dlod(gColorTex, float4(offset2.xy, 0.0f, 0.0f)).rgb;
    t = abs(C - Cleftleft);
    delta.z = max(max(t.r, t.g), t.b);

    float3 Ctoptop = tex2Dlod(gColorTex, float4(offset2.zw, 0.0f, 0.0f)).rgb;
    t = abs(C - Ctoptop);
    delta.w = max(max(t.r, t.g), t.b);

    maxDelta = max(maxDelta.xy, delta.zw);
    float finalDelta = max(maxDelta.x, maxDelta.y);

    edges.xy *= step(finalDelta, SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR * delta.xy);
    return float4(edges, 0.0f, 1.0f);
}
)HLSL";

inline constexpr const char* kWeightPS = R"HLSL(
float4 gRtMetrics        : register(c0); // (1/W, 1/H, W, H)
float4 gSubsampleIndices : register(c1); // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0)

sampler2D gEdgesTex  : register(s0); // LINEAR + CLAMP
sampler2D gAreaTex   : register(s1); // LINEAR + CLAMP (D3DFMT_A8L8 -> .ra; RGBA -> .rg)
sampler2D gSearchTex : register(s2); // POINT  + CLAMP (D3DFMT_L8 -> .r)

#ifdef SMAA_D3D9_AREATEX_RGBA
#define SMAA_AREATEX_SELECT(s) (s).rg
#else
#define SMAA_AREATEX_SELECT(s) (s).ra
#endif

static const int    SMAA_MAX_SEARCH_STEPS          = 16;
static const int    SMAA_MAX_SEARCH_STEPS_DIAG     = 8;
static const float  SMAA_CORNER_ROUNDING_NORM      = 0.25f;
static const float  SMAA_AREATEX_MAX_DISTANCE      = 16.0f;
static const float  SMAA_AREATEX_MAX_DISTANCE_DIAG = 20.0f;
static const float2 SMAA_AREATEX_PIXEL_SIZE        = float2(1.0f / 160.0f, 1.0f / 560.0f);
static const float  SMAA_AREATEX_SUBTEX_SIZE       = 1.0f / 7.0f;
static const float2 SMAA_SEARCHTEX_SIZE            = float2(66.0f, 33.0f);
static const float2 SMAA_SEARCHTEX_PACKED_SIZE     = float2(64.0f, 16.0f);

float2 SmaaRound2(float2 x) { return floor(x + 0.5f); }
float4 SmaaRound4(float4 x) { return floor(x + 0.5f); }

float4 SampleZero(sampler2D s, float2 uv) {
    return tex2Dlod(s, float4(uv, 0.0f, 0.0f));
}

float4 SampleZeroOffset(sampler2D s, float2 uv, float2 off) {
    return tex2Dlod(s, float4(uv + off * gRtMetrics.xy, 0.0f, 0.0f));
}

void SmaaMovc2(bool2 cond, inout float2 variable, float2 value) {
    [flatten] if (cond.x) variable.x = value.x;
    [flatten] if (cond.y) variable.y = value.y;
}

float2 SmaaDecodeDiagBilinearAccess2(float2 e) {
    e.r = e.r * abs(5.0f * e.r - 5.0f * 0.75f);
    return SmaaRound2(e);
}

float4 SmaaDecodeDiagBilinearAccess4(float4 e) {
    e.rb = e.rb * abs(5.0f * e.rb - 5.0f * 0.75f);
    return SmaaRound4(e);
}

float2 SmaaSearchDiag1(float2 texcoord, float2 dir, out float2 e) {
    float4 coord = float4(texcoord, -1.0f, 1.0f);
    float3 t = float3(gRtMetrics.xy, 1.0f);
    e = float2(0.0f, 0.0f);
    [loop]
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9f) {
        coord.xyz = t * float3(dir, 1.0f) + coord.xyz;
        e = SampleZero(gEdgesTex, coord.xy).rg;
        coord.w = dot(e, float2(0.5f, 0.5f));
    }
    return coord.zw;
}

float2 SmaaSearchDiag2(float2 texcoord, float2 dir, out float2 e) {
    float4 coord = float4(texcoord, -1.0f, 1.0f);
    coord.x += 0.25f * gRtMetrics.x;
    float3 t = float3(gRtMetrics.xy, 1.0f);
    e = float2(0.0f, 0.0f);
    [loop]
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9f) {
        coord.xyz = t * float3(dir, 1.0f) + coord.xyz;
        e = SampleZero(gEdgesTex, coord.xy).rg;
        e = SmaaDecodeDiagBilinearAccess2(e);
        coord.w = dot(e, float2(0.5f, 0.5f));
    }
    return coord.zw;
}

float2 SmaaAreaDiag(float2 dist, float2 e, float offset) {
    float2 texcoord = float2(SMAA_AREATEX_MAX_DISTANCE_DIAG, SMAA_AREATEX_MAX_DISTANCE_DIAG) * e + dist;
    texcoord = SMAA_AREATEX_PIXEL_SIZE * texcoord + 0.5f * SMAA_AREATEX_PIXEL_SIZE;
    texcoord.x += 0.5f;
    texcoord.y += SMAA_AREATEX_SUBTEX_SIZE * offset;
    return SMAA_AREATEX_SELECT(SampleZero(gAreaTex, texcoord));
}

float2 SmaaCalculateDiagWeights(float2 texcoord, float2 e, float4 subsampleIndices) {
    float2 weights = float2(0.0f, 0.0f);

    float4 d;
    float2 end;
    if (e.r > 0.0f) {
        d.xz = SmaaSearchDiag1(texcoord, float2(-1.0f, 1.0f), end);
        d.x += (end.y > 0.9f) ? 1.0f : 0.0f;
    } else {
        d.xz = float2(0.0f, 0.0f);
    }
    d.yw = SmaaSearchDiag1(texcoord, float2(1.0f, -1.0f), end);

    [branch]
    if (d.x + d.y > 2.0f) {
        float4 coords = float4(-d.x + 0.25f, d.x, d.y, -d.y - 0.25f) * gRtMetrics.xyxy + texcoord.xyxy;
        float4 c;
        c.xy = SampleZeroOffset(gEdgesTex, coords.xy, float2(-1.0f, 0.0f)).rg;
        c.zw = SampleZeroOffset(gEdgesTex, coords.zw, float2( 1.0f, 0.0f)).rg;
        c.yxwz = SmaaDecodeDiagBilinearAccess4(c.xyzw);

        float2 cc = float2(2.0f, 2.0f) * c.xz + c.yw;
        SmaaMovc2(bool2(step(0.9f, d.zw)), cc, float2(0.0f, 0.0f));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.z);
    }

    d.xz = SmaaSearchDiag2(texcoord, float2(-1.0f, -1.0f), end);
    if (SampleZeroOffset(gEdgesTex, texcoord, float2(1.0f, 0.0f)).r > 0.0f) {
        d.yw = SmaaSearchDiag2(texcoord, float2(1.0f, 1.0f), end);
        d.y += (end.y > 0.9f) ? 1.0f : 0.0f;
    } else {
        d.yw = float2(0.0f, 0.0f);
    }

    [branch]
    if (d.x + d.y > 2.0f) {
        float4 coords = float4(-d.x, -d.x, d.y, d.y) * gRtMetrics.xyxy + texcoord.xyxy;
        float4 c;
        c.x  = SampleZeroOffset(gEdgesTex, coords.xy, float2(-1.0f,  0.0f)).g;
        c.y  = SampleZeroOffset(gEdgesTex, coords.xy, float2( 0.0f, -1.0f)).r;
        c.zw = SampleZeroOffset(gEdgesTex, coords.zw, float2( 1.0f,  0.0f)).gr;
        float2 cc = float2(2.0f, 2.0f) * c.xz + c.yw;

        SmaaMovc2(bool2(step(0.9f, d.zw)), cc, float2(0.0f, 0.0f));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.w).gr;
    }

    return weights;
}

float SmaaSearchLength(float2 e, float offset) {
    float2 scale = SMAA_SEARCHTEX_SIZE * float2(0.5f, -1.0f);
    float2 bias  = SMAA_SEARCHTEX_SIZE * float2(offset, 1.0f);

    scale += float2(-1.0f,  1.0f);
    bias  += float2( 0.5f, -0.5f);

    scale *= 1.0f / SMAA_SEARCHTEX_PACKED_SIZE;
    bias  *= 1.0f / SMAA_SEARCHTEX_PACKED_SIZE;

    return SampleZero(gSearchTex, scale * e + bias).r;
}

float SmaaSearchXLeft(float2 texcoord, float end) {
    float2 e = float2(0.0f, 1.0f);
    [loop]
    while (texcoord.x > end && e.g > 0.8281f && e.r == 0.0f) {
        e = SampleZero(gEdgesTex, texcoord).rg;
        texcoord = -float2(2.0f, 0.0f) * gRtMetrics.xy + texcoord;
    }
    float offset = -(255.0f / 127.0f) * SmaaSearchLength(e, 0.0f) + 3.25f;
    return gRtMetrics.x * offset + texcoord.x;
}

float SmaaSearchXRight(float2 texcoord, float end) {
    float2 e = float2(0.0f, 1.0f);
    [loop]
    while (texcoord.x < end && e.g > 0.8281f && e.r == 0.0f) {
        e = SampleZero(gEdgesTex, texcoord).rg;
        texcoord = float2(2.0f, 0.0f) * gRtMetrics.xy + texcoord;
    }
    float offset = -(255.0f / 127.0f) * SmaaSearchLength(e, 0.5f) + 3.25f;
    return -gRtMetrics.x * offset + texcoord.x;
}

float SmaaSearchYUp(float2 texcoord, float end) {
    float2 e = float2(1.0f, 0.0f);
    [loop]
    while (texcoord.y > end && e.r > 0.8281f && e.g == 0.0f) {
        e = SampleZero(gEdgesTex, texcoord).rg;
        texcoord = -float2(0.0f, 2.0f) * gRtMetrics.xy + texcoord;
    }
    float offset = -(255.0f / 127.0f) * SmaaSearchLength(e.gr, 0.0f) + 3.25f;
    return gRtMetrics.y * offset + texcoord.y;
}

float SmaaSearchYDown(float2 texcoord, float end) {
    float2 e = float2(1.0f, 0.0f);
    [loop]
    while (texcoord.y < end && e.r > 0.8281f && e.g == 0.0f) {
        e = SampleZero(gEdgesTex, texcoord).rg;
        texcoord = float2(0.0f, 2.0f) * gRtMetrics.xy + texcoord;
    }
    float offset = -(255.0f / 127.0f) * SmaaSearchLength(e.gr, 0.5f) + 3.25f;
    return -gRtMetrics.y * offset + texcoord.y;
}

float2 SmaaArea(float2 dist, float e1, float e2, float offset) {
    float2 texcoord = float2(SMAA_AREATEX_MAX_DISTANCE, SMAA_AREATEX_MAX_DISTANCE) * SmaaRound2(4.0f * float2(e1, e2)) + dist;
    texcoord = SMAA_AREATEX_PIXEL_SIZE * texcoord + 0.5f * SMAA_AREATEX_PIXEL_SIZE;
    texcoord.y = SMAA_AREATEX_SUBTEX_SIZE * offset + texcoord.y;
    return SMAA_AREATEX_SELECT(SampleZero(gAreaTex, texcoord));
}

void SmaaDetectHorizontalCornerPattern(inout float2 weights, float4 texcoord, float2 d) {
    float2 leftRight = step(d.xy, d.yx);
    float2 rounding = (1.0f - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    float2 factor = float2(1.0f, 1.0f);
    factor.x -= rounding.x * SampleZeroOffset(gEdgesTex, texcoord.xy, float2(0.0f,  1.0f)).r;
    factor.x -= rounding.y * SampleZeroOffset(gEdgesTex, texcoord.zw, float2(1.0f,  1.0f)).r;
    factor.y -= rounding.x * SampleZeroOffset(gEdgesTex, texcoord.xy, float2(0.0f, -2.0f)).r;
    factor.y -= rounding.y * SampleZeroOffset(gEdgesTex, texcoord.zw, float2(1.0f, -2.0f)).r;

    weights *= saturate(factor);
}

void SmaaDetectVerticalCornerPattern(inout float2 weights, float4 texcoord, float2 d) {
    float2 leftRight = step(d.xy, d.yx);
    float2 rounding = (1.0f - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    float2 factor = float2(1.0f, 1.0f);
    factor.x -= rounding.x * SampleZeroOffset(gEdgesTex, texcoord.xy, float2( 1.0f, 0.0f)).g;
    factor.x -= rounding.y * SampleZeroOffset(gEdgesTex, texcoord.zw, float2( 1.0f, 1.0f)).g;
    factor.y -= rounding.x * SampleZeroOffset(gEdgesTex, texcoord.xy, float2(-2.0f, 0.0f)).g;
    factor.y -= rounding.y * SampleZeroOffset(gEdgesTex, texcoord.zw, float2(-2.0f, 1.0f)).g;

    weights *= saturate(factor);
}

float4 PSMain(float2 texcoord : TEXCOORD0) : COLOR0 {
    float2 pixcoord = texcoord * gRtMetrics.zw;

    float4 offset0 = gRtMetrics.xyxy * float4(-0.25f, -0.125f,  1.25f, -0.125f) + texcoord.xyxy;
    float4 offset1 = gRtMetrics.xyxy * float4(-0.125f, -0.25f, -0.125f,  1.25f) + texcoord.xyxy;
    float4 offset2 = gRtMetrics.xxyy * (float4(-2.0f, 2.0f, -2.0f, 2.0f) * float(SMAA_MAX_SEARCH_STEPS))
                   + float4(offset0.xz, offset1.yw);

    float4 weights = float4(0.0f, 0.0f, 0.0f, 0.0f);
    float2 e = SampleZero(gEdgesTex, texcoord).rg;

    [branch]
    if (e.g > 0.0f) {
        weights.rg = SmaaCalculateDiagWeights(texcoord, e, gSubsampleIndices);

        [branch]
        if (weights.r == -weights.g) {
            float2 d;
            float3 coords;
            coords.x = SmaaSearchXLeft(offset0.xy, offset2.x);
            coords.y = offset1.y;
            d.x = coords.x;

            float e1 = SampleZero(gEdgesTex, coords.xy).r;

            coords.z = SmaaSearchXRight(offset0.zw, offset2.y);
            d.y = coords.z;

            d = abs(SmaaRound2(gRtMetrics.zz * d - pixcoord.xx));
            float2 sqrt_d = sqrt(d);

            float e2 = SampleZeroOffset(gEdgesTex, coords.zy, float2(1.0f, 0.0f)).r;

            weights.rg = SmaaArea(sqrt_d, e1, e2, gSubsampleIndices.y);

            coords.y = texcoord.y;
            SmaaDetectHorizontalCornerPattern(weights.rg, coords.xyzy, d);
        } else {
            e.r = 0.0f;
        }
    }

    [branch]
    if (e.r > 0.0f) {
        float2 d;
        float3 coords;
        coords.y = SmaaSearchYUp(offset1.xy, offset2.z);
        coords.x = offset0.x;
        d.x = coords.y;

        float e1 = SampleZero(gEdgesTex, coords.xy).g;

        coords.z = SmaaSearchYDown(offset1.zw, offset2.w);
        d.y = coords.z;

        d = abs(SmaaRound2(gRtMetrics.ww * d - pixcoord.yy));
        float2 sqrt_d = sqrt(d);

        float e2 = SampleZeroOffset(gEdgesTex, coords.xz, float2(0.0f, 1.0f)).g;

        weights.ba = SmaaArea(sqrt_d, e1, e2, gSubsampleIndices.x);

        coords.x = texcoord.x;
        SmaaDetectVerticalCornerPattern(weights.ba, coords.xyxz, d);
    }

    return weights;
}
)HLSL";

inline constexpr const char* kBlendPS = R"HLSL(
float4 gRtMetrics                  : register(c0); // (1/W, 1/H, W, H)
row_major float4x4 gCurrToPrevClip : register(c3); // inv(currViewProj) * prevViewProj

sampler2D gColorTex : register(s0); // LINEAR + CLAMP
sampler2D gBlendTex : register(s1); // LINEAR + CLAMP
sampler2D gDepthTex : register(s2); // POINT  + CLAMP

void SmaaMovc2(bool2 cond, inout float2 variable, float2 value) {
    [flatten] if (cond.x) variable.x = value.x;
    [flatten] if (cond.y) variable.y = value.y;
}

void SmaaMovc4(bool4 cond, inout float4 variable, float4 value) {
    SmaaMovc2(cond.xy, variable.xy, value.xy);
    SmaaMovc2(cond.zw, variable.zw, value.zw);
}

float2 ComputeReprojVelocity(float2 uv) {
    float depth = tex2Dlod(gDepthTex, float4(uv, 0.0f, 0.0f)).r;
    float4 currClip = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, depth, 1.0f);
    float4 prevClip = mul(currClip, gCurrToPrevClip);
    if (prevClip.w <= 1e-6f) {
        return float2(1.0f, 1.0f);
    }
    float2 prevNdc = prevClip.xy / prevClip.w;
    float2 prevUV  = float2(prevNdc.x * 0.5f + 0.5f, 0.5f - prevNdc.y * 0.5f);
    return uv - prevUV;
}

float4 PSMain(float2 texcoord : TEXCOORD0) : COLOR0 {
    float4 offset = gRtMetrics.xyxy * float4(1.0f, 0.0f, 0.0f, 1.0f) + texcoord.xyxy;

    float4 a;
    a.x  = tex2Dlod(gBlendTex, float4(offset.xy, 0.0f, 0.0f)).a; // Right
    a.y  = tex2Dlod(gBlendTex, float4(offset.zw, 0.0f, 0.0f)).g; // Top
    a.wz = tex2Dlod(gBlendTex, float4(texcoord,  0.0f, 0.0f)).xz; // Bottom / Left

    [branch]
    if (dot(a, float4(1.0f, 1.0f, 1.0f, 1.0f)) < 1e-5f) {
        float4 color = tex2Dlod(gColorTex, float4(texcoord, 0.0f, 0.0f));
        float2 velocity = ComputeReprojVelocity(texcoord);
        color.a = saturate(sqrt(5.0f * length(velocity)));
        return color;
    } else {
        bool h = max(a.x, a.z) > max(a.y, a.w);

        float4 blendingOffset = float4(0.0f, a.y, 0.0f, a.w);
        float2 blendingWeight = a.yw;
        SmaaMovc4(bool4(h, h, h, h), blendingOffset, float4(a.x, 0.0f, a.z, 0.0f));
        SmaaMovc2(bool2(h, h), blendingWeight, a.xz);
        blendingWeight /= dot(blendingWeight, float2(1.0f, 1.0f));

        float4 blendingCoord = blendingOffset * float4(gRtMetrics.xy, -gRtMetrics.xy) + texcoord.xyxy;

        float4 color = blendingWeight.x * tex2Dlod(gColorTex, float4(blendingCoord.xy, 0.0f, 0.0f));
        color       += blendingWeight.y * tex2Dlod(gColorTex, float4(blendingCoord.zw, 0.0f, 0.0f));

        float2 velocity = blendingWeight.x * ComputeReprojVelocity(blendingCoord.xy)
                        + blendingWeight.y * ComputeReprojVelocity(blendingCoord.zw);
        color.a = saturate(sqrt(5.0f * length(velocity)));
        return color;
    }
}
)HLSL";

inline constexpr const char* kReprojectPS = R"HLSL(
float4 gRtMetrics                  : register(c0); // (1/W, 1/H, W, H)
float4 gReprojParams               : register(c2); // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
row_major float4x4 gCurrToPrevClip : register(c3); // inv(currViewProj) * prevViewProj

sampler2D gCurrentTex : register(s0); // SMAA-1x output from kBlendPS (.a = encoded velocity)
sampler2D gHistoryTex : register(s1); // previous frame's kReprojectPS output
sampler2D gDepthTex   : register(s2); // scene depth [0, 1]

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

float4 PSMain(float2 uv : TEXCOORD0) : COLOR0 {
    float4 current = tex2Dlod(gCurrentTex, float4(uv, 0.0f, 0.0f));

    float maxBlend = clamp(gReprojParams.y, 0.0f, 0.5f);
    if (maxBlend <= 1e-4f) {
        return current;
    }

    float depth = tex2Dlod(gDepthTex, float4(uv, 0.0f, 0.0f)).r;
    float4 currClip = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, depth, 1.0f);
    float4 prevClip = mul(currClip, gCurrToPrevClip);

    if (prevClip.w <= 1e-6f) {
        return current;
    }

    float2 prevNdc = prevClip.xy / prevClip.w;
    float2 prevUV  = float2(prevNdc.x * 0.5f + 0.5f, 0.5f - prevNdc.y * 0.5f);

    if (prevUV.x < 0.0f || prevUV.x > 1.0f || prevUV.y < 0.0f || prevUV.y > 1.0f) {
        return current;
    }

    float4 previous = tex2Dlod(gHistoryTex, float4(prevUV, 0.0f, 0.0f));

    // Official SMAA T2x velocity-divergence rejection (SMAA_REPROJECTION_WEIGHT_SCALE = 30.0):
    float weightScale = (gReprojParams.x > 0.0f) ? gReprojParams.x : 30.0f;
    float delta = abs(current.a * current.a - previous.a * previous.a) / 5.0f;
    float weight = maxBlend * saturate(1.0f - sqrt(delta) * weightScale);

    // 3x3 YCoCg color-neighborhood variance + AABB clamping:
    float2 texel = gRtMetrics.xy;
    float3 c00 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2(-texel.x, -texel.y), 0.0f, 0.0f)).rgb);
    float3 c10 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2( 0.0f,    -texel.y), 0.0f, 0.0f)).rgb);
    float3 c20 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2( texel.x, -texel.y), 0.0f, 0.0f)).rgb);
    float3 c01 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2(-texel.x,  0.0f   ), 0.0f, 0.0f)).rgb);
    float3 c11 = RGBToYCoCg(current.rgb);
    float3 c21 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2( texel.x,  0.0f   ), 0.0f, 0.0f)).rgb);
    float3 c02 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2(-texel.x,  texel.y), 0.0f, 0.0f)).rgb);
    float3 c12 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2( 0.0f,     texel.y), 0.0f, 0.0f)).rgb);
    float3 c22 = RGBToYCoCg(tex2Dlod(gCurrentTex, float4(uv + float2( texel.x,  texel.y), 0.0f, 0.0f)).rgb);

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

    float clipDist = length(prevYCoCg - clampedYCoCg);
    weight *= saturate(1.0f - clipDist * 4.0f);

    float3 resolved = lerp(current.rgb, clampedPrev, weight);
    return float4(resolved, current.a);
}
)HLSL";

} // namespace nr::graphics::smaa::d3d9
