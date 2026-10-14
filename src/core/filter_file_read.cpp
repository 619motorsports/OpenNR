#include "filter_startup.h"
#include "../runtime/rts.h"

namespace nr2003::core {

// Original six-byte RTS import jump; not another recovered body.
__declspec(naked) std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile*, void*, std::uint32_t) {
    __asm { jmp dword ptr [_fileReadExact] }
}

}
