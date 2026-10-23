#include "rts_concrete_file.h"
#include "rts_native_scan.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

// rts.dll 1001748D, 47 bytes. Keep the lock word pending through read and unlock.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_read_stream_1001748d(void* output, std::uint32_t size,
    std::uint32_t count, RtsFile* stream){
    __asm {
        push ebp
        mov ebp, esp
        push esi
        push dword ptr [ebp + 0x14]
        call rts_lock_file
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call rts_read_stream_locked_100174bc
        push dword ptr [ebp + 0x14]
        mov esi, eax
        call rts_unlock_file
        add esp, 0x18
        mov eax, esi
        pop esi
        pop ebp
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 100174BC, 232 bytes. The public output and stream words become remaining bytes and capacity.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_read_stream_locked_100174bc(void* output, std::uint32_t size,
    std::uint32_t count, RtsFile* stream){
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ebx
        push esi
        push edi
        mov edi, dword ptr [ebp + 0xc]
        imul edi, dword ptr [ebp + 0x10]
        mov ebx, dword ptr [ebp + 0x8]
        mov ecx, edi
        test edi, edi
        mov dword ptr [ebp - 0x4], edi
        mov dword ptr [ebp + 0x8], ecx
        jne native_100174e0
        xor eax, eax
        jmp native_10017589
    native_100174e0:
        mov esi, dword ptr [ebp + 0x14]
        test word ptr [esi + 0xc], 0x10c
        je native_100174f3
        mov eax, dword ptr [esi + 0x18]
        mov dword ptr [ebp + 0x14], eax
        jmp native_100174ff
    native_100174f3:
        mov dword ptr [ebp + 0x14], 0x1000
        jmp native_100174ff
    native_100174fc:
        mov ecx, dword ptr [ebp + 0x8]
    native_100174ff:
        test word ptr [esi + 0xc], 0x10c
        je native_10017531
        mov eax, dword ptr [esi + 0x4]
        test eax, eax
        je native_10017531
        cmp ecx, eax
        mov edi, ecx
        jb native_10017516
        mov edi, eax
    native_10017516:
        push edi
        push dword ptr [esi]
        push ebx
        call rts_memcpy_1001b3f0
        sub dword ptr [ebp + 0x8], edi
        sub dword ptr [esi + 0x4], edi
        add dword ptr [esi], edi
        add esp, 0xc
        add ebx, edi
        mov edi, dword ptr [ebp - 0x4]
        jmp native_1001757c
    native_10017531:
        cmp ecx, dword ptr [ebp + 0x14]
        jb native_10017564
        cmp dword ptr [ebp + 0x14], 0x0
        mov eax, ecx
        je native_10017547
        xor edx, edx
        div dword ptr [ebp + 0x14]
        mov eax, ecx
        sub eax, edx
    native_10017547:
        push eax
        push ebx
        push dword ptr [esi + 0x10]
        call rts_read_1001b1a6
        add esp, 0xc
        test eax, eax
        je native_1001758e
        cmp eax, -0x1
        je native_10017594
        sub dword ptr [ebp + 0x8], eax
        add ebx, eax
        jmp native_1001757c
    native_10017564:
        push esi
        call rts_filbuf_1001b0ca
        cmp eax, -0x1
        pop ecx
        je native_10017598
        mov byte ptr [ebx], al
        mov eax, dword ptr [esi + 0x18]
        inc ebx
        dec dword ptr [ebp + 0x8]
        mov dword ptr [ebp + 0x14], eax
    native_1001757c:
        cmp dword ptr [ebp + 0x8], 0x0
        jne native_100174fc
        mov eax, dword ptr [ebp + 0x10]
    native_10017589:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    native_1001758e:
        or dword ptr [esi + 0xc], 0x10
        jmp native_10017598
    native_10017594:
        or dword ptr [esi + 0xc], 0x20
    native_10017598:
        mov eax, edi
        xor edx, edx
        sub eax, dword ptr [ebp + 0x8]
        div dword ptr [ebp + 0xc]
        jmp native_10017589
    }
}
#pragma runtime_checks("", restore)

}
