#include "crt_descriptor_state.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct HandleWord { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D7C3F. The unsigned bound precedes the signed block index.
HANDLE __cdecl crt_descriptor_handle_006d7c3f(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value < static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = reinterpret_cast<std::uint32_t>(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto record = reinterpret_cast<const HandleWord*>(slot)->value + (value & 31u) * 36u;
        if (*reinterpret_cast<volatile std::uint8_t*>(record + 4u) & 1u)
            return reinterpret_cast<HANDLE>(reinterpret_cast<const HandleWord*>(record)->value);
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return INVALID_HANDLE_VALUE;
}

// Main 006D7BC0. SetStdHandle can replace the descriptor block before the final store.
std::int32_t __cdecl crt_clear_descriptor_handle_006d7bc0(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value < static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = reinterpret_cast<std::uint32_t>(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto offset = (value & 31u) * 36u;
        const auto record = reinterpret_cast<const HandleWord*>(slot)->value + offset;
        if ((*reinterpret_cast<volatile std::uint8_t*>(record + 4u) & 1u) != 0 &&
                reinterpret_cast<const HandleWord*>(record)->value != 0xffffffffu) {
            if (static_cast<volatile std::int32_t&>(crt_application_type_0075cc24) == 1 && value < 3u)
                SetStdHandle(0xfffffff6u - value, nullptr);
            auto* const current = reinterpret_cast<HandleWord*>(reinterpret_cast<const HandleWord*>(slot)->value + offset);
            current->value |= 0xffffffffu;
            return 0;
        }
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return -1;
}

}
