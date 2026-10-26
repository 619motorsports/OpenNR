#include "ogl_material_orchestrator.h"
#include <Windows.h>
#include <GL/gl.h>
#include <intrin.h>
namespace nr::graphics {
#pragma runtime_checks("", off)
// rend_ogl.dll 10029010..100290A7.
std::uint32_t __fastcall build_ogl_material_passes_10029010(void* self, void* packet, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* state = reinterpret_cast<volatile std::uint32_t*>(ogl_material_state_100dc330);
    state[0] = 0xffffffff;
    state[1] = 0xffffffff;
    state[2] = 0xffffffff;
    state[3] = 0xffffffff;
    state[5] = 0xffffffff;
    state[4] = 0xffffffff;
    state[6] = 0xbf800000;
    for (std::uint32_t index = 7; index < 11; ++index) {
        state[index + 4] = 0xffffffff;
        state[index] = 0xffffffff;
    }
    if (build_ogl_opaque_material_10029c50(self, packet) != 1) return 0;
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress());
    std::uint32_t result = 1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(homes + 3) != 0)
        result = build_ogl_effect_material_10029490(self, packet);
    const auto texture = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(self) + 0x48);
    if (texture != 0 && build_ogl_base_material_10029ad0(self, packet) != 1) return 0;
    return result;
}
#pragma runtime_checks("", restore)
// rend_ogl.dll 10029C50..10029E22. Preserve original public words and nested calls.
__declspec(naked) std::uint32_t __fastcall build_ogl_opaque_material_10029c50(void*, void*) {
    __asm {
    loc_10029c50:
        push ecx
    loc_10029c51:
        push esi
    loc_10029c52:
        push edi
    loc_10029c53:
        mov esi, ecx
    loc_10029c55:
        call begin_ogl_material_list_100296e0
    loc_10029c5a:
        mov edi, 01h
    loc_10029c5f:
        cmp eax, edi
    loc_10029c61:
        jne loc_10029e1d
    loc_10029c67:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029c6c:
        push ebx
    loc_10029c6d:
        xor ebx, ebx
    loc_10029c6f:
        cmp eax, ebx
    loc_10029c71:
        je loc_10029c9b
    loc_10029c73:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_10029c78:
        cmp eax, edi
    loc_10029c7a:
        jle loc_10029c94
    loc_10029c7c:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_10029c81:
        cmp eax, ebx
    loc_10029c83:
        je loc_10029c94
    loc_10029c85:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_10029c8b:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebx
    loc_10029c91:
        push ecx
    loc_10029c92:
        call eax
    loc_10029c94:
        xor eax, eax
    loc_10029c96:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_10029c9b:
        mov ecx, dword ptr [esi + 040h]
    loc_10029c9e:
        push ebp
    loc_10029c9f:
        mov ebp, glDisable
    loc_10029ca5:
        cmp ecx, ebx
    loc_10029ca7:
        mov ecx, dword ptr [4*eax + ogl_material_state_100dc330 + 01ch]
    loc_10029cae:
        je loc_10029cfd
    loc_10029cb0:
        cmp ecx, edi
    loc_10029cb2:
        je loc_10029ccc
    loc_10029cb4:
        push 0de1h
    loc_10029cb9:
        call glEnable
    loc_10029cbf:
        mov edx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029cc5:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 01ch], edi
    loc_10029ccc:
        push 03f800000h
    loc_10029cd1:
        push 03f800000h
    loc_10029cd6:
        push 03f800000h
    loc_10029cdb:
        call glColor3f
    loc_10029ce1:
        mov eax, dword ptr [esi + 05ch]
    loc_10029ce4:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ce7:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029ceb:
        mov dword ptr [edx + 0ch], edi
    loc_10029cee:
        mov eax, dword ptr [esi + 05ch]
    loc_10029cf1:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029cf4:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029cf8:
        mov dword ptr [edx + 010h], edi
    loc_10029cfb:
        jmp loc_10029d43
    loc_10029cfd:
        cmp ecx, ebx
    loc_10029cff:
        je loc_10029d14
    loc_10029d01:
        push 0de1h
    loc_10029d06:
        call ebp
    loc_10029d08:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029d0d:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], ebx
    loc_10029d14:
        mov ecx, dword ptr [esi + 05ch]
    loc_10029d17:
        add ecx, 0c0h
    loc_10029d1d:
        push ecx
    loc_10029d1e:
        call glColor4fv
    loc_10029d24:
        mov eax, dword ptr [esi + 05ch]
    loc_10029d27:
        mov ecx, 02h
    loc_10029d2c:
        mov edx, dword ptr [eax + 01ch]
    loc_10029d2f:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_10029d33:
        mov dword ptr [eax + 0ch], ecx
    loc_10029d36:
        mov eax, dword ptr [esi + 05ch]
    loc_10029d39:
        mov edx, dword ptr [eax + 01ch]
    loc_10029d3c:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_10029d40:
        mov dword ptr [eax + 010h], ecx
    loc_10029d43:
        cmp dword ptr [ogl_material_state_100dc330 + 0ch], edi
    loc_10029d49:
        je loc_10029d58
    loc_10029d4b:
        push edi
    loc_10029d4c:
        call glDepthMask
    loc_10029d52:
        mov dword ptr [ogl_material_state_100dc330 + 0ch], edi
    loc_10029d58:
        mov eax, dword ptr [ogl_material_state_100dc330 + 014h]
    loc_10029d5d:
        mov edi, 0201h
    loc_10029d62:
        cmp eax, edi
    loc_10029d64:
        je loc_10029d73
    loc_10029d66:
        push edi
    loc_10029d67:
        call glDepthFunc
    loc_10029d6d:
        mov dword ptr [ogl_material_state_100dc330 + 014h], edi
    loc_10029d73:
        cmp dword ptr [ogl_material_state_100dc330 + 08h], ebx
    loc_10029d79:
        je loc_10029d88
    loc_10029d7b:
        push 0bc0h
    loc_10029d80:
        call ebp
    loc_10029d82:
        mov dword ptr [ogl_material_state_100dc330 + 08h], ebx
    loc_10029d88:
        fld dword ptr [ogl_material_state_100dc330 + 018h]
    loc_10029d8e:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_10029d94:
        fnstsw ax
    loc_10029d96:
        test ah, 044h
    loc_10029d99:
        jnp loc_10029db5
    loc_10029d9b:
        push 03b810204h
    loc_10029da0:
        push 0206h
    loc_10029da5:
        call glAlphaFunc
    loc_10029dab:
        mov dword ptr [ogl_material_state_100dc330 + 018h], 03b810204h
    loc_10029db5:
        cmp dword ptr [ogl_material_state_100dc330 + 04h], ebx
    loc_10029dbb:
        je loc_10029dca
    loc_10029dbd:
        push 0be2h
    loc_10029dc2:
        call ebp
    loc_10029dc4:
        mov dword ptr [ogl_material_state_100dc330 + 04h], ebx
    loc_10029dca:
        mov eax, dword ptr [esi + 0ch]
    loc_10029dcd:
        mov byte ptr [esp + 010h], bl
    loc_10029dd1:
        test al, 04h
    loc_10029dd3:
        pop ebp
    loc_10029dd4:
        je loc_10029de5
    loc_10029dd6:
        mov eax, dword ptr [esi + 05ch]
    loc_10029dd9:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ddc:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029de0:
        mov dword ptr [edx + 08h], ebx
    loc_10029de3:
        jmp loc_10029e08
    loc_10029de5:
        test al, 02h
    loc_10029de7:
        mov eax, dword ptr [esi + 05ch]
    loc_10029dea:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ded:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029df1:
        je loc_10029dfc
    loc_10029df3:
        mov dword ptr [edx + 08h], 01h
    loc_10029dfa:
        jmp loc_10029e08
    loc_10029dfc:
        mov dword ptr [edx + 08h], 02h
    loc_10029e03:
        mov byte ptr [esp + 0ch], 01h
    loc_10029e08:
        mov eax, dword ptr [esp + 0ch]
    loc_10029e0c:
        mov ecx, esi
    loc_10029e0e:
        push eax
    loc_10029e0f:
        push 01h
    loc_10029e11:
        push 02h
    loc_10029e13:
        call finish_ogl_material_10029840
    loc_10029e18:
        pop ebx
    loc_10029e19:
        pop edi
    loc_10029e1a:
        pop esi
    loc_10029e1b:
        pop ecx
    loc_10029e1c:
        ret
    loc_10029e1d:
        pop edi
    loc_10029e1e:
        xor eax, eax
    loc_10029e20:
        pop esi
    loc_10029e21:
        pop ecx
    loc_10029e22:
        ret
    }
}
}
