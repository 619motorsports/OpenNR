#include "worker_packet_protocol.h"
#include "worker_packet_protocol_dependencies.h"
#include "protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "core/crt_heap_startup.h"
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0066C210, 638 bytes; retain native public and exception frames.
__declspec(naked) std::uint32_t __fastcall accept_worker_greeting_0066c210(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_0066c210:
        push -01h
    loc_0066c212:
        push offset worker_protocol_handler_006e13ac
    loc_0066c217:
        mov eax, dword ptr fs:[00h]
    loc_0066c21d:
        push eax
    loc_0066c21e:
        mov dword ptr fs:[00h], esp
    loc_0066c225:
        sub esp, 0ch
    loc_0066c228:
        push ebx
    loc_0066c229:
        push ebp
    loc_0066c22a:
        mov ebp, dword ptr [esp + 024h]
    loc_0066c22e:
        mov ebx, ecx
    loc_0066c230:
        push edi
    loc_0066c231:
        mov ecx, ebp
    loc_0066c233:
        call read_protocol_byte_00651630
    loc_0066c238:
        mov ecx, ebp
    loc_0066c23a:
        mov byte ptr [esp + 028h], al
    loc_0066c23e:
        call read_protocol_byte_00651630
    loc_0066c243:
        mov ecx, ebp
    loc_0066c245:
        mov byte ptr [esp + 0fh], al
    loc_0066c249:
        call read_protocol_word_00651640
    loc_0066c24e:
        cmp byte ptr [esp + 028h], 01h
    loc_0066c253:
        je loc_0066c26e
    loc_0066c255:
        pop edi
    loc_0066c256:
        pop ebp
    loc_0066c257:
        mov eax, 0186cdh
    loc_0066c25c:
        pop ebx
    loc_0066c25d:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c261:
        mov dword ptr fs:[00h], ecx
    loc_0066c268:
        add esp, 018h
    loc_0066c26b:
        ret 08h
    loc_0066c26e:
        mov al, byte ptr [esp + 0fh]
    loc_0066c272:
        test al, al
    loc_0066c274:
        je loc_0066c293
    loc_0066c276:
        cmp al, 01h
    loc_0066c278:
        je loc_0066c293
    loc_0066c27a:
        pop edi
    loc_0066c27b:
        pop ebp
    loc_0066c27c:
        mov eax, 0186ceh
    loc_0066c281:
        pop ebx
    loc_0066c282:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c286:
        mov dword ptr fs:[00h], ecx
    loc_0066c28d:
        add esp, 018h
    loc_0066c290:
        ret 08h
    loc_0066c293:
        cmp al, 01h
    loc_0066c295:
        push esi
    loc_0066c296:
        sete al
    loc_0066c299:
        neg al
    loc_0066c29b:
        sbb eax, eax
    loc_0066c29d:
        mov ecx, ebp
    loc_0066c29f:
        add eax, 03h
    loc_0066c2a2:
        mov dword ptr [ebx + 04h], eax
    loc_0066c2a5:
        call read_protocol_word_00651640
    loc_0066c2aa:
        mov edi, eax
    loc_0066c2ac:
        mov al, byte ptr [ebx + 0217ch]
    loc_0066c2b2:
        test al, al
    loc_0066c2b4:
        je loc_0066c388
    loc_0066c2ba:
        push 0228h
    loc_0066c2bf:
        call allocate_no_track_object_00401d10
    loc_0066c2c4:
        mov esi, eax
    loc_0066c2c6:
        add esp, 04h
    loc_0066c2c9:
        mov dword ptr [esp + 02ch], esi
    loc_0066c2cd:
        test esi, esi
    loc_0066c2cf:
        mov dword ptr [esp + 024h], 00h
    loc_0066c2d7:
        je loc_0066c3e1
    loc_0066c2dd:
        and edi, 0ffffh
    loc_0066c2e3:
        mov ecx, ebp
    loc_0066c2e5:
        push edi
    loc_0066c2e6:
        call take_protocol_bytes_006514f0
    loc_0066c2eb:
        push edi
    loc_0066c2ec:
        push eax
    loc_0066c2ed:
        mov ecx, esi
    loc_0066c2ef:
        call lower_protocol_006652b0
    loc_0066c2f4:
        mov al, byte ptr [esp + 02ch]
    loc_0066c2f8:
        lea ecx, [esi + 01c8h]
    loc_0066c2fe:
        push 00h
    loc_0066c300:
        mov byte ptr [esp + 028h], 01h
    loc_0066c305:
        mov byte ptr [ecx], al
    loc_0066c307:
        call lower_protocol_0062e820
    loc_0066c30c:
        lea ecx, [esp + 014h]
    loc_0066c310:
        lea edx, [esp + 015h]
    loc_0066c314:
        push ecx
    loc_0066c315:
        push edx
    loc_0066c316:
        lea ecx, [esi + 01d8h]
    loc_0066c31c:
        mov byte ptr [esp + 02ch], 02h
    loc_0066c321:
        call lower_protocol_0066f490
    loc_0066c326:
        lea eax, [esp + 016h]
    loc_0066c32a:
        lea ecx, [esp + 017h]
    loc_0066c32e:
        push eax
    loc_0066c32f:
        push ecx
    loc_0066c330:
        lea ecx, [esi + 01ech]
    loc_0066c336:
        mov byte ptr [esp + 02ch], 03h
    loc_0066c33b:
        call lower_protocol_0066f500
    loc_0066c340:
        lea edx, [esp + 018h]
    loc_0066c344:
        lea eax, [esp + 019h]
    loc_0066c348:
        push edx
    loc_0066c349:
        push eax
    loc_0066c34a:
        lea ecx, [esi + 0200h]
    loc_0066c350:
        mov byte ptr [esp + 02ch], 04h
    loc_0066c355:
        call lower_protocol_0066f630
    loc_0066c35a:
        lea ecx, [esp + 01ah]
    loc_0066c35e:
        lea edx, [esp + 01bh]
    loc_0066c362:
        push ecx
    loc_0066c363:
        push edx
    loc_0066c364:
        lea ecx, [esi + 0214h]
    loc_0066c36a:
        mov byte ptr [esp + 02ch], 05h
    loc_0066c36f:
        call lower_protocol_0066f6a0
    loc_0066c374:
        mov ecx, esi
    loc_0066c376:
        mov byte ptr [esp + 024h], 06h
    loc_0066c37b:
        mov dword ptr [esi], offset worker_protocol_view_006fcc4c
    loc_0066c381:
        call lower_protocol_0065f320
    loc_0066c386:
        jmp loc_0066c3e3
    loc_0066c388:
        push 01d0h
    loc_0066c38d:
        call allocate_no_track_object_00401d10
    loc_0066c392:
        mov esi, eax
    loc_0066c394:
        add esp, 04h
    loc_0066c397:
        mov dword ptr [esp + 02ch], esi
    loc_0066c39b:
        test esi, esi
    loc_0066c39d:
        mov dword ptr [esp + 024h], 07h
    loc_0066c3a5:
        je loc_0066c3e1
    loc_0066c3a7:
        and edi, 0ffffh
    loc_0066c3ad:
        mov ecx, ebp
    loc_0066c3af:
        push edi
    loc_0066c3b0:
        call take_protocol_bytes_006514f0
    loc_0066c3b5:
        push edi
    loc_0066c3b6:
        push eax
    loc_0066c3b7:
        mov ecx, esi
    loc_0066c3b9:
        call lower_protocol_006652b0
    loc_0066c3be:
        xor eax, eax
    loc_0066c3c0:
        mov ecx, esi
    loc_0066c3c2:
        mov byte ptr [esp + 024h], 08h
    loc_0066c3c7:
        mov dword ptr [esi + 01c8h], eax
    loc_0066c3cd:
        mov word ptr [esi + 01cch], ax
    loc_0066c3d4:
        mov dword ptr [esi], offset worker_protocol_view_006fcc3c
    loc_0066c3da:
        call lower_protocol_0065f320
    loc_0066c3df:
        jmp loc_0066c3e3
    loc_0066c3e1:
        xor esi, esi
    loc_0066c3e3:
        lea edi, [ebx + 02174h]
    loc_0066c3e9:
        push esi
    loc_0066c3ea:
        mov ecx, edi
    loc_0066c3ec:
        mov dword ptr [esp + 028h], 0ffffffffh
    loc_0066c3f4:
        call lower_protocol_006724d0
    loc_0066c3f9:
        mov ecx, dword ptr [edi]
    loc_0066c3fb:
        pop esi
    loc_0066c3fc:
        mov al, byte ptr [ecx + 018h]
    loc_0066c3ff:
        test al, al
    loc_0066c401:
        jne loc_0066c41c
    loc_0066c403:
        pop edi
    loc_0066c404:
        pop ebp
    loc_0066c405:
        mov eax, 0186cfh
    loc_0066c40a:
        pop ebx
    loc_0066c40b:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c40f:
        mov dword ptr fs:[00h], ecx
    loc_0066c416:
        add esp, 018h
    loc_0066c419:
        ret 08h
    loc_0066c41c:
        mov eax, dword ptr [ebx]
    loc_0066c41e:
        mov eax, dword ptr [eax + 01c0h]
    loc_0066c424:
        push eax
    loc_0066c425:
        call lower_protocol_0065f430
    loc_0066c42a:
        test al, al
    loc_0066c42c:
        je loc_0066c447
    loc_0066c42e:
        pop edi
    loc_0066c42f:
        pop ebp
    loc_0066c430:
        mov eax, 0186d0h
    loc_0066c435:
        pop ebx
    loc_0066c436:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c43a:
        mov dword ptr fs:[00h], ecx
    loc_0066c441:
        add esp, 018h
    loc_0066c444:
        ret 08h
    loc_0066c447:
        mov edi, dword ptr [edi]
    loc_0066c449:
        mov ecx, dword ptr [ebx]
    loc_0066c44b:
        push edi
    loc_0066c44c:
        call lower_protocol_006657d0
    loc_0066c451:
        test al, al
    loc_0066c453:
        jne loc_0066c46e
    loc_0066c455:
        pop edi
    loc_0066c456:
        pop ebp
    loc_0066c457:
        mov eax, 0186d1h
    loc_0066c45c:
        pop ebx
    loc_0066c45d:
        mov ecx, dword ptr [esp + 0ch]
    loc_0066c461:
        mov dword ptr fs:[00h], ecx
    loc_0066c468:
        add esp, 018h
    loc_0066c46b:
        ret 08h
    loc_0066c46e:
        mov ecx, dword ptr [esp + 02ch]
    loc_0066c472:
        push ecx
    loc_0066c473:
        mov ecx, ebx
    loc_0066c475:
        call lower_protocol_0066bf70
    loc_0066c47a:
        mov ecx, dword ptr [esp + 018h]
    loc_0066c47e:
        pop edi
    loc_0066c47f:
        pop ebp
    loc_0066c480:
        pop ebx
    loc_0066c481:
        mov dword ptr fs:[00h], ecx
    loc_0066c488:
        add esp, 018h
    loc_0066c48b:
        ret 08h
    }
}
// Main 0066C490, 800 bytes; retain native public and exception frames.
__declspec(naked) std::uint32_t __fastcall finish_worker_protocol_reply_0066c490(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_0066c490:
        push -01h
    loc_0066c492:
        push offset worker_protocol_handler_006e13f3
    loc_0066c497:
        mov eax, dword ptr fs:[00h]
    loc_0066c49d:
        push eax
    loc_0066c49e:
        mov dword ptr fs:[00h], esp
    loc_0066c4a5:
        sub esp, 040h
    loc_0066c4a8:
        push ebp
    loc_0066c4a9:
        push esi
    loc_0066c4aa:
        mov esi, ecx
    loc_0066c4ac:
        push edi
    loc_0066c4ad:
        push 01h
    loc_0066c4af:
        lea ecx, [esp + 034h]
    loc_0066c4b3:
        mov al, byte ptr [esi + 02170h]
    loc_0066c4b9:
        mov dword ptr [esi + 02180h], 00h
    loc_0066c4c3:
        push eax
    loc_0066c4c4:
        call lower_protocol_00658c10
    loc_0066c4c9:
        push 0cbh
    loc_0066c4ce:
        lea ecx, [esp + 034h]
    loc_0066c4d2:
        mov dword ptr [esp + 058h], 00h
    loc_0066c4da:
        call lower_protocol_00658e80
    loc_0066c4df:
        push 035h
    loc_0066c4e1:
        lea ecx, [esp + 034h]
    loc_0066c4e5:
        call lower_protocol_00658e80
    loc_0066c4ea:
        mov edi, dword ptr [esp + 05ch]
    loc_0066c4ee:
        lea ecx, [esp + 030h]
    loc_0066c4f2:
        test edi, edi
    loc_0066c4f4:
        je loc_0066c567
    loc_0066c4f6:
        push -04h
    loc_0066c4f8:
        call lower_protocol_00658e70
    loc_0066c4fd:
        push 01h
    loc_0066c4ff:
        lea ecx, [esp + 034h]
    loc_0066c503:
        call lower_protocol_00658e70
    loc_0066c508:
        push edi
    loc_0066c509:
        call lower_protocol_00696800
    loc_0066c50e:
        mov cl, byte ptr [esp + 060h]
    loc_0066c512:
        add esp, 04h
    loc_0066c515:
        mov byte ptr [esp + 014h], cl
    loc_0066c519:
        lea ecx, [esp + 014h]
    loc_0066c51d:
        push 00h
    loc_0066c51f:
        mov esi, eax
    loc_0066c521:
        call reset_native_string_0062e250
    loc_0066c526:
        mov edi, esi
    loc_0066c528:
        or ecx, -01h
    loc_0066c52b:
        xor eax, eax
    loc_0066c52d:
        repne scasb
    loc_0066c52f:
        not ecx
    loc_0066c531:
        dec ecx
    loc_0066c532:
        push ecx
    loc_0066c533:
        push esi
    loc_0066c534:
        lea ecx, [esp + 01ch]
    loc_0066c538:
        call assign_native_text_00630d80
    loc_0066c53d:
        lea edx, [esp + 014h]
    loc_0066c541:
        push 02h
    loc_0066c543:
        push edx
    loc_0066c544:
        lea ecx, [esp + 038h]
    loc_0066c548:
        mov byte ptr [esp + 05ch], 01h
    loc_0066c54d:
        call lower_protocol_00658ee0
    loc_0066c552:
        push 01h
    loc_0066c554:
        lea ecx, [esp + 018h]
    loc_0066c558:
        mov byte ptr [esp + 058h], 00h
    loc_0066c55d:
        call reset_native_string_0062e250
    loc_0066c562:
        jmp loc_0066c70d
    loc_0066c567:
        push 00h
    loc_0066c569:
        call lower_protocol_00658e70
    loc_0066c56e:
        push 01h
    loc_0066c570:
        push 00h
    loc_0066c572:
        lea ecx, [esp + 01ch]
    loc_0066c576:
        call lower_protocol_00658c10
    loc_0066c57b:
        mov eax, dword ptr [esi + 01068h]
    loc_0066c581:
        lea ecx, [esp + 014h]
    loc_0066c585:
        push eax
    loc_0066c586:
        mov byte ptr [esp + 058h], 02h
    loc_0066c58b:
        call lower_protocol_00658e70
    loc_0066c590:
        mov eax, dword ptr [esi + 01064h]
    loc_0066c596:
        mov ecx, dword ptr [esi + 01068h]
    loc_0066c59c:
        test eax, eax
    loc_0066c59e:
        jne loc_0066c5a5
    loc_0066c5a0:
        mov eax, offset worker_protocol_view_006fc618
    loc_0066c5a5:
        push ecx
    loc_0066c5a6:
        push eax
    loc_0066c5a7:
        lea ecx, [esp + 01ch]
    loc_0066c5ab:
        call lower_protocol_00658db0
    loc_0066c5b0:
        mov ecx, dword ptr [esp + 020h]
    loc_0066c5b4:
        mov edx, dword ptr [esp + 024h]
    loc_0066c5b8:
        mov eax, dword ptr [esi + 02174h]
    loc_0066c5be:
        push ecx
    loc_0066c5bf:
        lea ecx, [esp + 060h]
    loc_0066c5c3:
        push edx
    loc_0066c5c4:
        push ecx
    loc_0066c5c5:
        lea ecx, [eax + 020h]
    loc_0066c5c8:
        call lower_protocol_006a0bf0
    loc_0066c5cd:
        mov eax, dword ptr [esp + 05ch]
    loc_0066c5d1:
        mov byte ptr [esp + 054h], 03h
    loc_0066c5d6:
        test eax, eax
    loc_0066c5d8:
        jne loc_0066c611
    loc_0066c5da:
        lea ecx, [esp + 014h]
    loc_0066c5de:
        mov byte ptr [esp + 054h], al
    loc_0066c5e2:
        call lower_protocol_00658c60
    loc_0066c5e7:
        lea ecx, [esp + 030h]
    loc_0066c5eb:
        mov dword ptr [esp + 054h], 0ffffffffh
    loc_0066c5f3:
        call lower_protocol_00658c60
    loc_0066c5f8:
        mov eax, 0186d2h
    loc_0066c5fd:
        mov ecx, dword ptr [esp + 04ch]
    loc_0066c601:
        mov dword ptr fs:[00h], ecx
    loc_0066c608:
        pop edi
    loc_0066c609:
        pop esi
    loc_0066c60a:
        pop ebp
    loc_0066c60b:
        add esp, 04ch
    loc_0066c60e:
        ret 08h
    loc_0066c611:
        mov dx, word ptr [eax + 0ch]
    loc_0066c615:
        lea ecx, [esp + 030h]
    loc_0066c619:
        push edx
    loc_0066c61a:
        call lower_protocol_00658e70
    loc_0066c61f:
        mov eax, dword ptr [esp + 05ch]
    loc_0066c623:
        test eax, eax
    loc_0066c625:
        je loc_0066c62f
    loc_0066c627:
        mov ecx, dword ptr [eax + 0ch]
    loc_0066c62a:
        mov eax, dword ptr [eax + 08h]
    loc_0066c62d:
        jmp loc_0066c633
    loc_0066c62f:
        xor ecx, ecx
    loc_0066c631:
        xor eax, eax
    loc_0066c633:
        push ecx
    loc_0066c634:
        push eax
    loc_0066c635:
        lea ecx, [esp + 038h]
    loc_0066c639:
        call lower_protocol_00658db0
    loc_0066c63e:
        push 010cch
    loc_0066c643:
        call allocate_no_track_object_00401d10
    loc_0066c648:
        mov edi, eax
    loc_0066c64a:
        add esp, 04h
    loc_0066c64d:
        mov dword ptr [esp + 0ch], edi
    loc_0066c651:
        test edi, edi
    loc_0066c653:
        mov byte ptr [esp + 054h], 04h
    loc_0066c658:
        je loc_0066c691
    loc_0066c65a:
        mov al, byte ptr [esi + 02170h]
    loc_0066c660:
        lea edx, [esi + 010bch]
    loc_0066c666:
        push eax
    loc_0066c667:
        mov eax, 010b4h
    loc_0066c66c:
        call crt_stack_probe_006c5af0
    loc_0066c671:
        mov ecx, esp
    loc_0066c673:
        mov dword ptr [esp + 010c8h], esp
    loc_0066c67a:
        push edx
    loc_0066c67b:
        call lower_protocol_0066a5e0
    loc_0066c680:
        mov eax, dword ptr [esi + 04h]
    loc_0066c683:
        push 00h
    loc_0066c685:
        push eax
    loc_0066c686:
        mov ecx, edi
    loc_0066c688:
        call lower_protocol_00665cb0
    loc_0066c68d:
        mov ebp, eax
    loc_0066c68f:
        jmp loc_0066c693
    loc_0066c691:
        xor ebp, ebp
    loc_0066c693:
        mov edi, dword ptr [esi + 02178h]
    loc_0066c699:
        mov byte ptr [esp + 054h], 03h
    loc_0066c69e:
        cmp edi, ebp
    loc_0066c6a0:
        je loc_0066c6d8
    loc_0066c6a2:
        test edi, edi
    loc_0066c6a4:
        je loc_0066c6c0
    loc_0066c6a6:
        lea ecx, [edi + 04h]
    loc_0066c6a9:
        push ecx
    loc_0066c6aa:
        call dword ptr [InterlockedDecrement]
    loc_0066c6b0:
        test eax, eax
    loc_0066c6b2:
        jg loc_0066c6c0
    loc_0066c6b4:
        test edi, edi
    loc_0066c6b6:
        je loc_0066c6c0
    loc_0066c6b8:
        mov edx, dword ptr [edi]
    loc_0066c6ba:
        push 01h
    loc_0066c6bc:
        mov ecx, edi
    loc_0066c6be:
        call dword ptr [edx]
    loc_0066c6c0:
        test ebp, ebp
    loc_0066c6c2:
        je loc_0066c6d0
    loc_0066c6c4:
        lea eax, [ebp + 04h]
    loc_0066c6c7:
        push eax
    loc_0066c6c8:
        call dword ptr [InterlockedIncrement]
    loc_0066c6ce:
        jmp loc_0066c6d2
    loc_0066c6d0:
        xor ebp, ebp
    loc_0066c6d2:
        mov dword ptr [esi + 02178h], ebp
    loc_0066c6d8:
        mov esi, dword ptr [esp + 05ch]
    loc_0066c6dc:
        mov byte ptr [esp + 054h], 02h
    loc_0066c6e1:
        test esi, esi
    loc_0066c6e3:
        je loc_0066c6ff
    loc_0066c6e5:
        lea ecx, [esi + 04h]
    loc_0066c6e8:
        push ecx
    loc_0066c6e9:
        call dword ptr [InterlockedDecrement]
    loc_0066c6ef:
        test eax, eax
    loc_0066c6f1:
        jg loc_0066c6ff
    loc_0066c6f3:
        test esi, esi
    loc_0066c6f5:
        je loc_0066c6ff
    loc_0066c6f7:
        mov edx, dword ptr [esi]
    loc_0066c6f9:
        push 01h
    loc_0066c6fb:
        mov ecx, esi
    loc_0066c6fd:
        call dword ptr [edx]
    loc_0066c6ff:
        lea ecx, [esp + 014h]
    loc_0066c703:
        mov byte ptr [esp + 054h], 00h
    loc_0066c708:
        call lower_protocol_00658c60
    loc_0066c70d:
        lea eax, [esp + 0ch]
    loc_0066c711:
        push 01h
    loc_0066c713:
        push eax
    loc_0066c714:
        lea ecx, [esp + 038h]
    loc_0066c718:
        call lower_protocol_00659070
    loc_0066c71d:
        mov ebp, dword ptr [esp + 060h]
    loc_0066c721:
        mov edi, dword ptr [eax]
    loc_0066c723:
        mov byte ptr [esp + 054h], 05h
    loc_0066c728:
        mov esi, dword ptr [ebp]
    loc_0066c72b:
        cmp esi, edi
    loc_0066c72d:
        je loc_0066c762
    loc_0066c72f:
        test esi, esi
    loc_0066c731:
        je loc_0066c74d
    loc_0066c733:
        lea ecx, [esi + 04h]
    loc_0066c736:
        push ecx
    loc_0066c737:
        call dword ptr [InterlockedDecrement]
    loc_0066c73d:
        test eax, eax
    loc_0066c73f:
        jg loc_0066c74d
    loc_0066c741:
        test esi, esi
    loc_0066c743:
        je loc_0066c74d
    loc_0066c745:
        mov edx, dword ptr [esi]
    loc_0066c747:
        push 01h
    loc_0066c749:
        mov ecx, esi
    loc_0066c74b:
        call dword ptr [edx]
    loc_0066c74d:
        test edi, edi
    loc_0066c74f:
        je loc_0066c75d
    loc_0066c751:
        lea eax, [edi + 04h]
    loc_0066c754:
        push eax
    loc_0066c755:
        call dword ptr [InterlockedIncrement]
    loc_0066c75b:
        jmp loc_0066c75f
    loc_0066c75d:
        xor edi, edi
    loc_0066c75f:
        mov dword ptr [ebp], edi
    loc_0066c762:
        mov esi, dword ptr [esp + 0ch]
    loc_0066c766:
        mov byte ptr [esp + 054h], 00h
    loc_0066c76b:
        test esi, esi
    loc_0066c76d:
        je loc_0066c789
    loc_0066c76f:
        lea ecx, [esi + 04h]
    loc_0066c772:
        push ecx
    loc_0066c773:
        call dword ptr [InterlockedDecrement]
    loc_0066c779:
        test eax, eax
    loc_0066c77b:
        jg loc_0066c789
    loc_0066c77d:
        test esi, esi
    loc_0066c77f:
        je loc_0066c789
    loc_0066c781:
        mov edx, dword ptr [esi]
    loc_0066c783:
        push 01h
    loc_0066c785:
        mov ecx, esi
    loc_0066c787:
        call dword ptr [edx]
    loc_0066c789:
        lea ecx, [esp + 030h]
    loc_0066c78d:
        mov dword ptr [esp + 054h], 0ffffffffh
    loc_0066c795:
        call lower_protocol_00658c60
    loc_0066c79a:
        mov ecx, dword ptr [esp + 04ch]
    loc_0066c79e:
        pop edi
    loc_0066c79f:
        pop esi
    loc_0066c7a0:
        xor eax, eax
    loc_0066c7a2:
        mov dword ptr fs:[00h], ecx
    loc_0066c7a9:
        pop ebp
    loc_0066c7aa:
        add esp, 04ch
    loc_0066c7ad:
        ret 08h
    }
}
// Main 0066C7B0, 397 bytes; retain native public and exception frames.
__declspec(naked) std::uint32_t __fastcall accept_worker_payload_0066c7b0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_0066c7b0:
        push -01h
    loc_0066c7b2:
        push offset worker_protocol_handler_006e1408
    loc_0066c7b7:
        mov eax, dword ptr fs:[00h]
    loc_0066c7bd:
        push eax
    loc_0066c7be:
        mov dword ptr fs:[00h], esp
    loc_0066c7c5:
        sub esp, 010h
    loc_0066c7c8:
        push ebx
    loc_0066c7c9:
        push ebp
    loc_0066c7ca:
        push esi
    loc_0066c7cb:
        mov esi, dword ptr [esp + 02ch]
    loc_0066c7cf:
        mov ebx, ecx
    loc_0066c7d1:
        push edi
    loc_0066c7d2:
        mov ecx, esi
    loc_0066c7d4:
        call read_protocol_word_00651640
    loc_0066c7d9:
        mov edi, dword ptr [ebx]
    loc_0066c7db:
        and eax, 0ffffh
    loc_0066c7e0:
        push eax
    loc_0066c7e1:
        push eax
    loc_0066c7e2:
        mov ecx, esi
    loc_0066c7e4:
        call take_protocol_bytes_006514f0
    loc_0066c7e9:
        push eax
    loc_0066c7ea:
        lea eax, [esp + 038h]
    loc_0066c7ee:
        push eax
    loc_0066c7ef:
        lea ecx, [edi + 018h]
    loc_0066c7f2:
        call lower_protocol_006a1040
    loc_0066c7f7:
        mov eax, dword ptr [esp + 030h]
    loc_0066c7fb:
        mov dword ptr [esp + 028h], 00h
    loc_0066c803:
        test eax, eax
    loc_0066c805:
        jne loc_0066c811
    loc_0066c807:
        mov eax, 0186d3h
    loc_0066c80c:
        jmp loc_0066c928
    loc_0066c811:
        mov ecx, dword ptr [eax + 0ch]
    loc_0066c814:
        mov edx, dword ptr [eax + 08h]
    loc_0066c817:
        push ecx
    loc_0066c818:
        push edx
    loc_0066c819:
        lea ecx, [esp + 018h]
    loc_0066c81d:
        call construct_protocol_reader_006514b0
    loc_0066c822:
        lea ecx, [esp + 010h]
    loc_0066c826:
        call read_protocol_word_00651640
    loc_0066c82b:
        mov ecx, dword ptr [ebx + 0211ch]
    loc_0066c831:
        mov ebp, eax
    loc_0066c833:
        and ebp, 0ffffh
    loc_0066c839:
        cmp ebp, ecx
    loc_0066c83b:
        jne loc_0066c8f9
    loc_0066c841:
        mov eax, dword ptr [ebx + 02118h]
    loc_0066c847:
        mov esi, offset worker_protocol_view_006fc618
    loc_0066c84c:
        test eax, eax
    loc_0066c84e:
        je loc_0066c852
    loc_0066c850:
        mov esi, eax
    loc_0066c852:
        push ebp
    loc_0066c853:
        lea ecx, [esp + 014h]
    loc_0066c857:
        call take_protocol_bytes_006514f0
    loc_0066c85c:
        mov edi, eax
    loc_0066c85e:
        mov ecx, ebp
    loc_0066c860:
        xor eax, eax
    loc_0066c862:
        rep cmpsb
    loc_0066c864:
        jne loc_0066c8f9
    loc_0066c86a:
        mov ecx, dword ptr [esp + 018h]
    loc_0066c86e:
        mov eax, dword ptr [esp + 010h]
    loc_0066c872:
        mov edx, dword ptr [esp + 014h]
    loc_0066c876:
        sub ecx, eax
    loc_0066c878:
        add edx, eax
    loc_0066c87a:
        push ecx
    loc_0066c87b:
        push edx
    loc_0066c87c:
        lea ecx, [ebx + 08h]
    loc_0066c87f:
        call lower_protocol_0069ee00
    loc_0066c884:
        test al, al
    loc_0066c886:
        jne loc_0066c8b9
    loc_0066c888:
        mov esi, dword ptr [esp + 030h]
    loc_0066c88c:
        mov dword ptr [esp + 028h], 0ffffffffh
    loc_0066c894:
        test esi, esi
    loc_0066c896:
        je loc_0066c8b2
    loc_0066c898:
        lea eax, [esi + 04h]
    loc_0066c89b:
        push eax
    loc_0066c89c:
        call dword ptr [InterlockedDecrement]
    loc_0066c8a2:
        test eax, eax
    loc_0066c8a4:
        jg loc_0066c8b2
    loc_0066c8a6:
        test esi, esi
    loc_0066c8a8:
        je loc_0066c8b2
    loc_0066c8aa:
        mov edx, dword ptr [esi]
    loc_0066c8ac:
        push 01h
    loc_0066c8ae:
        mov ecx, esi
    loc_0066c8b0:
        call dword ptr [edx]
    loc_0066c8b2:
        mov eax, 0186d4h
    loc_0066c8b7:
        jmp loc_0066c928
    loc_0066c8b9:
        mov eax, dword ptr [esp + 034h]
    loc_0066c8bd:
        mov ecx, ebx
    loc_0066c8bf:
        push eax
    loc_0066c8c0:
        push 00h
    loc_0066c8c2:
        call finish_worker_protocol_reply_0066c490
    loc_0066c8c7:
        mov edi, eax
    loc_0066c8c9:
        mov eax, dword ptr [esp + 030h]
    loc_0066c8cd:
        test eax, eax
    loc_0066c8cf:
        mov dword ptr [esp + 028h], 0ffffffffh
    loc_0066c8d7:
        je loc_0066c8f5
    loc_0066c8d9:
        mov esi, eax
    loc_0066c8db:
        add eax, 04h
    loc_0066c8de:
        push eax
    loc_0066c8df:
        call dword ptr [InterlockedDecrement]
    loc_0066c8e5:
        test eax, eax
    loc_0066c8e7:
        jg loc_0066c8f5
    loc_0066c8e9:
        test esi, esi
    loc_0066c8eb:
        je loc_0066c8f5
    loc_0066c8ed:
        mov edx, dword ptr [esi]
    loc_0066c8ef:
        push 01h
    loc_0066c8f1:
        mov ecx, esi
    loc_0066c8f3:
        call dword ptr [edx]
    loc_0066c8f5:
        mov eax, edi
    loc_0066c8f7:
        jmp loc_0066c928
    loc_0066c8f9:
        mov esi, dword ptr [esp + 030h]
    loc_0066c8fd:
        mov dword ptr [esp + 028h], 0ffffffffh
    loc_0066c905:
        test esi, esi
    loc_0066c907:
        je loc_0066c923
    loc_0066c909:
        lea eax, [esi + 04h]
    loc_0066c90c:
        push eax
    loc_0066c90d:
        call dword ptr [InterlockedDecrement]
    loc_0066c913:
        test eax, eax
    loc_0066c915:
        jg loc_0066c923
    loc_0066c917:
        test esi, esi
    loc_0066c919:
        je loc_0066c923
    loc_0066c91b:
        mov edx, dword ptr [esi]
    loc_0066c91d:
        push 01h
    loc_0066c91f:
        mov ecx, esi
    loc_0066c921:
        call dword ptr [edx]
    loc_0066c923:
        mov eax, 0186d5h
    loc_0066c928:
        mov ecx, dword ptr [esp + 020h]
    loc_0066c92c:
        pop edi
    loc_0066c92d:
        pop esi
    loc_0066c92e:
        pop ebp
    loc_0066c92f:
        pop ebx
    loc_0066c930:
        mov dword ptr fs:[00h], ecx
    loc_0066c937:
        add esp, 01ch
    loc_0066c93a:
        ret 08h
    }
}
}
#pragma runtime_checks("", restore)

