#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

namespace nr::physics {
// RTS 10001AD0: the exported bool result occupies AL.
bool __cdecl release_persistent_10001ad0(void*) {
    using namespace persistent_detail;
    const auto* home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const object = pointer(home[0]);
    if (object == nullptr)
        return true;
    const auto remaining = word(object, 4) - 1u;
    word(object, 4) = remaining;
    if (remaining != 0)
        return false;
    const auto table = word(object);
    const auto destroy = word(pointer(table), 8);
    reinterpret_cast<void* (__thiscall*)(void*, std::uint32_t)>(destroy)(object, 1u);
    return true;
}
}
