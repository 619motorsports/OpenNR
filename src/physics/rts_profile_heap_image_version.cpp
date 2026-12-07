#include "rts_ptr32_compat.h"
#include "rts_profile_heap_startup.h"

namespace nr::physics {
// RTS 1001C5BD..1001C5E9, 45 bytes. Keep both header-byte stores and the final AL value.
__declspec(noinline) std::uint32_t __cdecl rts_profile_heap_image_version_1001c5bd(std::uint32_t* volatile output_home) {
    using Word = std::uint32_t;
    const Word output = nr::physics::rts_ptr_to_u32(output_home);
    const Word previous = *reinterpret_cast<const volatile Word*>(output);
    *reinterpret_cast<volatile Word*>(output) = previous & 0u;
    const Word module = nr::physics::rts_ptr_to_u32(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const volatile std::uint16_t*>(module) != 0x5A4Du) return module;
    const Word offset = *reinterpret_cast<const volatile Word*>(module + 0x3Cu);
    if (!offset) return module;
    const Word header = module + offset;
    const std::uint8_t major = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Au);
    *reinterpret_cast<volatile std::uint8_t*>(output) = major;
    const std::uint8_t minor = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Bu);
    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = minor;
    return (header & 0xFFFFFF00u) | minor;
}
}
