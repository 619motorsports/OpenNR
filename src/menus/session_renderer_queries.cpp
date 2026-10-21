#include "session_renderer_queries.h"
#include "bff_input.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
// Main 005D3510..005D351D.
std::int32_t __cdecl query_renderer_c8_005d3510() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xC8 / 4])(receiver);
}

// Main 005D3520..005D352D.
std::int32_t __cdecl query_renderer_cc_005d3520() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xCC / 4])(receiver);
}

// Main 005D3530..005D353D.
std::int32_t __cdecl query_renderer_d0_005d3530() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD0 / 4])(receiver);
}

// Main 005D3540..005D354D.
std::uint8_t __cdecl query_renderer_d4_005d3540() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD4 / 4])(receiver);
}

// Main 005D3550..005D355D.
std::uint8_t __cdecl query_renderer_d8_005d3550() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD8 / 4])(receiver);
}

// Main 005D3560..005D356D.
std::int32_t __cdecl query_renderer_dc_005d3560() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xDC / 4])(receiver);
}

// Main 005D4FA0..005D4FAD.
double __cdecl query_renderer_190_005d4fa0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = double (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0x190 / 4])(receiver);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
