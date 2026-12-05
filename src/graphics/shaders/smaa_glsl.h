#pragma once
// SMAA T2x + Reprojection (Moving) GLSL 330 Core Shader Suite for OpenGL (rend_ogl.dll).
// Matches the SM 6.0 HLSL shaders (smaa_edge_ps.hlsl, smaa_weight_ps.hlsl,
// smaa_blend_ps.hlsl, smaa_reproject_ps.hlsl) with OpenGL bottom-left texture origin
// and [-1, 1] NDC depth convention.
//
// Integration notes for OpenGL backend:
//   - Upload AreaTex (160x560 GL_RG8, LINEAR + CLAMP_TO_EDGE) and SearchTex (64x16 GL_R8,
//     NEAREST + CLAMP_TO_EDGE) from src/graphics/smaa_luts.h WITHOUT vertical flip
//     (GL_UNPACK_ALIGNMENT = 1).
//   - Clear Edges FBO and Weights FBO to (0, 0, 0, 0) every frame before Pass 1 and Pass 2.
//   - T2x projection jitter: because OpenGL's texture origin is bottom-left (mirrored Y
//     relative to D3D), flip the Y sign of the T2x subpixel jitter offsets:
//       frame 0 (subsampleIndices = (1,1,1,0)): jitter = (+0.25, +0.25) / (W, H) * 2 in NDC
//       frame 1 (subsampleIndices = (2,2,2,0)): jitter = (-0.25, -0.25) / (W, H) * 2 in NDC
//   - Matrix upload: uCurrToPrevClip = inv(currViewProj) * prevViewProj.
//     Upload row-major C++ float[16] with glUniformMatrix4fv(loc, 1, GL_FALSE, ptr) so that
//     GLSL `uCurrToPrevClip * currClip` matches HLSL `mul(currClip, gCurrToPrevClip)`.
//   - Pass 3 & 4 store encoded velocity magnitude sqrt(5 * |v|) in alpha for next frame's
//     velocity-divergence rejection. Blit RGB to the default framebuffer (or ignore alpha).

namespace nr::graphics::smaa::glsl {

inline constexpr const char* kFullscreenVS = R"GLSL(#version 330 core
out vec2 vTexCoord;

void main() {
    vec2 uv = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
    gl_Position = vec4(uv * 2.0 - 1.0, 0.0, 1.0);
    vTexCoord = uv;
}
)GLSL";

inline constexpr const char* kEdgePS = R"GLSL(#version 330 core
in vec2 vTexCoord;
out vec4 oEdges;

uniform vec4 uRtMetrics; // (1/W, 1/H, W, H)
uniform sampler2D uColorTex;

const float SMAA_THRESHOLD = 0.1;
const float SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR = 2.0;

void main() {
    vec2 texcoord = vTexCoord;
    vec4 offset0 = uRtMetrics.xyxy * vec4(-1.0, 0.0, 0.0, -1.0) + texcoord.xyxy;
    vec4 offset1 = uRtMetrics.xyxy * vec4( 1.0, 0.0, 0.0,  1.0) + texcoord.xyxy;
    vec4 offset2 = uRtMetrics.xyxy * vec4(-2.0, 0.0, 0.0, -2.0) + texcoord.xyxy;

    vec2 threshold = vec2(SMAA_THRESHOLD);

    vec4 delta;
    vec3 C = textureLod(uColorTex, texcoord, 0.0).rgb;

    vec3 Cleft = textureLod(uColorTex, offset0.xy, 0.0).rgb;
    vec3 t = abs(C - Cleft);
    delta.x = max(max(t.r, t.g), t.b);

    vec3 Ctop = textureLod(uColorTex, offset0.zw, 0.0).rgb;
    t = abs(C - Ctop);
    delta.y = max(max(t.r, t.g), t.b);

    vec2 edges = step(threshold, delta.xy);
    if (dot(edges, vec2(1.0)) == 0.0) {
        discard;
    }

    vec3 Cright = textureLod(uColorTex, offset1.xy, 0.0).rgb;
    t = abs(C - Cright);
    delta.z = max(max(t.r, t.g), t.b);

    vec3 Cbottom = textureLod(uColorTex, offset1.zw, 0.0).rgb;
    t = abs(C - Cbottom);
    delta.w = max(max(t.r, t.g), t.b);

    vec2 maxDelta = max(delta.xy, delta.zw);

    vec3 Cleftleft = textureLod(uColorTex, offset2.xy, 0.0).rgb;
    t = abs(C - Cleftleft);
    delta.z = max(max(t.r, t.g), t.b);

    vec3 Ctoptop = textureLod(uColorTex, offset2.zw, 0.0).rgb;
    t = abs(C - Ctoptop);
    delta.w = max(max(t.r, t.g), t.b);

    maxDelta = max(maxDelta.xy, delta.zw);
    float finalDelta = max(maxDelta.x, maxDelta.y);

    edges.xy *= step(finalDelta, SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR * delta.xy);
    oEdges = vec4(edges, 0.0, 1.0);
}
)GLSL";

inline constexpr const char* kWeightPS = R"GLSL(#version 330 core
in vec2 vTexCoord;
out vec4 oWeights;

uniform vec4 uRtMetrics;        // (1/W, 1/H, W, H)
uniform vec4 uSubsampleIndices; // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
uniform sampler2D uEdgesTex;    // LINEAR + CLAMP_TO_EDGE
uniform sampler2D uAreaTex;     // 160x560 RG8, LINEAR + CLAMP_TO_EDGE
uniform sampler2D uSearchTex;   // 64x16 R8, NEAREST + CLAMP_TO_EDGE

const int   SMAA_MAX_SEARCH_STEPS          = 16;
const int   SMAA_MAX_SEARCH_STEPS_DIAG     = 8;
const float SMAA_CORNER_ROUNDING_NORM      = 0.25;
const float SMAA_AREATEX_MAX_DISTANCE      = 16.0;
const float SMAA_AREATEX_MAX_DISTANCE_DIAG = 20.0;
const vec2  SMAA_AREATEX_PIXEL_SIZE        = vec2(1.0 / 160.0, 1.0 / 560.0);
const float SMAA_AREATEX_SUBTEX_SIZE       = 1.0 / 7.0;
const vec2  SMAA_SEARCHTEX_SIZE            = vec2(66.0, 33.0);
const vec2  SMAA_SEARCHTEX_PACKED_SIZE     = vec2(64.0, 16.0);

void SmaaMovc2(bvec2 cond, inout vec2 variable, vec2 value) {
    if (cond.x) variable.x = value.x;
    if (cond.y) variable.y = value.y;
}

vec2 SmaaDecodeDiagBilinearAccess2(vec2 e) {
    e.r = e.r * abs(5.0 * e.r - 5.0 * 0.75);
    return round(e);
}

vec4 SmaaDecodeDiagBilinearAccess4(vec4 e) {
    e.rb = e.rb * abs(5.0 * e.rb - 5.0 * 0.75);
    return round(e);
}

vec2 SmaaSearchDiag1(vec2 texcoord, vec2 dir, out vec2 e) {
    vec4 coord = vec4(texcoord, -1.0, 1.0);
    vec3 t = vec3(uRtMetrics.xy, 1.0);
    e = vec2(0.0);
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9) {
        coord.xyz = t * vec3(dir, 1.0) + coord.xyz;
        e = textureLod(uEdgesTex, coord.xy, 0.0).rg;
        coord.w = dot(e, vec2(0.5));
    }
    return coord.zw;
}

vec2 SmaaSearchDiag2(vec2 texcoord, vec2 dir, out vec2 e) {
    vec4 coord = vec4(texcoord, -1.0, 1.0);
    coord.x += 0.25 * uRtMetrics.x;
    vec3 t = vec3(uRtMetrics.xy, 1.0);
    e = vec2(0.0);
    while (coord.z < float(SMAA_MAX_SEARCH_STEPS_DIAG - 1) && coord.w > 0.9) {
        coord.xyz = t * vec3(dir, 1.0) + coord.xyz;
        e = textureLod(uEdgesTex, coord.xy, 0.0).rg;
        e = SmaaDecodeDiagBilinearAccess2(e);
        coord.w = dot(e, vec2(0.5));
    }
    return coord.zw;
}

vec2 SmaaAreaDiag(vec2 dist, vec2 e, float offset) {
    vec2 texcoord = vec2(SMAA_AREATEX_MAX_DISTANCE_DIAG) * e + dist;
    texcoord = SMAA_AREATEX_PIXEL_SIZE * texcoord + 0.5 * SMAA_AREATEX_PIXEL_SIZE;
    texcoord.x += 0.5;
    texcoord.y += SMAA_AREATEX_SUBTEX_SIZE * offset;
    return textureLod(uAreaTex, texcoord, 0.0).rg;
}

vec2 SmaaCalculateDiagWeights(vec2 texcoord, vec2 e, vec4 subsampleIndices) {
    vec2 weights = vec2(0.0);

    vec4 d;
    vec2 end;
    if (e.r > 0.0) {
        d.xz = SmaaSearchDiag1(texcoord, vec2(-1.0, 1.0), end);
        d.x += float(end.y > 0.9);
    } else {
        d.xz = vec2(0.0);
    }
    d.yw = SmaaSearchDiag1(texcoord, vec2(1.0, -1.0), end);

    if (d.x + d.y > 2.0) {
        vec4 coords = vec4(-d.x + 0.25, d.x, d.y, -d.y - 0.25) * uRtMetrics.xyxy + texcoord.xyxy;
        vec4 c;
        c.xy = textureLodOffset(uEdgesTex, coords.xy, 0.0, ivec2(-1, 0)).rg;
        c.zw = textureLodOffset(uEdgesTex, coords.zw, 0.0, ivec2( 1, 0)).rg;
        c.yxwz = SmaaDecodeDiagBilinearAccess4(c.xyzw);

        vec2 cc = vec2(2.0) * c.xz + c.yw;
        SmaaMovc2(bvec2(step(0.9, d.zw)), cc, vec2(0.0));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.z);
    }

    d.xz = SmaaSearchDiag2(texcoord, vec2(-1.0, -1.0), end);
    if (textureLodOffset(uEdgesTex, texcoord, 0.0, ivec2(1, 0)).r > 0.0) {
        d.yw = SmaaSearchDiag2(texcoord, vec2(1.0, 1.0), end);
        d.y += float(end.y > 0.9);
    } else {
        d.yw = vec2(0.0);
    }

    if (d.x + d.y > 2.0) {
        vec4 coords = vec4(-d.x, -d.x, d.y, d.y) * uRtMetrics.xyxy + texcoord.xyxy;
        vec4 c;
        c.x  = textureLodOffset(uEdgesTex, coords.xy, 0.0, ivec2(-1,  0)).g;
        c.y  = textureLodOffset(uEdgesTex, coords.xy, 0.0, ivec2( 0, -1)).r;
        c.zw = textureLodOffset(uEdgesTex, coords.zw, 0.0, ivec2( 1,  0)).gr;
        vec2 cc = vec2(2.0) * c.xz + c.yw;

        SmaaMovc2(bvec2(step(0.9, d.zw)), cc, vec2(0.0));
        weights += SmaaAreaDiag(d.xy, cc, subsampleIndices.w).gr;
    }

    return weights;
}

float SmaaSearchLength(vec2 e, float offset) {
    vec2 scale = SMAA_SEARCHTEX_SIZE * vec2(0.5, -1.0);
    vec2 bias  = SMAA_SEARCHTEX_SIZE * vec2(offset, 1.0);

    scale += vec2(-1.0,  1.0);
    bias  += vec2( 0.5, -0.5);

    scale *= 1.0 / SMAA_SEARCHTEX_PACKED_SIZE;
    bias  *= 1.0 / SMAA_SEARCHTEX_PACKED_SIZE;

    return textureLod(uSearchTex, scale * e + bias, 0.0).r;
}

float SmaaSearchXLeft(vec2 texcoord, float end) {
    vec2 e = vec2(0.0, 1.0);
    while (texcoord.x > end && e.g > 0.8281 && e.r == 0.0) {
        e = textureLod(uEdgesTex, texcoord, 0.0).rg;
        texcoord = -vec2(2.0, 0.0) * uRtMetrics.xy + texcoord;
    }
    float offset = -(255.0 / 127.0) * SmaaSearchLength(e, 0.0) + 3.25;
    return uRtMetrics.x * offset + texcoord.x;
}

float SmaaSearchXRight(vec2 texcoord, float end) {
    vec2 e = vec2(0.0, 1.0);
    while (texcoord.x < end && e.g > 0.8281 && e.r == 0.0) {
        e = textureLod(uEdgesTex, texcoord, 0.0).rg;
        texcoord = vec2(2.0, 0.0) * uRtMetrics.xy + texcoord;
    }
    float offset = -(255.0 / 127.0) * SmaaSearchLength(e, 0.5) + 3.25;
    return -uRtMetrics.x * offset + texcoord.x;
}

float SmaaSearchYUp(vec2 texcoord, float end) {
    vec2 e = vec2(1.0, 0.0);
    while (texcoord.y > end && e.r > 0.8281 && e.g == 0.0) {
        e = textureLod(uEdgesTex, texcoord, 0.0).rg;
        texcoord = -vec2(0.0, 2.0) * uRtMetrics.xy + texcoord;
    }
    float offset = -(255.0 / 127.0) * SmaaSearchLength(e.gr, 0.0) + 3.25;
    return uRtMetrics.y * offset + texcoord.y;
}

float SmaaSearchYDown(vec2 texcoord, float end) {
    vec2 e = vec2(1.0, 0.0);
    while (texcoord.y < end && e.r > 0.8281 && e.g == 0.0) {
        e = textureLod(uEdgesTex, texcoord, 0.0).rg;
        texcoord = vec2(0.0, 2.0) * uRtMetrics.xy + texcoord;
    }
    float offset = -(255.0 / 127.0) * SmaaSearchLength(e.gr, 0.5) + 3.25;
    return -uRtMetrics.y * offset + texcoord.y;
}

vec2 SmaaArea(vec2 dist, float e1, float e2, float offset) {
    vec2 texcoord = vec2(SMAA_AREATEX_MAX_DISTANCE) * round(4.0 * vec2(e1, e2)) + dist;
    texcoord = SMAA_AREATEX_PIXEL_SIZE * texcoord + 0.5 * SMAA_AREATEX_PIXEL_SIZE;
    texcoord.y = SMAA_AREATEX_SUBTEX_SIZE * offset + texcoord.y;
    return textureLod(uAreaTex, texcoord, 0.0).rg;
}

void SmaaDetectHorizontalCornerPattern(inout vec2 weights, vec4 texcoord, vec2 d) {
    vec2 leftRight = step(d.xy, d.yx);
    vec2 rounding = (1.0 - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    vec2 factor = vec2(1.0);
    factor.x -= rounding.x * textureLodOffset(uEdgesTex, texcoord.xy, 0.0, ivec2(0,  1)).r;
    factor.x -= rounding.y * textureLodOffset(uEdgesTex, texcoord.zw, 0.0, ivec2(1,  1)).r;
    factor.y -= rounding.x * textureLodOffset(uEdgesTex, texcoord.xy, 0.0, ivec2(0, -2)).r;
    factor.y -= rounding.y * textureLodOffset(uEdgesTex, texcoord.zw, 0.0, ivec2(1, -2)).r;

    weights *= clamp(factor, 0.0, 1.0);
}

void SmaaDetectVerticalCornerPattern(inout vec2 weights, vec4 texcoord, vec2 d) {
    vec2 leftRight = step(d.xy, d.yx);
    vec2 rounding = (1.0 - SMAA_CORNER_ROUNDING_NORM) * leftRight;
    rounding /= (leftRight.x + leftRight.y);

    vec2 factor = vec2(1.0);
    factor.x -= rounding.x * textureLodOffset(uEdgesTex, texcoord.xy, 0.0, ivec2( 1, 0)).g;
    factor.x -= rounding.y * textureLodOffset(uEdgesTex, texcoord.zw, 0.0, ivec2( 1, 1)).g;
    factor.y -= rounding.x * textureLodOffset(uEdgesTex, texcoord.xy, 0.0, ivec2(-2, 0)).g;
    factor.y -= rounding.y * textureLodOffset(uEdgesTex, texcoord.zw, 0.0, ivec2(-2, 1)).g;

    weights *= clamp(factor, 0.0, 1.0);
}

void main() {
    vec2 texcoord = vTexCoord;
    vec2 pixcoord = texcoord * uRtMetrics.zw;

    vec4 offset0 = uRtMetrics.xyxy * vec4(-0.25, -0.125,  1.25, -0.125) + texcoord.xyxy;
    vec4 offset1 = uRtMetrics.xyxy * vec4(-0.125, -0.25, -0.125,  1.25) + texcoord.xyxy;
    vec4 offset2 = uRtMetrics.xxyy * (vec4(-2.0, 2.0, -2.0, 2.0) * float(SMAA_MAX_SEARCH_STEPS))
                 + vec4(offset0.xz, offset1.yw);

    vec4 weights = vec4(0.0);
    vec2 e = textureLod(uEdgesTex, texcoord, 0.0).rg;

    if (e.g > 0.0) {
        weights.rg = SmaaCalculateDiagWeights(texcoord, e, uSubsampleIndices);
        if (weights.r == -weights.g) {
            vec2 d;
            vec3 coords;
            coords.x = SmaaSearchXLeft(offset0.xy, offset2.x);
            coords.y = offset1.y;
            d.x = coords.x;

            float e1 = textureLod(uEdgesTex, coords.xy, 0.0).r;

            coords.z = SmaaSearchXRight(offset0.zw, offset2.y);
            d.y = coords.z;

            d = abs(round(uRtMetrics.zz * d - pixcoord.xx));
            vec2 sqrt_d = sqrt(d);

            float e2 = textureLodOffset(uEdgesTex, coords.zy, 0.0, ivec2(1, 0)).r;

            weights.rg = SmaaArea(sqrt_d, e1, e2, uSubsampleIndices.y);

            coords.y = texcoord.y;
            SmaaDetectHorizontalCornerPattern(weights.rg, coords.xyzy, d);
        } else {
            e.r = 0.0;
        }
    }

    if (e.r > 0.0) {
        vec2 d;
        vec3 coords;
        coords.y = SmaaSearchYUp(offset1.xy, offset2.z);
        coords.x = offset0.x;
        d.x = coords.y;

        float e1 = textureLod(uEdgesTex, coords.xy, 0.0).g;

        coords.z = SmaaSearchYDown(offset1.zw, offset2.w);
        d.y = coords.z;

        d = abs(round(uRtMetrics.ww * d - pixcoord.yy));
        vec2 sqrt_d = sqrt(d);

        float e2 = textureLodOffset(uEdgesTex, coords.xz, 0.0, ivec2(0, 1)).g;

        weights.ba = SmaaArea(sqrt_d, e1, e2, uSubsampleIndices.x);

        coords.x = texcoord.x;
        SmaaDetectVerticalCornerPattern(weights.ba, coords.xyxz, d);
    }

    oWeights = weights;
}
)GLSL";

inline constexpr const char* kBlendPS = R"GLSL(#version 330 core
in vec2 vTexCoord;
out vec4 oColor;

uniform vec4 uRtMetrics;      // (1/W, 1/H, W, H)
uniform mat4 uCurrToPrevClip; // inv(currViewProj) * prevViewProj
uniform sampler2D uColorTex;  // LINEAR + CLAMP_TO_EDGE
uniform sampler2D uBlendTex;  // LINEAR + CLAMP_TO_EDGE
uniform sampler2D uDepthTex;  // NEAREST + CLAMP_TO_EDGE

void SmaaMovc2(bvec2 cond, inout vec2 variable, vec2 value) {
    if (cond.x) variable.x = value.x;
    if (cond.y) variable.y = value.y;
}

void SmaaMovc4(bvec4 cond, inout vec4 variable, vec4 value) {
    SmaaMovc2(cond.xy, variable.xy, value.xy);
    SmaaMovc2(cond.zw, variable.zw, value.zw);
}

vec2 ComputeReprojVelocity(vec2 uv) {
    float depth = textureLod(uDepthTex, uv, 0.0).r;
    vec4 currClip = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 prevClip = uCurrToPrevClip * currClip;
    if (prevClip.w <= 1e-6) {
        return vec2(1.0);
    }
    vec2 prevNdc = prevClip.xy / prevClip.w;
    vec2 prevUV  = prevNdc * 0.5 + 0.5;
    return uv - prevUV;
}

void main() {
    vec2 texcoord = vTexCoord;
    vec4 offset = uRtMetrics.xyxy * vec4(1.0, 0.0, 0.0, 1.0) + texcoord.xyxy;

    vec4 a;
    a.x  = textureLod(uBlendTex, offset.xy, 0.0).a; // Right
    a.y  = textureLod(uBlendTex, offset.zw, 0.0).g; // Top
    a.wz = textureLod(uBlendTex, texcoord,  0.0).xz; // Bottom / Left

    if (dot(a, vec4(1.0)) < 1e-5) {
        vec4 color = textureLod(uColorTex, texcoord, 0.0);
        vec2 velocity = ComputeReprojVelocity(texcoord);
        color.a = clamp(sqrt(5.0 * length(velocity)), 0.0, 1.0);
        oColor = color;
    } else {
        bool h = max(a.x, a.z) > max(a.y, a.w);

        vec4 blendingOffset = vec4(0.0, a.y, 0.0, a.w);
        vec2 blendingWeight = a.yw;
        SmaaMovc4(bvec4(h), blendingOffset, vec4(a.x, 0.0, a.z, 0.0));
        SmaaMovc2(bvec2(h), blendingWeight, a.xz);
        blendingWeight /= dot(blendingWeight, vec2(1.0));

        vec4 blendingCoord = blendingOffset * vec4(uRtMetrics.xy, -uRtMetrics.xy) + texcoord.xyxy;

        vec4 color = blendingWeight.x * textureLod(uColorTex, blendingCoord.xy, 0.0);
        color     += blendingWeight.y * textureLod(uColorTex, blendingCoord.zw, 0.0);

        vec2 velocity = blendingWeight.x * ComputeReprojVelocity(blendingCoord.xy)
                      + blendingWeight.y * ComputeReprojVelocity(blendingCoord.zw);
        color.a = clamp(sqrt(5.0 * length(velocity)), 0.0, 1.0);
        oColor = color;
    }
}
)GLSL";

inline constexpr const char* kReprojectPS = R"GLSL(#version 330 core
in vec2 vTexCoord;
out vec4 oResolved;

uniform vec4 uRtMetrics;      // (1/W, 1/H, W, H)
uniform vec4 uReprojParams;   // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
uniform mat4 uCurrToPrevClip; // inv(currViewProj) * prevViewProj
uniform sampler2D uCurrentTex; // SMAA-1x output from kBlendPS (.a = encoded velocity)
uniform sampler2D uHistoryTex; // previous frame's kReprojectPS output
uniform sampler2D uDepthTex;   // scene depth [0, 1]

vec3 RGBToYCoCg(vec3 rgb) {
    float y  =  0.25 * rgb.r + 0.50 * rgb.g + 0.25 * rgb.b;
    float co =  0.50 * rgb.r                - 0.50 * rgb.b;
    float cg = -0.25 * rgb.r + 0.50 * rgb.g - 0.25 * rgb.b;
    return vec3(y, co, cg);
}

vec3 YCoCgToRGB(vec3 ycocg) {
    float tmp = ycocg.x - ycocg.z;
    float r   = tmp + ycocg.y;
    float g   = ycocg.x + ycocg.z;
    float b   = tmp - ycocg.y;
    return clamp(vec3(r, g, b), 0.0, 1.0);
}

void main() {
    vec2 uv = vTexCoord;
    vec4 current = textureLod(uCurrentTex, uv, 0.0);

    float maxBlend = clamp(uReprojParams.y, 0.0, 0.5);
    if (maxBlend <= 1e-4) {
        oResolved = current;
        return;
    }

    float depth = textureLod(uDepthTex, uv, 0.0).r;
    vec4 currClip = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 prevClip = uCurrToPrevClip * currClip;

    if (prevClip.w <= 1e-6) {
        oResolved = current;
        return;
    }

    vec2 prevNdc = prevClip.xy / prevClip.w;
    vec2 prevUV  = prevNdc * 0.5 + 0.5;

    if (prevUV.x < 0.0 || prevUV.x > 1.0 || prevUV.y < 0.0 || prevUV.y > 1.0) {
        oResolved = current;
        return;
    }

    vec4 previous = textureLod(uHistoryTex, prevUV, 0.0);

    // Official SMAA T2x velocity-divergence rejection (SMAA_REPROJECTION_WEIGHT_SCALE = 30.0):
    float weightScale = (uReprojParams.x > 0.0) ? uReprojParams.x : 30.0;
    float delta = abs(current.a * current.a - previous.a * previous.a) / 5.0;
    float weight = maxBlend * clamp(1.0 - sqrt(delta) * weightScale, 0.0, 1.0);

    // 3x3 YCoCg color-neighborhood variance + AABB clamping:
    vec2 texel = uRtMetrics.xy;
    vec3 c00 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2(-texel.x, -texel.y), 0.0).rgb);
    vec3 c10 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2( 0.0,     -texel.y), 0.0).rgb);
    vec3 c20 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2( texel.x, -texel.y), 0.0).rgb);
    vec3 c01 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2(-texel.x,  0.0    ), 0.0).rgb);
    vec3 c11 = RGBToYCoCg(current.rgb);
    vec3 c21 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2( texel.x,  0.0    ), 0.0).rgb);
    vec3 c02 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2(-texel.x,  texel.y), 0.0).rgb);
    vec3 c12 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2( 0.0,      texel.y), 0.0).rgb);
    vec3 c22 = RGBToYCoCg(textureLod(uCurrentTex, uv + vec2( texel.x,  texel.y), 0.0).rgb);

    vec3 minC = min(min(min(c00, c10), min(c20, c01)), min(min(c11, c21), min(c02, min(c12, c22))));
    vec3 maxC = max(max(max(c00, c10), max(c20, c01)), max(max(c11, c21), max(c02, max(c12, c22))));

    vec3 m1 = c00 + c10 + c20 + c01 + c11 + c21 + c02 + c12 + c22;
    vec3 m2 = c00 * c00 + c10 * c10 + c20 * c20
            + c01 * c01 + c11 * c11 + c21 * c21
            + c02 * c02 + c12 * c12 + c22 * c22;
    vec3 mean   = m1 * (1.0 / 9.0);
    vec3 stddev = sqrt(max(m2 * (1.0 / 9.0) - mean * mean, vec3(0.0)));

    vec3 clipMin = minC;
    vec3 clipMax = maxC;
    if (uReprojParams.z > 0.0) {
        float gamma = uReprojParams.z;
        clipMin = max(minC, mean - gamma * stddev);
        clipMax = min(maxC, mean + gamma * stddev);
    }

    vec3 prevYCoCg    = RGBToYCoCg(previous.rgb);
    vec3 clampedYCoCg = clamp(prevYCoCg, clipMin, clipMax);
    vec3 clampedPrev  = YCoCgToRGB(clampedYCoCg);

    float clipDist = length(prevYCoCg - clampedYCoCg);
    weight *= clamp(1.0 - clipDist * 4.0, 0.0, 1.0);

    vec3 resolved = mix(current.rgb, clampedPrev, weight);
    oResolved = vec4(resolved, current.a);
}
)GLSL";

} // namespace nr::graphics::smaa::glsl
