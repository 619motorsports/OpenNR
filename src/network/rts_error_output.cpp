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

// rts.dll 10015143, 6 bytes. Portable raw byte copy.
void __cdecl rts_error_raw_output_10015143() {
    RtsErrorRegisters* const r = rts_error_active_registers;
    if (!r) return;
    r->edi = r->eax;
    while (r->ecx != 0) {
        at<std::uint8_t>(r->edi++) = at<std::uint8_t>(r->esi++);
        --r->ecx;
    }
}
// rts.dll 10015325, 32 bytes. Portable cursor position update.
void __cdecl rts_error_cursor_10015325() {
    RtsErrorRegisters* const r = rts_error_active_registers;
    if (!r) return;
    const std::uint16_t cx = static_cast<std::uint16_t>(r->ecx & 0xffffu);
    rts_error_window_1002bcac[2] = static_cast<std::uint8_t>(cx & 0xffu);
    rts_error_window_1002bcac[3] = static_cast<std::uint8_t>((cx >> 8) & 0xffu);
    const std::uint32_t row = (cx >> 8) & 0xffu;
    const std::uint32_t col = cx & 0xffu;
    const std::uint32_t pos = row * 0x50u + col;
    r->ebx = pos;
    r->edx = (r->edx & 0xffff0000u) | 0x3b4u;
    r->eax = ((pos & 0xffu) << 8) | 0x0fu;
}

#define RTS_ERROR_OUTPUT_SHELL(name, operation) \
void __cdecl name() { \
    if (rts_error_active_registers) operation(rts_error_active_registers); \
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

// rts.dll 10015345, 50 bytes.
void __cdecl rts_error_window_10015345(std::uint32_t first, std::uint32_t last, std::uint32_t color) {
    volatile std::uint32_t incoming[3] = {first, last, color};
    window(incoming);
}
// rts.dll 10015377, 67 bytes.
void __cdecl rts_error_clear_10015377() {
    clear();
}
}
