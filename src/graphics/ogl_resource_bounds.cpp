#include "ogl_resource_hierarchy.h"

namespace nr::graphics {
namespace {
std::uint32_t compare_words(void* destination, const void* source) {
    std::uint32_t status;
    __asm {
        mov edx, source
        mov ecx, destination
        fld dword ptr [edx]
        fcomp dword ptr [ecx]
        fnstsw ax
        mov status, eax
    }
    return status;
}
}

// rend_ogl.dll 100218B0..10021973; void is bounded by the audited 38 typed callers.
void __fastcall merge_ogl_resource_bounds_100218b0(void* destination, void*, const void* source) {
    using namespace hierarchy_detail;
    auto* input = const_cast<void*>(source);
    if (field<std::uint8_t>(destination, 24) == 0) {
        const auto active = field<std::uint8_t>(input, 24);
        field<std::uint8_t>(destination, 24) = active;
        if (active == 0) return;
        field<std::uint32_t>(destination, 0) = field<std::uint32_t>(input, 0);
        field<std::uint32_t>(destination, 4) = field<std::uint32_t>(input, 4);
        field<std::uint32_t>(destination, 8) = field<std::uint32_t>(input, 8);
        field<std::uint32_t>(destination, 12) = field<std::uint32_t>(input, 12);
        const auto fourth = field<std::uint32_t>(input, 16);
        const auto fifth = field<std::uint32_t>(input, 20);
        field<std::uint32_t>(destination, 16) = fourth;
        field<std::uint32_t>(destination, 20) = fifth;
        return;
    }
    if (field<std::uint8_t>(input, 24) == 0) return;
    for (std::uint32_t offset = 0; offset != 24; offset += 4) {
        const auto status = compare_words(at(destination, offset), at(input, offset));
        const bool replace = offset < 12 ? (((status >> 8) ^ (status >> 10)) & 1) != 0
                                         : (status & 0x4100) == 0;
        if (replace) field<std::uint32_t>(destination, offset) = field<std::uint32_t>(input, offset);
    }
}
}
