#include "ogl_material_factory.h"
namespace nr::graphics {
// rend_ogl.dll 100282E0..1002890C; retain the original published frame.
__declspec(naked) void* __cdecl create_ogl_material_100282e0(void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_100282e0:
        push ebp
    loc_100282e1:
        mov ebp, esp
    loc_100282e3:
        and esp, -08h
    loc_100282e6:
        sub esp, 024h
    loc_100282e9:
        push ebx
    loc_100282ea:
        push esi
    loc_100282eb:
        mov esi, dword ptr [ebp + 08h]
    loc_100282ee:
        xor ebx, ebx
    loc_100282f0:
        push edi
    loc_100282f1:
        mov eax, dword ptr [esi + 070h]
    loc_100282f4:
        mov ecx, dword ptr [esi + 074h]
    loc_100282f7:
        mov dword ptr [esp + 018h], eax
    loc_100282fb:
        mov al, byte ptr [esi + 088h]
    loc_10028301:
        test al, 02h
    loc_10028303:
        mov dword ptr [esp + 01ch], ecx
    loc_10028307:
        je loc_10028327
    loc_10028309:
        cmp dword ptr [esi + 01ch], ebx
    loc_1002830c:
        jne loc_10028327
    loc_1002830e:
        fld qword ptr [esp + 018h]
    loc_10028312:
        fcomp qword ptr [ogl_budget_zero_10065720]
    loc_10028318:
        fnstsw ax
    loc_1002831a:
        test ah, 044h
    loc_1002831d:
        jnp loc_10028327
    loc_1002831f:
        mov dword ptr [esp + 018h], ebx
    loc_10028323:
        mov dword ptr [esp + 01ch], ebx
    loc_10028327:
        lea edx, [esp + 028h]
    loc_1002832b:
        push 061h
    loc_1002832d:
        push edx
    loc_1002832e:
        call ogl_mem_allocate_10057d0e
    loc_10028333:
        add esp, 08h
    loc_10028336:
        test eax, eax
    loc_10028338:
        je loc_10028904
    loc_1002833e:
        mov ecx, dword ptr [esp + 028h]
    loc_10028342:
        cmp ecx, ebx
    loc_10028344:
        je loc_10028904
    loc_1002834a:
        call construct_ogl_material_1002dca0
    loc_1002834f:
        mov edi, eax
    loc_10028351:
        cmp edi, ebx
    loc_10028353:
        je loc_10028904
    loc_10028359:
        lea eax, [esp + 020h]
    loc_1002835d:
        push 0ffh
    loc_10028362:
        push eax
    loc_10028363:
        call ogl_mem_allocate_10057d0e
    loc_10028368:
        add esp, 08h
    loc_1002836b:
        test eax, eax
    loc_1002836d:
        je loc_100288fb
    loc_10028373:
        mov eax, dword ptr [esp + 020h]
    loc_10028377:
        cmp eax, ebx
    loc_10028379:
        je loc_100288fb
    loc_1002837f:
        mov ecx, 03f800000h
    loc_10028384:
        lea edx, [eax + 08h]
    loc_10028387:
        mov dword ptr [eax + 0f4h], ecx
    loc_1002838d:
        mov dword ptr [eax + 0f8h], ecx
    loc_10028393:
        xor ecx, ecx
    loc_10028395:
        mov dword ptr [eax + 04h], 01h
    loc_1002839c:
        mov dword ptr [eax + 01ch], ebx
    loc_1002839f:
        mov dword ptr [eax + 020h], ebx
    loc_100283a2:
        mov dword ptr [eax + 0e8h], ebx
    loc_100283a8:
        mov dword ptr [eax + 0ech], ebx
    loc_100283ae:
        mov dword ptr [eax + 0f0h], 0ffffffffh
    loc_100283b8:
        mov dword ptr [eax], offset ogl_material_aux_table_10066730
    loc_100283be:
        mov dword ptr [edx], ecx
    loc_100283c0:
        mov dword ptr [edi + 05ch], eax
    loc_100283c3:
        mov eax, dword ptr [esi + 08h]
    loc_100283c6:
        mov dword ptr [edx + 04h], ecx
    loc_100283c9:
        cmp eax, ebx
    loc_100283cb:
        mov dword ptr [edx + 08h], ecx
    loc_100283ce:
        mov dword ptr [edx + 0ch], ecx
    loc_100283d1:
        mov dword ptr [edx + 010h], ecx
    loc_100283d4:
        je loc_100283ef
    loc_100283d6:
        lea ecx, [edi + 02ch]
    loc_100283d9:
        push ecx
    loc_100283da:
        mov ecx, dword ptr [ogl_point_light_registry_1007a65c]
    loc_100283e0:
        push eax
    loc_100283e1:
        call find_ogl_shader_100213e0
    loc_100283e6:
        cmp eax, 01h
    loc_100283e9:
        jne loc_100288fb
    loc_100283ef:
        fld qword ptr [esp + 018h]
    loc_100283f3:
        fmul qword ptr [ogl_material_scale_10066728]
    loc_100283f9:
        mov eax, dword ptr [edi + 05ch]
    loc_100283fc:
        mov edx, dword ptr [esi + 088h]
    loc_10028402:
        mov ebx, dword ptr [ebp + 0ch]
    loc_10028405:
        mov byte ptr [esp + 0fh], 01h
    loc_1002840a:
        fadd qword ptr [ogl_budget_one_10065728]
    loc_10028410:
        mov dword ptr [eax + 0e8h], edx
    loc_10028416:
        fstp dword ptr [eax + 0e4h]
    loc_1002841c:
        fld qword ptr [esi + 080h]
    loc_10028422:
        fstp dword ptr [eax + 0e0h]
    loc_10028428:
        fld qword ptr [esi + 028h]
    loc_1002842b:
        fstp dword ptr [eax + 0b0h]
    loc_10028431:
        fld qword ptr [esi + 030h]
    loc_10028434:
        fstp dword ptr [eax + 0b4h]
    loc_1002843a:
        fld qword ptr [esi + 038h]
    loc_1002843d:
        fstp dword ptr [eax + 0b8h]
    loc_10028443:
        mov ecx, dword ptr [eax + 0e0h]
    loc_10028449:
        fld qword ptr [esi + 040h]
    loc_1002844c:
        mov dword ptr [eax + 0bch], ecx
    loc_10028452:
        mov ecx, dword ptr [esi + 08ch]
    loc_10028458:
        fstp dword ptr [eax + 0c0h]
    loc_1002845e:
        fld qword ptr [esi + 048h]
    loc_10028461:
        fstp dword ptr [eax + 0c4h]
    loc_10028467:
        fld qword ptr [esi + 050h]
    loc_1002846a:
        fstp dword ptr [eax + 0c8h]
    loc_10028470:
        mov edx, dword ptr [eax + 0e0h]
    loc_10028476:
        fld qword ptr [esi + 058h]
    loc_10028479:
        mov dword ptr [eax + 0cch], edx
    loc_1002847f:
        mov edx, dword ptr [esi + 094h]
    loc_10028485:
        fstp dword ptr [eax + 0d0h]
    loc_1002848b:
        fld qword ptr [esi + 060h]
    loc_1002848e:
        fstp dword ptr [eax + 0d4h]
    loc_10028494:
        fld qword ptr [esi + 068h]
    loc_10028497:
        fstp dword ptr [eax + 0d8h]
    loc_1002849d:
        mov dword ptr [eax + 0dch], 03f800000h
    loc_100284a7:
        mov dword ptr [eax + 0f0h], ecx
    loc_100284ad:
        mov ecx, dword ptr [esi + 098h]
    loc_100284b3:
        mov dword ptr [eax + 0f4h], edx
    loc_100284b9:
        mov dword ptr [eax + 0f8h], ecx
    loc_100284bf:
        mov eax, dword ptr [esi + 0ch]
    loc_100284c2:
        test eax, eax
    loc_100284c4:
        je loc_100284dd
    loc_100284c6:
        push 00h
    loc_100284c8:
        push ebx
    loc_100284c9:
        push eax
    loc_100284ca:
        call acquire_ogl_resource_reader_10005f70
    loc_100284cf:
        add esp, 0ch
    loc_100284d2:
        mov dword ptr [edi + 040h], eax
    loc_100284d5:
        test eax, eax
    loc_100284d7:
        jne loc_100284dd
    loc_100284d9:
        mov byte ptr [esp + 0fh], al
    loc_100284dd:
        mov eax, dword ptr [esi + 010h]
    loc_100284e0:
        test eax, eax
    loc_100284e2:
        je loc_10028503
    loc_100284e4:
        mov cl, byte ptr [esp + 0fh]
    loc_100284e8:
        test cl, cl
    loc_100284ea:
        je loc_10028503
    loc_100284ec:
        push 00h
    loc_100284ee:
        push ebx
    loc_100284ef:
        push eax
    loc_100284f0:
        call acquire_ogl_resource_reader_10005f70
    loc_100284f5:
        add esp, 0ch
    loc_100284f8:
        mov dword ptr [edi + 044h], eax
    loc_100284fb:
        test eax, eax
    loc_100284fd:
        jne loc_10028503
    loc_100284ff:
        mov byte ptr [esp + 0fh], al
    loc_10028503:
        mov eax, dword ptr [esi + 014h]
    loc_10028506:
        test eax, eax
    loc_10028508:
        je loc_10028529
    loc_1002850a:
        mov cl, byte ptr [esp + 0fh]
    loc_1002850e:
        test cl, cl
    loc_10028510:
        je loc_10028529
    loc_10028512:
        push 00h
    loc_10028514:
        push ebx
    loc_10028515:
        push eax
    loc_10028516:
        call acquire_ogl_resource_reader_10005f70
    loc_1002851b:
        add esp, 0ch
    loc_1002851e:
        mov dword ptr [edi + 048h], eax
    loc_10028521:
        test eax, eax
    loc_10028523:
        jne loc_10028529
    loc_10028525:
        mov byte ptr [esp + 0fh], al
    loc_10028529:
        mov eax, dword ptr [esi + 018h]
    loc_1002852c:
        test eax, eax
    loc_1002852e:
        je loc_1002854f
    loc_10028530:
        mov cl, byte ptr [esp + 0fh]
    loc_10028534:
        test cl, cl
    loc_10028536:
        je loc_1002854f
    loc_10028538:
        push 00h
    loc_1002853a:
        push ebx
    loc_1002853b:
        push eax
    loc_1002853c:
        call acquire_ogl_resource_reader_10005f70
    loc_10028541:
        add esp, 0ch
    loc_10028544:
        mov dword ptr [edi + 038h], eax
    loc_10028547:
        test eax, eax
    loc_10028549:
        jne loc_1002854f
    loc_1002854b:
        mov byte ptr [esp + 0fh], al
    loc_1002854f:
        mov eax, dword ptr [esi + 01ch]
    loc_10028552:
        test eax, eax
    loc_10028554:
        je loc_10028575
    loc_10028556:
        mov cl, byte ptr [esp + 0fh]
    loc_1002855a:
        test cl, cl
    loc_1002855c:
        je loc_10028575
    loc_1002855e:
        push 00h
    loc_10028560:
        push ebx
    loc_10028561:
        push eax
    loc_10028562:
        call acquire_ogl_resource_reader_10005f70
    loc_10028567:
        add esp, 0ch
    loc_1002856a:
        mov dword ptr [edi + 050h], eax
    loc_1002856d:
        test eax, eax
    loc_1002856f:
        jne loc_10028575
    loc_10028571:
        mov byte ptr [esp + 0fh], al
    loc_10028575:
        mov eax, dword ptr [esi + 020h]
    loc_10028578:
        test eax, eax
    loc_1002857a:
        je loc_1002859b
    loc_1002857c:
        mov cl, byte ptr [esp + 0fh]
    loc_10028580:
        test cl, cl
    loc_10028582:
        je loc_1002859b
    loc_10028584:
        push 00h
    loc_10028586:
        push ebx
    loc_10028587:
        push eax
    loc_10028588:
        call acquire_ogl_resource_reader_10005f70
    loc_1002858d:
        add esp, 0ch
    loc_10028590:
        mov dword ptr [edi + 04ch], eax
    loc_10028593:
        test eax, eax
    loc_10028595:
        jne loc_1002859b
    loc_10028597:
        mov byte ptr [esp + 0fh], al
    loc_1002859b:
        mov eax, dword ptr [esi + 024h]
    loc_1002859e:
        test eax, eax
    loc_100285a0:
        je loc_100285c5
    loc_100285a2:
        mov cl, byte ptr [esp + 0fh]
    loc_100285a6:
        test cl, cl
    loc_100285a8:
        je loc_100288fb
    loc_100285ae:
        push 00h
    loc_100285b0:
        push ebx
    loc_100285b1:
        push eax
    loc_100285b2:
        call acquire_ogl_resource_reader_10005f70
    loc_100285b7:
        add esp, 0ch
    loc_100285ba:
        mov dword ptr [edi + 054h], eax
    loc_100285bd:
        test eax, eax
    loc_100285bf:
        je loc_100288fb
    loc_100285c5:
        mov al, byte ptr [esp + 0fh]
    loc_100285c9:
        test al, al
    loc_100285cb:
        je loc_100288fb
    loc_100285d1:
        mov edx, dword ptr [edi + 05ch]
    loc_100285d4:
        xor eax, eax
    loc_100285d6:
        lea ecx, [edi + 038h]
    loc_100285d9:
        mov dword ptr [edx + 020h], eax
    loc_100285dc:
        mov dword ptr [esp + 010h], ecx
    loc_100285e0:
        cmp dword ptr [ecx], 00h
    loc_100285e3:
        je loc_100285f2
    loc_100285e5:
        lea ecx, [eax + 01h]
    loc_100285e8:
        mov ebx, 01h
    loc_100285ed:
        shl ebx, cl
    loc_100285ef:
        or dword ptr [edx + 020h], ebx
    loc_100285f2:
        mov ecx, dword ptr [esp + 010h]
    loc_100285f6:
        inc eax
    loc_100285f7:
        add ecx, 04h
    loc_100285fa:
        cmp eax, 09h
    loc_100285fd:
        mov dword ptr [esp + 010h], ecx
    loc_10028601:
        jl loc_100285e0
    loc_10028603:
        mov ecx, dword ptr [esi + 088h]
    loc_10028609:
        xor ebx, ebx
    loc_1002860b:
        mov dword ptr [edx + 01ch], ebx
    loc_1002860e:
        mov dword ptr [edx + 0ech], ebx
    loc_10028614:
        test cl, 01h
    loc_10028617:
        jne loc_10028664
    loc_10028619:
        mov eax, dword ptr [edi + 040h]
    loc_1002861c:
        cmp eax, ebx
    loc_1002861e:
        je loc_10028647
    loc_10028620:
        cmp byte ptr [eax + 085h], bl
    loc_10028626:
        je loc_10028634
    loc_10028628:
        mov dword ptr [edx + 0ech], 01h
    loc_10028632:
        jmp loc_10028647
    loc_10028634:
        mov al, byte ptr [eax + 084h]
    loc_1002863a:
        neg al
    loc_1002863c:
        sbb eax, eax
    loc_1002863e:
        and eax, 02h
    loc_10028641:
        mov dword ptr [edx + 0ech], eax
    loc_10028647:
        fld dword ptr [edx + 0e0h]
    loc_1002864d:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10028653:
        fnstsw ax
    loc_10028655:
        test ah, 05h
    loc_10028658:
        jp loc_10028664
    loc_1002865a:
        mov dword ptr [edx + 0ech], 02h
    loc_10028664:
        mov eax, 02h
    loc_10028669:
        cmp dword ptr [edx + 0ech], eax
    loc_1002866f:
        jne loc_10028677
    loc_10028671:
        or dword ptr [edi + 0ch], 010h
    loc_10028675:
        jmp loc_1002867b
    loc_10028677:
        or dword ptr [edi + 0ch], 08h
    loc_1002867b:
        test cl, 02h
    loc_1002867e:
        je loc_10028690
    loc_10028680:
        or dword ptr [edi + 0ch], eax
    loc_10028683:
        mov eax, dword ptr [edi + 0ch]
    loc_10028686:
        test cl, 010h
    loc_10028689:
        je loc_10028690
    loc_1002868b:
        or al, 04h
    loc_1002868d:
        mov dword ptr [edi + 0ch], eax
    loc_10028690:
        cmp dword ptr [esi + 014h], ebx
    loc_10028693:
        je loc_1002869d
    loc_10028695:
        mov eax, dword ptr [edi + 0ch]
    loc_10028698:
        or al, 040h
    loc_1002869a:
        mov dword ptr [edi + 0ch], eax
    loc_1002869d:
        mov al, byte ptr [ebp + 010h]
    loc_100286a0:
        test al, al
    loc_100286a2:
        je loc_100286ac
    loc_100286a4:
        mov eax, dword ptr [edi + 0ch]
    loc_100286a7:
        or al, -080h
    loc_100286a9:
        mov dword ptr [edi + 0ch], eax
    loc_100286ac:
        mov eax, dword ptr [ogl_material_cache_100dc384]
    loc_100286b1:
        mov dword ptr [esp + 010h], 01h
    loc_100286b9:
        cmp eax, ebx
    loc_100286bb:
        mov dword ptr [esp + 014h], edx
    loc_100286bf:
        je loc_10028710
    loc_100286c1:
        mov ecx, dword ptr [ogl_material_cache_100dc384 + 12]
    loc_100286c7:
        mov dword ptr [esp + 020h], edx
    loc_100286cb:
        lea eax, [esp + 020h]
    loc_100286cf:
        mov edx, dword ptr [ecx + 014h]
    loc_100286d2:
        lea ecx, [esp + 02ch]
    loc_100286d6:
        push eax
    loc_100286d7:
        push ecx
    loc_100286d8:
        mov ecx, offset ogl_material_cache_100dc384
    loc_100286dd:
        mov dword ptr [esp + 02ch], edx
    loc_100286e1:
        call find_ogl_material_cache_1002e460
    loc_100286e6:
        mov ebx, dword ptr [eax]
    loc_100286e8:
        cmp ebx, offset ogl_material_cache_100dc384 + 4
    loc_100286ee:
        je loc_10028710
    loc_100286f0:
        mov ecx, dword ptr [edi + 05ch]
    loc_100286f3:
        mov edx, dword ptr [ecx]
    loc_100286f5:
        call dword ptr [edx + 04h]
    loc_100286f8:
        mov esi, dword ptr [ebx + 014h]
    loc_100286fb:
        mov dword ptr [edi + 05ch], 00h
    loc_10028702:
        mov ecx, esi
    loc_10028704:
        mov eax, dword ptr [esi]
    loc_10028706:
        call dword ptr [eax]
    loc_10028708:
        mov dword ptr [edi + 05ch], esi
    loc_1002870b:
        jmp loc_100288da
    loc_10028710:
        mov eax, dword ptr [esi + 088h]
    loc_10028716:
        mov ebx, 01h
    loc_1002871b:
        test al, 04h
    loc_1002871d:
        je loc_10028767
    loc_1002871f:
        mov ecx, dword ptr [edi + 038h]
    loc_10028722:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_10028727:
        test ecx, ecx
    loc_10028729:
        setne cl
    loc_1002872c:
        cmp eax, ebx
    loc_1002872e:
        jle loc_1002874f
    loc_10028730:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 127]
    loc_10028735:
        test eax, eax
    loc_10028737:
        je loc_1002874f
    loc_10028739:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 63]
    loc_1002873e:
        test eax, eax
    loc_10028740:
        jl loc_1002874f
    loc_10028742:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 67]
    loc_10028747:
        test eax, eax
    loc_10028749:
        jl loc_1002874f
    loc_1002874b:
        mov eax, ebx
    loc_1002874d:
        jmp loc_10028751
    loc_1002874f:
        xor eax, eax
    loc_10028751:
        mov edx, dword ptr [esp + 018h]
    loc_10028755:
        and al, cl
    loc_10028757:
        mov ecx, dword ptr [esp + 01ch]
    loc_1002875b:
        push eax
    loc_1002875c:
        push ecx
    loc_1002875d:
        push edx
    loc_1002875e:
        mov ecx, edi
    loc_10028760:
        call build_ogl_material_passes_10029010
    loc_10028765:
        jmp loc_100287dc
    loc_10028767:
        cmp dword ptr [ogl_capabilities_10075d60 + 25], ebx
    loc_1002876d:
        jle loc_10028786
    loc_1002876f:
        test al, 08h
    loc_10028771:
        jne loc_10028786
    loc_10028773:
        mov eax, dword ptr [esp + 01ch]
    loc_10028777:
        mov ecx, dword ptr [esp + 018h]
    loc_1002877b:
        push eax
    loc_1002877c:
        push ecx
    loc_1002877d:
        mov ecx, edi
    loc_1002877f:
        call build_ogl_multi_unit_material_10029280
    loc_10028784:
        jmp loc_10028797
    loc_10028786:
        mov edx, dword ptr [esp + 01ch]
    loc_1002878a:
        mov eax, dword ptr [esp + 018h]
    loc_1002878e:
        push edx
    loc_1002878f:
        push eax
    loc_10028790:
        mov ecx, edi
    loc_10028792:
        call build_ogl_single_unit_material_100290b0
    loc_10028797:
        cmp eax, ebx
    loc_10028799:
        mov dword ptr [esp + 010h], eax
    loc_1002879d:
        jne loc_100287d4
    loc_1002879f:
        mov eax, dword ptr [edi + 038h]
    loc_100287a2:
        test eax, eax
    loc_100287a4:
        je loc_100287dc
    loc_100287a6:
        cmp dword ptr [ogl_capabilities_10075d60 + 25], ebx
    loc_100287ac:
        jle loc_100287dc
    loc_100287ae:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 127]
    loc_100287b3:
        test eax, eax
    loc_100287b5:
        je loc_100287dc
    loc_100287b7:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 63]
    loc_100287bc:
        test eax, eax
    loc_100287be:
        jl loc_100287dc
    loc_100287c0:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 67]
    loc_100287c5:
        test eax, eax
    loc_100287c7:
        jl loc_100287dc
    loc_100287c9:
        mov ecx, edi
    loc_100287cb:
        call build_ogl_effect_material_10029490
    loc_100287d0:
        mov dword ptr [esp + 010h], eax
    loc_100287d4:
        test eax, eax
    loc_100287d6:
        je loc_100288d3
    loc_100287dc:
        mov ecx, dword ptr [esp + 014h]
    loc_100287e0:
        mov edx, dword ptr [edi + 05ch]
    loc_100287e3:
        mov dword ptr [esp + 020h], ecx
    loc_100287e7:
        lea eax, [esp + 020h]
    loc_100287eb:
        lea ecx, [esp + 02ch]
    loc_100287ef:
        push eax
    loc_100287f0:
        push ecx
    loc_100287f1:
        mov ecx, offset ogl_material_cache_100dc384
    loc_100287f6:
        mov dword ptr [esp + 02ch], edx
    loc_100287fa:
        call insert_ogl_material_cache_1002e4c0
    loc_100287ff:
        cmp dword ptr [eax], offset ogl_material_cache_100dc384 + 4
    loc_10028805:
        jne loc_1002880f
    loc_10028807:
        mov dword ptr [esp + 010h], 00h
    loc_1002880f:
        test byte ptr [esi + 088h], 08h
    loc_10028816:
        je loc_100288d3
    loc_1002881c:
        mov ecx, dword ptr [ogl_material_cache_100dc384 + 12]
    loc_10028822:
        test ecx, ecx
    loc_10028824:
        je loc_10028838
    loc_10028826:
        mov eax, dword ptr [ecx + 08h]
    loc_10028829:
        test eax, eax
    loc_1002882b:
        je loc_1002883d
    loc_1002882d:
        mov ecx, eax
    loc_1002882f:
        mov eax, dword ptr [ecx + 08h]
    loc_10028832:
        test eax, eax
    loc_10028834:
        jne loc_1002882d
    loc_10028836:
        jmp loc_1002883d
    loc_10028838:
        mov ecx, offset ogl_material_cache_100dc384 + 4
    loc_1002883d:
        cmp ecx, offset ogl_material_cache_100dc384 + 4
    loc_10028843:
        mov edx, ecx
    loc_10028845:
        je loc_100288d3
    loc_1002884b:
        mov ecx, dword ptr [edx + 0ch]
    loc_1002884e:
        mov esi, edx
    loc_10028850:
        test ecx, ecx
    loc_10028852:
        je loc_10028868
    loc_10028854:
        mov eax, dword ptr [ecx + 08h]
    loc_10028857:
        test eax, eax
    loc_10028859:
        je loc_10028864
    loc_1002885b:
        mov ecx, eax
    loc_1002885d:
        mov eax, dword ptr [ecx + 08h]
    loc_10028860:
        test eax, eax
    loc_10028862:
        jne loc_1002885b
    loc_10028864:
        mov eax, ecx
    loc_10028866:
        jmp loc_1002887a
    loc_10028868:
        mov eax, dword ptr [edx + 04h]
    loc_1002886b:
        cmp edx, dword ptr [eax + 0ch]
    loc_1002886e:
        jne loc_1002887a
    loc_10028870:
        mov ecx, eax
    loc_10028872:
        mov eax, dword ptr [eax + 04h]
    loc_10028875:
        cmp ecx, dword ptr [eax + 0ch]
    loc_10028878:
        je loc_10028870
    loc_1002887a:
        mov esi, dword ptr [esi + 014h]
    loc_1002887d:
        mov dword ptr [esp + 020h], eax
    loc_10028881:
        mov edx, eax
    loc_10028883:
        mov eax, dword ptr [edi + 05ch]
    loc_10028886:
        cmp esi, eax
    loc_10028888:
        mov dword ptr [esp + 018h], edx
    loc_1002888c:
        je loc_100288c5
    loc_1002888e:
        lea edx, [esp + 02ch]
    loc_10028892:
        lea ecx, [esp + 014h]
    loc_10028896:
        push edx
    loc_10028897:
        mov dword ptr [esp + 030h], esi
    loc_1002889b:
        call equal_ogl_materials_10028b70
    loc_100288a0:
        test al, al
    loc_100288a2:
        je loc_100288c1
    loc_100288a4:
        mov eax, dword ptr [edi + 05ch]
    loc_100288a7:
        mov ecx, dword ptr [eax + 08h]
    loc_100288aa:
        mov edx, dword ptr [ecx]
    loc_100288ac:
        call dword ptr [edx + 04h]
    loc_100288af:
        mov eax, dword ptr [edi + 05ch]
    loc_100288b2:
        mov ecx, dword ptr [esi + 08h]
    loc_100288b5:
        mov dword ptr [eax + 08h], ecx
    loc_100288b8:
        mov esi, dword ptr [esi + 08h]
    loc_100288bb:
        mov ecx, esi
    loc_100288bd:
        mov edx, dword ptr [esi]
    loc_100288bf:
        call dword ptr [edx]
    loc_100288c1:
        mov edx, dword ptr [esp + 018h]
    loc_100288c5:
        cmp dword ptr [esp + 020h], offset ogl_material_cache_100dc384 + 4
    loc_100288cd:
        jne loc_1002884b
    loc_100288d3:
        cmp dword ptr [esp + 010h], 01h
    loc_100288d8:
        jne loc_100288fb
    loc_100288da:
        push 01h
    loc_100288dc:
        push 0c6ah
    loc_100288e1:
        push offset ogl_material_create_path_10071c48
    loc_100288e6:
        call consume_ogl_error_100143b3
    loc_100288eb:
        add esp, 0ch
    loc_100288ee:
        test al, al
    loc_100288f0:
        jne loc_100288fb
    loc_100288f2:
        mov eax, edi
    loc_100288f4:
        pop edi
    loc_100288f5:
        pop esi
    loc_100288f6:
        pop ebx
    loc_100288f7:
        mov esp, ebp
    loc_100288f9:
        pop ebp
    loc_100288fa:
        _emit 0c3h
    loc_100288fb:
        push edi
    loc_100288fc:
        call release_ogl_object_100060a0
    loc_10028901:
        add esp, 04h
    loc_10028904:
        pop edi
    loc_10028905:
        pop esi
    loc_10028906:
        xor eax, eax
    loc_10028908:
        pop ebx
    loc_10028909:
        mov esp, ebp
    loc_1002890b:
        pop ebp
    loc_1002890c:
        _emit 0c3h
    }
}
// rend_ogl.dll 100213E0..10021442; retain the original published frame.
__declspec(naked) std::uint32_t __stdcall find_ogl_shader_100213e0(const char*, void*) {
    __asm {
    loc_100213e0:
        sub esp, 044h
    loc_100213e3:
        mov eax, dword ptr [esp + 048h]
    loc_100213e7:
        push esi
    loc_100213e8:
        push 020h
    loc_100213ea:
        lea ecx, [esp + 08h]
    loc_100213ee:
        push eax
    loc_100213ef:
        push ecx
    loc_100213f0:
        call ogl_strncpy_10059c00
    loc_100213f5:
        mov esi, dword ptr [ogl_shader_registry_1007a660]
    loc_100213fb:
        lea edx, [esp + 010h]
    loc_100213ff:
        push 020h
    loc_10021401:
        lea eax, [esp + 034h]
    loc_10021405:
        push edx
    loc_10021406:
        push eax
    loc_10021407:
        call ogl_strncpy_10059c00
    loc_1002140c:
        mov ecx, dword ptr [esp + 068h]
    loc_10021410:
        add esp, 018h
    loc_10021413:
        lea edx, [esp + 024h]
    loc_10021417:
        lea eax, [esp + 04ch]
    loc_1002141b:
        mov dword ptr [esp + 044h], ecx
    loc_1002141f:
        push edx
    loc_10021420:
        push eax
    loc_10021421:
        mov ecx, esi
    loc_10021423:
        call insert_ogl_shader_cache_100231c0
    loc_10021428:
        mov ecx, dword ptr [ogl_shader_registry_1007a660]
    loc_1002142e:
        mov eax, dword ptr [eax]
    loc_10021430:
        add ecx, 04h
    loc_10021433:
        xor edx, edx
    loc_10021435:
        cmp eax, ecx
    loc_10021437:
        pop esi
    loc_10021438:
        setne dl
    loc_1002143b:
        mov eax, edx
    loc_1002143d:
        add esp, 044h
    loc_10021440:
        ret 08h
    }
}
}
