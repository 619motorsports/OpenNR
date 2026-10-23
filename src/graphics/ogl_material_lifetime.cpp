#include "ogl_material_lifetime.h"
namespace nr::graphics {
// rend_ogl.dll 10028910, 261 bytes; retain original public words and callback frames.
__declspec(naked) void __fastcall destroy_ogl_material_10028910(void*, void*) {
    __asm {
    loc_10028910:
        sub esp, 010h
    loc_10028913:
        push ebx
    loc_10028914:
        push ebp
    loc_10028915:
        push esi
    loc_10028916:
        push edi
    loc_10028917:
        mov edi, ecx
    loc_10028919:
        mov ebx, 09h
    loc_1002891e:
        xor ebp, ebp
    loc_10028920:
        mov dword ptr [edi], offset ogl_material_table_10066760
    loc_10028926:
        mov dword ptr [edi + 08h], offset ogl_material_link_table_10066758
    loc_1002892d:
        mov dword ptr [edi + 02ch], offset ogl_material_shader_table_10066754
    loc_10028934:
        mov dword ptr [edi + 034h], offset ogl_material_property_table_1006673c
    loc_1002893b:
        lea esi, [edi + 038h]
    loc_1002893e:
        mov eax, dword ptr [esi]
    loc_10028940:
        push eax
    loc_10028941:
        call release_ogl_object_100060a0
    loc_10028946:
        mov dword ptr [esi], ebp
    loc_10028948:
        add esp, 04h
    loc_1002894b:
        add esi, 04h
    loc_1002894e:
        dec ebx
    loc_1002894f:
        jne loc_1002893e
    loc_10028951:
        mov eax, dword ptr [edi + 05ch]
    loc_10028954:
        cmp eax, ebp
    loc_10028956:
        je loc_100289fd
    loc_1002895c:
        cmp dword ptr [eax + 04h], 01h
    loc_10028960:
        jne loc_100289f5
    loc_10028966:
        cmp dword ptr [ogl_material_cache_100dc384], ebp
    loc_1002896c:
        je loc_100289f5
    loc_10028972:
        mov ecx, dword ptr [ogl_material_cache_100dc384 + 12]
    loc_10028978:
        mov dword ptr [esp + 018h], eax
    loc_1002897c:
        lea eax, [esp + 018h]
    loc_10028980:
        mov edx, dword ptr [ecx + 014h]
    loc_10028983:
        lea ecx, [esp + 010h]
    loc_10028987:
        push eax
    loc_10028988:
        push ecx
    loc_10028989:
        mov ecx, offset ogl_material_cache_100dc384
    loc_1002898e:
        mov dword ptr [esp + 024h], edx
    loc_10028992:
        call find_ogl_material_cache_1002e460
    loc_10028997:
        mov esi, dword ptr [eax]
    loc_10028999:
        cmp esi, offset ogl_material_cache_100dc384 + 4
    loc_1002899f:
        je loc_100289f5
    loc_100289a1:
        cmp dword ptr [ogl_material_cache_100dc384], ebp
    loc_100289a7:
        je loc_100289e6
    loc_100289a9:
        mov ecx, esi
    loc_100289ab:
        call next_ogl_named_node_1002ddc0
    loc_100289b0:
        mov ebx, dword ptr [ogl_material_cache_100dc384]
    loc_100289b6:
        push esi
    loc_100289b7:
        dec ebx
    loc_100289b8:
        mov ecx, offset ogl_material_cache_100dc384 + 4
    loc_100289bd:
        mov dword ptr [ogl_material_cache_100dc384], ebx
    loc_100289c3:
        call remove_ogl_node_10057dce
    loc_100289c8:
        mov dword ptr [esi + 08h], ebp
    loc_100289cb:
        mov dword ptr [esi + 0ch], ebp
    loc_100289ce:
        mov dword ptr [esi + 04h], ebp
    loc_100289d1:
        call get_ogl_material_allocator_1002e7a0
    loc_100289d6:
        call get_ogl_material_allocator_1002e7a0
    loc_100289db:
        push esi
    loc_100289dc:
        call ogl_mem_free_10057d08
    loc_100289e1:
        add esp, 04h
    loc_100289e4:
        jmp loc_100289f5
    loc_100289e6:
        lea edx, [esp + 014h]
    loc_100289ea:
        mov ecx, offset ogl_material_cache_100dc384
    loc_100289ef:
        push edx
    loc_100289f0:
        call end_ogl_texture_cache_10006140
    loc_100289f5:
        mov ecx, dword ptr [edi + 05ch]
    loc_100289f8:
        mov eax, dword ptr [ecx]
    loc_100289fa:
        call dword ptr [eax + 04h]
    loc_100289fd:
        mov dword ptr [edi + 05ch], ebp
    loc_10028a00:
        mov dword ptr [edi + 02ch], offset ogl_pool_table_10065ef4
    loc_10028a07:
        mov dword ptr [edi], offset ogl_pool_table_100658bc
    loc_10028a0d:
        pop edi
    loc_10028a0e:
        pop esi
    loc_10028a0f:
        pop ebp
    loc_10028a10:
        pop ebx
    loc_10028a11:
        add esp, 010h
    loc_10028a14:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002DD60, 34 bytes; retain original public words and callback frames.
__declspec(naked) void* __fastcall delete_ogl_material_aux_1002dd60(void*, void*, std::uint32_t) {
    __asm {
    loc_1002dd60:
        push esi
    loc_1002dd61:
        mov esi, ecx
    loc_1002dd63:
        call destroy_ogl_material_aux_10028a20
    loc_1002dd68:
        test byte ptr [esp + 08h], 01h
    loc_1002dd6d:
        je loc_1002dd7c
    loc_1002dd6f:
        test esi, esi
    loc_1002dd71:
        je loc_1002dd7c
    loc_1002dd73:
        push esi
    loc_1002dd74:
        call ogl_mem_free_10057d08
    loc_1002dd79:
        add esp, 04h
    loc_1002dd7c:
        mov eax, esi
    loc_1002dd7e:
        pop esi
    loc_1002dd7f:
        ret 04h
    }
}
// rend_ogl.dll 1002DD90, 34 bytes; retain original public words and callback frames.
__declspec(naked) void* __fastcall delete_ogl_material_1002dd90(void*, void*, std::uint32_t) {
    __asm {
    loc_1002dd90:
        push esi
    loc_1002dd91:
        mov esi, ecx
    loc_1002dd93:
        call destroy_ogl_material_10028910
    loc_1002dd98:
        test byte ptr [esp + 08h], 01h
    loc_1002dd9d:
        je loc_1002ddac
    loc_1002dd9f:
        test esi, esi
    loc_1002dda1:
        je loc_1002ddac
    loc_1002dda3:
        push esi
    loc_1002dda4:
        call ogl_mem_free_10057d08
    loc_1002dda9:
        add esp, 04h
    loc_1002ddac:
        mov eax, esi
    loc_1002ddae:
        pop esi
    loc_1002ddaf:
        ret 04h
    }
}
// rend_ogl.dll 1002DA00, 21 bytes; retain original public words and callback frames.
__declspec(naked) void* __cdecl create_ogl_material_reader_1002da00(void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_1002da00:
        mov eax, dword ptr [esp + 0ch]
    loc_1002da04:
        mov ecx, dword ptr [esp + 08h]
    loc_1002da08:
        mov dword ptr [esp + 0ch], eax
    loc_1002da0c:
        mov dword ptr [esp + 08h], ecx
    loc_1002da10:
        jmp create_ogl_material_100282e0
    }
}
// rend_ogl.dll 10028A20, 68 bytes; retain original public words and callback frames.
__declspec(naked) void __fastcall destroy_ogl_material_aux_10028a20(void*, void*) {
    __asm {
    loc_10028a20:
        push ebx
    loc_10028a21:
        push edi
    loc_10028a22:
        mov edi, ecx
    loc_10028a24:
        xor ebx, ebx
    loc_10028a26:
        mov eax, dword ptr [edi + 01ch]
    loc_10028a29:
        mov dword ptr [edi], offset ogl_material_aux_table_10066730
    loc_10028a2f:
        test eax, eax
    loc_10028a31:
        jle loc_10028a54
    loc_10028a33:
        push esi
    loc_10028a34:
        lea esi, [edi + 08h]
    loc_10028a37:
        mov ecx, dword ptr [esi]
    loc_10028a39:
        test ecx, ecx
    loc_10028a3b:
        je loc_10028a48
    loc_10028a3d:
        mov eax, dword ptr [ecx]
    loc_10028a3f:
        call dword ptr [eax + 04h]
    loc_10028a42:
        mov dword ptr [esi], 00h
    loc_10028a48:
        mov eax, dword ptr [edi + 01ch]
    loc_10028a4b:
        inc ebx
    loc_10028a4c:
        add esi, 04h
    loc_10028a4f:
        cmp ebx, eax
    loc_10028a51:
        jl loc_10028a37
    loc_10028a53:
        pop esi
    loc_10028a54:
        mov dword ptr [edi + 01ch], 00h
    loc_10028a5b:
        mov ecx, edi
    loc_10028a5d:
        pop edi
    loc_10028a5e:
        pop ebx
    loc_10028a5f:
        jmp destroy_ogl_named_base_10005f60
    }
}
}
