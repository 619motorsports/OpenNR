#include "track_path_file.h"
#include "rts_temporary_memory.h"
#include "rts_piff_read.h"

namespace nr2003::core {
using namespace nr::physics;
// Main import tails; each binds the original RTS export.
__declspec(naked) std::int32_t __cdecl file_read_int32_005cfd5c(PapyFile*, void*) {
    __asm jmp rts_file_read_int32_10006780
}
__declspec(naked) std::int32_t __cdecl memory_allocate_temp_005cfeee(void**, std::uint32_t) {
    __asm jmp rts_memory_allocate_temp_1000c6b0
}
__declspec(naked) void __cdecl memory_free_temp_005cfee8(void*) {
    __asm jmp rts_memory_free_temp_1000c640
}
}
