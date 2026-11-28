#include "crt_error_text.h"
#include "crt_old_small_heap.h"
#include "task_thread.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D1063..006D11B5. Keep the adjacent buffers and original written-count home.
__declspec(noinline) __declspec(safebuffers) void __cdecl crt_error_write_006d1063(std::int32_t) {
    using Word = std::uint32_t;
    auto* const arguments = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word code = *arguments;
    const Word table = reinterpret_cast<Word>(crt_error_table_0075da88);
    const Word end = reinterpret_cast<Word>(&crt_old_small_header_0075db18);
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
    Word display = reinterpret_cast<Word>(module);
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
