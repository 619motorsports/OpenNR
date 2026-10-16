#include "rts_error_startup.h"

namespace nr2003::network {
namespace {
template<class T> T volatile& at(std::uint32_t address) {
    return *reinterpret_cast<T volatile*>(address);
}
void low_byte(std::uint32_t& target, std::uint8_t value) {
    target = (target & 0xFFFFFF00u) | value;
}
void __cdecl lower_hex(RtsErrorRegisters* r) {
    r->ecx = 8;
    r->edx = r->eax;
    do {
        r->edx = (r->edx << 4) | (r->edx >> 28);
        r->eax = r->edx & 15;
        low_byte(r->eax, rts_error_hex_1002bcb1[r->eax]);
        at<std::uint8_t>(r->edi++) = static_cast<std::uint8_t>(r->eax);
    } while (--r->ecx != 0);
}
void decimal(RtsErrorRegisters* r, bool signed_value, bool wide) {
    auto low_word = r->eax;
    auto high = wide ? r->edx : 0u;
    if (signed_value && static_cast<std::int32_t>(wide ? high : low_word) < 0) {
        at<std::uint8_t>(r->edi++) = '-';
        if (wide) { low_word = ~low_word + 1u; high = ~high + (low_word == 0 ? 1u : 0u); }
        else low_word = 0u - low_word;
    }
    std::uint8_t digits[24];
    std::uint32_t count = 0;
    do {
        const auto next_high = high / 10u;
        auto remainder = high % 10u;
        std::uint32_t next_low;
        // The native two-DIV wide step keeps the second quotient within one DWORD.
        __asm {
            mov eax, low_word
            mov edx, remainder
            mov ecx, 10
            div ecx
            mov next_low, eax
            mov remainder, edx
        }
        digits[count++] = static_cast<std::uint8_t>(remainder + '0');
        low_word = next_low;
        high = next_high;
        r->edx = remainder + '0';
    } while (high != 0 || low_word != 0);
    r->eax = 0;
    r->ebx = 10;
    do {
        low_byte(r->eax, digits[--count]);
        at<std::uint8_t>(r->edi++) = static_cast<std::uint8_t>(r->eax);
    } while (count != 0);
    r->ecx = 0;
}
void __cdecl unsigned_decimal(RtsErrorRegisters* r) { decimal(r, false, false); }
void __cdecl signed_decimal(RtsErrorRegisters* r) { decimal(r, true, false); }
void __cdecl signed_wide(RtsErrorRegisters* r) { decimal(r, true, true); }
void __cdecl unsigned_wide(RtsErrorRegisters* r) { decimal(r, false, true); }
}

// rts.dll 10015149, 26 bytes. Keep the actual DAA/ADD/ADC conversion and partial EAX.
__declspec(naked) void __cdecl rts_error_hex_upper_10015149() {
    __asm {
        mov ecx, 8
        mov edx, eax
    digit:
        rol edx, 4
        mov al, dl
        and al, 0fh
        daa
        add al, 0f0h
        adc al, 40h
        mov [edi], al
        inc edi
        dec ecx
        jnz digit
        _emit 0c3h
    }
}

// The shells retain every untouched GPR and entry DF, not arithmetic flags.
#define RTS_ERROR_NUMERIC_SHELL(name, operation) \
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
// rts.dll 10015163, 28 bytes.
RTS_ERROR_NUMERIC_SHELL(rts_error_hex_lower_10015163, lower_hex)
// rts.dll 1001517F, 46 bytes.
RTS_ERROR_NUMERIC_SHELL(rts_error_unsigned_1001517f, unsigned_decimal)
// rts.dll 100151AD, 58 bytes.
RTS_ERROR_NUMERIC_SHELL(rts_error_signed_100151ad, signed_decimal)
// rts.dll 100151E7, 90 bytes.
RTS_ERROR_NUMERIC_SHELL(rts_error_signed_wide_100151e7, signed_wide)
// rts.dll 10015241, 72 bytes.
RTS_ERROR_NUMERIC_SHELL(rts_error_unsigned_wide_10015241, unsigned_wide)
#undef RTS_ERROR_NUMERIC_SHELL
}
