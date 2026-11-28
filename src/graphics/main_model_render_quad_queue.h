#pragma once
#include "main_model_render_preparation.h"
#include "main_model_render_update.h"

namespace nr2003::network {
struct ModelRenderQuadStage {
    void* __thiscall append_005b4de0(void*);
    void __thiscall flush_005b5010();
};
std::uint32_t __cdecl encode_model_render_quad_005b4e60(void*, void*);
void __cdecl decode_model_render_quad_005b53e0(void*, void*);
void __cdecl start_model_render_quad_stage_005b4db0();
void __cdecl initialize_model_render_quad_stage_005b4dc0();
void __cdecl start_model_render_quad_queue_005b5230();
void __cdecl initialize_model_render_quad_queue_005b5240();
void __cdecl flush_model_render_quad_stage_005b5920();
extern std::uint8_t model_render_quad_stage_00e84ca0[];
extern std::uint8_t model_render_quad_tick_00eab1cc[];
extern const std::uint8_t quad_position_scale_006f7424[];
extern const std::uint8_t quad_position_inverse_006f7428[];
extern const std::uint8_t quad_height_bias_006f687c[];
}

namespace nr2003::server {
struct ModelRenderQuadQueue {
    void __thiscall append_005b4da0(void*);
};
struct ModelRenderQuadStage {
    void* __thiscall append_005b48f0(void*);
};
std::uint32_t __cdecl encode_model_render_quad_005b4970(void*, void*);
void __cdecl start_model_render_quad_stage_005b48c0();
void __cdecl start_model_render_quad_queue_005b4d40();
}
