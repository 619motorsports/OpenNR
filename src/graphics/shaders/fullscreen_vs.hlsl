// Fullscreen Triangle Vertex Shader
// Generates a single clip-space triangle covering the entire viewport from
// SV_VertexID (0, 1, 2) with zero vertex buffer required.
//
// Coordinates match D3D clip-space Y (and Vulkan with negative viewport height):
//   vertexId = 0 -> pos = (-1, +1), uv = (0, 0)  [top-left]
//   vertexId = 1 -> pos = (+3, +1), uv = (2, 0)  [far top-right]
//   vertexId = 2 -> pos = (-1, -3), uv = (0, 2)  [far bottom-left]

struct VSOutput {
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

VSOutput VSMain(uint vertexId : SV_VertexID) {
    VSOutput output;
    float2 uv = float2((vertexId << 1) & 2u, vertexId & 2u);
    output.position = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, 0.0f, 1.0f);
    output.uv = uv;
    return output;
}
