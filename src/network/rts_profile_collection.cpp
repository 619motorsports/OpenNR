#include "rts_profile_collection.h"

namespace nr::physics {
#pragma runtime_checks("", off)

// RTS 1000E270, 10 bytes. Preserve native public packets and late reads.
__declspec(naked) void __cdecl rts_initializer_1000e270() {
    __asm {
    native_1000e270:
        call rts_collection_pool_initialize_1000e280
    native_1000e275:
        jmp rts_collection_pool_register_1000e2d0
    }
}

// RTS 1000E280, 69 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint8_t* __cdecl rts_collection_pool_initialize_1000e280() {
    __asm {
    native_1000e280:
        mov eax, offset rts_collection_pool_10048b70 + 16
    native_1000e285:
        mov ecx, 0fah
    native_1000e28a:
        mov dword ptr [rts_collection_pool_10048b70 + 4], eax
    native_1000e28f:
        mov dword ptr [rts_collection_pool_10048b70 + 8], 0fa0h
    native_1000e299:
        mov dword ptr [rts_collection_pool_10048b70 + 12], ecx
    native_1000e29f:
        add ecx, eax
    native_1000e2a1:
        mov dword ptr [eax], ecx
    native_1000e2a3:
        mov ecx, dword ptr [rts_collection_pool_10048b70 + 12]
    native_1000e2a9:
        add eax, ecx
    native_1000e2ab:
        cmp eax, offset rts_collection_pool_10048b70 + 4016
    native_1000e2b0:
        jb native_1000e29f
    native_1000e2b2:
        sub eax, ecx
    native_1000e2b4:
        mov dword ptr [eax], 00h
    native_1000e2ba:
        mov eax, dword ptr [rts_collection_pool_10048b70 + 4]
    native_1000e2bf:
        mov dword ptr [rts_collection_pool_10048b70], eax
    native_1000e2c4:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E2D0, 12 bytes. Preserve native public packets and late reads.
__declspec(naked) std::int32_t __cdecl rts_collection_pool_register_1000e2d0() {
    __asm {
    native_1000e2d0:
        push offset rts_collection_pool_exit_1000e2e0
    native_1000e2d5:
        call rts_register_exit_100167b9
    native_1000e2da:
        pop ecx
    native_1000e2db:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E2E0, 1 bytes. Preserve native public packets and late reads.
__declspec(naked) void __cdecl rts_collection_pool_exit_1000e2e0() {
    __asm {
    native_1000e2e0:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E2F0, 21 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint8_t* __cdecl rts_collection_pool_pop_1000e2f0() {
    __asm {
    native_1000e2f0:
        mov eax, dword ptr [rts_collection_pool_10048b70]
    native_1000e2f5:
        test eax, eax
    native_1000e2f7:
        je native_1000e302
    native_1000e2f9:
        mov ecx, dword ptr [eax]
    native_1000e2fb:
        mov dword ptr [rts_collection_pool_10048b70], ecx
    native_1000e301:
        _emit 0c3h // Native RET without an immediate.
    native_1000e302:
        xor eax, eax
    native_1000e304:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E310, 18 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint8_t* __cdecl rts_collection_pool_push_1000e310(std::uint8_t*, std::uint32_t) {
    __asm {
    native_1000e310:
        mov eax, dword ptr [esp + 04h]
    native_1000e314:
        mov ecx, dword ptr [rts_collection_pool_10048b70]
    native_1000e31a:
        mov dword ptr [rts_collection_pool_10048b70], eax
    native_1000e31f:
        mov dword ptr [eax], ecx
    native_1000e321:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E330, 10 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint8_t* __fastcall rts_collection_construct_1000e330(std::uint8_t*, void*) {
    __asm {
    native_1000e330:
        mov eax, ecx
    native_1000e332:
        mov dword ptr [eax + 040h], 00h
    native_1000e339:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E340, 72 bytes. Preserve native public packets and late reads.
__declspec(naked) void __fastcall rts_collection_destroy_1000e340(std::uint8_t*, void*) {
    __asm {
    native_1000e340:
        push ebx
    native_1000e341:
        push edi
    native_1000e342:
        mov edi, ecx
    native_1000e344:
        xor ebx, ebx
    native_1000e346:
        mov eax, dword ptr [edi + 040h]
    native_1000e349:
        test eax, eax
    native_1000e34b:
        jle native_1000e37e
    native_1000e34d:
        push esi
    native_1000e34e:
        mov esi, dword ptr [edi + 4*ebx]
    native_1000e351:
        test esi, esi
    native_1000e353:
        je native_1000e36e
    native_1000e355:
        lea ecx, [esi + 0cch]
    native_1000e35b:
        call nr2003::core::SeriesProfileValue::destroy_rts_10012810
    native_1000e360:
        push 0fah
    native_1000e365:
        push esi
    native_1000e366:
        call rts_collection_pool_push_1000e310
    native_1000e36b:
        add esp, 08h
    native_1000e36e:
        mov dword ptr [edi + 4*ebx], 00h
    native_1000e375:
        mov eax, dword ptr [edi + 040h]
    native_1000e378:
        inc ebx
    native_1000e379:
        cmp ebx, eax
    native_1000e37b:
        jl native_1000e34e
    native_1000e37d:
        pop esi
    native_1000e37e:
        mov dword ptr [edi + 040h], 00h
    native_1000e385:
        pop edi
    native_1000e386:
        pop ebx
    native_1000e387:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E390, 239 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint32_t __fastcall rts_collection_insert_1000e390(std::uint8_t*, void*, std::uint8_t*) {
    __asm {
    native_1000e390:
        sub esp, 010h
    native_1000e393:
        mov eax, dword ptr [ecx + 040h]
    native_1000e396:
        _emit 089h // Native zero-displacement form.
        _emit 04ch
        _emit 024h
        _emit 000h
    native_1000e39a:
        cmp eax, 010h
    native_1000e39d:
        jge native_1000e477
    native_1000e3a3:
        push ebx
    native_1000e3a4:
        push ebp
    native_1000e3a5:
        push esi
    native_1000e3a6:
        mov esi, dword ptr [esp + 020h]
    native_1000e3aa:
        mov dword ptr [ecx + 4*eax], esi
    native_1000e3ad:
        mov ebp, dword ptr [ecx + 040h]
    native_1000e3b0:
        lea eax, [esi + 04h]
    native_1000e3b3:
        push edi
    native_1000e3b4:
        lea ecx, [ebp + 2*ebp]
    native_1000e3b8:
        shl ecx, 06h
    native_1000e3bb:
        lea ebx, [ecx + rts_collection_names_1004b630]
    native_1000e3c1:
        mov edx, ebx
    native_1000e3c3:
        sub edx, eax
    native_1000e3c5:
        mov cl, byte ptr [eax]
    native_1000e3c7:
        mov byte ptr [edx + eax], cl
    native_1000e3ca:
        inc eax
    native_1000e3cb:
        test cl, cl
    native_1000e3cd:
        jne native_1000e3c5
    native_1000e3cf:
        mov edi, ebx
    native_1000e3d1:
        or ecx, -01h
    native_1000e3d4:
        xor eax, eax
    native_1000e3d6:
        mov dx, word ptr [rts_collection_separator_1002ba06]
    native_1000e3dd:
        repne scasb
    native_1000e3df:
        or ecx, -01h
    native_1000e3e2:
        mov word ptr [edi - 01h], dx
    native_1000e3e6:
        lea edi, [esi + 044h]
    native_1000e3e9:
        repne scasb
    native_1000e3eb:
        not ecx
    native_1000e3ed:
        sub edi, ecx
    native_1000e3ef:
        mov esi, edi
    native_1000e3f1:
        mov edx, ecx
    native_1000e3f3:
        mov edi, ebx
    native_1000e3f5:
        or ecx, -01h
    native_1000e3f8:
        repne scasb
    native_1000e3fa:
        mov ecx, edx
    native_1000e3fc:
        dec edi
    native_1000e3fd:
        shr ecx, 02h
    native_1000e400:
        rep movsd
    native_1000e402:
        mov ecx, edx
    native_1000e404:
        and ecx, 03h
    native_1000e407:
        rep movsb
    native_1000e409:
        mov edi, ebx
    native_1000e40b:
        or ecx, -01h
    native_1000e40e:
        repne scasb
    native_1000e410:
        mov ecx, dword ptr [esp + 024h]
    native_1000e414:
        mov ax, word ptr [rts_collection_separator_1002ba08]
    native_1000e41a:
        mov word ptr [edi - 01h], ax
    native_1000e41e:
        lea eax, [esp + 014h]
    native_1000e422:
        mov edx, dword ptr [ecx + 0c8h]
    native_1000e428:
        push edx
    native_1000e429:
        push offset rts_collection_number_format_1002ba0c
    native_1000e42e:
        push eax
    native_1000e42f:
        call nr2003::network::rts_format_buffer_100166e0
    native_1000e434:
        lea edi, [esp + 020h]
    native_1000e438:
        or ecx, -01h
    native_1000e43b:
        xor eax, eax
    native_1000e43d:
        add esp, 0ch
    native_1000e440:
        repne scasb
    native_1000e442:
        not ecx
    native_1000e444:
        sub edi, ecx
    native_1000e446:
        mov esi, edi
    native_1000e448:
        mov edx, ecx
    native_1000e44a:
        mov edi, ebx
    native_1000e44c:
        or ecx, -01h
    native_1000e44f:
        repne scasb
    native_1000e451:
        mov ecx, edx
    native_1000e453:
        dec edi
    native_1000e454:
        shr ecx, 02h
    native_1000e457:
        rep movsd
    native_1000e459:
        mov eax, dword ptr [esp + 010h]
    native_1000e45d:
        mov ecx, edx
    native_1000e45f:
        and ecx, 03h
    native_1000e462:
        inc ebp
    native_1000e463:
        rep movsb
    native_1000e465:
        pop edi
    native_1000e466:
        mov dword ptr [eax + 040h], ebp
    native_1000e469:
        pop esi
    native_1000e46a:
        pop ebp
    native_1000e46b:
        mov eax, 01h
    native_1000e470:
        pop ebx
    native_1000e471:
        add esp, 010h
    native_1000e474:
        ret 04h
    native_1000e477:
        xor eax, eax
    native_1000e479:
        add esp, 010h
    native_1000e47c:
        ret 04h
    }
}

// RTS 1000E480, 84 bytes. Preserve native public packets and late reads.
__declspec(naked) std::uint8_t* __fastcall rts_collection_find_1000e480(std::uint8_t*, void*, const char*, const char*) {
    __asm {
    native_1000e480:
        push ebx
    native_1000e481:
        mov ebx, ecx
    native_1000e483:
        push ebp
    native_1000e484:
        push esi
    native_1000e485:
        mov ebp, dword ptr [ebx + 040h]
    native_1000e488:
        push edi
    native_1000e489:
        xor edi, edi
    native_1000e48b:
        test ebp, ebp
    native_1000e48d:
        jle native_1000e4c1
    native_1000e48f:
        mov esi, dword ptr [ebx + 4*edi]
    native_1000e492:
        mov eax, dword ptr [esp + 018h]
    native_1000e496:
        push eax
    native_1000e497:
        lea ecx, [esi + 044h]
    native_1000e49a:
        push ecx
    native_1000e49b:
        call rts_compare_profile_names_100180e0
    native_1000e4a0:
        add esp, 08h
    native_1000e4a3:
        test eax, eax
    native_1000e4a5:
        jne native_1000e4bc
    native_1000e4a7:
        mov edx, dword ptr [esp + 014h]
    native_1000e4ab:
        add esi, 04h
    native_1000e4ae:
        push edx
    native_1000e4af:
        push esi
    native_1000e4b0:
        call rts_compare_profile_names_100180e0
    native_1000e4b5:
        add esp, 08h
    native_1000e4b8:
        test eax, eax
    native_1000e4ba:
        je native_1000e4ca
    native_1000e4bc:
        inc edi
    native_1000e4bd:
        cmp edi, ebp
    native_1000e4bf:
        jl native_1000e48f
    native_1000e4c1:
        pop edi
    native_1000e4c2:
        pop esi
    native_1000e4c3:
        pop ebp
    native_1000e4c4:
        xor eax, eax
    native_1000e4c6:
        pop ebx
    native_1000e4c7:
        ret 08h
    native_1000e4ca:
        mov eax, dword ptr [ebx + 4*edi]
    native_1000e4cd:
        pop edi
    native_1000e4ce:
        pop esi
    native_1000e4cf:
        pop ebp
    native_1000e4d0:
        pop ebx
    native_1000e4d1:
        ret 08h
    }
}

// RTS 1000E4E0, 10 bytes. Preserve native public packets and late reads.
__declspec(naked) void __cdecl rts_initializer_1000e4e0() {
    __asm {
    native_1000e4e0:
        call rts_collection_global_construct_1000e4f0
    native_1000e4e5:
        jmp rts_collection_global_register_1000e500
    }
}

// RTS 1000E4F0, 10 bytes. Preserve native public packets and late reads.
__declspec(naked) void __cdecl rts_collection_global_construct_1000e4f0() {
    __asm {
    native_1000e4f0:
        mov ecx, offset rts_collection_global_1004b5e8
    native_1000e4f5:
        jmp rts_collection_construct_1000e330
    }
}

// RTS 1000E500, 12 bytes. Preserve native public packets and late reads.
__declspec(naked) std::int32_t __cdecl rts_collection_global_register_1000e500() {
    __asm {
    native_1000e500:
        push offset rts_collection_global_destroy_1000e510
    native_1000e505:
        call rts_register_exit_100167b9
    native_1000e50a:
        pop ecx
    native_1000e50b:
        _emit 0c3h // Native RET without an immediate.
    }
}

// RTS 1000E510, 10 bytes. Preserve native public packets and late reads.
__declspec(naked) void __cdecl rts_collection_global_destroy_1000e510() {
    __asm {
    native_1000e510:
        mov ecx, offset rts_collection_global_1004b5e8
    native_1000e515:
        jmp rts_collection_destroy_1000e340
    }
}
#pragma runtime_checks("", restore)
}
