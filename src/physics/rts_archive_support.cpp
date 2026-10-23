#include "rts_archive_manager.h"

namespace nr::physics {
using namespace archive_detail;

// rts.dll 10007A50, the complete three-byte partial-AL result.
__declspec(naked) std::uint8_t __cdecl rts_archive_log_enabled_10007a50() {
    __asm { xor al, al }
    __asm { _emit 0xc3 }
}

// rts.dll 1001699A, 40 bytes.
std::uint32_t __cdecl rts_archive_is_upper_1001699a(std::int32_t character) {
    if (field<std::int32_t>(&rts_profile_multibyte_width_1002c83c) > 1) return rts_isctype(character, 1);
    auto* table = field<void*>(&rts_profile_character_pointer_1002c630);
    return field<std::uint8_t>(table, static_cast<std::uint32_t>(character) * 2u) & 1u;
}

// rts.dll 10006760, 27 bytes. Retain the original nested read packet and full status normalization.
__declspec(naked) std::uint32_t __cdecl rts_archive_read_int16_10006760(void*, void*) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        mov ecx, dword ptr [esp + 04h]
        push 02h
        push eax
        push ecx
        call rts_profile_read_file_10006680
        add esp, 0ch
        dec eax
        neg eax
        sbb eax, eax
        inc eax
        ret
    }
}

// rts.dll 100067E0, 27 bytes. Retain the original nested read packet and full status normalization.
__declspec(naked) std::uint32_t __cdecl rts_archive_read_uint32_100067e0(void*, void*) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        mov ecx, dword ptr [esp + 04h]
        push 04h
        push eax
        push ecx
        call rts_profile_read_file_10006680
        add esp, 0ch
        dec eax
        neg eax
        sbb eax, eax
        inc eax
        ret
    }
}

// rts.dll 10009270, 40 bytes.
void __cdecl rts_archive_log_text_10009270(void* file, const char* text) {
    if (file == nullptr) return;
    const auto count = length(text);
    rts_archive_file_write_10006a80(file, text, count);
}

// rts.dll 100091F0, 119 bytes. The name read follows the formatter callback.
__declspec(noinline) void __cdecl rts_archive_log_name_100091f0(void*, const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    if (file == nullptr) return;
    char buffer[128];
    nr2003::network::rts_format_buffer_100166e0(buffer, rts_archive_log_prefix_1002b414);
    auto* destination = add(buffer, length(buffer));
    auto* source = reinterpret_cast<const char*>(words[1]);
    auto byte = field<std::int8_t>(const_cast<char*>(source));
    while (byte != 0) {
        if (byte >= 'A' && byte <= 'Z') byte += 32;
        field<std::uint8_t>(destination) = static_cast<std::uint8_t>(byte);
        ++source;
        destination = add(destination, 1);
        byte = field<std::int8_t>(const_cast<char*>(source));
    }
    field<std::uint8_t>(destination) = 10;
    field<std::uint8_t>(destination, 1) = 0;
    rts_archive_log_text_10009270(file, buffer);
}
}
