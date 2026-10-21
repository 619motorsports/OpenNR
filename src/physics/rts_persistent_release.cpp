#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
using namespace persistent_detail;
bool __cdecl release_persistent_10001ad0(void* object) {
    if (object == nullptr) return true;
    const auto count = word(object, 4) - 1u;
    word(object, 4) = count;
    if (count != 0) return false;
    using Delete = void* (__thiscall*)(void*, std::uint32_t);
    const auto table = word(object);
    const auto target = word(pointer(table), 8);
    reinterpret_cast<Delete>(target)(object, 1);
    return true;
}
}
