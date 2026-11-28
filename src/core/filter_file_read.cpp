#include "filter_startup.h"
#include "../runtime/rts.h"

namespace nr2003::core {

// Main 005CFDB6: RTS import boundary.
std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile* file, void* bytes, std::uint32_t size) {
    return static_cast<std::int32_t>(::_fileReadExact(reinterpret_cast<::PapyFile*>(file), bytes, size));
}

}
