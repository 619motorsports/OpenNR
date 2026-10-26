#include "ogl_convex_region.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
template<class T> volatile T& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rend_ogl.dll 100143D0..10014439. The allocator publishes the actual size word.
#pragma optimize("", off)
std::uint32_t __fastcall create_ogl_convex_region_100143d0(void*, void*, void**) {
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const allocation = allocate_ogl_renderer_10001000(
        0xe0u, 0x10000u, ogl_convex_name_10070eec, ogl_convex_source_10070ea8, 0x8e0u);
    auto* const object = allocation ? construct_ogl_convex_region_100159e0(allocation) : nullptr;
    if (object == nullptr) return 0;
    auto* const output = reinterpret_cast<void* volatile*>(homes[0]);
    *output = object;
    return 1;
}
#pragma optimize("", on)

// rend_ogl.dll 100159E0..10015A22. All other allocation bytes remain untouched.
void* __fastcall construct_ogl_convex_region_100159e0(void* object) {
    field<std::uint32_t>(object, 8) = 1;
    field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    field<std::uint8_t>(object, 0xc) = 0xff;
    field<std::uint8_t>(object, 0xd) = 0xff;
    field<std::uint8_t>(object, 0xe) = 0xff;
    field<std::uint8_t>(object, 0xf) = 0xff;
    field<const void*>(object, 0) = ogl_convex_table_10065f24;
    field<std::uint32_t>(object, 0x10) = 0;
    field<std::uint32_t>(object, 0xd4) = 0;
    field<std::uint32_t>(object, 0xd8) = 0;
    field<std::uint32_t>(object, 0xdc) = 0;
    field<const void*>(object, 4) = ogl_convex_reference_table_10065f18;
    return object;
}

// rend_ogl.dll 10015A30..10015A39. Retain the captured full EAX return.
#pragma optimize("gs", on)
std::uint32_t __fastcall set_ogl_convex_flags_10015a30(void* object, void*, volatile std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0x10u) = captured;
    return captured;
}

// rend_ogl.dll 10015A40..10015A4B. Capture the source pointer before the store.
const std::uint32_t* __fastcall set_ogl_convex_color_10015a40(void* object, void*, const std::uint32_t* volatile color) {
    const auto* const source = color;
    const auto captured = *reinterpret_cast<const volatile std::uint32_t*>(source);
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0xcu) = captured;
    return source;
}
#pragma optimize("", on)

// rend_ogl.dll 10015A50..10015A77. Each later float is read after the prior store.
#pragma float_control(push)
#pragma float_control(except, off)
#pragma fenv_access(off)
#pragma float_control(precise, off)
#pragma optimize("gs", on)
void __fastcall set_ogl_convex_bounds_10015a50(void* object, void*, volatile std::uint32_t index,
    volatile float first, volatile float second, volatile float third, volatile float fourth) {
    const auto base = reinterpret_cast<std::uint32_t>(object) + (index << 5u);
    *reinterpret_cast<volatile double*>(base + 0x14u) = first;
    *reinterpret_cast<volatile double*>(base + 0x1cu) = second;
    *reinterpret_cast<volatile double*>(base + 0x24u) = third;
    *reinterpret_cast<volatile double*>(base + 0x2cu) = fourth;
}
#pragma optimize("", on)
#pragma float_control(pop)
#pragma fenv_access(on)

// rend_ogl.dll 10015A80..10015AA0. The first store precedes the third public read.
#pragma optimize("gs", on)
std::uint32_t __fastcall set_ogl_convex_descriptor_10015a80(void* object, void*, volatile std::uint32_t first,
    volatile std::uint32_t second, volatile std::uint32_t third) {
    const auto a = first;
    const auto b = second;
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0xd4u) = a;
    const auto c = third;
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0xd8u) = b;
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0xdcu) = c;
    return c;
}
#pragma optimize("", on)

// rend_ogl.dll 10015AB0..10015AE9, 58 bytes. Publish both tables before base destruction.
void* __fastcall delete_ogl_convex_region_10015ab0(void* reference, void*, std::uint32_t) {
    // Volatile retains the native zero-allocation guard after both stores.
    const volatile std::uintptr_t allocation = reinterpret_cast<std::uintptr_t>(reference) - 4u;
    *static_cast<const void* volatile*>(reference) = ogl_convex_reference_table_10065f18;
    *reinterpret_cast<const void* volatile*>(allocation) = ogl_convex_table_10065f24;
    destroy_ogl_named_base_10005f60(allocation != 0 ? reference : nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0 && allocation != 0)
        ogl_mem_free_10057d08(reinterpret_cast<void*>(allocation));
    return reinterpret_cast<void*>(allocation);
}
}
