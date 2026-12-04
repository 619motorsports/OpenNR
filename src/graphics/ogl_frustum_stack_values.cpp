#include "ogl_frustum_stack.h"
#pragma runtime_checks("", off)
namespace nr::graphics {
// rend_ogl.dll 1004C070..1004C08E. Preserve the native pointer in EDX and signed offset in EAX.
std::uint64_t __fastcall pop_ogl_frustum_frame_1004c070(void* manager) {
    const auto address = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(manager));
    auto* depth = reinterpret_cast<volatile std::uint16_t*>(address + 0x1868u);
    *depth = static_cast<std::uint16_t>(*depth - 1u);
    const auto current = static_cast<std::int16_t>(*depth);
    const auto offset = static_cast<std::uint32_t>(current) * 192u;
    const auto frame = address + 4u + offset;
    *reinterpret_cast<volatile std::uint32_t*>(address + 0x1804u) = frame;
    return (static_cast<std::uint64_t>(frame) << 32u) | offset;
}
}
