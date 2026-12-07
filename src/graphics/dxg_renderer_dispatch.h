#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct DxgRenderer;
struct DxgRenderContext;
using DxgRendererSlot = void (__cdecl*)();

template<std::size_t Size>
struct DxgRendererDispatch {
    DxgRendererSlot slots[Size];
};

extern const DxgRendererDispatch<136> dxg_renderer_table_10097018;
extern const DxgRendererDispatch<132> dxg_renderer_base_table_10097238;
extern const DxgRendererDispatch<13> dxg_renderer_aux_table_100974dc;
extern DxgRenderer* volatile dxg_active_renderer_100b5aa0;

enum class DxgMathFamily { baseline, psgp, sse, amd_3dnow };
DxgMathFamily dxg_math_family();

struct DxgImmediateVertex {
    float x, y, z, reciprocalW;
    std::uint32_t diffuse;
};
NR_ASSERT_LAYOUT_32((sizeof(DxgImmediateVertex) == 0x14 &&
              offsetof(DxgImmediateVertex, z) == 0x08 &&
              offsetof(DxgImmediateVertex, diffuse) == 0x10), "");
extern DxgImmediateVertex dxg_line_vertices_100b5948[2];
void __fastcall set_dxg_immediate_filters_10009cf0(DxgRenderer*, void*, std::uint32_t mag, std::uint32_t min);

std::int32_t __fastcall set_dxg_renderer_context_100096a0(DxgRenderer*, void*, DxgRenderContext*);
void __fastcall destroy_dxg_render_context_10007bb0(DxgRenderContext*);
std::uint8_t __cdecl clear_dxg_device_caches_10053660();
void __fastcall reset_dxg_renderer_states_10009a30(DxgRenderer*);
std::int32_t __fastcall set_dxg_cull_mode_1000c278(DxgRenderer*, void*, std::uint32_t);

inline constexpr float dxg_benchmark_slope_limit = 0.0066f;
enum class DxgSlopeOrder : std::uint8_t { AtMostLimit, AboveLimit, Unordered };
struct DxgBenchmarkSlopes {
    float before, after;
    DxgSlopeOrder beforeOrder;
};
float dxg_benchmark_slope(std::uint32_t high, std::uint32_t low, std::uint32_t span, std::uint32_t base);
std::uint32_t dxg_benchmark_time_limit(std::uint32_t time, float& rounded);
float dxg_initial_benchmark_slope(std::uint32_t high, std::uint32_t span, float roundedBase);
DxgBenchmarkSlopes dxg_refine_benchmark_slopes(std::uint32_t low, std::uint32_t middle, std::uint32_t high,
                                              std::uint32_t left, std::uint32_t right, std::uint32_t base);
float dxg_benchmark_rate(std::uint32_t iterations, std::uint32_t time);

} // namespace nr::graphics
