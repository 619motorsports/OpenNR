#include "rts_error_console.h"
#include "rts_error_startup.h"
#include "rts_message_format.h"
#include <windows.h>
#include <cstdarg>
#include "physics/rts_custom_memory.h"

// === src/network/rts_error_console.cpp ===
namespace nr2003::network {
namespace {
std::uint32_t word(volatile std::uint32_t* arguments, std::uint32_t index) {
    return arguments[index];
}
std::uint8_t byte(volatile std::uint32_t* arguments, std::uint32_t index) {
    return *reinterpret_cast<volatile std::uint8_t*>(arguments + index);
}
}

// NR RTS 10004CB0 is a complete one-byte RET body.
void __cdecl rts_runtime_error_end_10004cb0() {}

// rts.dll 10004CC0, 10 bytes. Read only the low BYTE of the full caller word.
void __cdecl rts_runtime_set_error_device_10004cc0(std::uint32_t value) {
    *reinterpret_cast<volatile std::uint8_t*>(rts_error_device_1002b234) =
        *reinterpret_cast<volatile std::uint8_t*>(&value);
}

// rts.dll 10015011, 6 bytes.
std::uint32_t __cdecl rts_console_get_memory_10015011() {
    return rts_console_base_1002bcc2;
}

// The five native PUSHAD bodies use these readable operations behind exact register-save shells.
static void __cdecl set_memory(volatile std::uint32_t* arguments, std::uint32_t flags) {
    const auto memory = word(arguments, 0);
    const auto step = (flags & 0x400u) != 0 ? 0xFFFFFFFEu : 2u;
    rts_console_base_1002bcc2 = memory;
    rts_console_end_1002bcc6 = memory;
    rts_console_end_1002bcc6 = rts_console_end_1002bcc6 + 0xFA0u;
    auto address = memory;
    for (std::uint32_t remaining = 0x7D0; remaining != 0; --remaining) {
        *reinterpret_cast<volatile std::uint16_t*>(address) = 0x720;
        address += step;
    }
}

static void __cdecl set_attribute(volatile std::uint32_t* arguments, std::uint32_t) {
    const auto offset = word(arguments, 0);
    const auto attribute = byte(arguments, 1);
    auto remaining = word(arguments, 2);
    auto address = rts_console_base_1002bcc2 + offset;
    do {
        *reinterpret_cast<volatile std::uint8_t*>(address) = attribute;
        address += 2;
    } while (--remaining != 0);
}

static void __cdecl xy_attribute(volatile std::uint32_t* arguments, std::uint32_t) {
    const auto x = word(arguments, 0);
    const auto y = word(arguments, 1);
    const auto attribute = byte(arguments, 2);
    auto remaining = word(arguments, 3);
    auto address = rts_console_base_1002bcc2 + y * 0xA0u + x * 2u + 1u;
    do {
        *reinterpret_cast<volatile std::uint8_t*>(address) = attribute;
        address += 2;
    } while (--remaining != 0);
}

static void __cdecl xy_character(volatile std::uint32_t* arguments, std::uint32_t) {
    const auto x = word(arguments, 0);
    const auto y = word(arguments, 1);
    const auto character = byte(arguments, 2);
    auto remaining = word(arguments, 3);
    auto address = rts_console_base_1002bcc2 + y * 0xA0u + x * 2u;
    do {
        *reinterpret_cast<volatile std::uint8_t*>(address) = character;
        address += 2;
    } while (--remaining != 0);
}

static void __cdecl xy_character_attribute(volatile std::uint32_t* arguments, std::uint32_t) {
    const auto x = word(arguments, 0);
    const auto y = word(arguments, 1);
    const auto character = byte(arguments, 2);
    const auto attribute = byte(arguments, 3);
    auto address = rts_console_base_1002bcc2 + y * 0xA0u + x * 2u;
    const auto cell = static_cast<std::uint16_t>(character | (static_cast<std::uint16_t>(attribute) << 8));
    auto remaining = word(arguments, 4);
    do {
        *reinterpret_cast<volatile std::uint16_t*>(address) = cell;
        address += 2;
    } while (--remaining != 0);
}

// rts.dll 10014FE5, 44 bytes.
void __cdecl rts_runtime_set_debug_memory_10014fe5(void* memory) {
    volatile std::uint32_t arguments[1] = {reinterpret_cast<std::uint32_t>(memory)};
    set_memory(arguments, 0u);
}

// rts.dll 100153BA, 32 bytes.
void __cdecl rts_console_set_attribute_100153ba(
    std::uint32_t offset, std::uint32_t attribute, std::uint32_t count) {
    volatile std::uint32_t arguments[3] = {offset, attribute, count};
    set_attribute(arguments, 0u);
}

// rts.dll 100153DA, 46 bytes.
void __cdecl rts_console_xy_attribute_100153da(
    std::uint32_t x, std::uint32_t y, std::uint32_t attribute, std::uint32_t count) {
    volatile std::uint32_t arguments[4] = {x, y, attribute, count};
    xy_attribute(arguments, 0u);
}

// rts.dll 10015408, 45 bytes.
void __cdecl rts_console_xy_character_10015408(
    std::uint32_t x, std::uint32_t y, std::uint32_t character, std::uint32_t count) {
    volatile std::uint32_t arguments[4] = {x, y, character, count};
    xy_character(arguments, 0u);
}

// rts.dll 10015435, 51 bytes.
void __cdecl rts_console_xy_character_attribute_10015435(
    std::uint32_t x, std::uint32_t y, std::uint32_t character, std::uint32_t attribute, std::uint32_t count) {
    volatile std::uint32_t arguments[5] = {x, y, character, attribute, count};
    xy_character_attribute(arguments, 0u);
}
}

// === src/network/rts_error_registers.cpp ===
namespace nr2003::network {

// Bridge the real register callback ABI without exposing a DF-set state to C++.
__declspec(naked) void __cdecl rts_error_invoke(RtsErrorRoutine, RtsErrorRegisters*) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        mov eax, [esp + 4]
        test dword ptr [eax + 32], 400h
        jz load_registers
        std
    load_registers:
        mov edi, [eax]
        mov esi, [eax + 4]
        mov ebp, [eax + 8]
        mov ebx, [eax + 16]
        mov edx, [eax + 20]
        mov ecx, [eax + 24]
        mov eax, [eax + 28]
        call dword ptr [esp]
        pushfd
        pushad
        cld
        mov edi, [esp + 40]
        mov eax, [esp]
        mov [edi], eax
        mov eax, [esp + 4]
        mov [edi + 4], eax
        mov eax, [esp + 8]
        mov [edi + 8], eax
        mov eax, [esp + 16]
        mov [edi + 16], eax
        mov eax, [esp + 20]
        mov [edi + 20], eax
        mov eax, [esp + 24]
        mov [edi + 24], eax
        mov eax, [esp + 28]
        mov [edi + 28], eax
        mov eax, [esp + 32]
        mov [edi + 32], eax
        add esp, 44
        popad
        pop ebp
        ret
    }
}
}

// === src/network/rts_error_formatter.cpp ===
namespace nr2003::network {
namespace {
template<class T> T volatile& at(std::uint32_t address) {
    return *reinterpret_cast<T volatile*>(address);
}
void low_byte(std::uint32_t& target, std::uint8_t value) {
    target = (target & 0xFFFFFF00u) | value;
}
void __cdecl format(volatile std::uint32_t* incoming, std::uint8_t* scratch, RtsErrorRegisters* saved) {
    RtsErrorRegisters r = *saved;
    auto& arguments = at<std::uint32_t>(reinterpret_cast<std::uint32_t>(scratch) + 192u);
    r.esi = incoming[2];
    r.edi = reinterpret_cast<std::uint32_t>(scratch);
    r.eax = r.esi + 4u;
    arguments = r.eax;
    r.esi = at<std::uint32_t>(r.esi);
    for (;;) {
        low_byte(r.eax, at<std::uint8_t>(r.esi++));
        if (static_cast<std::uint8_t>(r.eax) == 0) break;
        if (static_cast<std::uint8_t>(r.eax) != '%') {
            at<std::uint8_t>(r.edi++) = static_cast<std::uint8_t>(r.eax);
            continue;
        }
        low_byte(r.eax, at<std::uint8_t>(r.esi++));
        auto specifier = static_cast<std::uint8_t>(r.eax);
        if (specifier == 0) break;
        if (specifier == 'w') {
            low_byte(r.eax, at<std::uint8_t>(r.esi++));
            specifier = static_cast<std::uint8_t>(r.eax);
            if (specifier == 0) break;
            if (specifier == 'd' || specifier == 'u') {
                r.ebx = arguments;
                arguments = arguments + 4u;
                r.ebx = at<std::uint32_t>(r.ebx);
                r.edx = at<std::uint32_t>(r.ebx);
                r.eax = at<std::uint32_t>(r.ebx + 4u);
                rts_error_invoke(specifier == 'd' ? rts_error_signed_wide_100151e7 : rts_error_unsigned_wide_10015241, &r);
                continue;
            }
            at<std::uint16_t>(r.edi) = 0x7725;
            r.edi += 2;
        } else if (specifier == 'd' || specifier == 'u' || specifier == 'x' || specifier == 'X') {
            r.ebx = arguments;
            arguments = arguments + 4u;
            r.eax = at<std::uint32_t>(r.ebx);
            const auto routine = specifier == 'd' ? rts_error_signed_100151ad :
                specifier == 'u' ? rts_error_unsigned_1001517f :
                specifier == 'x' ? rts_error_hex_lower_10015163 : rts_error_hex_upper_10015149;
            rts_error_invoke(routine, &r);
            continue;
        } else if (specifier == 's') {
            r.ebx = arguments;
            arguments = arguments + 4u;
            r.ebx = at<std::uint32_t>(r.ebx);
            for (;;) {
                low_byte(r.eax, at<std::uint8_t>(r.ebx++));
                if (static_cast<std::uint8_t>(r.eax) == 0) break;
                at<std::uint8_t>(r.edi++) = static_cast<std::uint8_t>(r.eax);
            }
            continue;
        } else if (specifier == 'c') {
            r.ebx = arguments;
            arguments = arguments + 4u;
            low_byte(r.eax, at<std::uint8_t>(r.ebx));
        } else if (specifier != '%') {
            at<std::uint8_t>(r.edi++) = '%';
        }
        at<std::uint8_t>(r.edi++) = static_cast<std::uint8_t>(r.eax);
    }
    r.ecx = r.edi;
    r.esi = reinterpret_cast<std::uint32_t>(scratch);
    r.ecx -= r.esi;
    if (r.ecx != 0) {
        r.eax = incoming[1];
        const auto handler = reinterpret_cast<RtsErrorRoutine>(incoming[0]);
        rts_error_invoke(handler, &r);
        saved->flags = r.flags;
    }
}
}

// rts.dll 10014E90, 341 bytes.
void __cdecl rts_error_format_10014e90(
    RtsErrorRoutine handler, std::uint32_t context, volatile std::uint32_t* arguments) {
    volatile std::uint32_t incoming[3] = {
        reinterpret_cast<std::uint32_t>(handler),
        context,
        reinterpret_cast<std::uint32_t>(arguments),
    };
    std::uint8_t scratch[0xC4]{};
    RtsErrorRegisters saved{};
    format(incoming, scratch, &saved);
}

// rts.dll 10015018, 35 bytes.
void __cdecl rts_error_print_10015018(const char* format_text, ...) {
    if (rts_error_disabled_1002bcc1 != 0) return;
    rts_error_format_10014e90(
        rts_error_output_100150d6, 0u, reinterpret_cast<volatile std::uint32_t*>(&format_text));
}

// rts.dll 1001503B, 27 bytes.
void __cdecl rts_error_offset_print_1001503b(std::uint32_t offset, const char* format_text, ...) {
    rts_error_format_10014e90(
        rts_error_offset_output_1001510c, offset, reinterpret_cast<volatile std::uint32_t*>(&format_text));
}

// rts.dll 10015056, 42 bytes.
void __cdecl rts_error_xy_print_10015056(std::uint32_t x, std::uint32_t y, const char* format_text, ...) {
    const std::uint32_t offset = y * 0xA0u + (x << 1);
    rts_error_format_10014e90(
        rts_error_offset_output_1001510c, offset, reinterpret_cast<volatile std::uint32_t*>(&format_text));
}

// rts.dll 10015080, 59 bytes.
void __cdecl rts_error_xy_attribute_print_10015080(
    std::uint32_t x, std::uint32_t y, std::uint32_t attribute, const char* format_text, ...) {
    const std::uint32_t offset = y * 0xA0u + (x << 1);
    std::uint32_t packed = (offset << 16) | (attribute & 0xFFu);
    rts_error_format_10014e90(
        rts_error_attribute_output_10015127,
        reinterpret_cast<std::uint32_t>(&packed),
        reinterpret_cast<volatile std::uint32_t*>(&format_text));
}

// rts.dll 100150BB, 27 bytes.
void __cdecl rts_error_buffer_print_100150bb(std::uint32_t destination, const char* format_text, ...) {
    rts_error_format_10014e90(
        rts_error_raw_output_10015143, destination, reinterpret_cast<volatile std::uint32_t*>(&format_text));
}
}

// === src/network/rts_error_debugger.cpp ===
namespace nr2003::network {
namespace {
void __cdecl debugger(char* buffer, const char* pattern, const void* arguments) {
    struct {
        decltype(&::OutputDebugStringA) volatile output;
        char* volatile buffer;
    } captured;
    captured.buffer = buffer;
    rts_format_buffer_arguments_10016e7c(captured.buffer, pattern, arguments);
    captured.output = &::OutputDebugStringA;
    captured.output(captured.buffer);
    captured.output(rts_error_newline_1002b240);
}
}

// rts.dll 10004ED0, 61 bytes. Keep the actual 256-byte stack buffer.
void __cdecl rts_error_debugger_print_10004ed0(const char* pattern, ...) {
    char buffer[256];
    std::va_list arguments;
    va_start(arguments, pattern);
    debugger(buffer, pattern, arguments);
    va_end(arguments);
}

// rts.dll 10016E7C, 81 bytes. Only four fields of the native 32-byte stream receive initial values.
std::int32_t __cdecl rts_format_buffer_arguments_10016e7c(char* output, const char* pattern, const void* arguments) {
    struct {
        nr::physics::RtsFile stream;
        volatile std::int32_t result;
    } captured;
    auto& stream = captured.stream;
    const auto target = static_cast<char* volatile&>(output);
    const auto actual_arguments = static_cast<const void* volatile&>(arguments);
    stream.base = target;
    stream.cursor = target;
    const auto actual_pattern = static_cast<const char* volatile&>(pattern);
    stream.flags = 0x42;
    stream.count = 0x7FFFFFFF;
    captured.result = rts_format_stream_10018459(&stream, actual_pattern, actual_arguments);
    const auto remaining = static_cast<std::uint32_t>(stream.count) - 1u;
    stream.count = static_cast<std::int32_t>(remaining);
    if (static_cast<std::int32_t>(remaining) >= 0) {
        *reinterpret_cast<volatile std::uint8_t*>(stream.cursor) &= 0;
    } else {
        rts_flush_character_10018341(0, &stream);
    }
    return captured.result;
}
}

// === src/network/rts_error_startup.cpp ===
namespace nr2003::network {
namespace {
void __cdecl begin(volatile std::uint8_t* scratch) {
    rts_error_callback_1003bd6c = reinterpret_cast<RtsErrorRoutine>(rts_runtime_set_debug_memory_10014fe5);
    rts_error_callback_1003bd58 = reinterpret_cast<RtsErrorRoutine>(rts_console_get_memory_10015011);
    rts_error_callback_1003bd70 = reinterpret_cast<RtsErrorRoutine>(rts_error_print_10015018);
    rts_error_callback_1003bd3c = rts_error_return_10004f10;
    rts_error_callback_1003bd5c = reinterpret_cast<RtsErrorRoutine>(rts_error_offset_print_1001503b);
    rts_error_callback_1003bd50 = reinterpret_cast<RtsErrorRoutine>(rts_error_buffer_print_100150bb);
    rts_error_callback_1003bd4c = rts_error_return_10015017;
    rts_error_callback_1003bd44 = rts_error_return_10004f50;
    rts_error_callback_1003bd40 = reinterpret_cast<RtsErrorRoutine>(rts_error_window_10015345);
    rts_error_callback_1003bd64 = rts_error_clear_10015377;
    rts_error_callback_1003bd60 = reinterpret_cast<RtsErrorRoutine>(rts_console_set_attribute_100153ba);
    rts_error_callback_1003bd30 = reinterpret_cast<RtsErrorRoutine>(rts_error_xy_print_10015056);
    rts_error_callback_1003bd48 = reinterpret_cast<RtsErrorRoutine>(rts_error_xy_attribute_print_10015080);
    rts_error_callback_1003bd34 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_attribute_100153da);
    rts_error_callback_1003bd38 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_character_10015408);
    rts_error_callback_1003bd68 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_character_attribute_10015435);
    std::uint32_t index = 0;
    std::uint8_t value;
    do {
        value = *reinterpret_cast<volatile std::uint8_t*>(rts_error_device_1002b234 + index);
        *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uint32_t>(scratch) + index) = value;
        ++index;
    } while (value != 0);
    switch (*scratch) {
    case 'A': case 'a': rts_error_kind_1002b238 = 1; break;
    case 'C': case 'c': rts_error_kind_1002b238 = 3; break;
    case 'F': case 'f': rts_error_kind_1002b238 = 2; break;
    case 'N': case 'n': rts_error_kind_1002b238 = 0; break;
    default: break;
    }
    if (nr::physics::rts_memory_windows_version_10014b60() != 3) return;
    const auto getter = reinterpret_cast<std::uint32_t (__cdecl*)()>(rts_error_callback_1003bd58);
    if (getter() != 0xB0000) return;
    rts_error_callback_1003bd70 = reinterpret_cast<RtsErrorRoutine>(rts_error_debugger_print_10004ed0);
    rts_error_callback_1003bd3c = rts_error_return_10004f10;
    rts_error_callback_1003bd5c = rts_error_return_10004f20;
    rts_error_callback_1003bd50 = rts_error_return_10004f30;
    rts_error_callback_1003bd4c = rts_error_return_10004f40;
    rts_error_callback_1003bd44 = rts_error_return_10004f50;
    rts_error_callback_1003bd40 = rts_error_return_10004f60;
    rts_error_callback_1003bd64 = rts_error_return_10004f70;
    rts_error_callback_1003bd60 = rts_error_return_10004f80;
    rts_error_callback_1003bd30 = rts_error_return_10004f90;
    rts_error_callback_1003bd48 = rts_error_return_10004fa0;
    rts_error_callback_1003bd34 = rts_error_return_10004fb0;
    rts_error_callback_1003bd38 = rts_error_return_10004fc0;
    rts_error_callback_1003bd68 = rts_error_return_10004fd0;
}
}

// rts.dll 10004CD0, 437 bytes.
std::uint32_t __cdecl rts_runtime_error_begin_10004cd0() {
    std::uint8_t scratch[4]{};
    begin(scratch);
    return 1;
}

// Stock disassembly shows these fourteen callbacks contain only RET.
void __cdecl rts_error_return_10015017() {}
void __cdecl rts_error_return_10004f10() {}
void __cdecl rts_error_return_10004f20() {}
void __cdecl rts_error_return_10004f30() {}
void __cdecl rts_error_return_10004f40() {}
void __cdecl rts_error_return_10004f50() {}
void __cdecl rts_error_return_10004f60() {}
void __cdecl rts_error_return_10004f70() {}
void __cdecl rts_error_return_10004f80() {}
void __cdecl rts_error_return_10004f90() {}
void __cdecl rts_error_return_10004fa0() {}
void __cdecl rts_error_return_10004fb0() {}
void __cdecl rts_error_return_10004fc0() {}
void __cdecl rts_error_return_10004fd0() {}

}
