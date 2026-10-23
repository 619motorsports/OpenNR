#include "lap_time_class.h"
namespace nr2003::menus {
}
namespace nr2003::network {
using namespace nr2003::menus;
// Main 006C5825, 220 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl worker_clock_006c5825(std::int32_t*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0cch
        lea eax, [ebp - 010h]
        push eax
        call dword ptr [lap_class_data_006e922c]
        lea eax, [ebp - 020h]
        push eax
        call dword ptr [lap_class_data_006e9134]
        mov ax, word ptr [ebp - 016h]
        cmp ax, word ptr [lap_class_data_00f9f1ea]
        jne lap_label_006c588a
        mov ax, word ptr [ebp - 018h]
        cmp ax, word ptr [lap_class_data_00f9f1e8]
        jne lap_label_006c588a
        mov ax, word ptr [ebp - 01ah]
        cmp ax, word ptr [lap_class_data_00f9f1e6]
        jne lap_label_006c588a
        mov ax, word ptr [ebp - 01eh]
        cmp ax, word ptr [lap_class_data_00f9f1e2]
        jne lap_label_006c588a
        mov ax, word ptr [ebp - 020h]
        cmp ax, word ptr [lap_class_data_00f9f1e0]
        jne lap_label_006c588a
        mov eax, dword ptr [lap_class_data_00f9f1d8]
        jmp lap_label_006c58cf
    lap_label_006c588a:
        lea eax, [ebp - 0cch]
        push eax
        call dword ptr [lap_class_data_006e9138]
        cmp eax, -01h
        je lap_label_006c58b7
        cmp eax, 02h
        jne lap_label_006c58b3
        cmp word ptr [ebp - 032h], 00h
        je lap_label_006c58b3
        cmp dword ptr [ebp - 024h], 00h
        je lap_label_006c58b3
        push 01h
        pop eax
        jmp lap_label_006c58ba
    lap_label_006c58b3:
        xor eax, eax
        jmp lap_label_006c58ba
    lap_label_006c58b7:
        or eax, -01h
    lap_label_006c58ba:
        push esi
        push edi
        lea esi, [ebp - 020h]
        mov edi, offset lap_class_data_00f9f1e0
        movsd
        movsd
        movsd
        movsd
        pop edi
        mov dword ptr [lap_class_data_00f9f1d8], eax
        pop esi
    lap_label_006c58cf:
        push eax
        movzx eax, word ptr [ebp - 04h]
        push eax
        movzx eax, word ptr [ebp - 06h]
        push eax
        movzx eax, word ptr [ebp - 08h]
        push eax
        movzx eax, word ptr [ebp - 0ah]
        push eax
        movzx eax, word ptr [ebp - 0eh]
        push eax
        movzx eax, word ptr [ebp - 010h]
        push eax
        call lap_crt_calendar_to_epoch_006cef83
        mov ecx, dword ptr [ebp + 08h]
        add esp, 01ch
        test ecx, ecx
        je lap_label_006c58ff
        mov dword ptr [ecx], eax
    lap_label_006c58ff:
        leave
        _emit 0xc3
    }
}
}
namespace nr2003::menus {
// Main 006C56C5, 352 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_crt_localtime_wrapper_006c56c5(std::uint32_t ) {
    __asm {
        push ebp
        mov ebp, esp
        push esi
        mov esi, dword ptr [ebp + 08h]
        cmp dword ptr [esi], 00h
        jge lap_label_006c56d8
        xor eax, eax
        jmp lap_label_006c57ea
    lap_label_006c56d8:
        call lap_crt_initialize_timezone_006ce9ab
        mov eax, dword ptr [esi]
        cmp eax, 03f480h
        jle lap_label_006c573e
        cmp eax, 07ffc0b7fh
        jge lap_label_006c573e
        sub eax, dword ptr [lap_class_data_0075d1ac]
        mov dword ptr [ebp + 08h], eax
        lea eax, [ebp + 08h]
        push eax
        call lap_crt_utc_calendar_006cae46
        cmp dword ptr [lap_class_data_0075d1b0], 00h
        pop ecx
        mov esi, eax
        je lap_label_006c57e8
        push esi
        call lap_crt_is_daylight_time_locked_006cec76
        test eax, eax
        pop ecx
        je lap_label_006c57e8
        mov eax, dword ptr [lap_class_data_0075d1b4]
        sub dword ptr [ebp + 08h], eax
        lea eax, [ebp + 08h]
        push eax
        call lap_crt_utc_calendar_006cae46
        mov esi, eax
        pop ecx
        mov dword ptr [esi + 020h], 01h
        jmp lap_label_006c57e8
    lap_label_006c573e:
        push esi
        call lap_crt_utc_calendar_006cae46
        mov esi, eax
        push esi
        call lap_crt_is_daylight_time_locked_006cec76
        pop ecx
        test eax, eax
        mov eax, dword ptr [esi]
        pop ecx
        je lap_label_006c575a
        sub eax, dword ptr [lap_class_data_0075d1b4]
    lap_label_006c575a:
        sub eax, dword ptr [lap_class_data_0075d1ac]
        push edi
        push 03ch
        mov dword ptr [ebp + 08h], eax
        pop ecx
        cdq
        mov edi, ecx
        idiv edi
        test edx, edx
        mov dword ptr [esi], edx
        jge lap_label_006c5779
        add edx, ecx
        mov dword ptr [esi], edx
        sub dword ptr [ebp + 08h], ecx
    lap_label_006c5779:
        mov eax, dword ptr [ebp + 08h]
        mov edi, ecx
        cdq
        idiv edi
        add eax, dword ptr [esi + 04h]
        mov dword ptr [ebp + 08h], eax
        cdq
        idiv edi
        pop edi
        test edx, edx
        mov dword ptr [esi + 04h], edx
        jge lap_label_006c579b
        add edx, 03ch
        mov dword ptr [esi + 04h], edx
        sub dword ptr [ebp + 08h], ecx
    lap_label_006c579b:
        mov eax, dword ptr [ebp + 08h]
        push 018h
        cdq
        idiv ecx
        pop ecx
        add eax, dword ptr [esi + 08h]
        mov dword ptr [ebp + 08h], eax
        cdq
        idiv ecx
        test edx, edx
        mov dword ptr [esi + 08h], edx
        jge lap_label_006c57bc
        add edx, ecx
        mov dword ptr [esi + 08h], edx
        sub dword ptr [ebp + 08h], ecx
    lap_label_006c57bc:
        mov eax, dword ptr [ebp + 08h]
        push 018h
        cdq
        pop ecx
        idiv ecx
        mov ecx, eax
        test ecx, ecx
        mov dword ptr [ebp + 08h], ecx
        jle lap_label_006c57ed
        mov eax, dword ptr [esi + 018h]
        push 07h
        add eax, ecx
        pop ecx
        cdq
        idiv ecx
        mov dword ptr [esi + 018h], edx
        mov eax, dword ptr [ebp + 08h]
        add dword ptr [esi + 0ch], eax
    lap_label_006c57e2:
        mov eax, dword ptr [ebp + 08h]
        add dword ptr [esi + 01ch], eax
    lap_label_006c57e8:
        mov eax, esi
    lap_label_006c57ea:
        pop esi
        pop ebp
        _emit 0xc3
    lap_label_006c57ed:
        jge lap_label_006c57e8
        mov eax, dword ptr [esi + 018h]
        push 07h
        lea eax, [eax + ecx + 07h]
        pop ecx
        cdq
        idiv ecx
        mov dword ptr [esi + 018h], edx
        mov eax, dword ptr [ebp + 08h]
        add dword ptr [esi + 0ch], eax
        mov eax, dword ptr [esi + 0ch]
        test eax, eax
        jg lap_label_006c57e2
        add eax, 01fh
        dec dword ptr [esi + 014h]
        mov dword ptr [esi + 0ch], eax
        mov dword ptr [esi + 01ch], 016ch
        mov dword ptr [esi + 010h], 0bh
        jmp lap_label_006c57e8
    }
}
// Main 006C59FF, 153 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_crt_wide_time_formatter_wrapper_006c59ff(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        and dword ptr [ebp - 04h], 00h
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 010h]
        call lap_crt_wide_length_006c5c1a
        mov ebx, dword ptr [ebp + 0ch]
        mov esi, eax
        inc esi
        lea edi, [ebx + ebx]
        push edi
        call lap_class_provider_006c683a
        pop ecx
        mov dword ptr [ebp + 0ch], eax
        test eax, eax
        pop ecx
        je lap_label_006c5a93
        add esi, esi
        push esi
        call lap_class_provider_006c683a
        test eax, eax
        pop ecx
        mov dword ptr [ebp - 08h], eax
        je lap_label_006c5a7e
        push esi
        push dword ptr [ebp + 010h]
        push eax
        call lap_crt_wide_to_bytes_locked_006cf839
        add esp, 0ch
        cmp eax, -01h
        je lap_label_006c5a7e
        push dword ptr [ebp + 014h]
        push dword ptr [ebp - 08h]
        push edi
        push dword ptr [ebp + 0ch]
        call lap_crt_strftime_006c9d14
        add esp, 010h
        test eax, eax
        je lap_label_006c5a7e
        push ebx
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        call lap_crt_bytes_to_wide_locked_006c638e
        add esp, 0ch
        cmp eax, -01h
        mov dword ptr [ebp - 04h], eax
        jne lap_label_006c5a7e
        and dword ptr [ebp - 04h], 00h
    lap_label_006c5a7e:
        push dword ptr [ebp + 0ch]
        call lap_class_provider_006c6751
        push dword ptr [ebp - 08h]
        call lap_class_provider_006c6751
        mov eax, dword ptr [ebp - 04h]
        pop ecx
        pop ecx
    lap_label_006c5a93:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    }
}
}
