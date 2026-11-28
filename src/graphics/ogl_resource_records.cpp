#include "ogl_resource_constructor.h"
#include "ogl_depth_atlas.h"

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

#if !defined(__clang__) || !defined(_M_IX86)
#error The verified native thiscall module requires Clang i686 lowering.
#endif

namespace nr::graphics {

// rend_ogl.dll 10020080, 103 bytes. Genuine ECX receiver and one stack pointer.
// The rectangle formal is read only after the actual frustum/OpenGL calls.
__declspec(noinline) void __attribute__((thiscall)) capture_ogl_compiled_instance_10020080(
    void* object, void* volatile rectangle) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    push_ogl_frustum_frame_1004c020(
        ogl_frustum_plane_manager_1017a914, nullptr, bytes + 0x44, bytes + 0x60);
    glPushMatrix();
    const auto z = ogl_frame_field<float>(object, 0x4C);
    const auto y = ogl_frame_field<float>(object, 0x48);
    const auto x = ogl_frame_field<float>(object, 0x44);
    glTranslatef(x, y, z);
    const auto rz = ogl_frame_field<float>(object, 0x5C);
    const auto ry = ogl_frame_field<float>(object, 0x58);
    const auto rx = ogl_frame_field<float>(object, 0x54);
    const auto angle = ogl_frame_field<float>(object, 0x50);
    glRotatef(angle, rx, ry, rz);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    auto* input = rectangle;
    using Capture = void (__thiscall*)(void*, void*);
    const auto method = ogl_frame_field<Capture>(ogl_frame_field<void*>(resource, 0), 0x18);
    method(resource, input);
    glPopMatrix();
    pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
}

// rend_ogl.dll 10020230, 23 bytes. The real null path consumes three words.
__declspec(noinline) void __attribute__((thiscall)) set_ogl_compiled_child_vector_10020230(
    void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    if (!child) return;
    const auto captured_third = static_cast<volatile std::uint32_t&>(third);
    auto* const primary = ogl_frame_field<void*>(child, 0);
    static_cast<volatile std::uint32_t&>(third) = captured_third;
    using Method = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto method = ogl_frame_field<Method>(primary, 0x28);
    [[clang::musttail]] return method(child, first, second, captured_third);
}

} // namespace nr::graphics

// Forwarding methods use the observed x86 thiscall packet.
// Physical x86 thiscall projection only; no original C++ declaration is inferred.
// No extra EDX semantic parameter or incompatible canonical-target cast is introduced.
#if !defined(__clang__)
#error These complete native forwarding methods require verified Clang musttail lowering.
#endif

namespace nr::graphics {

// rend_ogl.dll 10022B60, 8 bytes. Real graph consumers use void/zero stack words.
void __attribute__((thiscall)) forward_ogl_transform_phase34_10022b60(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    using Method = void (__thiscall*)(void*);
    const auto method = ogl_frame_field<Method>(ogl_frame_field<void*>(child, 0), 0x34);
    [[clang::musttail]] return method(child);
}

// rend_ogl.dll 10022B70, 8 bytes. Real graph consumers use void/zero stack words.
void __attribute__((thiscall)) forward_ogl_transform_phase38_10022b70(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    using Method = void (__thiscall*)(void*);
    const auto method = ogl_frame_field<Method>(ogl_frame_field<void*>(child, 0), 0x38);
    [[clang::musttail]] return method(child);
}

// rend_ogl.dll 10022C00, 8 bytes. Actual inner transform target10020080 consumes one pointer.
void __attribute__((thiscall)) capture_ogl_tso_child_10022c00(void* object, void* rectangle) {
    auto* child = ogl_frame_field<void*>(object, 0x30);
    using Method = void (__thiscall*)(void*, void*);
    const auto method = ogl_frame_field<Method>(ogl_frame_field<void*>(child, 0), 0x18);
    [[clang::musttail]] return method(child, rectangle);
}

// rend_ogl.dll 10022C10, 16 bytes. Actual inner target10020230 consumes all three words.
void __attribute__((thiscall)) set_ogl_tso_child_vector_10022c10(
    void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    auto* child = ogl_frame_field<void*>(object, 0x30);
    const auto captured_third = static_cast<volatile std::uint32_t&>(third);
    static_cast<volatile std::uint32_t&>(third) = captured_third;
    auto* const primary = ogl_frame_field<void*>(child, 0);
    using Method = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto method = ogl_frame_field<Method>(primary, 0x28);
    [[clang::musttail]] return method(child, first, second, captured_third);
}

// rend_ogl.dll 10022C30, 8 bytes. Actual inner view forwards to10022B60.
void __attribute__((thiscall)) forward_ogl_tso_phase34_10022c30(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x30);
    using Method = void (__thiscall*)(void*);
    const auto method = ogl_frame_field<Method>(ogl_frame_field<void*>(child, 0), 0x34);
    [[clang::musttail]] return method(child);
}

// rend_ogl.dll 10022C40, 8 bytes. Actual inner view forwards to10022B70.
void __attribute__((thiscall)) forward_ogl_tso_phase38_10022c40(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x30);
    using Method = void (__thiscall*)(void*);
    const auto method = ogl_frame_field<Method>(ogl_frame_field<void*>(child, 0), 0x38);
    [[clang::musttail]] return method(child);
}

}


namespace nr::graphics {
// rend_ogl.dll 1001EAA0, 91 bytes. Two live child lists share captured first words.
__declspec(noinline) void __attribute__((thiscall)) propagate_ogl_group_words_1001eaa0(
    void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    const auto captured_second = static_cast<volatile std::uint32_t&>(second);
    const auto captured_first = static_cast<volatile std::uint32_t&>(first);
    using Method = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    std::int32_t index = 0;
    auto count = ogl_frame_field<std::int32_t>(object, 0x2C);
    if (count > 0) {
        do {
            auto* children = ogl_frame_field<void*>(object, 0x38);
            auto* child = ogl_frame_field<void*>(children, static_cast<std::uint32_t>(index) * 4u);
            const auto current_third = static_cast<volatile std::uint32_t&>(third);
            auto* primary = ogl_frame_field<void*>(child, 0);
            const auto method = ogl_frame_field<Method>(primary, 0x28);
            method(child, captured_first, captured_second, current_third);
            count = ogl_frame_field<std::int32_t>(object, 0x2C);
            ++index;
        } while (index < count);
    }
    index = 0;
    count = ogl_frame_field<std::int32_t>(object, 0x30);
    if (count > 0) {
        do {
            auto* children = ogl_frame_field<void*>(object, 0x3C);
            const auto current_third = static_cast<volatile std::uint32_t&>(third);
            auto* child = ogl_frame_field<void*>(children, static_cast<std::uint32_t>(index) * 4u);
            auto* primary = ogl_frame_field<void*>(child, 0);
            const auto method = ogl_frame_field<Method>(primary, 0x28);
            method(child, captured_first, captured_second, current_third);
            count = ogl_frame_field<std::int32_t>(object, 0x30);
            ++index;
        } while (index < count);
    }
}
} // namespace nr::graphics
