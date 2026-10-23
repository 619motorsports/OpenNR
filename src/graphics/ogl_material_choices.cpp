#include "ogl_material_factory.h"
namespace nr::graphics {
// rend_ogl.dll 100290B0..10029275; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall build_ogl_single_unit_material_100290b0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_100290b0:
        push ecx
    loc_100290b1:
        push ebx
    loc_100290b2:
        push esi
    loc_100290b3:
        mov esi, ecx
    loc_100290b5:
        or ecx, -01h
    loc_100290b8:
        push edi
    loc_100290b9:
        mov dword ptr [ogl_material_state_100dc330], ecx
    loc_100290bf:
        mov dword ptr [ogl_material_state_100dc330 + 4], ecx
    loc_100290c5:
        mov dword ptr [ogl_material_state_100dc330 + 8], ecx
    loc_100290cb:
        mov dword ptr [ogl_material_state_100dc330 + 12], ecx
    loc_100290d1:
        mov dword ptr [ogl_material_state_100dc330 + 20], ecx
    loc_100290d7:
        mov dword ptr [ogl_material_state_100dc330 + 16], ecx
    loc_100290dd:
        mov dword ptr [ogl_material_state_100dc330 + 24], 0bf800000h
    loc_100290e7:
        mov eax, 01ch
    loc_100290ec:
        mov dword ptr [eax + ogl_material_state_100dc330 + 16], ecx
    loc_100290f2:
        mov dword ptr [eax + ogl_material_state_100dc330], ecx
    loc_100290f8:
        add eax, 04h
    loc_100290fb:
        cmp eax, 02ch
    loc_100290fe:
        jl loc_100290ec
    loc_10029100:
        fld qword ptr [esp + 014h]
    loc_10029104:
        fcomp qword ptr [ogl_budget_zero_10065720]
    loc_1002910a:
        fnstsw ax
    loc_1002910c:
        and eax, 04100h
    loc_10029111:
        jne loc_10029117
    loc_10029113:
        mov bl, 01h
    loc_10029115:
        jmp loc_10029119
    loc_10029117:
        xor bl, bl
    loc_10029119:
        mov ecx, dword ptr [esi + 054h]
    loc_1002911c:
        mov eax, dword ptr [esi + 048h]
    loc_1002911f:
        test ecx, ecx
    loc_10029121:
        setne dl
    loc_10029124:
        test eax, eax
    loc_10029126:
        mov byte ptr [esp + 014h], dl
    loc_1002912a:
        je loc_10029140
    loc_1002912c:
        mov eax, dword ptr [esi + 05ch]
    loc_1002912f:
        cmp dword ptr [eax + 0ech], 02h
    loc_10029136:
        je loc_10029140
    loc_10029138:
        mov cl, 01h
    loc_1002913a:
        mov byte ptr [esp + 0ch], cl
    loc_1002913e:
        jmp loc_10029149
    loc_10029140:
        mov byte ptr [esp + 0ch], 00h
    loc_10029145:
        mov cl, byte ptr [esp + 0ch]
    loc_10029149:
        test bl, bl
    loc_1002914b:
        je loc_10029174
    loc_1002914d:
        test dl, dl
    loc_1002914f:
        jne loc_10029174
    loc_10029151:
        test cl, cl
    loc_10029153:
        jne loc_10029174
    loc_10029155:
        mov eax, dword ptr [esi + 040h]
    loc_10029158:
        test eax, eax
    loc_1002915a:
        jne loc_10029174
    loc_1002915c:
        mov eax, dword ptr [esi + 04ch]
    loc_1002915f:
        test eax, eax
    loc_10029161:
        jne loc_10029174
    loc_10029163:
        mov eax, dword ptr [esi + 05ch]
    loc_10029166:
        mov edi, dword ptr [eax + 0ech]
    loc_1002916c:
        test edi, edi
    loc_1002916e:
        jne loc_10029174
    loc_10029170:
        mov al, 01h
    loc_10029172:
        jmp loc_10029176
    loc_10029174:
        xor al, al
    loc_10029176:
        mov edi, dword ptr [esi + 040h]
    loc_10029179:
        test edi, edi
    loc_1002917b:
        jne loc_10029189
    loc_1002917d:
        test cl, cl
    loc_1002917f:
        je loc_10029189
    loc_10029181:
        test dl, dl
    loc_10029183:
        jne loc_10029189
    loc_10029185:
        mov cl, 01h
    loc_10029187:
        jmp loc_1002918b
    loc_10029189:
        xor cl, cl
    loc_1002918b:
        test bl, bl
    loc_1002918d:
        je loc_100291b2
    loc_1002918f:
        test al, al
    loc_10029191:
        jne loc_100291b2
    loc_10029193:
        mov bl, 01h
    loc_10029195:
        test cl, cl
    loc_10029197:
        je loc_100291d1
    loc_10029199:
        mov ecx, esi
    loc_1002919b:
        call build_ogl_modulated_pass_1002a3e0
    loc_100291a0:
        cmp eax, 01h
    loc_100291a3:
        je loc_1002922e
    loc_100291a9:
        pop edi
    loc_100291aa:
        pop esi
    loc_100291ab:
        xor eax, eax
    loc_100291ad:
        pop ebx
    loc_100291ae:
        pop ecx
    loc_100291af:
        ret 08h
    loc_100291b2:
        xor bl, bl
    loc_100291b4:
        test al, al
    loc_100291b6:
        je loc_10029195
    loc_100291b8:
        mov ecx, esi
    loc_100291ba:
        call build_ogl_untextured_pass_1002a240
    loc_100291bf:
        cmp eax, 01h
    loc_100291c2:
        je loc_1002926a
    loc_100291c8:
        pop edi
    loc_100291c9:
        pop esi
    loc_100291ca:
        xor eax, eax
    loc_100291cc:
        pop ebx
    loc_100291cd:
        pop ecx
    loc_100291ce:
        ret 08h
    loc_100291d1:
        mov edi, dword ptr [esp + 0ch]
    loc_100291d5:
        test dl, dl
    loc_100291d7:
        sete cl
    loc_100291da:
        push ecx
    loc_100291db:
        push edi
    loc_100291dc:
        mov ecx, esi
    loc_100291de:
        call build_ogl_primary_pass_10029e30
    loc_100291e3:
        cmp eax, 01h
    loc_100291e6:
        je loc_100291f1
    loc_100291e8:
        pop edi
    loc_100291e9:
        pop esi
    loc_100291ea:
        xor eax, eax
    loc_100291ec:
        pop ebx
    loc_100291ed:
        pop ecx
    loc_100291ee:
        ret 08h
    loc_100291f1:
        mov al, byte ptr [esp + 014h]
    loc_100291f5:
        test al, al
    loc_100291f7:
        je loc_10029211
    loc_100291f9:
        push 01h
    loc_100291fb:
        push edi
    loc_100291fc:
        mov ecx, esi
    loc_100291fe:
        call build_ogl_secondary_pass_1002a230
    loc_10029203:
        cmp eax, 01h
    loc_10029206:
        je loc_10029211
    loc_10029208:
        pop edi
    loc_10029209:
        pop esi
    loc_1002920a:
        xor eax, eax
    loc_1002920c:
        pop ebx
    loc_1002920d:
        pop ecx
    loc_1002920e:
        ret 08h
    loc_10029211:
        mov al, byte ptr [esp + 0ch]
    loc_10029215:
        test al, al
    loc_10029217:
        je loc_1002922e
    loc_10029219:
        mov ecx, esi
    loc_1002921b:
        call build_ogl_alpha_pass_1002a570
    loc_10029220:
        cmp eax, 01h
    loc_10029223:
        je loc_1002922e
    loc_10029225:
        pop edi
    loc_10029226:
        pop esi
    loc_10029227:
        xor eax, eax
    loc_10029229:
        pop ebx
    loc_1002922a:
        pop ecx
    loc_1002922b:
        ret 08h
    loc_1002922e:
        test bl, bl
    loc_10029230:
        je loc_1002926a
    loc_10029232:
        mov eax, dword ptr [esi + 050h]
    loc_10029235:
        test eax, eax
    loc_10029237:
        je loc_10029255
    loc_10029239:
        mov eax, dword ptr [esi + 04ch]
    loc_1002923c:
        test eax, eax
    loc_1002923e:
        jne loc_10029255
    loc_10029240:
        mov ecx, esi
    loc_10029242:
        call build_ogl_masked_detail_pass_1002ac50
    loc_10029247:
        cmp eax, 01h
    loc_1002924a:
        je loc_1002926a
    loc_1002924c:
        pop edi
    loc_1002924d:
        pop esi
    loc_1002924e:
        xor eax, eax
    loc_10029250:
        pop ebx
    loc_10029251:
        pop ecx
    loc_10029252:
        ret 08h
    loc_10029255:
        mov ecx, esi
    loc_10029257:
        call build_ogl_detail_pass_1002a6f0
    loc_1002925c:
        cmp eax, 01h
    loc_1002925f:
        je loc_1002926a
    loc_10029261:
        pop edi
    loc_10029262:
        pop esi
    loc_10029263:
        xor eax, eax
    loc_10029265:
        pop ebx
    loc_10029266:
        pop ecx
    loc_10029267:
        ret 08h
    loc_1002926a:
        pop edi
    loc_1002926b:
        pop esi
    loc_1002926c:
        mov eax, 01h
    loc_10029271:
        pop ebx
    loc_10029272:
        pop ecx
    loc_10029273:
        ret 08h
    }
}
// rend_ogl.dll 10029280..1002948D; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall build_ogl_multi_unit_material_10029280(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_10029280:
        push ecx
    loc_10029281:
        push ebx
    loc_10029282:
        push esi
    loc_10029283:
        mov esi, ecx
    loc_10029285:
        or ecx, -01h
    loc_10029288:
        push edi
    loc_10029289:
        mov dword ptr [ogl_material_state_100dc330], ecx
    loc_1002928f:
        mov dword ptr [ogl_material_state_100dc330 + 4], ecx
    loc_10029295:
        mov dword ptr [ogl_material_state_100dc330 + 8], ecx
    loc_1002929b:
        mov dword ptr [ogl_material_state_100dc330 + 12], ecx
    loc_100292a1:
        mov dword ptr [ogl_material_state_100dc330 + 20], ecx
    loc_100292a7:
        mov dword ptr [ogl_material_state_100dc330 + 16], ecx
    loc_100292ad:
        mov dword ptr [ogl_material_state_100dc330 + 24], 0bf800000h
    loc_100292b7:
        mov eax, 01ch
    loc_100292bc:
        mov dword ptr [eax + ogl_material_state_100dc330 + 16], ecx
    loc_100292c2:
        mov dword ptr [eax + ogl_material_state_100dc330], ecx
    loc_100292c8:
        add eax, 04h
    loc_100292cb:
        cmp eax, 02ch
    loc_100292ce:
        jl loc_100292bc
    loc_100292d0:
        fld qword ptr [esp + 014h]
    loc_100292d4:
        fcomp qword ptr [ogl_budget_zero_10065720]
    loc_100292da:
        fnstsw ax
    loc_100292dc:
        and eax, 04100h
    loc_100292e1:
        jne loc_100292e7
    loc_100292e3:
        mov bl, 01h
    loc_100292e5:
        jmp loc_100292e9
    loc_100292e7:
        xor bl, bl
    loc_100292e9:
        mov ecx, dword ptr [esi + 054h]
    loc_100292ec:
        mov eax, dword ptr [esi + 048h]
    loc_100292ef:
        test ecx, ecx
    loc_100292f1:
        setne cl
    loc_100292f4:
        test eax, eax
    loc_100292f6:
        mov byte ptr [esp + 014h], cl
    loc_100292fa:
        je loc_10029310
    loc_100292fc:
        mov eax, dword ptr [esi + 05ch]
    loc_100292ff:
        cmp dword ptr [eax + 0ech], 02h
    loc_10029306:
        je loc_10029310
    loc_10029308:
        mov dl, 01h
    loc_1002930a:
        mov byte ptr [esp + 0ch], dl
    loc_1002930e:
        jmp loc_10029319
    loc_10029310:
        mov byte ptr [esp + 0ch], 00h
    loc_10029315:
        mov dl, byte ptr [esp + 0ch]
    loc_10029319:
        test bl, bl
    loc_1002931b:
        je loc_1002934b
    loc_1002931d:
        test dl, dl
    loc_1002931f:
        jne loc_1002934b
    loc_10029321:
        test cl, cl
    loc_10029323:
        jne loc_1002934b
    loc_10029325:
        mov eax, dword ptr [esi + 040h]
    loc_10029328:
        test eax, eax
    loc_1002932a:
        jne loc_1002934b
    loc_1002932c:
        mov eax, dword ptr [esi + 04ch]
    loc_1002932f:
        test eax, eax
    loc_10029331:
        jne loc_1002934b
    loc_10029333:
        mov eax, dword ptr [esi + 050h]
    loc_10029336:
        test eax, eax
    loc_10029338:
        jne loc_1002934b
    loc_1002933a:
        mov eax, dword ptr [esi + 05ch]
    loc_1002933d:
        mov edi, dword ptr [eax + 0ech]
    loc_10029343:
        test edi, edi
    loc_10029345:
        jne loc_1002934b
    loc_10029347:
        mov al, 01h
    loc_10029349:
        jmp loc_1002934d
    loc_1002934b:
        xor al, al
    loc_1002934d:
        mov edi, dword ptr [esi + 040h]
    loc_10029350:
        test edi, edi
    loc_10029352:
        jne loc_10029360
    loc_10029354:
        test dl, dl
    loc_10029356:
        je loc_10029360
    loc_10029358:
        test cl, cl
    loc_1002935a:
        jne loc_10029360
    loc_1002935c:
        mov cl, 01h
    loc_1002935e:
        jmp loc_10029362
    loc_10029360:
        xor cl, cl
    loc_10029362:
        test bl, bl
    loc_10029364:
        je loc_10029389
    loc_10029366:
        test al, al
    loc_10029368:
        jne loc_10029389
    loc_1002936a:
        mov bl, 01h
    loc_1002936c:
        test cl, cl
    loc_1002936e:
        mov ecx, esi
    loc_10029370:
        je loc_100293a8
    loc_10029372:
        call build_ogl_modulated_pass_1002a3e0
    loc_10029377:
        cmp eax, 01h
    loc_1002937a:
        je loc_1002942d
    loc_10029380:
        pop edi
    loc_10029381:
        pop esi
    loc_10029382:
        xor eax, eax
    loc_10029384:
        pop ebx
    loc_10029385:
        pop ecx
    loc_10029386:
        ret 08h
    loc_10029389:
        xor bl, bl
    loc_1002938b:
        test al, al
    loc_1002938d:
        je loc_1002936c
    loc_1002938f:
        mov ecx, esi
    loc_10029391:
        call build_ogl_untextured_pass_1002a240
    loc_10029396:
        cmp eax, 01h
    loc_10029399:
        je loc_10029482
    loc_1002939f:
        pop edi
    loc_100293a0:
        pop esi
    loc_100293a1:
        xor eax, eax
    loc_100293a3:
        pop ebx
    loc_100293a4:
        pop ecx
    loc_100293a5:
        ret 08h
    loc_100293a8:
        mov al, byte ptr [esp + 014h]
    loc_100293ac:
        test al, al
    loc_100293ae:
        je loc_100293ff
    loc_100293b0:
        mov edi, dword ptr [esp + 0ch]
    loc_100293b4:
        push 00h
    loc_100293b6:
        push edi
    loc_100293b7:
        call build_ogl_primary_pass_10029e30
    loc_100293bc:
        cmp eax, 01h
    loc_100293bf:
        je loc_100293ca
    loc_100293c1:
        pop edi
    loc_100293c2:
        pop esi
    loc_100293c3:
        xor eax, eax
    loc_100293c5:
        pop ebx
    loc_100293c6:
        pop ecx
    loc_100293c7:
        ret 08h
    loc_100293ca:
        push 01h
    loc_100293cc:
        push edi
    loc_100293cd:
        mov ecx, esi
    loc_100293cf:
        call build_ogl_secondary_pass_1002a230
    loc_100293d4:
        cmp eax, 01h
    loc_100293d7:
        je loc_100293e2
    loc_100293d9:
        pop edi
    loc_100293da:
        pop esi
    loc_100293db:
        xor eax, eax
    loc_100293dd:
        pop ebx
    loc_100293de:
        pop ecx
    loc_100293df:
        ret 08h
    loc_100293e2:
        mov al, byte ptr [esp + 0ch]
    loc_100293e6:
        test al, al
    loc_100293e8:
        je loc_1002942d
    loc_100293ea:
        mov ecx, esi
    loc_100293ec:
        call build_ogl_alpha_pass_1002a570
    loc_100293f1:
        cmp eax, 01h
    loc_100293f4:
        je loc_1002942d
    loc_100293f6:
        pop edi
    loc_100293f7:
        pop esi
    loc_100293f8:
        xor eax, eax
    loc_100293fa:
        pop ebx
    loc_100293fb:
        pop ecx
    loc_100293fc:
        ret 08h
    loc_100293ff:
        test dl, dl
    loc_10029401:
        je loc_10029416
    loc_10029403:
        call build_ogl_multi_texture_pass_1002add0
    loc_10029408:
        cmp eax, 01h
    loc_1002940b:
        je loc_1002942d
    loc_1002940d:
        pop edi
    loc_1002940e:
        pop esi
    loc_1002940f:
        xor eax, eax
    loc_10029411:
        pop ebx
    loc_10029412:
        pop ecx
    loc_10029413:
        ret 08h
    loc_10029416:
        push 01h
    loc_10029418:
        push 00h
    loc_1002941a:
        call build_ogl_primary_pass_10029e30
    loc_1002941f:
        cmp eax, 01h
    loc_10029422:
        je loc_1002942d
    loc_10029424:
        pop edi
    loc_10029425:
        pop esi
    loc_10029426:
        xor eax, eax
    loc_10029428:
        pop ebx
    loc_10029429:
        pop ecx
    loc_1002942a:
        ret 08h
    loc_1002942d:
        test bl, bl
    loc_1002942f:
        je loc_10029482
    loc_10029431:
        mov eax, dword ptr [esi + 04ch]
    loc_10029434:
        test eax, eax
    loc_10029436:
        mov eax, dword ptr [esi + 050h]
    loc_10029439:
        je loc_10029454
    loc_1002943b:
        test eax, eax
    loc_1002943d:
        je loc_1002946d
    loc_1002943f:
        mov ecx, esi
    loc_10029441:
        call build_ogl_multi_detail_pass_1002b060
    loc_10029446:
        cmp eax, 01h
    loc_10029449:
        je loc_10029482
    loc_1002944b:
        pop edi
    loc_1002944c:
        pop esi
    loc_1002944d:
        xor eax, eax
    loc_1002944f:
        pop ebx
    loc_10029450:
        pop ecx
    loc_10029451:
        ret 08h
    loc_10029454:
        test eax, eax
    loc_10029456:
        je loc_1002946d
    loc_10029458:
        mov ecx, esi
    loc_1002945a:
        call build_ogl_masked_detail_pass_1002ac50
    loc_1002945f:
        cmp eax, 01h
    loc_10029462:
        je loc_10029482
    loc_10029464:
        pop edi
    loc_10029465:
        pop esi
    loc_10029466:
        xor eax, eax
    loc_10029468:
        pop ebx
    loc_10029469:
        pop ecx
    loc_1002946a:
        ret 08h
    loc_1002946d:
        mov ecx, esi
    loc_1002946f:
        call build_ogl_detail_pass_1002a6f0
    loc_10029474:
        cmp eax, 01h
    loc_10029477:
        je loc_10029482
    loc_10029479:
        pop edi
    loc_1002947a:
        pop esi
    loc_1002947b:
        xor eax, eax
    loc_1002947d:
        pop ebx
    loc_1002947e:
        pop ecx
    loc_1002947f:
        ret 08h
    loc_10029482:
        pop edi
    loc_10029483:
        pop esi
    loc_10029484:
        mov eax, 01h
    loc_10029489:
        pop ebx
    loc_1002948a:
        pop ecx
    loc_1002948b:
        ret 08h
    }
}
}
