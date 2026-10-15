#include "rts_stream_formatter.h"

namespace nr2003::network {

// rts.dll 10018C38, 13 bytes. The argument cursor is reloaded after its native DWORD increment.
std::uint32_t __cdecl rts_formatter_argument_10018c38(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 4u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    return *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
}

// rts.dll 10018C45, 16 bytes. Preserve the separate low-DWORD then high-DWORD reads.
std::uint64_t __cdecl rts_formatter_argument64_10018c45(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 8u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(address - 8u);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

// rts.dll 10018C55, 14 bytes. Only AX changes after the full cursor reload.
std::uint32_t __cdecl rts_formatter_argument_word_10018c55(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 4u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    const auto word = *reinterpret_cast<const volatile std::uint16_t*>(address - 4u);
    return (address & 0xffff0000u) | word;
}

}
