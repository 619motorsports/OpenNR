#include "rts_error_startup.h"

namespace nr2003::network {
namespace {
template<class T> T volatile& at(std::uint32_t address) {
    return *reinterpret_cast<T volatile*>(address);
}
void low_byte(std::uint32_t& target, std::uint8_t value) {
    target = (target & 0xFFFFFF00u) | value;
}
void attribute(std::uint32_t& target, std::uint8_t value) {
    target = (target & 0xFFFF00FFu) | (static_cast<std::uint32_t>(value) << 8);
}
void __cdecl character(RtsErrorRegisters* r) {
    const auto value = static_cast<std::uint8_t>(r->eax);
    if (value == '\r') { r->ebx = 0; return; }
    if (value != '\n') {
        at<std::uint16_t>(r->ebx + r->edi) = static_cast<std::uint16_t>(r->eax);
        r->ebx += 2;
        if (r->ebx < 0xA0u) return;
    }
    r->edi += 0xA0u;
    ++rts_error_window_1002bcac[3];
    if (r->edi >= rts_console_end_1002bcc6) {
        r->edi = rts_console_base_1002bcc2;
        rts_error_window_1002bcac[3] = 0;
    }
    low_byte(r->eax, ' ');
    for (std::uint32_t offset = 0x9E;; offset -= 2) {
        at<std::uint16_t>(r->edi + offset) = static_cast<std::uint16_t>(r->eax);
        if (offset == 0) break;
    }
    r->ebx = 0;
}
void __cdecl output(RtsErrorRegisters* r) {
    r->edi = static_cast<std::uint32_t>(rts_error_window_1002bcac[3]) * 0xA0u;
    r->edi += rts_console_base_1002bcc2;
    r->ebx = static_cast<std::uint32_t>(rts_error_window_1002bcac[2]) * 2u;
    attribute(r->eax, rts_error_window_1002bcac[4]);
    do {
        low_byte(r->eax, at<std::uint8_t>(r->esi++));
        rts_error_invoke(rts_error_character_10015289, r);
    } while (--r->ecx != 0);
    r->ebx >>= 1;
    rts_error_window_1002bcac[2] = static_cast<std::uint8_t>(r->ebx);
}
void __cdecl offset_output(RtsErrorRegisters* r) {
    r->edi = rts_console_base_1002bcc2;
    r->edi += r->eax;
    attribute(r->eax, rts_error_window_1002bcac[4]);
    do {
        low_byte(r->eax, at<std::uint8_t>(r->esi++));
        at<std::uint16_t>(r->edi) = static_cast<std::uint16_t>(r->eax);
        r->edi += 2;
    } while (--r->ecx != 0);
}
void __cdecl attribute_output(RtsErrorRegisters* r) {
    r->edi = rts_console_base_1002bcc2;
    r->ebx = at<std::uint32_t>(r->eax);
    attribute(r->eax, static_cast<std::uint8_t>(r->ebx));
    r->ebx >>= 16;
    r->edi += r->ebx;
    do {
        low_byte(r->eax, at<std::uint8_t>(r->esi++));
        at<std::uint16_t>(r->edi) = static_cast<std::uint16_t>(r->eax);
        r->edi += 2;
    } while (--r->ecx != 0);
}
void __cdecl window(volatile std::uint32_t* incoming) {
    const auto first = *reinterpret_cast<volatile std::uint8_t*>(incoming);
    const auto last = *reinterpret_cast<volatile std::uint8_t*>(incoming + 1);
    const auto color = *reinterpret_cast<volatile std::uint8_t*>(incoming + 2);
    rts_error_window_1002bcac[2] = 0;
    rts_error_window_1002bcac[3] = first;
    rts_error_window_1002bcac[0] = first;
    rts_error_window_1002bcac[1] = last;
    rts_error_window_1002bcac[4] = color;
    rts_error_clear_10015377();
}
void __cdecl clear() {
    auto address = rts_console_base_1002bcc2;
    address += 0xA0u * static_cast<std::uint32_t>(rts_error_window_1002bcac[0]);
    const auto last = rts_error_window_1002bcac[1];
    const auto first = rts_error_window_1002bcac[0];
    const auto rows = static_cast<std::uint8_t>(static_cast<std::uint8_t>(last - first) + 1u);
    auto count = static_cast<std::uint32_t>(rows) * 40u;
    while (count != 0) {
        at<std::uint32_t>(address) = 0x07200720;
        address += 4;
        --count;
    }
    RtsErrorRegisters r{};
    r.ecx = static_cast<std::uint32_t>(rts_error_window_1002bcac[0]) << 8;
    rts_error_invoke(rts_error_cursor_10015325, &r);
}
}

// rts.dll 10015143, 6 bytes. These are the complete native custom-register copy semantics.
__declspec(naked) void __cdecl rts_error_raw_output_10015143() {
    __asm {
        mov edi, eax
        cld
        rep movsb
        ret
    }
}
// rts.dll 10015325, 32 bytes. The legacy port setup has no OUT instruction.
__declspec(naked) void __cdecl rts_error_cursor_10015325() {
    __asm {
        mov word ptr rts_error_window_1002bcac[2], cx
        mov eax, 50h
        mul ch
        xor ebx, ebx
        mov bl, cl
        add ebx, eax
        mov dx, 3b4h
        mov ah, bh
        mov al, 0eh
        mov ah, bl
        inc eax
        ret
    }
}

#define RTS_ERROR_OUTPUT_SHELL(name, operation) \
__declspec(naked) void __cdecl name() { \
    __asm pushfd \
    __asm pushad \
    __asm cld \
    __asm mov eax, esp \
    __asm push eax \
    __asm call operation \
    __asm add esp, 4 \
    __asm test dword ptr [esp + 32], 400h \
    __asm jz forward_done \
    __asm std \
    __asm forward_done: \
    __asm popad \
    __asm lea esp, [esp + 4] \
    __asm ret \
}
// rts.dll 100150D6, 54 bytes.
RTS_ERROR_OUTPUT_SHELL(rts_error_output_100150d6, output)
// rts.dll 1001510C, 27 bytes.
RTS_ERROR_OUTPUT_SHELL(rts_error_offset_output_1001510c, offset_output)
// rts.dll 10015127, 28 bytes.
RTS_ERROR_OUTPUT_SHELL(rts_error_attribute_output_10015127, attribute_output)
// rts.dll 10015289, 78 bytes.
RTS_ERROR_OUTPUT_SHELL(rts_error_character_10015289, character)
#undef RTS_ERROR_OUTPUT_SHELL

// rts.dll 10015345, 50 bytes. All three low BYTEs precede the first global store.
__declspec(naked) void __cdecl rts_error_window_10015345(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        cld
        lea eax, [ebp + 8]
        push eax
        call window
        add esp, 4
        cld
        popad
        pop ebp
        ret
    }
}
// rts.dll 10015377, 67 bytes. Native CLD also determines the exit DF.
__declspec(naked) void __cdecl rts_error_clear_10015377() {
    __asm {
        pushad
        cld
        call clear
        cld
        popad
        ret
    }
}
}
