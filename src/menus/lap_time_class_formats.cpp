#include "lap_time_class.h"
#include "../core/game_server_session_advance.h"
namespace nr2003::menus {
// Main 004354D0, 211 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_localized_duration_unit_formatting_004354d0(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        sub esp, 0ch
        push esi
        push edi
        mov edi, dword ptr [esp + 01ch]
        cmp edi, 014h
        jl lap_label_00435590
        mov esi, dword ptr [esp + 018h]
        test esi, esi
        je lap_label_0043559d
        mov al, byte ptr [lap_class_data_008947ca]
        xor ecx, ecx
        mov dword ptr [esp + 09h], ecx
        mov byte ptr [esp + 08h], al
        mov dword ptr [esp + 0dh], ecx
        mov byte ptr [esp + 011h], cl
        call lap_class_provider_004430c0
        mov ecx, dword ptr [esp + 028h]
        test eax, eax
        je lap_label_0043554b
        mov edx, dword ptr [esp + 024h]
        mov eax, dword ptr [esp + 020h]
        push edx
        push eax
        push ecx
        lea edx, [esp + 014h]
        push offset lap_class_data_00725ec4
        push edx
        call lap_class_provider_006c4f81
        lea eax, [esp + 01ch]
        push eax
        push edi
        push esi
        push 02914h
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        add esp, 028h
        pop edi
        pop esi
        add esp, 0ch
        _emit 0xc3
    lap_label_0043554b:
        fld qword ptr [esp + 020h]
        fmul qword ptr [lap_class_data_006ee6e8]
        sub esp, 08h
        lea edx, [esp + 010h]
        fadd qword ptr [lap_class_data_006ee6e0]
        fstp qword ptr [esp]
        push ecx
        push offset lap_class_data_00725ecc
        push edx
        call lap_class_provider_006c4f81
        lea eax, [esp + 01ch]
        push eax
        push edi
        push esi
        push 02913h
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        add esp, 028h
        pop edi
        pop esi
        add esp, 0ch
        _emit 0xc3
    lap_label_00435590:
        mov eax, dword ptr [esp + 018h]
        test eax, eax
        je lap_label_0043559d
        mov word ptr [eax], 00h
    lap_label_0043559d:
        pop edi
        pop esi
        add esp, 0ch
        _emit 0xc3
    }
}
// Main 004355B0, 478 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_localized_normalized_compass_direction_004355b0(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        fld qword ptr [esp + 0ch]
        fadd qword ptr [lap_class_data_006ee730]
        fcom qword ptr [lap_class_data_006ee728]
        fnstsw ax
        and eax, 0100h
        jne lap_label_004355de
    lap_label_004355c9:
        fsub qword ptr [lap_class_data_006ee728]
        fcom qword ptr [lap_class_data_006ee728]
        fnstsw ax
        and eax, 0100h
        je lap_label_004355c9
    lap_label_004355de:
        fcom qword ptr [lap_class_data_006ea4b0]
        fnstsw ax
        test ah, 05h
        jp lap_label_00435600
    lap_label_004355eb:
        fadd qword ptr [lap_class_data_006ee728]
        fcom qword ptr [lap_class_data_006ea4b0]
        fnstsw ax
        test ah, 05h
        jnp lap_label_004355eb
        jmp lap_label_00435613
    lap_label_00435600:
        fcom qword ptr [lap_class_data_006ea4b0]
        fnstsw ax
        and eax, 0100h
        jne lap_label_004356d2
    lap_label_00435613:
        fcom qword ptr [core::session_advance_cosine_scale_006ee720]
        fnstsw ax
        test ah, 05h
        jp lap_label_004356d2
        fcom qword ptr [lap_class_data_006ea4b0]
        fnstsw ax
        and eax, 0100h
        jne lap_label_00435688
        fcom qword ptr [core::session_advance_sine_scale_006ee718]
        fnstsw ax
        test ah, 05h
        jp lap_label_00435688
        fcomp qword ptr [lap_class_data_006ee710]
        mov ecx, dword ptr [esp + 04h]
        mov dl, byte ptr [esp + 014h]
        fnstsw ax
        test ah, 05h
        mov eax, dword ptr [esp + 08h]
        push eax
        push ecx
        mov ecx, offset lap_class_data_00f72794
        jp lap_label_00435674
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 02925h
        push edx
        call lap_class_provider_005f9730
        _emit 0xc3
    lap_label_00435674:
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 02926h
        push edx
        call lap_class_provider_005f9730
        _emit 0xc3
    lap_label_00435688:
        fcom qword ptr [core::session_advance_sine_scale_006ee718]
        fnstsw ax
        and eax, 0100h
        jne lap_label_004356ba
        fcomp qword ptr [lap_class_data_006ee708]
        fnstsw ax
        test ah, 05h
        jp lap_label_004356bc
        mov dl, byte ptr [esp + 014h]
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 0292bh
        jmp lap_label_00435778
    lap_label_004356ba:
        fstp st(0)
    lap_label_004356bc:
        mov dl, byte ptr [esp + 014h]
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 02929h
        jmp lap_label_00435778
    lap_label_004356d2:
        fcom qword ptr [core::session_advance_cosine_scale_006ee720]
        fnstsw ax
        and eax, 0100h
        jne lap_label_00435736
        fcom qword ptr [lap_class_data_006ee700]
        fnstsw ax
        test ah, 05h
        jp lap_label_00435736
        fcomp qword ptr [lap_class_data_006ee6f8]
        mov ecx, dword ptr [esp + 04h]
        mov dl, byte ptr [esp + 014h]
        fnstsw ax
        test ah, 05h
        mov eax, dword ptr [esp + 08h]
        push eax
        push ecx
        mov ecx, offset lap_class_data_00f72794
        jp lap_label_00435722
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 02928h
        push edx
        call lap_class_provider_005f9730
        _emit 0xc3
    lap_label_00435722:
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 0292ah
        push edx
        call lap_class_provider_005f9730
        _emit 0xc3
    lap_label_00435736:
        fcom qword ptr [lap_class_data_006ee700]
        fnstsw ax
        and eax, 0100h
        jne lap_label_00435765
        fcomp qword ptr [lap_class_data_006ee6f0]
        fnstsw ax
        test ah, 05h
        jp lap_label_00435767
        mov dl, byte ptr [esp + 014h]
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 0292ch
        jmp lap_label_00435778
    lap_label_00435765:
        fstp st(0)
    lap_label_00435767:
        mov dl, byte ptr [esp + 014h]
        neg dl
        sbb edx, edx
        and edx, 011h
        add edx, 02927h
    lap_label_00435778:
        mov eax, dword ptr [esp + 08h]
        mov ecx, dword ptr [esp + 04h]
        push eax
        push ecx
        mov ecx, offset lap_class_data_00f72794
        push edx
        call lap_class_provider_005f9730
        _emit 0xc3
    }
}
// Main 005F99E0, 229 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_byte_localized_formatter_005f99e0(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t , ...) {
    __asm {
        mov eax, 01108h
        call lap_class_provider_006c5af0
        push ebx
        push esi
        mov esi, dword ptr [esp + 0111ch]
        test esi, esi
        jne lap_label_005f9a02
        pop esi
        xor eax, eax
        pop ebx
        add esp, 01108h
        _emit 0xc3
    lap_label_005f9a02:
        mov ebx, dword ptr [esp + 01118h]
        test ebx, ebx
        jne lap_label_005f9a1d
        mov byte ptr [esi], bl
        pop esi
        mov eax, 01h
        pop ebx
        add esp, 01108h
        _emit 0xc3
    lap_label_005f9a1d:
        mov eax, dword ptr [esp + 01120h]
        push edi
        lea ecx, [esp + 014h]
        push eax
        push ecx
        mov ecx, dword ptr [esp + 01120h]
        push ebx
        xor edi, edi
        call lap_class_provider_005f9820
        test eax, eax
        je lap_label_005f9ab9
        mov ecx, dword ptr [esp + 01124h]
        lea edx, [esp + 01128h]
        lea eax, [esp + 010h]
        mov dword ptr [esp + 010h], edx
        dec ecx
        push eax
        lea edx, [esp + 010h]
        push ecx
        push edx
        push edi
        lea eax, [esp + 024h]
        push ebx
        push eax
        push 0500h
        call dword ptr [lap_class_data_006e91f8]
        test eax, eax
        mov dword ptr [esp + 010h], edi
        jbe lap_label_005f9aa7
        mov edx, dword ptr [esp + 0ch]
        or ecx, -01h
        mov edi, edx
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        push edx
        push esi
        call lap_class_provider_006c4b00
        mov edi, dword ptr [esp + 018h]
        or ecx, -01h
        xor eax, eax
        add esp, 0ch
        repne scasb
        not ecx
        dec ecx
        mov edi, 01h
        mov byte ptr [ecx + esi], al
    lap_label_005f9aa7:
        mov ecx, dword ptr [esp + 0ch]
        push ecx
        call dword ptr [lap_class_data_006e91fc]
        test edi, edi
        jne lap_label_005f9ab9
        mov byte ptr [esi], 00h
    lap_label_005f9ab9:
        mov eax, edi
        pop edi
        pop esi
        pop ebx
        add esp, 01108h
        _emit 0xc3
    }
}
// Main 00434ED0, 101 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_localized_report_date_formatter_00434ed0(std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0ch]
        push esi
        cmp ebx, 0ah
        push edi
        jl lap_label_00434f24
        mov edi, dword ptr [esp + 010h]
        test edi, edi
        je lap_label_00434f31
        lea eax, [esp + 018h]
        push eax
        call lap_class_crt_localtime_wrapper_006c56c5
        add esp, 04h
        mov esi, eax
        call lap_class_date_order_mode_getter_00443100
        dec ebx
        push esi
        test eax, eax
        je lap_label_00434f11
        push offset lap_class_data_00725df4
        push ebx
        push edi
        call lap_class_crt_wide_time_formatter_wrapper_006c59ff
        add esp, 010h
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    lap_label_00434f11:
        push offset lap_class_data_00725e08
        push ebx
        push edi
        call lap_class_crt_wide_time_formatter_wrapper_006c59ff
        add esp, 010h
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    lap_label_00434f24:
        mov eax, dword ptr [esp + 010h]
        test eax, eax
        je lap_label_00434f31
        mov word ptr [eax], 00h
    lap_label_00434f31:
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    }
}
std::uint32_t __cdecl lap_class_date_order_mode_getter_00443100() {
    auto* mode = reinterpret_cast<volatile std::uint32_t*>(lap_class_data_00895c78);
    const auto value = *mode;
    if (value == 0) return 0;
    if (value != 1) *mode = 1;
    return 1;
}
}
