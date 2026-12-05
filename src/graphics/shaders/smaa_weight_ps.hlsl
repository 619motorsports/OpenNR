// SMAA Pass 2: Blending Weight Calculation (High Preset, T2x Subsample-Aware)
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0)  : SmaaCB
//   t0 (vk::binding 4)  : gEdgesTex   (output of SmaaEdgePS)
//   t1 (vk::binding 5)  : gAreaTex    (160x560 R8G8_UNORM LUT from smaa_luts.h)
//   t2 (vk::binding 6)  : gSearchTex  (64x16 R8_UNORM LUT from smaa_luts.h)
//   s0 (vk::binding 8)  : gEdgesSamp  (LINEAR + CLAMP — required for bilinear edge search!)
//   s1 (vk::binding 9)  : gAreaSamp   (LINEAR + CLAMP)
//   s2 (vk::binding 10) : gSearchSamp (POINT  + CLAMP)
//
// Output:
//   RGBA8_UNORM blending weights. Target should be cleared to (0,0,0,0) each frame.

[[vk::binding(0, 0)]]
cbuffer SmaaCB : register(b0) {
    float4 gRtMetrics;                  // (1/W, 1/H, W, H)
    float4 gSubsampleIndices;           // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
    float4 gReprojParams;               // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
    row_major float4x4 gCurrToPrevClip; // inv(currViewProj) * prevViewProj
};

[[vk::binding(4, 0)]] Texture2D    gEdgesTex   : register(t0);
[[vk::binding(5, 0)]] Texture2D    gAreaTex    : register(t1);
[[vk::binding(6, 0)]] Texture2D    gSearchTex  : register(t2);

[[vk::binding(8, 0)]]  SamplerState gEdgesSamp  : register(s0);
[[vk::binding(9, 0)]]  SamplerState gAreaSamp   : register(s1);
[[vk::binding(10, 0)]] SamplerState gSearchSamp : register(s2);

// SMAA High Preset constants
static const int   SMAA_MAX_SEARCH_STEPS          = 16;
static const int   SMAA_MAX_SEARCH_STEPS_DIAG     = 8;
static const float SMAA_CORNER_ROUNDING_NORM      = 0.25f; // 25 / 100
static const float SMAA_AREATEX_MAX_DISTANCE      = 16.0f;
static const float SMAA_AREATEX_MAX_DISTANCE_DIAG = 20.0f;
static const float2 SMAA_AREATEX_PIXEL_SIZE       = float2(1.0f / 160.0f, 1.0f / 560.0f);
static const float SMAA_AREATEX_SUBTEX_SIZE       = 1.0f / 7.0f;
static const float2 SMAA_SEARCHTEX_SIZE           = float2(66.0f, 33.0f);
static const float2 SMAA_SEARCHTEX_PACKED_SIZE    = float2(64.0f, 16.0f);

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

void SmaaMovc2(bool2 cond, inout float2 variable, float2 value) {
    [flatten] if (cond.x) variable.x = value.x;
    [flatten] if (cond.y) variable.y = value.y;
}

// ---------------------------------------------------------------------------
// Diagonal Search Functions
// ---------------------------------------------------------------------------

float2 SmaaDecodeDiagBilinearAccess2(float2 e) {
    e.r = e.r * abs(5.0f * e.r - 5.0f * 0.75f);
    return round(e);
}

float4 SmaaDecodeDiagBilinearAccess4(float4 e) {
    e.rb = e.rb * abs(5.0f * e.rb - 5.0f * 0.75f);
    return round(e);
}

float2 SmaaSearchDiag1(float2 texcoord, float2 dir, out float2 e) {
    float4 coord = float4(texcoord, -1.0f, 1.0f);
    float3 t = float3(gRtMetrics.xy, 1.0f);
    e = float2(0.0f, 0.0f);
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9f) {
        coord.xyz = mad(t, float3(dir, 1.0f), coord.xyz);
        e = gEdgesTex.SampleLevel(gEdgesSamp, coord.xy, 0.0f).rg;
        coord.w = dot(e, float2(0.5f, 0.5f));
    }
    return coord.zw;
}

float2 SmaaSearchDiag2(float2 texcoord, float2 dir, out float2 e) {
    float4 coord = float4(texcoord, -1.0f, 1.0f);
    coord.x += 0.25f * gRtMetrics.x;
    float3 t = float3(gRtMetrics.xy, 1.0f);
    e = float2(0.0f, 0.0f);
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9f) {
        coord.xyz = mad(t, float3(dir, 1.0f), coord.xyz);
        e = gEdgesTex.SampleLevel(gEdgesSamp, coord.xy, 0.0f).rg;
        e = SmaaDecodeDiagBilinearAccess2(e);
        coord.w = dot(e, float2(0.5f, 0.5f));
    }
    return coord.zw;
}

float2 SmaaAreaDiag(float2 dist, float2 e, float offset) {
    float2 texcoord = mad(float2(SMAA_AREATEX_MAX_DISTANCE_DIAG, SMAA_AREATEX_MAX_DISTANCE_DIAG), e, dist);
    texcoord = mad(SMAA_AREATEX_PIXEL_SIZE, texcoord, 0.5f * SMAA_AREATEX_PIXEL_SIZE);
    texcoord.x += 0.5f;
    texcoord.y += SMAA_AREATEX_SUBTEX_SIZE * offset;
    return gAreaTex.SampleLevel(gAreaSamp, texcoord, 0.0f).rg;
}

float2 SmaaCalculateDiagWeights(float2 texcoord, float2 e, float4 subsampleIndices) {
    float2 weights = float2(0.0f, 0.0f);

    float4 d;
    float2 end;
    if (e.r > 0.0f) {
        d.xz = SmaaSearchDiag1(texcoord, float2(-1.0f, 1.0f), end);
        d.x += float(end.y > 0.9f);
    } else {
        d.xz = float2(0.0f, 0.0f);
    }
    d.yw = SmaaSearchDiag1(texcoord, float2(1.0f, -1.0f), end);

    [branch]
    if (d.x + d.y > 2.0f) {
        float4 coords = mad(float4(-d.x + 0.25f, d.x, d.y, -d.y - 0.25f), gRtMetrics.xyxy, texcoord.xyxy);
        float4 c;
        c.xy = gEdgesTex.SampleLevel(gEdgesSamp, coords.xy, 0.0f, int2(-1, 0)).rg;
        c.zw = gEdgesTex.SampleLevel(gEdgesSamp, coords.zw, 0.0f, int2( 1, 0)).rg;
        c.yxwz = SmaaDecodeDiagBilinearAccess4(c.xyzw);

        float2 cc = mad(float2(2.0f, 2.0f), c.xz, c.yw);
        SmaaMovc2(bool2(step(0.9f, d.zw)), cc, float2(0.0f, 0.0f));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.z);
    }

    d.xz = SmaaSearchDiag2(texcoord, float2(-1.0f, -1.0f), end);
    if (gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f, int2(1, 0)).r > 0.0f) {
        d.yw = SmaaSearchDiag2(texcoord, float2(1.0f, 1.0f), end);
        d.y += float(end.y > 0.9f);
    } else {
        d.yw = float2(0.0f, 0.0f);
    }

    [branch]
    if (d.x + d.y > 2.0f) {
        float4 coords = mad(float4(-d.x, -d.x, d.y, d.y), gRtMetrics.xyxy, texcoord.xyxy);
        float4 c;
        c.x  = gEdgesTex.SampleLevel(gEdgesSamp, coords.xy, 0.0f, int2(-1,  0)).g;
        c.y  = gEdgesTex.SampleLevel(gEdgesSamp, coords.xy, 0.0f, int2( 0, -1)).r;
        c.zw = gEdgesTex.SampleLevel(gEdgesSamp, coords.zw, 0.0f, int2( 1,  0)).gr;
        float2 cc = mad(float2(2.0f, 2.0f), c.xz, c.yw);

        SmaaMovc2(bool2(step(0.9f, d.zw)), cc, float2(0.0f, 0.0f));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.w).gr;
    }

    return weights;
}

// ---------------------------------------------------------------------------
// Horizontal / Vertical Search Functions
// ---------------------------------------------------------------------------

float SmaaSearchLength(float2 e, float offset) {
    float2 scale = SMAA_SEARCHTEX_SIZE * float2(0.5f, -1.0f);
    float2 bias  = SMAA_SEARCHTEX_SIZE * float2(offset, 1.0f);

    scale += float2(-1.0f,  1.0f);
    bias  += float2( 0.5f, -0.5f);

    scale *= 1.0f / SMAA_SEARCHTEX_PACKED_SIZE;
    bias  *= 1.0f / SMAA_SEARCHTEX_PACKED_SIZE;

    return gSearchTex.SampleLevel(gSearchSamp, mad(scale, e, bias), 0.0f).r;
}

float SmaaSearchXLeft(float2 texcoord, float end) {
    float2 e = float2(0.0f, 1.0f);
    while (texcoord.x > end && e.g > 0.8281f && e.r == 0.0f) {
        e = gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f).rg;
        texcoord = mad(-float2(2.0f, 0.0f), gRtMetrics.xy, texcoord);
    }
    float offset = mad(-(255.0f / 127.0f), SmaaSearchLength(e, 0.0f), 3.25f);
    return mad(gRtMetrics.x, offset, texcoord.x);
}

float SmaaSearchXRight(float2 texcoord, float end) {
    float2 e = float2(0.0f, 1.0f);
    while (texcoord.x < end && e.g > 0.8281f && e.r == 0.0f) {
        e = gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f).rg;
        texcoord = mad(float2(2.0f, 0.0f), gRtMetrics.xy, texcoord);
    }
    float offset = mad(-(255.0f / 127.0f), SmaaSearchLength(e, 0.5f), 3.25f);
    return mad(-gRtMetrics.x, offset, texcoord.x);
}

float SmaaSearchYUp(float2 texcoord, float end) {
    float2 e = float2(1.0f, 0.0f);
    while (texcoord.y > end && e.r > 0.8281f && e.g == 0.0f) {
        e = gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f).rg;
        texcoord = mad(-float2(0.0f, 2.0f), gRtMetrics.xy, texcoord);
    }
    float offset = mad(-(255.0f / 127.0f), SmaaSearchLength(e.gr, 0.0f), 3.25f);
    return mad(gRtMetrics.y, offset, texcoord.y);
}

float SmaaSearchYDown(float2 texcoord, float end) {
    float2 e = float2(1.0f, 0.0f);
    while (texcoord.y < end && e.r > 0.8281f && e.g == 0.0f) {
        e = gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f).rg;
        texcoord = mad(float2(0.0f, 2.0f), gRtMetrics.xy, texcoord);
    }
    float offset = mad(-(255.0f / 127.0f), SmaaSearchLength(e.gr, 0.5f), 3.25f);
    return mad(-gRtMetrics.y, offset, texcoord.y);
}

float2 SmaaArea(float2 dist, float e1, float e2, float offset) {
    float2 texcoord = mad(float2(SMAA_AREATEX_MAX_DISTANCE, SMAA_AREATEX_MAX_DISTANCE), round(4.0f * float2(e1, e2)), dist);
    texcoord = mad(SMAA_AREATEX_PIXEL_SIZE, texcoord, 0.5f * SMAA_AREATEX_PIXEL_SIZE);
    texcoord.y = mad(SMAA_AREATEX_SUBTEX_SIZE, offset, texcoord.y);
    return gAreaTex.SampleLevel(gAreaSamp, texcoord, 0.0f).rg;
}

// ---------------------------------------------------------------------------
// Corner Detection
// ---------------------------------------------------------------------------

void SmaaDetectHorizontalCornerPattern(inout float2 weights, float4 texcoord, float2 d) {
    float2 leftRight = step(d.xy, d.yx);
    float2 rounding = (1.0f - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    float2 factor = float2(1.0f, 1.0f);
    factor.x -= rounding.x * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.xy, 0.0f, int2(0,  1)).r;
    factor.x -= rounding.y * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.zw, 0.0f, int2(1,  1)).r;
    factor.y -= rounding.x * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.xy, 0.0f, int2(0, -2)).r;
    factor.y -= rounding.y * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.zw, 0.0f, int2(1, -2)).r;

    weights *= saturate(factor);
}

void SmaaDetectVerticalCornerPattern(inout float2 weights, float4 texcoord, float2 d) {
    float2 leftRight = step(d.xy, d.yx);
    float2 rounding = (1.0f - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    float2 factor = float2(1.0f, 1.0f);
    factor.x -= rounding.x * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.xy, 0.0f, int2( 1, 0)).g;
    factor.x -= rounding.y * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.zw, 0.0f, int2( 1, 1)).g;
    factor.y -= rounding.x * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.xy, 0.0f, int2(-2, 0)).g;
    factor.y -= rounding.y * gEdgesTex.SampleLevel(gEdgesSamp, texcoord.zw, 0.0f, int2(-2, 1)).g;

    weights *= saturate(factor);
}

float4 PSMain(PSInput input) : SV_Target0 {
    float2 texcoord = input.uv;
    float2 pixcoord = texcoord * gRtMetrics.zw;

    float4 offset0 = mad(gRtMetrics.xyxy, float4(-0.25f, -0.125f,  1.25f, -0.125f), texcoord.xyxy);
    float4 offset1 = mad(gRtMetrics.xyxy, float4(-0.125f, -0.25f, -0.125f,  1.25f), texcoord.xyxy);
    float4 offset2 = mad(gRtMetrics.xxyy,
                         float4(-2.0f, 2.0f, -2.0f, 2.0f) * float(SMAA_MAX_SEARCH_STEPS),
                         float4(offset0.xz, offset1.yw));

    float4 weights = float4(0.0f, 0.0f, 0.0f, 0.0f);
    float2 e = gEdgesTex.SampleLevel(gEdgesSamp, texcoord, 0.0f).rg;

    [branch]
    if (e.g > 0.0f) { // Edge at north
        weights.rg = SmaaCalculateDiagWeights(texcoord, e, gSubsampleIndices);

        [branch]
        if (weights.r == -weights.g) { // No diagonal found -> horizontal processing
            float2 d;
            float3 coords;
            coords.x = SmaaSearchXLeft(offset0.xy, offset2.x);
            coords.y = offset1.y;
            d.x = coords.x;

            float e1 = gEdgesTex.SampleLevel(gEdgesSamp, coords.xy, 0.0f).r;

            coords.z = SmaaSearchXRight(offset0.zw, offset2.y);
            d.y = coords.z;

            d = abs(round(mad(gRtMetrics.zz, d, -pixcoord.xx)));
            float2 sqrt_d = sqrt(d);

            float e2 = gEdgesTex.SampleLevel(gEdgesSamp, coords.zy, 0.0f, int2(1, 0)).r;

            weights.rg = SmaaArea(sqrt_d, e1, e2, gSubsampleIndices.y);

            coords.y = texcoord.y;
            SmaaDetectHorizontalCornerPattern(weights.rg, coords.xyzy, d);
        } else {
            e.r = 0.0f; // Skip vertical processing
        }
    }

    [branch]
    if (e.r > 0.0f) { // Edge at west
        float2 d;
        float3 coords;
        coords.y = SmaaSearchYUp(offset1.xy, offset2.z);
        coords.x = offset0.x;
        d.x = coords.y;

        float e1 = gEdgesTex.SampleLevel(gEdgesSamp, coords.xy, 0.0f).g;

        coords.z = SmaaSearchYDown(offset1.zw, offset2.w);
        d.y = coords.z;

        d = abs(round(mad(gRtMetrics.ww, d, -pixcoord.yy)));
        float2 sqrt_d = sqrt(d);

        float e2 = gEdgesTex.SampleLevel(gEdgesSamp, coords.xz, 0.0f, int2(0, 1)).g;

        weights.ba = SmaaArea(sqrt_d, e1, e2, gSubsampleIndices.x);

        coords.x = texcoord.x;
        SmaaDetectVerticalCornerPattern(weights.ba, coords.xyxz, d);
    }

    return weights;
}
