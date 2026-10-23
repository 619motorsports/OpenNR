#include "ogl_shader_cache.h"
namespace nr::graphics {
// rend_ogl.dll 100231C0, 568 bytes; original public and pending words.
__declspec(naked) void** __fastcall insert_ogl_shader_cache_100231c0(void*, void*, void**, const void*) {
    __asm {
    loc_100231c0:
        sub esp, 08h
    loc_100231c3:
        push ebx
    loc_100231c4:
        mov ebx, ecx
    loc_100231c6:
        push ebp
    loc_100231c7:
        mov dword ptr [esp + 0ch], ebx
    loc_100231cb:
        call get_ogl_shader_allocator_100234c0
    loc_100231d0:
        push offset ogl_node_label_1006a434
    loc_100231d5:
        push 01h
    loc_100231d7:
        push 034h
    loc_100231d9:
        lea ecx, [eax + 034h]
    loc_100231dc:
        call allocate_ogl_texture_node_100063e0
    loc_100231e1:
        mov ebp, eax
    loc_100231e3:
        test ebp, ebp
    loc_100231e5:
        mov dword ptr [esp + 08h], ebp
    loc_100231e9:
        je loc_100233e7
    loc_100231ef:
        push esi
    loc_100231f0:
        push edi
    loc_100231f1:
        mov ecx, ebp
    loc_100231f3:
        call initialize_ogl_texture_node_10006410
    loc_100231f8:
        mov eax, dword ptr [esp + 020h]
    loc_100231fc:
        lea ecx, [ebp + 010h]
    loc_100231ff:
        push eax
    loc_10023200:
        call copy_ogl_shader_key_10023490
    loc_10023205:
        mov edi, dword ptr [ebx + 0ch]
    loc_10023208:
        add ebx, 04h
    loc_1002320b:
        test edi, edi
    loc_1002320d:
        mov esi, ebp
    loc_1002320f:
        mov cl, 01h
    loc_10023211:
        je loc_1002323a
    loc_10023213:
        lea ecx, [edi + 010h]
    loc_10023216:
        mov ebx, edi
    loc_10023218:
        push ecx
    loc_10023219:
        mov ecx, dword ptr [esp + 024h]
    loc_1002321d:
        call less_ogl_shader_key_100234f0
    loc_10023222:
        test al, al
    loc_10023224:
        je loc_1002322d
    loc_10023226:
        mov edi, dword ptr [edi + 08h]
    loc_10023229:
        mov cl, 01h
    loc_1002322b:
        jmp loc_10023232
    loc_1002322d:
        mov edi, dword ptr [edi + 0ch]
    loc_10023230:
        xor cl, cl
    loc_10023232:
        test edi, edi
    loc_10023234:
        jne loc_10023213
    loc_10023236:
        mov ebp, dword ptr [esp + 010h]
    loc_1002323a:
        lea eax, [ebp + 04h]
    loc_1002323d:
        test cl, cl
    loc_1002323f:
        mov dword ptr [eax], ebx
    loc_10023241:
        je loc_10023248
    loc_10023243:
        mov dword ptr [ebx + 08h], ebp
    loc_10023246:
        jmp loc_1002324b
    loc_10023248:
        mov dword ptr [ebx + 0ch], ebp
    loc_1002324b:
        mov ebx, dword ptr [esp + 014h]
    loc_1002324f:
        mov dword ptr [ebp], 01h
    loc_10023256:
        mov ecx, dword ptr [eax]
    loc_10023258:
        lea edi, [ebx + 04h]
    loc_1002325b:
        cmp ecx, edi
    loc_1002325d:
        je loc_100233c9
    loc_10023263:
        mov ecx, dword ptr [eax]
    loc_10023265:
        cmp dword ptr [ecx], 01h
    loc_10023268:
        jne loc_100233c9
    loc_1002326e:
        mov edx, dword ptr [ecx + 04h]
    loc_10023271:
        cmp ecx, dword ptr [edx + 08h]
    loc_10023274:
        jne loc_1002332d
    loc_1002327a:
        mov edx, dword ptr [edx + 0ch]
    loc_1002327d:
        test edx, edx
    loc_1002327f:
        je loc_100232a7
    loc_10023281:
        cmp dword ptr [edx], 01h
    loc_10023284:
        jne loc_100232a7
    loc_10023286:
        mov dword ptr [ecx], 00h
    loc_1002328c:
        mov dword ptr [edx], 00h
    loc_10023292:
        mov ecx, dword ptr [eax]
    loc_10023294:
        mov edx, dword ptr [ecx + 04h]
    loc_10023297:
        mov dword ptr [edx], 01h
    loc_1002329d:
        mov eax, dword ptr [eax]
    loc_1002329f:
        mov esi, dword ptr [eax + 04h]
    loc_100232a2:
        jmp loc_100233bb
    loc_100232a7:
        cmp esi, dword ptr [ecx + 0ch]
    loc_100232aa:
        jne loc_100232de
    loc_100232ac:
        mov esi, ecx
    loc_100232ae:
        mov ecx, dword ptr [esi + 0ch]
    loc_100232b1:
        mov edx, dword ptr [ecx + 08h]
    loc_100232b4:
        mov dword ptr [esi + 0ch], edx
    loc_100232b7:
        mov eax, dword ptr [ecx + 08h]
    loc_100232ba:
        test eax, eax
    loc_100232bc:
        je loc_100232c1
    loc_100232be:
        mov dword ptr [eax + 04h], esi
    loc_100232c1:
        mov edx, dword ptr [esi + 04h]
    loc_100232c4:
        lea eax, [esi + 04h]
    loc_100232c7:
        mov dword ptr [ecx + 04h], edx
    loc_100232ca:
        mov edx, dword ptr [eax]
    loc_100232cc:
        cmp esi, dword ptr [edx + 08h]
    loc_100232cf:
        jne loc_100232d6
    loc_100232d1:
        mov dword ptr [edx + 08h], ecx
    loc_100232d4:
        jmp loc_100232d9
    loc_100232d6:
        mov dword ptr [edx + 0ch], ecx
    loc_100232d9:
        mov dword ptr [ecx + 08h], esi
    loc_100232dc:
        mov dword ptr [eax], ecx
    loc_100232de:
        mov ecx, dword ptr [eax]
    loc_100232e0:
        mov dword ptr [ecx], 00h
    loc_100232e6:
        mov edx, dword ptr [eax]
    loc_100232e8:
        mov ecx, dword ptr [edx + 04h]
    loc_100232eb:
        mov dword ptr [ecx], 01h
    loc_100232f1:
        mov edx, dword ptr [eax]
    loc_100232f3:
        mov eax, dword ptr [edx + 04h]
    loc_100232f6:
        mov ecx, dword ptr [eax + 08h]
    loc_100232f9:
        mov edx, dword ptr [ecx + 0ch]
    loc_100232fc:
        mov dword ptr [eax + 08h], edx
    loc_100232ff:
        mov edx, dword ptr [ecx + 0ch]
    loc_10023302:
        test edx, edx
    loc_10023304:
        je loc_10023309
    loc_10023306:
        mov dword ptr [edx + 04h], eax
    loc_10023309:
        mov edx, dword ptr [eax + 04h]
    loc_1002330c:
        mov dword ptr [ecx + 04h], edx
    loc_1002330f:
        mov edx, dword ptr [eax + 04h]
    loc_10023312:
        cmp eax, dword ptr [edx + 08h]
    loc_10023315:
        jne loc_10023322
    loc_10023317:
        mov dword ptr [edx + 08h], ecx
    loc_1002331a:
        mov dword ptr [ecx + 0ch], eax
    loc_1002331d:
        jmp loc_100233b8
    loc_10023322:
        mov dword ptr [edx + 0ch], ecx
    loc_10023325:
        mov dword ptr [ecx + 0ch], eax
    loc_10023328:
        jmp loc_100233b8
    loc_1002332d:
        mov edx, dword ptr [edx + 08h]
    loc_10023330:
        test edx, edx
    loc_10023332:
        je loc_1002333d
    loc_10023334:
        cmp dword ptr [edx], 01h
    loc_10023337:
        je loc_10023286
    loc_1002333d:
        cmp esi, dword ptr [ecx + 08h]
    loc_10023340:
        jne loc_10023374
    loc_10023342:
        mov esi, ecx
    loc_10023344:
        mov ecx, dword ptr [esi + 08h]
    loc_10023347:
        mov edx, dword ptr [ecx + 0ch]
    loc_1002334a:
        mov dword ptr [esi + 08h], edx
    loc_1002334d:
        mov eax, dword ptr [ecx + 0ch]
    loc_10023350:
        test eax, eax
    loc_10023352:
        je loc_10023357
    loc_10023354:
        mov dword ptr [eax + 04h], esi
    loc_10023357:
        mov edx, dword ptr [esi + 04h]
    loc_1002335a:
        lea eax, [esi + 04h]
    loc_1002335d:
        mov dword ptr [ecx + 04h], edx
    loc_10023360:
        mov edx, dword ptr [eax]
    loc_10023362:
        cmp esi, dword ptr [edx + 08h]
    loc_10023365:
        jne loc_1002336c
    loc_10023367:
        mov dword ptr [edx + 08h], ecx
    loc_1002336a:
        jmp loc_1002336f
    loc_1002336c:
        mov dword ptr [edx + 0ch], ecx
    loc_1002336f:
        mov dword ptr [ecx + 0ch], esi
    loc_10023372:
        mov dword ptr [eax], ecx
    loc_10023374:
        mov ecx, dword ptr [eax]
    loc_10023376:
        mov dword ptr [ecx], 00h
    loc_1002337c:
        mov edx, dword ptr [eax]
    loc_1002337e:
        mov ecx, dword ptr [edx + 04h]
    loc_10023381:
        mov dword ptr [ecx], 01h
    loc_10023387:
        mov edx, dword ptr [eax]
    loc_10023389:
        mov eax, dword ptr [edx + 04h]
    loc_1002338c:
        mov ecx, dword ptr [eax + 0ch]
    loc_1002338f:
        mov edx, dword ptr [ecx + 08h]
    loc_10023392:
        mov dword ptr [eax + 0ch], edx
    loc_10023395:
        mov edx, dword ptr [ecx + 08h]
    loc_10023398:
        test edx, edx
    loc_1002339a:
        je loc_1002339f
    loc_1002339c:
        mov dword ptr [edx + 04h], eax
    loc_1002339f:
        mov edx, dword ptr [eax + 04h]
    loc_100233a2:
        mov dword ptr [ecx + 04h], edx
    loc_100233a5:
        mov edx, dword ptr [eax + 04h]
    loc_100233a8:
        cmp eax, dword ptr [edx + 08h]
    loc_100233ab:
        jne loc_100233b2
    loc_100233ad:
        mov dword ptr [edx + 08h], ecx
    loc_100233b0:
        jmp loc_100233b5
    loc_100233b2:
        mov dword ptr [edx + 0ch], ecx
    loc_100233b5:
        mov dword ptr [ecx + 08h], eax
    loc_100233b8:
        mov dword ptr [eax + 04h], ecx
    loc_100233bb:
        mov ecx, dword ptr [esi + 04h]
    loc_100233be:
        lea eax, [esi + 04h]
    loc_100233c1:
        cmp ecx, edi
    loc_100233c3:
        jne loc_10023263
    loc_100233c9:
        mov eax, dword ptr [ebx + 0ch]
    loc_100233cc:
        pop edi
    loc_100233cd:
        pop esi
    loc_100233ce:
        mov dword ptr [eax], 00h
    loc_100233d4:
        mov eax, dword ptr [ebx]
    loc_100233d6:
        inc eax
    loc_100233d7:
        mov dword ptr [ebx], eax
    loc_100233d9:
        mov eax, dword ptr [esp + 014h]
    loc_100233dd:
        mov dword ptr [eax], ebp
    loc_100233df:
        pop ebp
    loc_100233e0:
        pop ebx
    loc_100233e1:
        add esp, 08h
    loc_100233e4:
        ret 08h
    loc_100233e7:
        mov eax, dword ptr [esp + 014h]
    loc_100233eb:
        add ebx, 04h
    loc_100233ee:
        pop ebp
    loc_100233ef:
        mov dword ptr [eax], ebx
    loc_100233f1:
        pop ebx
    loc_100233f2:
        add esp, 08h
    loc_100233f5:
        ret 08h
    }
}
// rend_ogl.dll 100234F0, 39 bytes; original public and pending words.
__declspec(naked) std::uint32_t __fastcall less_ogl_shader_key_100234f0(const void*, void*, const void*) {
    __asm {
    loc_100234f0:
        mov eax, dword ptr [esp + 04h]
    loc_100234f4:
        push ebx
    loc_100234f5:
        cmp ecx, eax
    loc_100234f7:
        mov bl, 01h
    loc_100234f9:
        je loc_10023511
    loc_100234fb:
        push 020h
    loc_100234fd:
        push eax
    loc_100234fe:
        push ecx
    loc_100234ff:
        call compare_ogl_selector_prefix_10059db0
    loc_10023504:
        add esp, 0ch
    loc_10023507:
        test eax, eax
    loc_10023509:
        jl loc_10023511
    loc_1002350b:
        xor al, al
    loc_1002350d:
        pop ebx
    loc_1002350e:
        ret 04h
    loc_10023511:
        mov al, bl
    loc_10023513:
        pop ebx
    loc_10023514:
        ret 04h
    }
}
// rend_ogl.dll 10023490, 33 bytes; original public and pending words.
__declspec(naked) void* __fastcall copy_ogl_shader_key_10023490(void*, void*, const void*) {
    __asm {
    loc_10023490:
        push esi
    loc_10023491:
        push edi
    loc_10023492:
        mov edi, dword ptr [esp + 0ch]
    loc_10023496:
        mov esi, ecx
    loc_10023498:
        push 020h
    loc_1002349a:
        push edi
    loc_1002349b:
        push esi
    loc_1002349c:
        call ogl_strncpy_10059c00
    loc_100234a1:
        mov eax, dword ptr [edi + 020h]
    loc_100234a4:
        add esp, 0ch
    loc_100234a7:
        mov dword ptr [esi + 020h], eax
    loc_100234aa:
        mov eax, esi
    loc_100234ac:
        pop edi
    loc_100234ad:
        pop esi
    loc_100234ae:
        ret 04h
    }
}
}
