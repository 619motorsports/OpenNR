#include "crt_descriptor_state.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct LockWord { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D7D28. Initialization uses the captured record; entry uses the current block.
void __cdecl crt_lock_descriptor_006d7d28(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = reinterpret_cast<std::uint32_t>(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto offset = (value & 31u) * 36u;
    const auto record = reinterpret_cast<const LockWord*>(slot)->value + offset;
    auto* const initialized = reinterpret_cast<LockWord*>(record + 8u);
    if (initialized->value == 0) {
        crt_lock_006d0236(17);
        if (initialized->value == 0) {
            InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(record + 12u));
            initialized->value = initialized->value + 1u;
        }
        crt_unlock_006d0297(17);
    }
    const auto current = reinterpret_cast<const LockWord*>(slot)->value;
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(current + offset + 12u));
}

// Main 006D7D87. The native path has no descriptor bound check.
void __cdecl crt_unlock_descriptor_006d7d87(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = reinterpret_cast<std::uint32_t>(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto current = reinterpret_cast<const LockWord*>(slot)->value;
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(current + (value & 31u) * 36u + 12u));
}

}
