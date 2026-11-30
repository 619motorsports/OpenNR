#include "main_renderer.h"
#include "menus/bff_input.h"

namespace {

template<unsigned Slot, class Result, class... Args>
Result renderer_call(void* receiver, Args... args) {
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    using Call = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Call>(reinterpret_cast<void* volatile*>(table)[Slot / 4])(receiver, args...);
}

void configure_renderer(void* receiver, std::uint32_t value, std::uint32_t enabled) {
    renderer_call<0xec, void>(receiver, value, enabled);
}

void set_renderer_100(void* receiver, std::uint32_t enabled) {
    if (receiver == nullptr) return;
    renderer_call<0x100, void>(receiver, enabled);
}

void set_renderer_callbacks(void* receiver, void* first, void* second, void* third) {
    renderer_call<0x3c, void>(receiver, first, second, third);
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;
extern void* renderer_context_00f5d8c4;
extern void* renderer_auxiliary_00f5d8c8;
extern void* renderer_surface_00f5d8cc;
extern volatile std::int32_t renderer_mode_bounds_00f5d8d0;
extern volatile std::int32_t renderer_mode_extent_00f5d8d4;
extern volatile std::int32_t renderer_mode_width_00f5d8d8;
extern volatile std::int32_t renderer_mode_stride_00f5d8dc;

namespace {
constexpr double renderer_mode_aspect_limit = 0x1.570a3d70a3d71p+0; // Server 006F75D0.
}

std::uint32_t __cdecl query_renderer_modes_005d30b0(void** output, std::uint32_t refresh) {
    auto& auxiliary = static_cast<void* volatile&>(renderer_auxiliary_00f5d8c8);
    auto* modes = auxiliary;
    if (modes == nullptr || static_cast<std::uint8_t>(refresh) != 0) {
        if (modes != nullptr) {
            renderer_call<0x04, void>(modes);
            auxiliary = nullptr;
        }
        auto* const renderer = static_cast<void* volatile&>(renderer_00f5d8e4);
        if (renderer_call<0x30, std::uint32_t>(renderer, &renderer_auxiliary_00f5d8c8) != 1) return 0;
        modes = auxiliary;
    }
    *output = modes;
    return 1;
}

void* __cdecl get_renderer_surface_005d3100() {
    return static_cast<void* volatile&>(renderer_surface_00f5d8cc);
}

std::uint32_t __cdecl select_renderer_mode_005d3110(void* mode) {
    auto* const renderer = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto& context = static_cast<void* volatile&>(renderer_context_00f5d8c4);
    if (renderer == nullptr || context == nullptr) return 0;

    auto* const selected_context = renderer_call<0x40, void*>(renderer, mode);
    if (selected_context == nullptr) return 0;

    static_cast<void* volatile&>(renderer_surface_00f5d8cc) = mode;
    const auto mode_height = renderer_call<0x04, std::int32_t>(mode);
    const auto mode_width = renderer_call<0x00, std::int32_t>(mode);
    std::uint16_t status;
    __asm {
        fild dword ptr [mode_width]
        fidiv dword ptr [mode_height]
        fcomp qword ptr [renderer_mode_aspect_limit]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x100u) == 0) {
        // The original wraps the scale and difference to 32 bits before signed division.
        renderer_mode_width_00f5d8d8 = mode_width;
        const auto mode_extent = static_cast<std::int32_t>(4u * static_cast<std::uint32_t>(mode_height)) / 3;
        renderer_mode_extent_00f5d8d4 = mode_extent;
        const auto difference = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(mode_width) - static_cast<std::uint32_t>(mode_extent));
        renderer_mode_stride_00f5d8dc = difference / 2;

        // Keep the divide fault if the selected dimensions make the quotient invalid.
        std::int32_t mode_bounds;
        __asm {
            mov eax, mode_width
            cdq
            idiv dword ptr [mode_extent]
            mov mode_bounds, eax
        }
        renderer_mode_bounds_00f5d8d0 = mode_bounds;
    }
    context = selected_context;
    return 1;
}

// Server 005D2FB0 dispatches both words to renderer slot EC.
void __cdecl configure_renderer_ec_005d2fb0(std::uint32_t value, std::uint32_t enabled) {
    configure_renderer(static_cast<void* volatile&>(renderer_00f5d8e4), value, enabled);
}

// Server 005D3570..005D3587.
void __cdecl set_renderer_100_005d3570(std::uint32_t enabled) {
    set_renderer_100(static_cast<void* volatile&>(renderer_00f5d8e4), enabled);
}

// Server 005D3F90..005D3FAA.
void __cdecl set_renderer_callbacks_005d3f90(void* first, void* second, void* third) {
    set_renderer_callbacks(static_cast<void* volatile&>(renderer_00f5d8e4), first, second, third);
}

// Server 005D3BD0..005D3BDD and 005D31D0..005D31DD.
std::uint32_t __cdecl begin_renderer_e8_005d3bd0() {
    return renderer_call<0xe8, std::uint32_t>(static_cast<void* volatile&>(renderer_00f5d8e4));
}

void __cdecl reset_renderer_005d31d0() {
    renderer_call<0x44, void>(static_cast<void* volatile&>(renderer_00f5d8e4));
}

// Server 005D2EF0..005D2F4E.
std::int32_t __cdecl close_renderer_context_005d2ef0() {
    auto& renderer = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto& context = static_cast<void* volatile&>(renderer_context_00f5d8c4);
    auto& auxiliary = static_cast<void* volatile&>(renderer_auxiliary_00f5d8c8);
    if (context != nullptr) {
        renderer_call<0x1c, void>(renderer, 0u);
        auto* const receiver = renderer;
        renderer_call<0x08, void>(receiver, context);
        context = nullptr;
    }
    reset_renderer_005d31d0();
    if (auto* const receiver = auxiliary) renderer_call<0x04, void>(receiver);
    auxiliary = nullptr;
    context = nullptr;
    return 1;
}

// Server 005D4000..005D4013 passes the resource out-parameter to slot A4.
std::uint32_t __cdecl create_session_renderer_resource_005d4000(void** output) {
    return renderer_call<0xa4, std::uint32_t>(static_cast<void* volatile&>(renderer_00f5d8e4), output);
}
}
#else
namespace nr2003::menus {

// Main 005D34A0 uses the same call with the Main renderer.
void __cdecl configure_renderer_ec_005d34a0(std::uint32_t value, std::uint32_t enabled) {
    configure_renderer(static_cast<void* volatile&>(renderer_00f5e874), value, enabled);
}

// Main 005D3A60..005D3A77, 24 bytes. A null renderer makes this call a no-op.
void __cdecl set_renderer_100_005d3a60(std::uint32_t enabled) {
    set_renderer_100(static_cast<void* volatile&>(renderer_00f5e874), enabled);
}

// Main 005D4480..005D449A, 27 bytes.
void __cdecl set_renderer_callbacks_005d4480(void* first, void* second, void* third) {
    set_renderer_callbacks(static_cast<void* volatile&>(renderer_00f5e874), first, second, third);
}

// Main 005D40C0..005D40CD, 14 bytes. Retain the provider's full status word.
std::uint32_t __cdecl begin_renderer_e8_005d40c0() {
    return renderer_call<0xe8, std::uint32_t>(static_cast<void* volatile&>(renderer_00f5e874));
}

}
#endif
