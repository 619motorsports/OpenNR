#include "filter_startup.h"
#include "../runtime/rts.h"

namespace nr2003::core {

// Original six-byte RTS import jump; not another recovered body.
__declspec(naked) std::uint32_t __cdecl file_size_005cfe22(PapyFile*) {
    __asm { jmp dword ptr [fileSize] }
}

}
