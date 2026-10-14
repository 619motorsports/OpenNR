#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x10024DF8, original native IAT bridge.
__declspec(naked) void __stdcall rts_profile_seh_rtl_unwind_10024df8(void*, void*, EXCEPTION_RECORD*, void*) {
    __asm { JMP dword ptr [RtlUnwind] }
}

}
