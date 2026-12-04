#include "filter_startup.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 004E34F0..004E34FF.
void __cdecl fix_filter_pointers_004e34f0(void* filter, void* end) {
    if (filter) std::memcpy(static_cast<std::byte*>(filter) + 8, &end, sizeof end);
}

}
