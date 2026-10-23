#include "game_server_track_controller.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using network::preparation_literal_006f0e78;

// Main 0051A870, 336 bytes. The original public middle word holds the rounded first curve result.
__declspec(naked) void TrackFrameController::query_0051a870(void*, std::uint32_t, std::uint32_t) {
    __asm {
        fld	dword ptr [esp + 0ch]
        fcomp	dword ptr [track_zero_006ea454]
        mov	eax, dword ptr [esp + 0ch]
        push	esi
        mov	esi, ecx
        mov	dword ptr [esi + 0484h], eax
        fnstsw	ax
        test	ah, 05h
        jp branch_51a898
        mov	dword ptr [esi + 0484h], 00h
    branch_51a898:
        fld	dword ptr [esi + 0550h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        and	eax, 04100h
        jne branch_51a8b5
        fld	dword ptr [track_zero_006ea454]
        jmp branch_51a8b9
    branch_51a8b5:
        fld	dword ptr [esp + 0ch]
    branch_51a8b9:
        mov	ecx, dword ptr [esi + 0484h]
        lea	edx, [esi + 010h]
        fstp	dword ptr [esi + 0488h]
        push	ecx
        push	edx
        call interpolate_track_controller_005677d1
        fmul	dword ptr [esi + 0554h]
        add	esp, 08h
        fst	dword ptr [esp + 0ch]
        fstp	dword ptr [esi + 048ch]
        fld	dword ptr [esp + 010h]
        fcomp	dword ptr [preparation_literal_006f0e78]
        fnstsw	ax
        test	ah, 05h
        jp branch_51a8fb
        fld	dword ptr [preparation_literal_006f0e78]
        jmp branch_51a8ff
    branch_51a8fb:
        fld	dword ptr [esp + 010h]
    branch_51a8ff:
        fdivr	dword ptr [preparation_literal_006f0e78]
        fmul	dword ptr [esi + 0554h]
        fmul	dword ptr [controller_query_scale_006f4738]
        fld	dword ptr [esp + 0ch]
        fsub	st(0), st(1)
        fst	dword ptr [esi + 048ch]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_51a934
        mov	dword ptr [esi + 048ch], 00h
    branch_51a934:
        fld	dword ptr [esi + 048ch]
        fmul	dword ptr [esi + 0488h]
        mov	eax, dword ptr [esi + 0484h]
        lea	ecx, [esi + 0224h]
        push	eax
        push	ecx
        fadd	st(0), st(1)
        fstp	dword ptr [esi + 048ch]
        fstp	st(0)
        call interpolate_track_controller_005677d1
        fst	dword ptr [esi + 0490h]
        fld	dword ptr [esi + 0560h]
        fcomp	dword ptr [track_zero_006ea454]
        add	esp, 08h
        fnstsw	ax
        and	eax, 04100h
        jne branch_51a989
        fadd	dword ptr [esi + 0560h]
        fstp	dword ptr [esi + 0490h]
        jmp branch_51a98b
    branch_51a989:
        fstp	st(0)
    branch_51a98b:
        fld	dword ptr [esp + 010h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_51a9aa
        fld	dword ptr [esi + 0490h]
        fchs
        fstp	dword ptr [esi + 0490h]
    branch_51a9aa:
        fld	dword ptr [esi + 048ch]
        fsub	dword ptr [esi + 0490h]
        mov	edx, dword ptr [esp + 08h]
        pop	esi
        fstp	dword ptr [edx]
        ret	0ch
    }
}

// Main 005677D1, 71 bytes. FIST keeps the extended fraction and preserves the native EDX save.
__declspec(naked) void __cdecl interpolate_track_controller_005677d1(const void*, std::uint32_t) {
    __asm {
        push	ebp
        mov	ebp, esp
        sub	esp, 04h
        push	edx
        mov	eax, dword ptr [ebp + 08h]
        fld	dword ptr [ebp + 0ch]
        fsub	dword ptr [eax]
        fmul	dword ptr [eax + 04h]
        fist	dword ptr [ebp - 04h]
        mov	edx, dword ptr [ebp - 04h]
        or	edx, edx
        jns branch_5677f3
        fldz
        xor	edx, edx
        jmp branch_567803
    branch_5677f3:
        cmp	edx, dword ptr [eax + 08h]
        jle branch_567800
        fild	dword ptr [eax + 08h]
        mov	edx, dword ptr [eax + 08h]
        jmp branch_567803
    branch_567800:
        fild	dword ptr [ebp - 04h]
    branch_567803:
        fsubp	st(1), st(0)
        fld	dword ptr [eax + 4*edx + 010h]
        fsub	dword ptr [eax + 4*edx + 0ch]
        fmulp	st(1), st(0)
        fadd	dword ptr [eax + 4*edx + 0ch]
        pop	edx
        mov	esp, ebp
        pop	ebp
        ret
    }
}

}
