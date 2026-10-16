#include "rts_error_console.h"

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

// rts.dll 10014FE5, 44 bytes. Preserve every GPR and pass the actual incoming argument address.
__declspec(naked) void __cdecl rts_runtime_set_debug_memory_10014fe5(void*) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        pushfd
        cld
        push dword ptr [esp]
        lea eax, [ebp + 8]
        push eax
        call set_memory
        add esp, 8
        pop edx
        test edx, 400h
        jz forward_done
        std
    forward_done:
        popad
        pop ebp
        ret
    }
}

// rts.dll 100153BA, 32 bytes. The shell preserves the native PUSHAD contract.
__declspec(naked) void __cdecl rts_console_set_attribute_100153ba(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        pushfd
        cld
        push dword ptr [esp]
        lea eax, [ebp + 8]
        push eax
        call set_attribute
        add esp, 8
        pop edx
        test edx, 400h
        jz forward_done
        std
    forward_done:
        popad
        pop ebp
        ret
    }
}

// rts.dll 100153DA, 46 bytes.
__declspec(naked) void __cdecl rts_console_xy_attribute_100153da(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        pushfd
        cld
        push dword ptr [esp]
        lea eax, [ebp + 8]
        push eax
        call xy_attribute
        add esp, 8
        pop edx
        test edx, 400h
        jz forward_done
        std
    forward_done:
        popad
        pop ebp
        ret
    }
}

// rts.dll 10015408, 45 bytes.
__declspec(naked) void __cdecl rts_console_xy_character_10015408(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        pushfd
        cld
        push dword ptr [esp]
        lea eax, [ebp + 8]
        push eax
        call xy_character
        add esp, 8
        pop edx
        test edx, 400h
        jz forward_done
        std
    forward_done:
        popad
        pop ebp
        ret
    }
}

// rts.dll 10015435, 51 bytes.
__declspec(naked) void __cdecl rts_console_xy_character_attribute_10015435(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        pushfd
        cld
        push dword ptr [esp]
        lea eax, [ebp + 8]
        push eax
        call xy_character_attribute
        add esp, 8
        pop edx
        test edx, 400h
        jz forward_done
        std
    forward_done:
        popad
        pop ebp
        ret
    }
}
}
