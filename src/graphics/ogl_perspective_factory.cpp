#include "ogl_perspective_view.h"
namespace nr::graphics {
// rend_ogl.dll 10004200..100043B1. Preserve the original packet and instruction order.
__declspec(naked) std::uint32_t __fastcall create_ogl_perspective_view_10004200(void*, void*, void**) {
    __asm {
        sub esp, 08h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push ebx
        push esi
        push 0104h
        push eax
        call ogl_mem_allocate_10057d0e
        add esp, 08h
        xor ebx, ebx
        test eax, eax
        je loc_1000439b
        mov esi, dword ptr [esp + 08h]
        cmp esi, ebx
        je loc_1000439b
        mov dword ptr [esi], offset ogl_named_resource_table_10065550
        push edi
        mov dword ptr [esi], offset ogl_perspective_table_10065510
        xor ecx, ecx
        mov dword ptr [esi + 08h], 01h
        mov dword ptr [esi + 04h], offset ogl_resource_view_table_100654a8
        xor eax, eax
        xor edx, edx
        xor edi, edi
        mov dword ptr [esi + 01ch], ecx
        mov dword ptr [esi + 010h], edx
        mov dword ptr [esi + 014h], edi
        mov dword ptr [esi + 018h], eax
        lea ecx, [esi + 055h]
        mov byte ptr [esi + 020h], bl
        call initialize_ogl_perspective_matrix_10058a70
        push ebx
        push ebx
        lea ecx, [esi + 031h]
        mov edi, 03f800000h
        mov eax, 03e800000h
        push ebx
        push ecx
        mov dword ptr [esi + 0a1h], ebx
        mov byte ptr [esi + 0c1h], bl
        mov dword ptr [esi + 0dah], ebx
        mov dword ptr [esi + 0deh], ebx
        mov dword ptr [esi + 0e2h], edi
        mov dword ptr [esi + 0eah], 03fc90fdbh
        mov dword ptr [esi + 0eeh], edi
        mov dword ptr [esi + 0f2h], eax
        mov dword ptr [esi + 0f6h], 0461c4000h
        mov byte ptr [esi + 0fah], bl
        mov dword ptr [esi + 0fbh], eax
        mov dword ptr [esi + 0ffh], 0451c4000h
        mov byte ptr [esi + 0103h], bl
        mov dword ptr [esi], offset ogl_perspective_table_10065468
        mov dword ptr [esi + 04h], offset ogl_perspective_table_10065400
        call set_ogl_resource_rotation_10058300
        add esp, 010h
        mov ecx, esi
        mov dword ptr [esi + 0a5h], edi
        mov dword ptr [esi + 0a9h], edi
        push ebx
        push ebx
        push ebx
        mov dword ptr [esi + 0adh], edi
        mov dword ptr [esi + 021h], ebx
        mov dword ptr [esi + 025h], ebx
        mov dword ptr [esi + 029h], ebx
        call set_ogl_perspective_orientation_100049f0
        push 040h
        push 040h
        push ebx
        push ebx
        mov ecx, esi
        call set_ogl_perspective_rectangle_10004ad0
        mov edx, dword ptr [esi + 018h]
        mov ecx, dword ptr [esi + 010h]
        fld dword ptr [ogl_upload_one_100653d0]
        sub edx, ecx
        inc edx
        je loc_10004359
        mov eax, dword ptr [esi + 01ch]
        mov edx, dword ptr [esi + 014h]
        sub eax, edx
        inc eax
        je loc_10004359
        mov ecx, dword ptr [esi + 018h]
        mov edi, dword ptr [esi + 010h]
        mov edx, dword ptr [esi + 01ch]
        sub ecx, edi
        inc ecx
        mov dword ptr [esp + 010h], ecx
        mov ecx, dword ptr [esi + 014h]
        fstp st(0)
        fild dword ptr [esp + 010h]
        sub edx, ecx
        inc edx
        mov dword ptr [esp + 010h], edx
        fidiv dword ptr [esp + 010h]
    loc_10004359:
        mov eax, dword ptr [esi + 0deh]
        mov ecx, dword ptr [esi + 0dah]
        mov edx, dword ptr [esi + 0f6h]
        push eax
        mov eax, dword ptr [esi + 0f2h]
        push ecx
        fmul dword ptr [esi + 0eeh]
        push edx
        push eax
        push ecx
        mov ecx, dword ptr [esi + 0eah]
        fstp dword ptr [esp]
        push ecx
        lea ecx, [esi + 0c2h]
        call set_ogl_perspective_frustum_100043c0
        mov byte ptr [esi + 0c1h], 01h
        pop edi
        jmp loc_1000439d
    loc_1000439b:
        xor esi, esi
    loc_1000439d:
        mov edx, dword ptr [esp + 014h]
        xor eax, eax
        cmp esi, ebx
        mov dword ptr [edx], esi
        pop esi
        setne al
        pop ebx
        add esp, 08h
        ret 04h
    }
}
}
