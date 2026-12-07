#include "../platform/ptr32.h"
#include "crt_error.h"
#include "crt_error_text.h"
#include "crt_old_small_heap.h"
#include "task_thread.h"
#include <intrin.h>

// === src/core/crt_error.cpp ===
namespace nr2003::core {

std::int32_t crt_application_type_0075cc24 = 2;
void (__cdecl* crt_exit_pointer_0075cc20)(std::int32_t) = crt_immediate_exit_006c7ad0;

void __cdecl crt_message_exit_006c6708(std::int32_t code) {
    if (crt_error_mode_00f9f1f8 == 1) crt_error_banner_006d102a();
    crt_error_write_006d1063(code);
    crt_exit_pointer_0075cc20(255);
}

void __cdecl crt_error_banner_006d102a() {
    if (crt_error_mode_00f9f1f8 == 1 ||
        (crt_error_mode_00f9f1f8 == 0 && crt_application_type_0075cc24 == 1)) {
        crt_error_write_006d1063(252);
        if (crt_banner_callback_00f9f4cc) crt_banner_callback_00f9f4cc();
        crt_error_write_006d1063(255);
    }
}

void __cdecl crt_immediate_exit_006c7ad0(std::int32_t code) {
    crt_finalize_exit_006c7aff(code, 1, 0);
}

}

// === src/core/crt_error_text_data.cpp ===
namespace nr2003::core {

const char crt_error_text_00700280[37] = "R6002\r\n- floating point not loaded\r\n";
const char crt_error_text_00700254[42] = "R6008\r\n- not enough space for arguments\r\n";
const char crt_error_text_00700228[44] = "R6009\r\n- not enough space for environment\r\n";
const char crt_error_text_00700204[33] = "\r\nabnormal program termination\r\n";
const char crt_error_text_007001d8[44] = "R6016\r\n- not enough space for thread data\r\n";
const char crt_error_text_007001a8[45] = "R6017\r\n- unexpected multithread lock error\r\n";
const char crt_error_text_00700184[33] = "R6018\r\n- unexpected heap error\r\n";
const char crt_error_text_00700158[41] = "R6019\r\n- unable to open console device\r\n";
const char crt_error_text_00700120[53] = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
const char crt_error_text_007000f8[38] = "R6025\r\n- pure virtual function call\r\n";
const char crt_error_text_007000c0[53] = "R6026\r\n- not enough space for stdio initialization\r\n";
const char crt_error_text_00700088[53] = "R6027\r\n- not enough space for lowio initialization\r\n";
const char crt_error_text_00700060[37] = "R6028\r\n- unable to initialize heap\r\n";
const char crt_error_text_00700050[15] = "DOMAIN error\r\n";
const char crt_error_text_00700040[13] = "SING error\r\n";
const char crt_error_text_00700030[14] = "TLOSS error\r\n";
const char crt_error_text_00758d60[3] = "\r\n";
const char crt_error_text_00700020[15] = "runtime error ";
const char crt_error_text_007002a8[37] = "Microsoft Visual C++ Runtime Library";
const char crt_error_text_007002d0[3] = "\n\n";
const char crt_error_text_007002d4[26] = "Runtime Error!\n\nProgram: ";
const char crt_error_text_007002f0[4] = "...";
const char crt_error_text_007002f4[23] = "<program name unknown>";
const char crt_error_text_00700a64[19] = "GetLastActivePopup";
const char crt_error_text_00700a78[16] = "GetActiveWindow";
const char crt_error_text_00700a88[12] = "MessageBoxA";
const char crt_error_text_00700a94[11] = "user32.dll";


}

// === src/core/crt_error_write.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D1063..006D11B5. Keep the adjacent buffers and original written-count home.
__declspec(noinline) __declspec(safebuffers) void __cdecl crt_error_write_006d1063(std::int32_t) {
    using Word = std::uint32_t;
    auto* const arguments = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word code = *arguments;
    const Word table = nr::platform::ptr_to_u32(crt_error_table_0075da88);
    const Word end = nr::platform::ptr_to_u32(&crt_old_small_header_0075db18);
    Word record = table;
    for (;;) {
        if (*reinterpret_cast<const volatile Word*>(record) == code) break;
        record += 8u;
        if (static_cast<std::int32_t>(record) >= static_cast<std::int32_t>(end)) break;
    }
    if (*reinterpret_cast<const volatile Word*>(record) != code) return;
    const Word text_slot = record + 4u;
    const Word mode = *reinterpret_cast<const volatile Word*>(&crt_error_mode_00f9f1f8);
    bool console = mode == 1;
    if (mode == 0) console = *reinterpret_cast<const volatile Word*>(&crt_application_type_0075cc24) == 1;
    if (console) {
        const Word text = *reinterpret_cast<const volatile Word*>(text_slot);
        const Word length = crt_strlen_006cbb00(reinterpret_cast<const char*>(text));
        const Word current = *reinterpret_cast<const volatile Word*>(text_slot);
        const auto handle = GetStdHandle(static_cast<DWORD>(-12));
        WriteFile(handle, reinterpret_cast<const void*>(current), length,
            reinterpret_cast<LPDWORD>(const_cast<Word*>(arguments)), nullptr);
        return;
    }
    if (code == 252u) return;
    char scratch[0x1a4];
    auto* const module = scratch;
    auto* const message = scratch + 0x104;
    if (GetModuleFileNameA(nullptr, module, 0x104) == 0)
        crt_strcpy_006d3a20(module, crt_error_text_007002f4);
    Word display = nr::platform::ptr_to_u32(module);
    if (crt_strlen_006cbb00(module) + 1u > 60u) {
        display += crt_strlen_006cbb00(module) - 59u;
        copy_n_006c4b00(reinterpret_cast<char*>(display), crt_error_text_007002f0, 3);
    }
    crt_strcpy_006d3a20(message, crt_error_text_007002d4);
    crt_strcat_006d3a30(message, reinterpret_cast<const char*>(display));
    crt_strcat_006d3a30(message, crt_error_text_007002d0);
    const Word text = *reinterpret_cast<const volatile Word*>(text_slot);
    crt_strcat_006d3a30(message, reinterpret_cast<const char*>(text));
    crt_message_box_006d75b8(message, crt_error_text_007002a8, 0x12010);
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
