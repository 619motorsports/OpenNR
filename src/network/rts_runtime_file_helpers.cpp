#include "rts_runtime_startup.h"
#include "../physics/rts_profile_construction.h"
#include <windows.h>
#include "rts_message_format.h"
#include "../physics/rts_startup_providers.h"
#include <cstdarg>
#include "../physics/rts_native_scan.h"
#include "../physics/rts_profile_command_line.h"
#include <intrin.h>
#include "../physics/rts_custom_memory.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_tree_lifecycle.h"

namespace nr2003::network {

// rts.dll 10007A00, 19 bytes. Each native slot has a DWORD pointer and a BYTE flag.
void __thiscall RtsOpenFilePool::clear_10007a00() {
    auto* slot = reinterpret_cast<std::uint8_t*>(this);
    for (std::uint32_t remaining = 20; remaining != 0; --remaining, slot += 5) {
        *reinterpret_cast<volatile std::uint8_t*>(slot + 4) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(slot) = 0;
    }
}

// rts.dll 10007A20, 27 bytes. Scan all twenty flags even after an occupied slot.
std::uint32_t __thiscall RtsOpenFilePool::released_10007a20() {
    auto* flag = reinterpret_cast<const volatile std::uint8_t*>(this) + 4;
    std::uint32_t result = 1;
    for (std::uint32_t remaining = 20; remaining != 0; --remaining, flag += 5) {
        if (*flag == 1) result = 0;
    }
    return result;
}

// rts.dll 10007A60, 1 byte. The original body is RET.
void __cdecl rts_file_stop_log_10007a60(std::uint32_t) {}

// rts.dll 10012EE0, 6 bytes. The returned native buffer has no proven complete extent.
const char* __cdecl rts_file_main_command_10012ee0() {
    return rts_runtime_executable_1004e238;
}

}

namespace nr::physics {

// rts.dll 10007A70, 3 bytes. The original body returns zero in AL.
std::uint8_t __cdecl rts_file_log_enabled_10007a70() { return 0; }

// rts.dll 10007A80, 1 byte. The original body is RET.
void __cdecl rts_file_log_10007a80(const char*, ...) {}

}

