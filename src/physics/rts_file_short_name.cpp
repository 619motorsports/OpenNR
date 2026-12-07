#include "../platform/msvc_alias.h"
#include "rts_file_short_name.h"

#include <cstdint>
#include <cstring>

namespace nr::physics {
// RTS 10006A70 dispatches through byte offset 0x30 of the file's method table.
const char* __cdecl rts_file_short_name_10006a70(void* file) {
    using ShortName = const char* (__thiscall*)(void*);
    NR_ASSERT_LAYOUT_32((sizeof(ShortName) == 4), "");

    const std::uintptr_t* methods;
    std::memcpy(&methods, file, sizeof(methods));
    return reinterpret_cast<ShortName>(methods[0x30 / sizeof(*methods)])(file);
}
}
