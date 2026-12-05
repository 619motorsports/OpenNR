// SMAA Pass 1: Color Edge Detection (High Preset)
// Paired with fullscreen_vs.hlsl (FullscreenVS).
//
// Unified Single-Set Binding Layout (matches common.hlsli / DX12 root sig / Vulkan set 0):
//   b0 (vk::binding 0) : SmaaCB
//   t0 (vk::binding 4) : gColorTex (gamma-encoded scene color, non-sRGB view)
//   s0 (vk::binding 8) : gLinearClampSamp (linear-clamp or point-clamp sampler)
//
// Output:
//   RG edge mask (R = left edge, G = top edge). Target MUST be cleared to (0,0,0,0) each frame
//   because pixels without edges are discarded.

[[vk::binding(0, 0)]]
cbuffer SmaaCB : register(b0) {
    float4 gRtMetrics;                  // (1/W, 1/H, W, H)
    float4 gSubsampleIndices;           // T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0); 1x: (0,0,0,0)
    float4 gReprojParams;               // x = weightScale (30), y = maxBlend (0.5), z = clampGamma (1.25), w = 0
    row_major float4x4 gCurrToPrevClip; // inv(currViewProj) * prevViewProj
};

[[vk::binding(4, 0)]] Texture2D    gColorTex        : register(t0);
[[vk::binding(8, 0)]] SamplerState gLinearClampSamp : register(s0);

// SMAA High Preset constants
static const float SMAA_THRESHOLD = 0.1f;
static const float SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR = 2.0f;

struct PSInput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float4 PSMain(PSInput input) : SV_Target0 {
    float2 texcoord = input.uv;
    float4 offset0 = mad(gRtMetrics.xyxy, float4(-1.0f, 0.0f, 0.0f, -1.0f), texcoord.xyxy);
    float4 offset1 = mad(gRtMetrics.xyxy, float4( 1.0f, 0.0f, 0.0f,  1.0f), texcoord.xyxy);
    float4 offset2 = mad(gRtMetrics.xyxy, float4(-2.0f, 0.0f, 0.0f, -2.0f), texcoord.xyxy);

    float2 threshold = float2(SMAA_THRESHOLD, SMAA_THRESHOLD);

    // Calculate color deltas against left and top neighbors:
    float4 delta;
    float3 C = gColorTex.SampleLevel(gLinearClampSamp, texcoord, 0.0f).rgb;

    float3 Cleft = gColorTex.SampleLevel(gLinearClampSamp, offset0.xy, 0.0f).rgb;
    float3 t = abs(C - Cleft);
    delta.x = max(max(t.r, t.g), t.b);

    float3 Ctop = gColorTex.SampleLevel(gLinearClampSamp, offset0.zw, 0.0f).rgb;
    t = abs(C - Ctop);
    delta.y = max(max(t.r, t.g), t.b);

    float2 edges = step(threshold, delta.xy);

    // Discard if there is no edge:
    if (dot(edges, float2(1.0f, 1.0f)) == 0.0f) {
        discard;
    }

    // Calculate right and bottom deltas:
    float3 Cright = gColorTex.SampleLevel(gLinearClampSamp, offset1.xy, 0.0f).rgb;
    t = abs(C - Cright);
    delta.z = max(max(t.r, t.g), t.b);

    float3 Cbottom = gColorTex.SampleLevel(gLinearClampSamp, offset1.zw, 0.0f).rgb;
    t = abs(C - Cbottom);
    delta.w = max(max(t.r, t.g), t.b);

    float2 maxDelta = max(delta.xy, delta.zw);

    // Calculate left-left and top-top deltas:
    float3 Cleftleft = gColorTex.SampleLevel(gLinearClampSamp, offset2.xy, 0.0f).rgb;
    t = abs(C - Cleftleft);
    delta.z = max(max(t.r, t.g), t.b);

    float3 Ctoptop = gColorTex.SampleLevel(gLinearClampSamp, offset2.zw, 0.0f).rgb;
    t = abs(C - Ctoptop);
    delta.w = max(max(t.r, t.g), t.b);

    maxDelta = max(maxDelta.xy, delta.zw);
    float finalDelta = max(maxDelta.x, maxDelta.y);

    // Local contrast adaptation:
    edges.xy *= step(finalDelta, SMAA_LOCAL_CONTRAST_ADAPTATION_FACTOR * delta.xy);

    return float4(edges, 0.0f, 1.0f);
}
