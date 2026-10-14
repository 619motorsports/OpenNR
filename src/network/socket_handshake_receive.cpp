#include "socket_handshake.h"
#include "crc32.h"
#include "context_protocol.h"
#include "core/series_profiles.h"
#include "core/series_selection.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::format_006c4f81;
using nr2003::core::compare_strings_006c6530;

// Preserve CMP AX's original accumulator-form encoding.
__declspec(naked) void __cdecl socket_receive_phase_005c63a0(SocketObject*) {
    __asm {
        sub esp, 0x344
        push ebx
        push ebp
        push esi
        push edi
        mov edi, dword ptr [esp + 0x358]
        push edi
        call socket_phase_005c6ba0
        add esp, 0x4
        sub eax, 0x0
        je handshake_5c686f
        dec eax
        je handshake_5c64da
        dec eax
        jne handshake_5c6b12
        mov eax, dword ptr [edi + 0x8]
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        je handshake_5c6448
        lea ecx, [esp + 0x10]
        push ecx
        push edi
        call receive_packet_005c5930
        add esp, 0x8
        test al, al
        je handshake_5c6b12
        mov edx, dword ptr [edi + 0x8]
        push 0x19
        add edx, 0x127
        push offset client_identity_007530f8
        push edx
        call compare_packet_text_006d8090
        add esp, 0xc
        test eax, eax
        jne handshake_5c6b12
        push 0x2
        push edi
        call set_socket_state_005c6b70
        mov al, byte ptr [connection_log_flag_00f45ed9]
        add esp, 0x8
        test al, al
        je handshake_5c6b12
        push 0x0
        push 0x409
        push edi
        call report_socket_005c2ff0
        add esp, 0xc
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6448:
        lea eax, [esp + 0x10]
        push eax
        push edi
        call receive_packet_005c5930
        add esp, 0x8
        test al, al
        je handshake_5c6b12
        mov eax, dword ptr [edi + 0x8]
        mov esi, dword ptr [esp + 0x10]
        add eax, 0x127
        xor ecx, ecx
        test esi, esi
        jle handshake_5c6490
    handshake_5c6470:
        mov dl, byte ptr [eax]
        test dl, dl
        je handshake_5c6481
        cmp dl, 0x3a
        je handshake_5c6481
        inc eax
        inc ecx
        cmp ecx, esi
        jl handshake_5c6470
    handshake_5c6481:
        test ecx, ecx
        jle handshake_5c6490
        cmp ecx, esi
        jge handshake_5c6490
        cmp byte ptr [eax], 0x3a
        jne handshake_5c6490
        inc eax
        inc ecx
    handshake_5c6490:
        sub esi, ecx
        cmp esi, 0x19
        jb handshake_5c64af
        push 0x19
        push offset server_identity_007530dc
        push eax
        call compare_packet_text_006d8090
        add esp, 0xc
        test eax, eax
        je handshake_5c6b12
    handshake_5c64af:
        push 0x2
        push edi
        call set_socket_state_005c6b70
        push 0x0
        push 0x409
        push edi
        call report_socket_005c2ff0
        push 0x1
        push edi
        call set_socket_phase_005c6b90
        add esp, 0x1c
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c64da:
        mov ebp, dword ptr [edi + 0x8]
        lea ecx, [esp + 0x48]
        push ecx
        push 0x4004667f
        mov edx, dword ptr [ebp + 0x8]
        push edx
        call ioctl_native_socket_006c377c
        cmp eax, -0x1
        je handshake_5c6817
        mov eax, dword ptr [esp + 0x48]
        test eax, eax
        jbe handshake_5c6b12
        mov edx, dword ptr [packet_config_0075316c + 0x4]
        lea eax, [esp + 0x14]
        lea ecx, [esp + 0x38]
        push eax
        push ecx
        mov dword ptr [esp + 0x1c], 0x10
        mov ecx, dword ptr [ebp + 0x8]
        push 0x0
        lea eax, [esp + 0x58]
        push edx
        push eax
        push ecx
        call receive_native_datagram_006c37b2
        cmp eax, -0x1
        mov dword ptr [esp + 0x10], eax
        je handshake_5c679c
        lea edx, [esp + 0x10]
        lea eax, [esp + 0x4c]
        push edx
        push eax
        call accept_packet_crc_005c5a00
        add esp, 0x8
        test al, al
        mov al, byte ptr [ebp + 0xf5]
        je handshake_5c6770
        test al, al
        je handshake_5c661c
        mov edx, dword ptr [esp + 0x38]
        lea esi, [ebp + 0xd8]
        mov ecx, esi
        push 0x0
        mov dword ptr [ecx], edx
        mov eax, dword ptr [esp + 0x40]
        mov dword ptr [ecx + 0x4], eax
        mov edx, dword ptr [esp + 0x44]
        mov dword ptr [ecx + 0x8], edx
        mov eax, dword ptr [esp + 0x48]
        mov dword ptr [ecx + 0xc], eax
        call set_native_socket_error_006c37ac
        mov ecx, dword ptr [ebp + 0x8]
        push 0x10
        push esi
        push ecx
        call connect_native_socket_006c37d0
        cmp eax, -0x1
        jne handshake_5c65ea
        call get_native_socket_error_006c3794
        cmp eax, 0x2733
        je handshake_5c65ea
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je handshake_5c6b12
        call get_native_socket_error_006c3794
        push eax
        lea edx, [esp + 0x1c]
        push offset connect_error_format_007537ac
        push edx
        call format_006c4f81
        lea eax, [esp + 0x24]
        push eax
        push 0x40e
        push edi
        call report_socket_005c2ff0
        add esp, 0x18
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c65ea:
        lea ecx, [esp + 0x18]
        push esi
        push ecx
        call decode_socket_address_005c84b0
        lea edx, [esp + 0x20]
        add ebp, 0xf7
        push edx
        push ebp
        call format_socket_address_005c8410
        push 0x2
        push edi
        call set_socket_phase_005c6b90
        add esp, 0x18
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c661c:
        xor esi, esi
        lea ecx, [esp + 0x4c]
        xor edx, edx
    handshake_5c6624:
        mov al, byte ptr [ecx]
        test al, al
        je handshake_5c6645
        cmp al, 0x3a
        je handshake_5c6645
        cmp al, 0x30
        jl handshake_5c6641
        cmp al, 0x39
        jg handshake_5c6641
        movsx ax, al
        lea esi, [esi + 4*esi]
        lea esi, [eax + 2*esi - 0x30]
    handshake_5c6641:
        inc ecx
        inc edx
        jmp handshake_5c6624
    handshake_5c6645:
        test edx, edx
        jle handshake_5c6655
        cmp edx, dword ptr [esp + 0x10]
        jge handshake_5c6655
        cmp byte ptr [ecx], 0x3a
        jne handshake_5c6655
        inc ecx
    handshake_5c6655:
        push offset full_reply_007537b0
        push ecx
        call compare_strings_006c6530
        add esp, 0x8
        test eax, eax
        je handshake_5c6742
        mov ax, word ptr [esp + 0x38]
        _emit 0x66
        _emit 0x3D
        _emit 0x02
        _emit 0x00
        jne handshake_5c6683
        push esi
        call network_native_short_006c37ca
        mov word ptr [esp + 0x3a], ax
        jmp handshake_5c6694
    handshake_5c6683:
        _emit 0x66
        _emit 0x3D
        _emit 0x06
        _emit 0x00
        jne handshake_5c6694
        push esi
        call network_native_short_006c37ca
        mov word ptr [esp + 0x44], ax
    handshake_5c6694:
        mov ecx, dword ptr [esp + 0x14]
        lea ebx, [ebp + 0xd8]
        mov edx, ecx
        lea esi, [esp + 0x38]
        mov edi, ebx
        push 0x0
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        and ecx, 0x3
        rep movsb
        call set_native_socket_error_006c37ac
        mov eax, dword ptr [ebp + 0x8]
        push 0x10
        push ebx
        push eax
        call connect_native_socket_006c37d0
        cmp eax, -0x1
        jne handshake_5c6718
        call get_native_socket_error_006c3794
        cmp eax, 0x2733
        je handshake_5c6718
        call get_native_socket_error_006c3794
        push eax
        lea ecx, [esp + 0x1c]
        push offset reply_error_format_007537b8
        push ecx
        call format_006c4f81
        mov esi, dword ptr [esp + 0x364]
        lea edx, [esp + 0x24]
        push edx
        push 0x40e
        push esi
        call report_socket_005c2ff0
        push 0x4
        push esi
        call set_socket_state_005c6b70
        add esp, 0x20
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6718:
        mov esi, dword ptr [esp + 0x358]
        push 0x2
        push esi
        call set_socket_phase_005c6b90
        mov eax, dword ptr [esi + 0x8]
        add esp, 0x8
        pop edi
        pop esi
        pop ebp
        mov dword ptr [eax + 0xec], 0x0
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6742:
        push 0x0
        push 0x463
        push edi
        call report_socket_005c2ff0
        push 0x463
        push edi
        call set_socket_error_005c3170
        push 0x4
        push edi
        call set_socket_state_005c6b70
        add esp, 0x1c
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6770:
        test al, al
        je handshake_5c6781
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je handshake_5c6b12
    handshake_5c6781:
        push 0x0
        push 0x3fa
        push edi
        call report_socket_005c2ff0
        add esp, 0xc
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c679c:
        push 0x4
        push edi
        call set_socket_state_005c6b70
        add esp, 0x8
        call get_native_socket_error_006c3794
        cmp eax, 0x2738
        jne handshake_5c67ce
        push 0x0
        push 0x3f7
        push edi
        call report_socket_005c2ff0
        add esp, 0xc
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c67ce:
        mov ecx, dword ptr [edi + 0x8]
        mov dl, byte ptr [ecx + 0xf5]
        test dl, dl
        je handshake_5c67e9
        mov cl, byte ptr [connection_log_flag_00f45ed9]
        test cl, cl
        je handshake_5c6b12
    handshake_5c67e9:
        push eax
        lea edx, [esp + 0x1c]
        push offset bind_error_format_007537bc
        push edx
        call format_006c4f81
        lea eax, [esp + 0x24]
        push eax
        push 0x40e
        push edi
        call report_socket_005c2ff0
        add esp, 0x18
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6817:
        push 0x4
        push edi
        call set_socket_state_005c6b70
        mov ecx, dword ptr [edi + 0x8]
        add esp, 0x8
        mov al, byte ptr [ecx + 0xf5]
        test al, al
        je handshake_5c683c
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je handshake_5c6b12
    handshake_5c683c:
        call get_native_socket_error_006c3794
        push eax
        lea edx, [esp + 0x1c]
        push offset poll_error_format_007537c0
        push edx
        call format_006c4f81
        lea eax, [esp + 0x24]
        push eax
        push 0x40e
        push edi
        call report_socket_005c2ff0
        add esp, 0x18
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c686f:
        mov ecx, dword ptr [edi + 0x8]
        mov al, byte ptr [ecx + 0xf5]
        test al, al
        je handshake_5c6b12
        call socket_list_open_005c6ec0
        test al, al
        je handshake_5c6b12
        call poll_socket_handshake_005c6f30
        test al, al
        je handshake_5c6b12
        push edi
        call advance_socket_handshake_005c70b0
        add esp, 0x4
        test eax, eax
        je handshake_5c6b12
        mov esi, dword ptr [edi + 0x8]
        xor edx, edx
        mov dword ptr [esp + 0x18], edx
        mov ax, word ptr [esi + 0xb8]
        mov dword ptr [esp + 0x1c], edx
        mov dword ptr [esp + 0x20], edx
        _emit 0x66
        _emit 0x3D
        _emit 0x02
        _emit 0x00
        mov word ptr [esp + 0x24], dx
        jne handshake_5c68e4
        mov eax, dword ptr [esi + 0xbc]
        mov dword ptr [esp + 0x18], edx
        push eax
        call host_native_long_006c37c4
        mov dword ptr [esp + 0x1c], eax
        jmp handshake_5c6911
    handshake_5c68e4:
        _emit 0x66
        _emit 0x3D
        _emit 0x06
        _emit 0x00
        jne handshake_5c6911
        mov ecx, dword ptr [esi + 0xba]
        lea edx, [esi + 0xbe]
        mov dword ptr [esp + 0x1c], ecx
        mov dword ptr [esp + 0x18], 0x1
        mov eax, dword ptr [edx]
        mov dword ptr [esp + 0x20], eax
        mov cx, word ptr [edx + 0x4]
        mov word ptr [esp + 0x24], cx
    handshake_5c6911:
        lea edx, [esp + 0x18]
        lea eax, [esp + 0x10]
        push edx
        push eax
        call find_socket_adapter_005c5130
        add esp, 0x8
        test al, al
        je handshake_5c6aef
        mov eax, dword ptr [esp + 0x18]
        test eax, eax
        jne handshake_5c6a24
        mov ecx, dword ptr [esp + 0x10]
        lea eax, [8*ecx]
        sub eax, ecx
        lea edx, [eax + 4*eax]
        mov eax, dword ptr [ecx + 8*edx + ipv4_records_00f48490 + 0x4]
        test eax, eax
        je handshake_5c6a49
    handshake_5c6956:
        mov cl, byte ptr [packet_config_0075316c + 0x10]
        mov ax, word ptr [esi + 0xa4]
        xor edx, edx
        mov dh, cl
        and ecx, 0xf
        xor edx, eax
        and edx, 0xf00
        xor edx, eax
        mov word ptr [esi + 0xa4], dx
        mov ax, word ptr [esi + 0xa6]
        and eax, 0xf2f0
        mov edx, 0x304
        xor eax, ecx
        mov ecx, dword ptr [packet_config_0075316c + 0x18]
        or ah, 0x2
        mov word ptr [esi + 0xa6], ax
        mov eax, dword ptr [packet_config_0075316c + 0x14]
        mov word ptr [esi + 0xa8], ax
        mov word ptr [esi + 0xac], ax
        mov eax, ecx
        mov word ptr [esi + 0xb0], dx
        mov bx, word ptr [esi + 0xa4]
        and ecx, 0xf
        shl eax, 0xc
        xor bx, ax
        and ebx, 0xfff
        xor ebx, eax
        mov word ptr [esi + 0xa4], bx
        mov ax, word ptr [esi + 0xa6]
        shl ecx, 0x4
        and eax, 0xf0f
        xor ecx, eax
        mov eax, dword ptr [packet_config_0075316c + 0x1C]
    handshake_5c69ef:
        or ch, 0x20
        push 0x1
        mov word ptr [esi + 0xa6], cx
        mov word ptr [esi + 0xaa], ax
        mov word ptr [esi + 0xae], ax
        push edi
        mov word ptr [esi + 0xb2], dx
        call set_socket_phase_005c6b90
        add esp, 0x8
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    handshake_5c6a24:
        cmp eax, 0x1
        jne handshake_5c6956
        mov eax, dword ptr [esp + 0x10]
        lea ecx, [eax + 8*eax]
        lea edx, [eax + 4*ecx]
        lea ecx, [eax + 4*edx]
        mov edx, dword ptr [eax + 2*ecx + ipx_records_00f48b98 + 0xA]
        test edx, edx
        jne handshake_5c6956
    handshake_5c6a49:
        lea edi, [esi + 0xa4]
        push 0x11
        push edi
        call set_packet_count_005c3670
        mov cl, byte ptr [packet_config_0075316c]
        mov ax, word ptr [edi]
        xor edx, edx
        add esp, 0x8
        mov dh, cl
        and ecx, 0xf
        xor edx, eax
        and edx, 0xf00
        xor edx, eax
        mov word ptr [edi], dx
        mov ax, word ptr [esi + 0xa6]
        and eax, 0xf2f0
        mov edx, 0x304
        xor eax, ecx
        mov ecx, dword ptr [packet_config_0075316c + 0x8]
        or ah, 0x2
        mov word ptr [esi + 0xa6], ax
        mov eax, dword ptr [packet_config_0075316c + 0x4]
        mov word ptr [esi + 0xa8], ax
        mov word ptr [esi + 0xac], ax
        mov eax, ecx
        mov word ptr [esi + 0xb0], dx
        mov bx, word ptr [edi]
        and ecx, 0xf
        shl eax, 0xc
        xor bx, ax
        and ebx, 0xfff
        xor ebx, eax
        mov word ptr [edi], bx
        mov ax, word ptr [esi + 0xa6]
        mov edi, dword ptr [esp + 0x358]
        and eax, 0xf0f
        shl ecx, 0x4
        xor ecx, eax
        mov eax, dword ptr [packet_config_0075316c + 0xC]
        jmp handshake_5c69ef
    handshake_5c6aef:
        push 0x40d
        push edi
        call set_socket_error_005c3170
        push 0x4
        push edi
        call set_socket_state_005c6b70
        push 0x0
        push 0x40d
        push edi
        call report_socket_005c2ff0
        add esp, 0x1c
    handshake_5c6b12:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x344
        ret
    }
}

}

