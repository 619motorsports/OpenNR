#include "rts_error_startup.h"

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

// rts.dll 10014E90, 341 bytes. The 192-byte buffer and mutable cursor use the actual native frame.
__declspec(naked) void __cdecl rts_error_format_10014e90(RtsErrorRoutine, std::uint32_t, volatile std::uint32_t*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0c4h
        pushfd
        pushad
        cld
        mov eax, esp
        push eax
        lea eax, [ebp - 0c4h]
        push eax
        lea eax, [ebp + 8]
        push eax
        call format
        add esp, 12
        test dword ptr [esp + 32], 400h
        jz forward_done
        std
    forward_done:
        popad
        lea esp, [esp + 4]
        mov esp, ebp
        pop ebp
        ret
    }
}

// rts.dll 10015018, 35 bytes. Preserve EAX and the actual variadic word address.
__declspec(naked) void __cdecl rts_error_print_10015018(const char*, ...) {
    __asm {
        push ebp
        mov ebp, esp
        push eax
        cmp byte ptr rts_error_disabled_1002bcc1, 0
        jne done
        lea eax, [ebp + 8]
        push eax
        push 0
        push offset rts_error_output_100150d6
        call rts_error_format_10014e90
        add esp, 12
    done:
        pop eax
        pop ebp
        ret
    }
}
// rts.dll 1001503B, 27 bytes.
__declspec(naked) void __cdecl rts_error_offset_print_1001503b(std::uint32_t, const char*, ...) {
    __asm {
        push ebp
        mov ebp, esp
        push eax
        lea eax, [ebp + 12]
        push eax
        push dword ptr [ebp + 8]
        push offset rts_error_offset_output_1001510c
        call rts_error_format_10014e90
        add esp, 12
        pop eax
        pop ebp
        ret
    }
}
// rts.dll 10015056, 42 bytes. EDX retains the high DWORD of the actual unsigned multiply.
__declspec(naked) void __cdecl rts_error_xy_print_10015056(std::uint32_t, std::uint32_t, const char*, ...) {
    __asm {
        push ebp
        mov ebp, esp
        push eax
        push ecx
        mov eax, 0a0h
        mul dword ptr [ebp + 12]
        mov ecx, [ebp + 8]
        shl ecx, 1
        add ecx, eax
        lea eax, [ebp + 16]
        push eax
        push ecx
        push offset rts_error_offset_output_1001510c
        call rts_error_format_10014e90
        add esp, 12
        pop ecx
        pop eax
        pop ebp
        ret
    }
}
// rts.dll 10015080, 59 bytes. The packed attribute word remains in the actual native local slot.
__declspec(naked) void __cdecl rts_error_xy_attribute_print_10015080(std::uint32_t, std::uint32_t, std::uint32_t, const char*, ...) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 4
        push eax
        push ecx
        mov eax, 0a0h
        mul dword ptr [ebp + 12]
        mov ecx, [ebp + 8]
        shl ecx, 1
        add ecx, eax
        shl ecx, 16
        mov cl, [ebp + 16]
        mov [ebp - 4], ecx
        lea eax, [ebp + 20]
        lea ecx, [ebp - 4]
        push eax
        push ecx
        push offset rts_error_attribute_output_10015127
        call rts_error_format_10014e90
        add esp, 12
        pop ecx
        pop eax
        mov esp, ebp
        pop ebp
        ret
    }
}
// rts.dll 100150BB, 27 bytes.
__declspec(naked) void __cdecl rts_error_buffer_print_100150bb(std::uint32_t, const char*, ...) {
    __asm {
        push ebp
        mov ebp, esp
        push eax
        lea eax, [ebp + 12]
        push eax
        push dword ptr [ebp + 8]
        push offset rts_error_raw_output_10015143
        call rts_error_format_10014e90
        add esp, 12
        pop eax
        pop ebp
        ret
    }
}
}
