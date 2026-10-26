#include "ogl_heap_selector.h"

namespace nr::graphics {

static_assert(offsetof(IMAGE_DOS_HEADER, e_lfanew) == 0x3c);
static_assert(offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MajorLinkerVersion) == 0x1a);
static_assert(offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MinorLinkerVersion) == 0x1b);

// rend_ogl.dll 1005F2AE..1005F2DA, 45 bytes. Store major before loading minor, including aliases.
void __cdecl read_ogl_linker_version_1005f2ae(std::uint32_t* volatile output_home) {
    auto* destination = reinterpret_cast<volatile std::uint8_t*>(output_home);
    *reinterpret_cast<volatile std::uint32_t*>(destination) &= 0u;
    const auto module = reinterpret_cast<std::uintptr_t>(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const volatile std::uint16_t*>(module) != 0x5A4D) return;
    const auto offset = *reinterpret_cast<const volatile std::uint32_t*>(module + 0x3Cu);
    if (offset == 0) return;
    const auto header = module + offset;
    const auto major = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Au);
    destination[0] = major;
    const auto minor = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Bu);
    destination[1] = minor;
}

}
