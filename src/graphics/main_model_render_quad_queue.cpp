#include "main_model_render_quad_queue.h"
#include "network/record_controller_finish.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace quad_queue_detail {
static std::uintptr_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
static volatile std::uint32_t& word(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint32_t*>(p); }
static volatile std::uint16_t& half(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint16_t*>(p); }
static volatile std::uint8_t& byte(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint8_t*>(p); }
}
using namespace quad_queue_detail;

// NR2003.exe005B4DB0..005B4DB4, the real CRT entry for the staging initializer.
void __cdecl start_model_render_quad_stage_005b4db0() { initialize_model_render_quad_stage_005b4dc0(); }

// NR2003.exe005B4DC0..005B4DDF. Only timestamps and the count are initialized here.
void __cdecl initialize_model_render_quad_stage_005b4dc0() {
    auto cursor = address(model_render_quad_stage_00e84ca0) + 33u;
    for (unsigned remaining = 64; remaining != 0; --remaining, cursor += 35u) word(cursor) = 0x80000000u;
    half(address(model_render_quad_stage_00e84ca0)) = 0;
}

// NR2003.exe005B4DE0..005B4E55. The encoder may change the live staging count through its output.
void* __thiscall ModelRenderQuadStage::append_005b4de0(void* input) {
    const std::uintptr_t volatile self = address(this);
    const auto index = half(self);
    if (index >= 64) return nullptr;
    const auto result = encode_model_render_quad_005b4e60(reinterpret_cast<void*>(self + 2u + index * 35u), input);
    if (static_cast<std::uint8_t>(result) == 0) return nullptr;
    const auto late_index = half(self);
    word(self + 33u + late_index * 35u) = word(address(model_render_quad_tick_00eab1cc));
    half(self) = static_cast<std::uint16_t>(half(self) + 1u);
    return reinterpret_cast<void*>(self - 33u + half(self) * 35u);
}

// NR2003.exe005B5010..005B5067. Begin's word remains pending through reserve and the size capture.
void __thiscall ModelRenderQuadStage::flush_005b5010() {
    const std::uintptr_t volatile self = address(this);
    std::uint32_t payload;
    std::uintptr_t allocation;
    __asm {
        push 0Eh
        call begin_controller_event_00501870
        mov edx, self
        movzx eax, word ptr [edx]
        imul eax, eax, 23h
        mov payload, eax
        add eax, 4
        push eax
        call reserve_controller_event_00501a20
        add esp, 8
        mov allocation, eax
    }
    if (allocation != 0) {
        word(allocation) = word(address(model_render_quad_tick_00eab1cc));
        auto source = self + 2u;
        auto destination = allocation + 4u;
        for (auto remaining = payload >> 2; remaining != 0; --remaining, source += 4u, destination += 4u)
            word(destination) = word(source);
        for (auto remaining = payload & 3u; remaining != 0; --remaining, ++source, ++destination)
            byte(destination) = byte(source);
    }
    half(self) = 0;
    commit_controller_event_00501a40();
}

// NR2003.exe005B5230..005B5234, the real CRT entry for the ring initializer.
void __cdecl start_model_render_quad_queue_005b5230() { initialize_model_render_quad_queue_005b5240(); }

// NR2003.exe005B5240..005B5249.
void __cdecl initialize_model_render_quad_queue_005b5240() {
    reinterpret_cast<ModelRenderQuadQueue*>(preparation_state_00e85580)->initialize_005b5260();
}

// NR2003.exe005B5250..005B525D. Only AL is the native boolean result.
bool __thiscall ModelRenderQuadQueue::take_reset_005b5250() {
    if (byte(address(this)) != 1) return false;
    byte(address(this)) = 0;
    return true;
}

// NR2003.exe005B5260..005B526E. Keep the native store order.
void __thiscall ModelRenderQuadQueue::initialize_005b5260() {
    const auto self = address(this);
    word(self + 9u) = 0;
    word(self + 1u) = 0;
    word(self + 5u) = 0;
    byte(self) = 1;
}

// NR2003.exe005B5270..005B5289.
void __thiscall ModelRenderQuadQueue::clear_005b5270() {
    const auto self = address(this);
    word(self + 5u) = 0;
    word(self + 1u) = word(self + 9u);
    word(self + 1u) = word(self + 1u) & 0x3FFu;
}

// NR2003.exe005B5290..005B5306. Forward DWORD/WORD/BYTE copy preserves native overlap behavior.
void __thiscall ModelRenderQuadQueue::append_005b5290(void* input) {
    const std::uintptr_t volatile self = address(this);
    auto source = address(reinterpret_cast<ModelRenderQuadStage*>(model_render_quad_stage_00e84ca0)->append_005b4de0(input));
    if (source == 0) return;
    const auto destination = self + 13u + (word(self + 9u) & 0x3FFu) * 31u;
    auto output = destination;
    for (unsigned remaining = 7; remaining != 0; --remaining, source += 4u, output += 4u) word(output) = word(source);
    half(output) = half(source);
    byte(output + 2u) = byte(source + 2u);
    word(destination + 27u) = word(address(model_render_quad_tick_00eab1cc));
    word(self + 5u) = word(self + 5u) + 1u;
    word(self + 9u) = word(self + 9u) + 1u;
    if (static_cast<std::int32_t>(word(self + 5u)) > 1024) {
        word(self + 5u) = 1024;
        word(self + 1u) = word(self + 9u);
        word(self + 1u) = word(self + 1u) & 0x3FFu;
    }
}

// NR2003.exe005B5310..005B5342. The returned slot is captured before updating either counter.
void* __thiscall ModelRenderQuadQueue::pop_005b5310() {
    const auto self = address(this);
    if (static_cast<std::int32_t>(word(self + 5u)) <= 0) return nullptr;
    const auto result = self + 13u + word(self + 1u) * 31u;
    word(self + 1u) = word(self + 1u) + 1u;
    word(self + 1u) = word(self + 1u) & 0x3FFu;
    word(self + 5u) = word(self + 5u) - 1u;
    return reinterpret_cast<void*>(result);
}

// NR2003.exe005B5350..005B538E. The actual output can alias a ring word.
void* __thiscall ModelRenderQuadQueue::first_005b5350(std::uint32_t* output) {
    const auto self = address(this);
    const auto was_wrapped = static_cast<std::int32_t>(word(self + 9u)) > 1024;
    const auto current = word(self + 9u);
    if (was_wrapped) {
        const auto index = current & 0x3FFu;
        *static_cast<volatile std::uint32_t*>(output) = index;
        return reinterpret_cast<void*>(self + 13u + index * 31u);
    }
    if (static_cast<std::int32_t>(current) <= 0) return nullptr;
    *static_cast<volatile std::uint32_t*>(output) = 0;
    return reinterpret_cast<void*>(self + 13u);
}

// NR2003.exe005B5390..005B53DF. Read the current insertion word after incrementing the public index.
void* __thiscall ModelRenderQuadQueue::next_005b5390(std::uint32_t* output) {
    const auto self = address(this);
    const auto next = *static_cast<volatile std::uint32_t*>(output) + 1u;
    *static_cast<volatile std::uint32_t*>(output) = next;
    if (static_cast<std::int32_t>(word(self + 9u)) < 1024) {
        if (static_cast<std::int32_t>(next) >= static_cast<std::int32_t>(word(self + 9u))) return nullptr;
        return reinterpret_cast<void*>(self + 13u + next * 31u);
    }
    const auto wrapped = next & 0x3FFu;
    *static_cast<volatile std::uint32_t*>(output) = wrapped;
    if (wrapped == (word(self + 9u) & 0x3FFu)) return nullptr;
    return reinterpret_cast<void*>(self + 13u + wrapped * 31u);
}

// NR2003.exe005B5920..005B5930. Increment even when recording allocation fails.
void __cdecl flush_model_render_quad_stage_005b5920() {
    reinterpret_cast<ModelRenderQuadStage*>(model_render_quad_stage_00e84ca0)->flush_005b5010();
    word(address(model_render_quad_tick_00eab1cc)) = word(address(model_render_quad_tick_00eab1cc)) + 1u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
