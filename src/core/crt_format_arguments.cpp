#include "crt_formatted_output.h"

#include <cstring>

namespace nr2003::core {

namespace {
template <class T, unsigned SlotSize>
T read_argument(const void** cursor) {
    auto& slot = *static_cast<const void* volatile*>(cursor);
    slot = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(slot) + SlotSize);
    const auto address = reinterpret_cast<std::uintptr_t>(slot) - SlotSize;
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof value);
    return value;
}
}

// 006CCDA3, 006CCDB0, and 006CCDC0 advance the cursor before reading.
std::uint32_t __cdecl crt_format_argument32_006ccda3(const void** cursor) {
    return read_argument<std::uint32_t, 4>(cursor);
}

std::uint64_t __cdecl crt_format_argument64_006ccdb0(const void** cursor) {
    return read_argument<std::uint64_t, 8>(cursor);
}

std::uint16_t __cdecl crt_format_argument16_006ccdc0(const void** cursor) {
    return read_argument<std::uint16_t, 4>(cursor);
}

}
