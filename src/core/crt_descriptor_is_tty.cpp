#include "crt_formatted_output.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct DescriptorBlockPointer { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D711B. The unsigned bound precedes the signed block index.
std::int32_t __cdecl crt_descriptor_is_tty_006d711b(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value >= static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) return 0;
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = reinterpret_cast<std::uint32_t>(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto base = reinterpret_cast<const DescriptorBlockPointer*>(slot)->value;
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(base + (value & 31u) * 36u + 4u);
    return flags & 0x40;
}

}
