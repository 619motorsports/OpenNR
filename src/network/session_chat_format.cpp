#include "session_chat.h"
#include "core/crt_formatted_output.h"

namespace nr2003::network {
// NR2003.exe 005B5FC0..005B602C. Preserve late reads after the first formatter call.
__declspec(noinline) std::uint32_t __cdecl format_client_text_005b5fc0(
    char*, std::int32_t, const char*, std::uint32_t, const char*) {
    char format[32];
    struct Capture { char* output; const char* prefix; const char* text; std::uint32_t type, size; } volatile saved;
    __asm {
        mov eax, [ebp + 0Ch]
        mov saved.size, eax
    }
    if (static_cast<std::int32_t>(saved.size) <= 16) {
        __asm {
            mov eax, [ebp + 8]
            mov saved.output, eax
        }
        *reinterpret_cast<volatile char*>(saved.output) = 0;
        return 0;
    }
    core::format_006c4f81(format, client_text_format_007522fc, saved.size - 15u);
    __asm {
        mov eax, [ebp + 10h]
        mov saved.prefix, eax
    }
    auto trimmed = saved.prefix;
    while (*reinterpret_cast<const volatile char*>(trimmed) == ' ') ++trimmed;
    __asm {
        mov ecx, [ebp + 18h]
        mov saved.text, ecx
        mov edx, [ebp + 14h]
        mov saved.type, edx
        mov ecx, [ebp + 8]
        mov saved.output, ecx
    }
    core::format_006c4f81(saved.output, format, saved.type & 0xFFu, trimmed, saved.text);
    return 1;
}

// NR2003.exe 00574370..005743A1. The second flag read is conditional.
std::uint8_t* __cdecl client_model_record_00574370(std::uint32_t index) {
    const auto offset = index * 0xCEu;
    const auto address = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(client_model_records_00c72730)) + offset;
    if (!*reinterpret_cast<volatile std::uint8_t*>(address) &&
        !*reinterpret_cast<volatile std::uint8_t*>(address + 1u)) return nullptr;
    return reinterpret_cast<std::uint8_t*>(address + 7u);
}

// NR2003.exe 0055C800..0055C805.
messageQueue* __cdecl client_local_queue_0055c800() {
    return reinterpret_cast<messageQueue*>(client_message_queue_00c067ec);
}

// NR2003.exe 0055C810..0055C815.
messageQueue* __cdecl client_formatted_queue_0055c810() {
    return reinterpret_cast<messageQueue*>(formatted_message_queue_00c06808);
}
}
