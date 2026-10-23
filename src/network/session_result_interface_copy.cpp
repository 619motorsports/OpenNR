#include "session_result_native_construction.h"
namespace nr2003::network {
// Each source load precedes its native-width store, including valid overlap.
// Main 005C14C0.
__declspec(naked) void __thiscall SessionInterfaceCopy::simulation_005c14c0(const void*) {
    __asm {
        push	ebx
        push	ebp
        push	esi
        mov	esi, dword ptr [esp + 010h]
        mov	eax, ecx
        mov	ebp, 0ffffffdch
        mov	ecx, dword ptr [esi + 04h]
        push	edi
        mov	dword ptr [eax + 04h], ecx
        mov	edx, dword ptr [esi + 08h]
        mov	dword ptr [eax + 08h], edx
        mov	ecx, dword ptr [esi + 0ch]
        mov	dword ptr [eax + 0ch], ecx
        mov	edx, dword ptr [esi + 010h]
        mov	dword ptr [eax + 010h], edx
        mov	ecx, dword ptr [esi + 014h]
        mov	dword ptr [eax + 014h], ecx
        mov	edx, dword ptr [esi + 018h]
        mov	dword ptr [eax + 018h], edx
        mov	ecx, dword ptr [esi + 01ch]
        mov	dword ptr [eax + 01ch], ecx
        mov	edx, dword ptr [esi + 020h]
        mov	dword ptr [eax + 020h], edx
        mov	edx, esi
        sub	edx, eax
        lea	edi, [eax + 024h]
        sub	ebp, eax
    branch_005c1508:
        mov	cl, byte ptr [edx + edi]
        mov	byte ptr [edi], cl
        inc	edi
        lea	ecx, [edi + ebp]
        cmp	ecx, 0200h
        jb branch_005c1508
        mov	ecx, dword ptr [esi + 0224h]
        mov	ebp, 0fffffdd8h
        mov	dword ptr [eax + 0224h], ecx
        lea	edi, [eax + 0228h]
        sub	ebp, eax
    branch_005c1532:
        mov	cl, byte ptr [edi + edx]
        mov	byte ptr [edi], cl
        inc	edi
        lea	ecx, [edi + ebp]
        cmp	ecx, 0200h
        jb branch_005c1532
        mov	ecx, dword ptr [esi + 0428h]
        mov	dword ptr [eax + 0428h], ecx
        mov	ecx, dword ptr [esi + 042ch]
        mov	dword ptr [eax + 042ch], ecx
        lea	ecx, [eax + 0434h]
        mov	esi, 030h
    branch_005c1566:
        mov	edi, dword ptr [ecx + edx]
        mov	dword ptr [ecx], edi
        mov	edi, dword ptr [ecx + edx + 04h]
        mov	dword ptr [ecx + 04h], edi
        add	ecx, 0ch
        dec	esi
        jne branch_005c1566
        lea	ecx, [eax + 0674h]
        mov	esi, 030h
    branch_005c1583:
        mov	edi, dword ptr [ecx + edx]
        mov	dword ptr [ecx], edi
        mov	edi, dword ptr [ecx + edx + 04h]
        mov	dword ptr [ecx + 04h], edi
        add	ecx, 0ch
        dec	esi
        jne branch_005c1583
        mov	edi, 0fffff750h
        lea	esi, [eax + 08b0h]
        sub	edi, eax
    branch_005c15a2:
        mov	cl, byte ptr [esi + edx]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c15a2
        mov	edi, 0fffff720h
        lea	esi, [eax + 08e0h]
        sub	edi, eax
    branch_005c15bd:
        mov	cl, byte ptr [esi + edx]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c15bd
        lea	ecx, [eax + 0910h]
        mov	esi, 030h
    branch_005c15d6:
        mov	edi, dword ptr [ecx + edx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	esi
        jne branch_005c15d6
        mov	edi, 0fffff630h
        lea	esi, [eax + 09d0h]
        sub	edi, eax
    branch_005c15ee:
        mov	cl, byte ptr [esi + edx]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c15ee
        mov	edi, 0fffff600h
        lea	esi, [eax + 0a00h]
        sub	edi, eax
    branch_005c1609:
        mov	cl, byte ptr [esi + edx]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [esi + edi]
        cmp	ecx, 030h
        jb branch_005c1609
        mov	edi, 0fffff5d0h
        lea	esi, [eax + 0a30h]
        sub	edi, eax
    branch_005c1624:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c1624
        mov	edi, 0fffff5a0h
        lea	esi, [eax + 0a60h]
        sub	edi, eax
    branch_005c163f:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c163f
        mov	edi, 0fffff570h
        lea	esi, [eax + 0a90h]
        sub	edi, eax
    branch_005c165a:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c165a
        mov	edi, 0fffff540h
        lea	esi, [eax + 0ac0h]
        sub	edi, eax
    branch_005c1675:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c1675
        mov	edi, 0fffff510h
        lea	esi, [eax + 0af0h]
        sub	edi, eax
    branch_005c1690:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 0120h
        jb branch_005c1690
        lea	ecx, [eax + 0c10h]
        mov	esi, 064h
    branch_005c16ac:
        lea	edi, [edx + ecx]
        mov	ebx, ecx
        add	ecx, 0ch
        dec	esi
        mov	ebp, dword ptr [edi]
        mov	dword ptr [ebx], ebp
        mov	ebp, dword ptr [edi + 04h]
        mov	dword ptr [ebx + 04h], ebp
        mov	edi, dword ptr [edi + 08h]
        mov	dword ptr [ebx + 08h], edi
        jne branch_005c16ac
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	04h
    }
}

// Main 005C16D0.
__declspec(naked) void __thiscall SessionInterfaceCopy::race_005c16d0(const void*) {
    __asm {
        push	esi
        mov	esi, dword ptr [esp + 08h]
        mov	eax, ecx
        push	edi
        mov	ecx, dword ptr [esi + 04h]
        mov	edi, 0ch
        mov	dword ptr [eax + 04h], ecx
        mov	edx, dword ptr [esi + 08h]
        mov	dword ptr [eax + 08h], edx
        mov	ecx, dword ptr [esi + 0ch]
        mov	dword ptr [eax + 0ch], ecx
        mov	edx, dword ptr [esi + 010h]
        mov	dword ptr [eax + 010h], edx
        mov	ecx, dword ptr [esi + 014h]
        mov	dword ptr [eax + 014h], ecx
        mov	edx, dword ptr [esi + 018h]
        mov	dword ptr [eax + 018h], edx
        mov	ecx, dword ptr [esi + 01ch]
        mov	dword ptr [eax + 01ch], ecx
        mov	edx, dword ptr [esi + 020h]
        mov	dword ptr [eax + 020h], edx
        mov	cl, byte ptr [esi + 024h]
        mov	edx, esi
        mov	byte ptr [eax + 024h], cl
        lea	ecx, [eax + 029h]
        sub	edx, eax
        push	ebx
    branch_005c171b:
        mov	ebx, dword ptr [edx + ecx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [edx + ecx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 0ch
        dec	edi
        jne branch_005c171b
        mov	ecx, dword ptr [esi + 0b5h]
        lea	edi, [eax + 0cbh]
        mov	dword ptr [eax + 0b5h], ecx
        mov	ecx, dword ptr [esi + 0b9h]
        mov	dword ptr [eax + 0b9h], ecx
        mov	ecx, dword ptr [esi + 0c1h]
        mov	dword ptr [eax + 0c1h], ecx
        mov	ecx, dword ptr [esi + 0c5h]
        mov	dword ptr [eax + 0c5h], ecx
        mov	cx, word ptr [esi + 0c9h]
        mov	word ptr [eax + 0c9h], cx
        mov	ecx, 0ffffff35h
        sub	ecx, eax
    branch_005c1778:
        mov	bl, byte ptr [edi + edx]
        mov	byte ptr [edi], bl
        inc	edi
        lea	ebx, [ecx + edi]
        cmp	ebx, 030h
        jb branch_005c1778
        mov	ecx, 0ffffff05h
        lea	edi, [eax + 0fbh]
        sub	ecx, eax
    branch_005c1793:
        mov	bl, byte ptr [edi + edx]
        mov	byte ptr [edi], bl
        inc	edi
        lea	ebx, [ecx + edi]
        cmp	ebx, 030h
        jb branch_005c1793
        mov	cl, byte ptr [esi + 012bh]
        lea	edi, [eax + 012ch]
        mov	byte ptr [eax + 012bh], cl
        mov	ecx, 0fffffed4h
        sub	ecx, eax
    branch_005c17ba:
        mov	bl, byte ptr [edi + edx]
        mov	byte ptr [edi], bl
        inc	edi
        lea	ebx, [ecx + edi]
        cmp	ebx, 030h
        jb branch_005c17ba
        lea	ecx, [eax + 015ch]
        mov	edi, 030h
    branch_005c17d3:
        mov	ebx, dword ptr [ecx + edx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [ecx + edx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 08h
        dec	edi
        jne branch_005c17d3
        lea	ecx, [eax + 02dch]
        mov	edi, 030h
    branch_005c17f0:
        mov	ebx, dword ptr [ecx + edx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [ecx + edx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 08h
        dec	edi
        jne branch_005c17f0
        lea	ecx, [eax + 045ch]
        mov	edi, 030h
    branch_005c180d:
        mov	ebx, dword ptr [edx + ecx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [edx + ecx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 08h
        dec	edi
        jne branch_005c180d
        lea	ecx, [eax + 05dch]
        mov	edi, 030h
    branch_005c182a:
        mov	ebx, dword ptr [edx + ecx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [edx + ecx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 08h
        dec	edi
        jne branch_005c182a
        lea	ecx, [eax + 075ch]
        mov	edi, 030h
    branch_005c1847:
        mov	ebx, dword ptr [edx + ecx]
        mov	dword ptr [ecx], ebx
        mov	ebx, dword ptr [edx + ecx + 04h]
        mov	dword ptr [ecx + 04h], ebx
        add	ecx, 08h
        dec	edi
        jne branch_005c1847
        mov	ecx, 0fffff724h
        lea	edi, [eax + 08dch]
        sub	ecx, eax
    branch_005c1866:
        mov	bl, byte ptr [edx + edi]
        mov	byte ptr [edi], bl
        inc	edi
        lea	ebx, [ecx + edi]
        cmp	ebx, 030h
        jb branch_005c1866
        lea	ecx, [eax + 090ch]
        mov	edi, 030h
    branch_005c187f:
        mov	ebx, dword ptr [edx + ecx]
        mov	dword ptr [ecx], ebx
        add	ecx, 04h
        dec	edi
        jne branch_005c187f
        mov	ecx, dword ptr [esi + 09cch]
        pop	ebx
        mov	dword ptr [eax + 09cch], ecx
        mov	ecx, dword ptr [esi + 09d0h]
        mov	dword ptr [eax + 09d0h], ecx
        mov	ecx, dword ptr [esi + 09d4h]
        mov	dword ptr [eax + 09d4h], ecx
        mov	ecx, dword ptr [esi + 09d8h]
        mov	dword ptr [eax + 09d8h], ecx
        mov	ecx, dword ptr [esi + 09dch]
        mov	dword ptr [eax + 09dch], ecx
        lea	ecx, [eax + 09e0h]
        mov	esi, 0240h
    branch_005c18d2:
        mov	edi, dword ptr [edx + ecx]
        mov	dword ptr [ecx], edi
        mov	edi, dword ptr [edx + ecx + 04h]
        mov	dword ptr [ecx + 04h], edi
        add	ecx, 08h
        dec	esi
        jne branch_005c18d2
        lea	ecx, [eax + 01be0h]
        mov	esi, 030h
    branch_005c18ef:
        mov	di, word ptr [edx + ecx]
        mov	word ptr [ecx], di
        add	ecx, 02h
        dec	esi
        jne branch_005c18ef
        mov	edi, 0ffffe3c0h
        lea	esi, [eax + 01c40h]
        sub	edi, eax
    branch_005c1909:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 0900h
        jb branch_005c1909
        lea	ecx, [eax + 02540h]
        mov	esi, 0600h
    branch_005c1925:
        mov	edi, dword ptr [edx + ecx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	esi
        jne branch_005c1925
        mov	edi, 0ffffc2c0h
        lea	esi, [eax + 03d40h]
        sub	edi, eax
    branch_005c193d:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c193d
        lea	ecx, [eax + 03d70h]
        mov	esi, 030h
    branch_005c1956:
        mov	edi, dword ptr [ecx + edx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	esi
        jne branch_005c1956
        lea	ecx, [eax + 03e30h]
        mov	esi, 030h
    branch_005c196c:
        mov	edi, dword ptr [ecx + edx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	esi
        jne branch_005c196c
        mov	edi, 0ffffc110h
        lea	esi, [eax + 03ef0h]
        sub	edi, eax
    branch_005c1984:
        mov	cl, byte ptr [esi + edx]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c1984
        mov	edi, 0ffffc0e0h
        lea	esi, [eax + 03f20h]
        sub	edi, eax
    branch_005c199f:
        mov	cl, byte ptr [edx + esi]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 030h
        jb branch_005c199f
        pop	edi
        pop	esi
        ret	04h
    }
}

// Main 005C19C0.
__declspec(naked) void __thiscall SessionInterfaceCopy::named_005c19c0(const void*) {
    __asm {
        mov	eax, ecx
        mov	ecx, dword ptr [esp + 04h]
        push	esi
        mov	esi, ecx
        mov	edx, dword ptr [ecx + 04h]
        push	edi
        mov	dword ptr [eax + 04h], edx
        mov	edx, dword ptr [ecx + 08h]
        mov	dword ptr [eax + 08h], edx
        mov	edx, dword ptr [ecx + 0ch]
        mov	dword ptr [eax + 0ch], edx
        mov	edx, dword ptr [ecx + 010h]
        mov	dword ptr [eax + 010h], edx
        mov	edx, dword ptr [ecx + 014h]
        mov	dword ptr [eax + 014h], edx
        mov	edx, dword ptr [ecx + 018h]
        mov	dword ptr [eax + 018h], edx
        mov	edx, dword ptr [ecx + 01ch]
        mov	dword ptr [eax + 01ch], edx
        mov	edx, dword ptr [ecx + 020h]
        mov	dword ptr [eax + 020h], edx
        mov	edx, dword ptr [ecx + 024h]
        mov	dword ptr [eax + 024h], edx
        mov	edx, dword ptr [ecx + 028h]
        mov	dword ptr [eax + 028h], edx
        mov	dx, word ptr [ecx + 02ch]
        mov	word ptr [eax + 02ch], dx
        mov	edx, dword ptr [ecx + 02eh]
        mov	dword ptr [eax + 02eh], edx
        mov	edx, dword ptr [ecx + 032h]
        mov	dword ptr [eax + 032h], edx
        mov	edx, dword ptr [ecx + 03ah]
        mov	dword ptr [eax + 03ah], edx
        mov	edx, dword ptr [ecx + 03eh]
        mov	dword ptr [eax + 03eh], edx
        mov	edx, dword ptr [ecx + 046h]
        mov	dword ptr [eax + 046h], edx
        mov	edx, dword ptr [ecx + 04ah]
        mov	dword ptr [eax + 04ah], edx
        mov	edx, dword ptr [ecx + 052h]
        mov	dword ptr [eax + 052h], edx
        mov	edx, dword ptr [ecx + 056h]
        mov	dword ptr [eax + 056h], edx
        mov	edx, dword ptr [ecx + 05eh]
        mov	dword ptr [eax + 05eh], edx
        mov	edx, dword ptr [ecx + 062h]
        mov	dword ptr [eax + 062h], edx
        lea	edx, [eax + 066h]
        sub	esi, eax
        mov	edi, 030h
        push	ebx
    branch_005c1a55:
        mov	ebx, dword ptr [esi + edx]
        mov	dword ptr [edx], ebx
        mov	ebx, dword ptr [esi + edx + 04h]
        mov	dword ptr [edx + 04h], ebx
        add	edx, 08h
        dec	edi
        jne branch_005c1a55
        mov	cl, byte ptr [ecx + 01e6h]
        mov	edx, 030h
        mov	byte ptr [eax + 01e6h], cl
        lea	ecx, [eax + 01e7h]
        pop	ebx
    branch_005c1a7f:
        mov	di, word ptr [ecx + esi]
        mov	word ptr [ecx], di
        add	ecx, 02h
        dec	edx
        jne branch_005c1a7f
        pop	edi
        pop	esi
        ret	04h
    }
}

// Main 005C1AA0.
__declspec(naked) void __thiscall SessionInterfaceCopy::model_005c1aa0(const void*) {
    __asm {
        mov	edx, dword ptr [esp + 04h]
        mov	eax, ecx
        push	ebx
        push	ebp
        mov	ecx, dword ptr [edx + 04h]
        mov	ebp, edx
        mov	dword ptr [eax + 04h], ecx
        mov	ecx, dword ptr [edx + 08h]
        mov	dword ptr [eax + 08h], ecx
        mov	ecx, dword ptr [edx + 0ch]
        mov	dword ptr [eax + 0ch], ecx
        mov	ecx, dword ptr [edx + 010h]
        mov	dword ptr [eax + 010h], ecx
        mov	ecx, dword ptr [edx + 014h]
        mov	dword ptr [eax + 014h], ecx
        mov	ecx, dword ptr [edx + 018h]
        mov	dword ptr [eax + 018h], ecx
        mov	ecx, dword ptr [edx + 01ch]
        mov	dword ptr [eax + 01ch], ecx
        mov	ecx, dword ptr [edx + 020h]
        mov	dword ptr [eax + 020h], ecx
        mov	ecx, dword ptr [edx + 024h]
        mov	dword ptr [eax + 024h], ecx
        mov	ecx, dword ptr [edx + 028h]
        push	esi
        push	edi
        mov	dword ptr [eax + 028h], ecx
        lea	ebx, [eax + 02ch]
        sub	ebp, eax
        mov	dword ptr [esp + 014h], 09h
    branch_005c1af5:
        lea	esi, [ebx + ebp]
        mov	ecx, 082h
        mov	edi, ebx
        add	ebx, 0208h
        rep movsd
        mov	ecx, dword ptr [esp + 014h]
        dec	ecx
        mov	dword ptr [esp + 014h], ecx
        jne branch_005c1af5
        mov	edi, 0ffffed8ch
        lea	esi, [eax + 01274h]
        sub	edi, eax
    branch_005c1b1f:
        mov	cl, byte ptr [esi + ebp]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 09h
        jb branch_005c1b1f
        mov	cl, byte ptr [edx + 0127dh]
        lea	ebx, [eax + 01287h]
        mov	byte ptr [eax + 0127dh], cl
        mov	ecx, dword ptr [edx + 0127eh]
        mov	dword ptr [eax + 0127eh], ecx
        mov	ecx, dword ptr [edx + 01282h]
        mov	dword ptr [eax + 01282h], ecx
        mov	cl, byte ptr [edx + 01286h]
        mov	byte ptr [eax + 01286h], cl
        mov	dword ptr [esp + 014h], 02ch
    branch_005c1b6b:
        lea	esi, [ebx + ebp]
        mov	ecx, 082h
        mov	edi, ebx
        add	ebx, 0208h
        rep movsd
        mov	ecx, dword ptr [esp + 014h]
        dec	ecx
        mov	dword ptr [esp + 014h], ecx
        jne branch_005c1b6b
        mov	edi, 0ffff9419h
        lea	esi, [eax + 06be7h]
        sub	edi, eax
    branch_005c1b95:
        mov	cl, byte ptr [esi + ebp]
        mov	byte ptr [esi], cl
        inc	esi
        lea	ecx, [edi + esi]
        cmp	ecx, 09740h
        jb branch_005c1b95
        mov	dl, byte ptr [edx + 010327h]
        pop	edi
        pop	esi
        pop	ebp
        mov	byte ptr [eax + 010327h], dl
        pop	ebx
        ret	04h
    }
}

// Main 005C1BC0.
__declspec(naked) void __thiscall SessionInterfaceCopy::session_005c1bc0(const void*) {
    __asm {
        mov	eax, ecx
        mov	ecx, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 04h]
        mov	dword ptr [eax + 04h], edx
        mov	edx, dword ptr [ecx + 08h]
        mov	dword ptr [eax + 08h], edx
        mov	edx, dword ptr [ecx + 0ch]
        mov	dword ptr [eax + 0ch], edx
        mov	edx, dword ptr [ecx + 010h]
        mov	dword ptr [eax + 010h], edx
        mov	edx, dword ptr [ecx + 014h]
        mov	dword ptr [eax + 014h], edx
        mov	edx, dword ptr [ecx + 018h]
        mov	dword ptr [eax + 018h], edx
        mov	edx, dword ptr [ecx + 01ch]
        mov	dword ptr [eax + 01ch], edx
        mov	edx, dword ptr [ecx + 020h]
        mov	dword ptr [eax + 020h], edx
        mov	ecx, dword ptr [ecx + 024h]
        mov	dword ptr [eax + 024h], ecx
        ret	04h
    }
}

}
