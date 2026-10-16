#include "ogl_resource_constructor.h"

namespace nr::graphics {
// rend_ogl.dll 100059B0, 42 bytes. The signed gate follows the wrapped decrement.
__declspec(noinline) std::uint32_t __stdcall construct_ogl_resource_array_100059b0(
    void* volatile output, volatile std::uint32_t stride, volatile std::uint32_t count,
    OglResourceElementConstructor volatile callback) {
    struct Capture {
        void* volatile output;
        volatile std::uint32_t stride;
        OglResourceElementConstructor volatile callback;
        volatile std::uint32_t remaining;
    } captured;
    captured.remaining = count;
    auto result = captured.remaining - 1u;
    if (static_cast<std::int32_t>(result) < 0) return result;
    captured.callback = callback;
    captured.stride = stride;
    captured.output = output;
    do {
        result = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(captured.callback(captured.output)));
        const auto address = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(captured.output));
        captured.output = reinterpret_cast<void*>(address + captured.stride);
        captured.remaining = captured.remaining - 1u;
    } while (captured.remaining);
    return result;
}

// rend_ogl.dll 10055310, 16 bytes.
void* __fastcall construct_ogl_resource_pair_10055310(void* object) {
    ogl_frame_field<std::uint32_t>(object, 0) = 0;
    ogl_frame_field<std::uint32_t>(object, 4) = 0;
    return object;
}

// rend_ogl.dll 10055330, 32 bytes. Preserve the interleaved incoming-byte reads.
__declspec(noinline) void* __fastcall construct_ogl_resource_color_10055330(
    void* object, void*, volatile std::uint8_t first, volatile std::uint8_t second,
    volatile std::uint8_t third, volatile std::uint8_t fourth) {
    const auto b = second;
    const auto a = first;
    ogl_frame_field<std::uint8_t>(object, 0) = a;
    const auto c = third;
    ogl_frame_field<std::uint8_t>(object, 1) = b;
    const auto d = fourth;
    ogl_frame_field<std::uint8_t>(object, 2) = c;
    ogl_frame_field<std::uint8_t>(object, 3) = d;
    return object;
}

// rend_ogl.dll 10055350, 24 bytes. Field 8 is written twice.
void* __fastcall construct_ogl_resource_chain_10055350(void* object) {
    ogl_frame_field<std::uint32_t>(object, 0) = 0;
    ogl_frame_field<std::uint32_t>(object, 4) = 0;
    ogl_frame_field<std::uint32_t>(object, 8) = 0;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0;
    ogl_frame_field<void*>(object, 8) = static_cast<std::uint8_t*>(object) + 4;
    return object;
}

// rend_ogl.dll 10055370, 37 bytes. Unlisted slot fields remain untouched.
void* __fastcall construct_ogl_resource_slot_10055370(void* object) {
    for (std::uint32_t offset = 0; offset != 0x20; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x20) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 0;
    return object;
}

// rend_ogl.dll 100553A0, 101 bytes.
void* __fastcall initialize_ogl_resource_slot_pool_100553a0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 0x28E10) = 0;
    for (std::uint32_t offset = 0; offset != 0x400; offset += 4)
        ogl_frame_field<std::uint32_t>(object, 0x28A04 + offset) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x28E0C) = 0;
    auto slot = static_cast<std::uint8_t*>(object) + 0x1D004;
    for (std::uint32_t remaining = 128; remaining; --remaining, slot += 0x174) {
        ogl_frame_field<std::uint32_t>(slot, 0x2C) = 0;
        ogl_frame_field<std::uint32_t>(slot, 0x30) = 0;
        ogl_frame_field<std::uint32_t>(slot, 4) = 0;
        ogl_frame_field<std::uint32_t>(slot, 0) = 0;
        ogl_frame_field<std::uint8_t>(slot, 0x20) = 0;
        const auto previous = ogl_frame_field<void*>(object, 0x28E0C);
        ogl_frame_field<void*>(slot, 0) = previous;
        ogl_frame_field<void*>(object, 0x28E0C) = slot;
    }
    auto sentinel = static_cast<std::uint8_t*>(object) + 0x28E04;
    ogl_frame_field<void*>(object, 0x28E08) = sentinel;
    ogl_frame_field<void*>(sentinel, 0) = sentinel;
    return sentinel;
}

// rend_ogl.dll 10057960, 41 bytes.
void* __cdecl get_ogl_resource_shared_state_10057960() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017ad15, 0);
    if (!(guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017ad15, 0) = static_cast<std::uint8_t>(guard | 1);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_resource_shared_1017ad20;
}
}
