#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include <windows.h>

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::core {
// Main 0062E040, 519 bytes; retain published native homes.
__declspec(naked) void* __fastcall assign_native_substring_0062e040(void*, void*, const void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_0062e040:
        mov eax, dword ptr [esp + 08h]
    loc_0062e044:
        push ebx
    loc_0062e045:
        push ebp
    loc_0062e046:
        push esi
    loc_0062e047:
        push edi
    loc_0062e048:
        mov edi, dword ptr [esp + 014h]
    loc_0062e04c:
        mov ebp, ecx
    loc_0062e04e:
        mov esi, dword ptr [edi + 08h]
    loc_0062e051:
        cmp esi, eax
    loc_0062e053:
        jae loc_0062e05a
    loc_0062e055:
        call throw_native_string_position_006d9f3c
    loc_0062e05a:
        mov edx, dword ptr [esp + 018h]
    loc_0062e05e:
        mov eax, dword ptr [esp + 01ch]
    loc_0062e062:
        mov ebx, esi
    loc_0062e064:
        sub ebx, edx
    loc_0062e066:
        cmp eax, ebx
    loc_0062e068:
        jae loc_0062e06c
    loc_0062e06a:
        mov ebx, eax
    loc_0062e06c:
        cmp ebp, edi
    loc_0062e06e:
        jne loc_0062e129
    loc_0062e074:
        mov eax, dword ptr [esp + 018h]
    loc_0062e078:
        mov esi, dword ptr [ebp + 08h]
    loc_0062e07b:
        add ebx, eax
    loc_0062e07d:
        or edi, -01h
    loc_0062e080:
        cmp esi, ebx
    loc_0062e082:
        jae loc_0062e089
    loc_0062e084:
        call throw_native_string_position_006d9f3c
    loc_0062e089:
        sub esi, ebx
    loc_0062e08b:
        cmp esi, -01h
    loc_0062e08e:
        jae loc_0062e096
    loc_0062e090:
        mov edi, esi
    loc_0062e092:
        test edi, edi
    loc_0062e094:
        jbe loc_0062e0d4
    loc_0062e096:
        mov ecx, ebp
    loc_0062e098:
        call detach_native_string_006336c0
    loc_0062e09d:
        mov esi, dword ptr [ebp + 08h]
    loc_0062e0a0:
        mov ecx, dword ptr [ebp + 04h]
    loc_0062e0a3:
        mov edx, esi
    loc_0062e0a5:
        lea eax, [ebx + ecx]
    loc_0062e0a8:
        sub edx, ebx
    loc_0062e0aa:
        sub edx, edi
    loc_0062e0ac:
        lea ecx, [eax + edi]
    loc_0062e0af:
        push edx
    loc_0062e0b0:
        push ecx
    loc_0062e0b1:
        push eax
    loc_0062e0b2:
        call crt_move_006c5390
    loc_0062e0b7:
        add esp, 0ch
    loc_0062e0ba:
        sub esi, edi
    loc_0062e0bc:
        mov ecx, ebp
    loc_0062e0be:
        push 00h
    loc_0062e0c0:
        push esi
    loc_0062e0c1:
        call reserve_native_string_00630f30
    loc_0062e0c6:
        test al, al
    loc_0062e0c8:
        je loc_0062e0d4
    loc_0062e0ca:
        mov edx, dword ptr [ebp + 04h]
    loc_0062e0cd:
        mov dword ptr [ebp + 08h], esi
    loc_0062e0d0:
        mov byte ptr [esi + edx], 00h
    loc_0062e0d4:
        mov edi, dword ptr [esp + 018h]
    loc_0062e0d8:
        mov eax, dword ptr [ebp + 08h]
    loc_0062e0db:
        cmp eax, edi
    loc_0062e0dd:
        jae loc_0062e0e1
    loc_0062e0df:
        mov edi, eax
    loc_0062e0e1:
        test edi, edi
    loc_0062e0e3:
        jbe loc_0062e23e
    loc_0062e0e9:
        mov ecx, ebp
    loc_0062e0eb:
        call detach_native_string_006336c0
    loc_0062e0f0:
        mov esi, dword ptr [ebp + 08h]
    loc_0062e0f3:
        mov eax, dword ptr [ebp + 04h]
    loc_0062e0f6:
        sub esi, edi
    loc_0062e0f8:
        lea ecx, [eax + edi]
    loc_0062e0fb:
        push esi
    loc_0062e0fc:
        push ecx
    loc_0062e0fd:
        push eax
    loc_0062e0fe:
        call crt_move_006c5390
    loc_0062e103:
        add esp, 0ch
    loc_0062e106:
        mov ecx, ebp
    loc_0062e108:
        push 00h
    loc_0062e10a:
        push esi
    loc_0062e10b:
        call reserve_native_string_00630f30
    loc_0062e110:
        test al, al
    loc_0062e112:
        je loc_0062e23e
    loc_0062e118:
        push esi
    loc_0062e119:
        mov ecx, ebp
    loc_0062e11b:
        call terminate_native_string_00630f10
    loc_0062e120:
        pop edi
    loc_0062e121:
        mov eax, ebp
    loc_0062e123:
        pop esi
    loc_0062e124:
        pop ebp
    loc_0062e125:
        pop ebx
    loc_0062e126:
        ret 0ch
    loc_0062e129:
        test ebx, ebx
    loc_0062e12b:
        jbe loc_0062e1a2
    loc_0062e12d:
        cmp ebx, esi
    loc_0062e12f:
        jne loc_0062e1a2
    loc_0062e131:
        mov edi, dword ptr [edi + 04h]
    loc_0062e134:
        mov eax, offset protocol_native_view_006fc5f8
    loc_0062e139:
        test edi, edi
    loc_0062e13b:
        je loc_0062e13f
    loc_0062e13d:
        mov eax, edi
    loc_0062e13f:
        xor edx, edx
    loc_0062e141:
        mov dl, byte ptr [eax - 01h]
    loc_0062e144:
        cmp edx, -01h
    loc_0062e147:
        jge loc_0062e19e
    loc_0062e149:
        mov eax, dword ptr [ebp + 04h]
    loc_0062e14c:
        xor ebx, ebx
    loc_0062e14e:
        cmp eax, ebx
    loc_0062e150:
        je loc_0062e169
    loc_0062e152:
        mov cl, byte ptr [eax - 01h]
    loc_0062e155:
        dec eax
    loc_0062e156:
        test cl, cl
    loc_0062e158:
        je loc_0062e160
    loc_0062e15a:
        dec cl
    loc_0062e15c:
        mov byte ptr [eax], cl
    loc_0062e15e:
        jmp loc_0062e169
    loc_0062e160:
        push eax
    loc_0062e161:
        call delete_no_track_object_00401cf0
    loc_0062e166:
        add esp, 04h
    loc_0062e169:
        cmp edi, ebx
    loc_0062e16b:
        mov dword ptr [ebp + 04h], ebx
    loc_0062e16e:
        mov dword ptr [ebp + 08h], ebx
    loc_0062e171:
        mov dword ptr [ebp + 0ch], ebx
    loc_0062e174:
        mov eax, offset protocol_native_view_006fc5f8
    loc_0062e179:
        je loc_0062e17d
    loc_0062e17b:
        mov eax, edi
    loc_0062e17d:
        mov ecx, dword ptr [esp + 014h]
    loc_0062e181:
        mov dword ptr [ebp + 04h], eax
    loc_0062e184:
        mov dword ptr [ebp + 08h], esi
    loc_0062e187:
        pop edi
    loc_0062e188:
        mov edx, dword ptr [ecx + 0ch]
    loc_0062e18b:
        mov cl, byte ptr [eax - 01h]
    loc_0062e18e:
        inc cl
    loc_0062e190:
        mov dword ptr [ebp + 0ch], edx
    loc_0062e193:
        mov byte ptr [eax - 01h], cl
    loc_0062e196:
        mov eax, ebp
    loc_0062e198:
        pop esi
    loc_0062e199:
        pop ebp
    loc_0062e19a:
        pop ebx
    loc_0062e19b:
        ret 0ch
    loc_0062e19e:
        mov edi, dword ptr [esp + 014h]
    loc_0062e1a2:
        mov ecx, ebp
    loc_0062e1a4:
        call native_string_limit_006335c0
    loc_0062e1a9:
        cmp eax, ebx
    loc_0062e1ab:
        jae loc_0062e1b2
    loc_0062e1ad:
        call throw_native_string_length_006d9d10
    loc_0062e1b2:
        mov eax, dword ptr [ebp + 04h]
    loc_0062e1b5:
        mov dword ptr [ebp + 08h], 00h
    loc_0062e1bc:
        test eax, eax
    loc_0062e1be:
        je loc_0062e1dd
    loc_0062e1c0:
        mov cl, byte ptr [eax - 01h]
    loc_0062e1c3:
        test cl, cl
    loc_0062e1c5:
        je loc_0062e1dd
    loc_0062e1c7:
        test ebx, ebx
    loc_0062e1c9:
        mov ecx, ebp
    loc_0062e1cb:
        jne loc_0062e20a
    loc_0062e1cd:
        push 01h
    loc_0062e1cf:
        call reset_native_string_0062e250
    loc_0062e1d4:
        pop edi
    loc_0062e1d5:
        mov eax, ebp
    loc_0062e1d7:
        pop esi
    loc_0062e1d8:
        pop ebp
    loc_0062e1d9:
        pop ebx
    loc_0062e1da:
        ret 0ch
    loc_0062e1dd:
        test ebx, ebx
    loc_0062e1df:
        jne loc_0062e1f3
    loc_0062e1e1:
        push 01h
    loc_0062e1e3:
        mov ecx, ebp
    loc_0062e1e5:
        call reset_native_string_0062e250
    loc_0062e1ea:
        pop edi
    loc_0062e1eb:
        mov eax, ebp
    loc_0062e1ed:
        pop esi
    loc_0062e1ee:
        pop ebp
    loc_0062e1ef:
        pop ebx
    loc_0062e1f0:
        ret 0ch
    loc_0062e1f3:
        mov eax, dword ptr [ebp + 0ch]
    loc_0062e1f6:
        cmp eax, 01fh
    loc_0062e1f9:
        ja loc_0062e1ff
    loc_0062e1fb:
        cmp eax, ebx
    loc_0062e1fd:
        jae loc_0062e210
    loc_0062e1ff:
        push 01h
    loc_0062e201:
        mov ecx, ebp
    loc_0062e203:
        call reset_native_string_0062e250
    loc_0062e208:
        mov ecx, ebp
    loc_0062e20a:
        push ebx
    loc_0062e20b:
        call grow_native_string_006335d0
    loc_0062e210:
        mov edx, dword ptr [edi + 04h]
    loc_0062e213:
        test edx, edx
    loc_0062e215:
        jne loc_0062e21c
    loc_0062e217:
        mov edx, offset protocol_native_view_006fc5f8
    loc_0062e21c:
        mov esi, dword ptr [esp + 018h]
    loc_0062e220:
        mov eax, dword ptr [ebp + 04h]
    loc_0062e223:
        mov ecx, ebx
    loc_0062e225:
        add esi, edx
    loc_0062e227:
        mov edx, ecx
    loc_0062e229:
        mov edi, eax
    loc_0062e22b:
        shr ecx, 02h
    loc_0062e22e:
        rep movsd
    loc_0062e230:
        mov ecx, edx
    loc_0062e232:
        and ecx, 03h
    loc_0062e235:
        rep movsb
    loc_0062e237:
        mov dword ptr [ebp + 08h], ebx
    loc_0062e23a:
        mov byte ptr [eax + ebx], 00h
    loc_0062e23e:
        pop edi
    loc_0062e23f:
        mov eax, ebp
    loc_0062e241:
        pop esi
    loc_0062e242:
        pop ebp
    loc_0062e243:
        pop ebx
    loc_0062e244:
        ret 0ch
    }
}
// Main 0062E250, 66 bytes; retain published native homes.
__declspec(naked) void __fastcall reset_native_string_0062e250(void*, void*, std::uint32_t) {
    __asm {
    loc_0062e250:
        mov al, byte ptr [esp + 04h]
    loc_0062e254:
        push esi
    loc_0062e255:
        test al, al
    loc_0062e257:
        mov esi, ecx
    loc_0062e259:
        je loc_0062e279
    loc_0062e25b:
        mov eax, dword ptr [esi + 04h]
    loc_0062e25e:
        test eax, eax
    loc_0062e260:
        je loc_0062e279
    loc_0062e262:
        mov cl, byte ptr [eax - 01h]
    loc_0062e265:
        dec eax
    loc_0062e266:
        test cl, cl
    loc_0062e268:
        je loc_0062e270
    loc_0062e26a:
        dec cl
    loc_0062e26c:
        mov byte ptr [eax], cl
    loc_0062e26e:
        jmp loc_0062e279
    loc_0062e270:
        push eax
    loc_0062e271:
        call delete_no_track_object_00401cf0
    loc_0062e276:
        add esp, 04h
    loc_0062e279:
        mov dword ptr [esi + 04h], 00h
    loc_0062e280:
        mov dword ptr [esi + 08h], 00h
    loc_0062e287:
        mov dword ptr [esi + 0ch], 00h
    loc_0062e28e:
        pop esi
    loc_0062e28f:
        ret 04h
    }
}
// Main 00630D80, 154 bytes; retain published native homes.
__declspec(naked) void* __fastcall assign_native_text_00630d80(void*, void*, const char*, std::uint32_t) {
    __asm {
    loc_00630d80:
        push ebx
    loc_00630d81:
        mov ebx, dword ptr [esp + 0ch]
    loc_00630d85:
        push ebp
    loc_00630d86:
        cmp ebx, -03h
    loc_00630d89:
        mov ebp, ecx
    loc_00630d8b:
        jbe loc_00630d92
    loc_00630d8d:
        call throw_native_string_length_006d9d10
    loc_00630d92:
        mov eax, dword ptr [ebp + 04h]
    loc_00630d95:
        xor ecx, ecx
    loc_00630d97:
        cmp eax, ecx
    loc_00630d99:
        mov dword ptr [ebp + 08h], ecx
    loc_00630d9c:
        je loc_00630dbe
    loc_00630d9e:
        mov dl, byte ptr [eax - 01h]
    loc_00630da1:
        test dl, dl
    loc_00630da3:
        je loc_00630dbe
    loc_00630da5:
        cmp ebx, ecx
    loc_00630da7:
        jne loc_00630de7
    loc_00630da9:
        dec dl
    loc_00630dab:
        mov dword ptr [ebp + 04h], ecx
    loc_00630dae:
        mov byte ptr [eax - 01h], dl
    loc_00630db1:
        mov dword ptr [ebp + 08h], ecx
    loc_00630db4:
        mov dword ptr [ebp + 0ch], ecx
    loc_00630db7:
        mov eax, ebp
    loc_00630db9:
        pop ebp
    loc_00630dba:
        pop ebx
    loc_00630dbb:
        ret 08h
    loc_00630dbe:
        cmp ebx, ecx
    loc_00630dc0:
        jne loc_00630dd2
    loc_00630dc2:
        push 01h
    loc_00630dc4:
        mov ecx, ebp
    loc_00630dc6:
        call reset_native_string_0062e250
    loc_00630dcb:
        mov eax, ebp
    loc_00630dcd:
        pop ebp
    loc_00630dce:
        pop ebx
    loc_00630dcf:
        ret 08h
    loc_00630dd2:
        mov eax, dword ptr [ebp + 0ch]
    loc_00630dd5:
        cmp eax, 01fh
    loc_00630dd8:
        ja loc_00630dde
    loc_00630dda:
        cmp eax, ebx
    loc_00630ddc:
        jae loc_00630def
    loc_00630dde:
        push 01h
    loc_00630de0:
        mov ecx, ebp
    loc_00630de2:
        call reset_native_string_0062e250
    loc_00630de7:
        mov ecx, ebp
    loc_00630de9:
        push ebx
    loc_00630dea:
        call grow_native_string_006335d0
    loc_00630def:
        mov eax, dword ptr [ebp + 04h]
    loc_00630df2:
        mov ecx, ebx
    loc_00630df4:
        push esi
    loc_00630df5:
        mov esi, dword ptr [esp + 010h]
    loc_00630df9:
        mov edx, ecx
    loc_00630dfb:
        push edi
    loc_00630dfc:
        mov edi, eax
    loc_00630dfe:
        mov dword ptr [ebp + 08h], ebx
    loc_00630e01:
        shr ecx, 02h
    loc_00630e04:
        rep movsd
    loc_00630e06:
        mov ecx, edx
    loc_00630e08:
        and ecx, 03h
    loc_00630e0b:
        rep movsb
    loc_00630e0d:
        mov byte ptr [eax + ebx], 00h
    loc_00630e11:
        pop edi
    loc_00630e12:
        pop esi
    loc_00630e13:
        mov eax, ebp
    loc_00630e15:
        pop ebp
    loc_00630e16:
        pop ebx
    loc_00630e17:
        ret 08h
    }
}
// Main 00630F10, 17 bytes; retain published native homes.
__declspec(naked) void __fastcall terminate_native_string_00630f10(void*, void*, std::uint32_t) {
    __asm {
    loc_00630f10:
        mov eax, dword ptr [esp + 04h]
    loc_00630f14:
        mov dword ptr [ecx + 08h], eax
    loc_00630f17:
        mov ecx, dword ptr [ecx + 04h]
    loc_00630f1a:
        mov byte ptr [eax + ecx], 00h
    loc_00630f1e:
        ret 04h
    }
}
// Main 00630F30, 284 bytes; retain published native homes.
__declspec(naked) std::uint32_t __fastcall reserve_native_string_00630f30(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_00630f30:
        push ebx
    loc_00630f31:
        push esi
    loc_00630f32:
        push edi
    loc_00630f33:
        mov edi, dword ptr [esp + 010h]
    loc_00630f37:
        cmp edi, -03h
    loc_00630f3a:
        mov esi, ecx
    loc_00630f3c:
        jbe loc_00630f43
    loc_00630f3e:
        call throw_native_string_length_006d9d10
    loc_00630f43:
        mov cl, byte ptr [esp + 014h]
    loc_00630f47:
        xor ebx, ebx
    loc_00630f49:
        cmp cl, bl
    loc_00630f4b:
        je loc_00630f52
    loc_00630f4d:
        mov dword ptr [esi + 08h], ebx
    loc_00630f50:
        jmp loc_00630f5a
    loc_00630f52:
        cmp edi, dword ptr [esi + 08h]
    loc_00630f55:
        jae loc_00630f5a
    loc_00630f57:
        mov dword ptr [esi + 08h], edi
    loc_00630f5a:
        mov eax, dword ptr [esi + 04h]
    loc_00630f5d:
        cmp eax, ebx
    loc_00630f5f:
        je loc_00630f88
    loc_00630f61:
        mov dl, byte ptr [eax - 01h]
    loc_00630f64:
        cmp dl, bl
    loc_00630f66:
        je loc_00630f88
    loc_00630f68:
        cmp edi, ebx
    loc_00630f6a:
        jne loc_0063103c
    loc_00630f70:
        mov cl, dl
    loc_00630f72:
        mov dword ptr [esi + 04h], ebx
    loc_00630f75:
        dec cl
    loc_00630f77:
        mov dword ptr [esi + 08h], ebx
    loc_00630f7a:
        mov dword ptr [esi + 0ch], ebx
    loc_00630f7d:
        pop edi
    loc_00630f7e:
        mov byte ptr [eax - 01h], cl
    loc_00630f81:
        pop esi
    loc_00630f82:
        xor al, al
    loc_00630f84:
        pop ebx
    loc_00630f85:
        ret 08h
    loc_00630f88:
        cmp edi, ebx
    loc_00630f8a:
        jne loc_00630fdc
    loc_00630f8c:
        cmp cl, bl
    loc_00630f8e:
        je loc_00630fcb
    loc_00630f90:
        cmp eax, ebx
    loc_00630f92:
        je loc_00630fba
    loc_00630f94:
        mov cl, byte ptr [eax - 01h]
    loc_00630f97:
        dec eax
    loc_00630f98:
        cmp cl, bl
    loc_00630f9a:
        je loc_00630fb1
    loc_00630f9c:
        dec cl
    loc_00630f9e:
        mov dword ptr [esi + 04h], ebx
    loc_00630fa1:
        mov dword ptr [esi + 0ch], ebx
    loc_00630fa4:
        mov dword ptr [esi + 08h], ebx
    loc_00630fa7:
        pop edi
    loc_00630fa8:
        mov byte ptr [eax], cl
    loc_00630faa:
        pop esi
    loc_00630fab:
        xor al, al
    loc_00630fad:
        pop ebx
    loc_00630fae:
        ret 08h
    loc_00630fb1:
        push eax
    loc_00630fb2:
        call delete_no_track_object_00401cf0
    loc_00630fb7:
        add esp, 04h
    loc_00630fba:
        mov dword ptr [esi + 04h], ebx
    loc_00630fbd:
        mov dword ptr [esi + 0ch], ebx
    loc_00630fc0:
        mov dword ptr [esi + 08h], ebx
    loc_00630fc3:
        pop edi
    loc_00630fc4:
        pop esi
    loc_00630fc5:
        xor al, al
    loc_00630fc7:
        pop ebx
    loc_00630fc8:
        ret 08h
    loc_00630fcb:
        cmp eax, ebx
    loc_00630fcd:
        je loc_00630fd4
    loc_00630fcf:
        mov byte ptr [eax], bl
    loc_00630fd1:
        mov dword ptr [esi + 08h], ebx
    loc_00630fd4:
        pop edi
    loc_00630fd5:
        pop esi
    loc_00630fd6:
        xor al, al
    loc_00630fd8:
        pop ebx
    loc_00630fd9:
        ret 08h
    loc_00630fdc:
        cmp cl, bl
    loc_00630fde:
        je loc_00631037
    loc_00630fe0:
        mov ecx, dword ptr [esi + 0ch]
    loc_00630fe3:
        cmp ecx, 01fh
    loc_00630fe6:
        ja loc_00630fec
    loc_00630fe8:
        cmp ecx, edi
    loc_00630fea:
        jae loc_00631044
    loc_00630fec:
        cmp eax, ebx
    loc_00630fee:
        je loc_0063101e
    loc_00630ff0:
        mov cl, byte ptr [eax - 01h]
    loc_00630ff3:
        dec eax
    loc_00630ff4:
        cmp cl, bl
    loc_00630ff6:
        je loc_00631015
    loc_00630ff8:
        dec cl
    loc_00630ffa:
        push edi
    loc_00630ffb:
        mov byte ptr [eax], cl
    loc_00630ffd:
        mov ecx, esi
    loc_00630fff:
        mov dword ptr [esi + 04h], ebx
    loc_00631002:
        mov dword ptr [esi + 08h], ebx
    loc_00631005:
        mov dword ptr [esi + 0ch], ebx
    loc_00631008:
        call grow_native_string_006335d0
    loc_0063100d:
        pop edi
    loc_0063100e:
        pop esi
    loc_0063100f:
        mov al, 01h
    loc_00631011:
        pop ebx
    loc_00631012:
        ret 08h
    loc_00631015:
        push eax
    loc_00631016:
        call delete_no_track_object_00401cf0
    loc_0063101b:
        add esp, 04h
    loc_0063101e:
        mov ecx, esi
    loc_00631020:
        push edi
    loc_00631021:
        mov dword ptr [esi + 04h], ebx
    loc_00631024:
        mov dword ptr [esi + 08h], ebx
    loc_00631027:
        mov dword ptr [esi + 0ch], ebx
    loc_0063102a:
        call grow_native_string_006335d0
    loc_0063102f:
        pop edi
    loc_00631030:
        pop esi
    loc_00631031:
        mov al, 01h
    loc_00631033:
        pop ebx
    loc_00631034:
        ret 08h
    loc_00631037:
        cmp dword ptr [esi + 0ch], edi
    loc_0063103a:
        jae loc_00631044
    loc_0063103c:
        mov ecx, esi
    loc_0063103e:
        push edi
    loc_0063103f:
        call grow_native_string_006335d0
    loc_00631044:
        pop edi
    loc_00631045:
        pop esi
    loc_00631046:
        mov al, 01h
    loc_00631048:
        pop ebx
    loc_00631049:
        ret 08h
    }
}
// Main 006335C0, 6 bytes; retain published native homes.
__declspec(naked) std::uint32_t __cdecl native_string_limit_006335c0() {
    __asm {
    loc_006335c0:
        mov eax, 0fffffffdh
    loc_006335c5:
        ret
    }
}
// Main 006335D0, 238 bytes; retain published native homes.
__declspec(naked) void __fastcall grow_native_string_006335d0(void*, void*, std::uint32_t) {
    __asm {
    loc_006335d0:
        push ebp
    loc_006335d1:
        mov ebp, esp
    loc_006335d3:
        push -01h
    loc_006335d5:
        push offset protocol_native_handler_006dc3c0
    loc_006335da:
        mov eax, dword ptr fs:[00h]
    loc_006335e0:
        push eax
    loc_006335e1:
        mov dword ptr fs:[00h], esp
    loc_006335e8:
        sub esp, 0ch
    loc_006335eb:
        mov eax, dword ptr [ebp + 08h]
    loc_006335ee:
        push ebx
    loc_006335ef:
        push esi
    loc_006335f0:
        mov esi, eax
    loc_006335f2:
        or esi, 01fh
    loc_006335f5:
        push edi
    loc_006335f6:
        mov ebx, ecx
    loc_006335f8:
        cmp esi, -03h
    loc_006335fb:
        mov dword ptr [ebp - 010h], esp
    loc_006335fe:
        mov dword ptr [ebp - 018h], ebx
    loc_00633601:
        mov dword ptr [ebp - 014h], esi
    loc_00633604:
        jbe loc_0063360b
    loc_00633606:
        mov dword ptr [ebp - 014h], eax
    loc_00633609:
        mov esi, eax
    loc_0063360b:
        lea eax, [esi + 02h]
    loc_0063360e:
        mov dword ptr [ebp - 04h], 00h
    loc_00633615:
        test eax, eax
    loc_00633617:
        jge loc_0063361b
    loc_00633619:
        xor eax, eax
    loc_0063361b:
        push eax
    loc_0063361c:
        call allocate_no_track_object_00401d10
    loc_00633621:
        add esp, 04h
    loc_00633624:
        mov dword ptr [ebp + 08h], eax
    loc_00633627:
        jmp loc_00633650
    loc_00633629:
        mov eax, dword ptr [ebp + 08h]
    loc_0063362c:
        mov dword ptr [ebp - 014h], eax
    loc_0063362f:
        add eax, 02h
    loc_00633632:
        test eax, eax
    loc_00633634:
        jge loc_00633638
    loc_00633636:
        xor eax, eax
    loc_00633638:
        push eax
    loc_00633639:
        call allocate_no_track_object_00401d10
    loc_0063363e:
        mov dword ptr [ebp + 08h], eax
    loc_00633641:
        add esp, 04h
    loc_00633644:
        mov eax, offset loc_0063364a
    loc_00633649:
        ret
    loc_0063364a:
        mov ebx, dword ptr [ebp - 018h]
    loc_0063364d:
        mov esi, dword ptr [ebp - 014h]
    loc_00633650:
        mov edx, dword ptr [ebx + 08h]
    loc_00633653:
        test edx, edx
    loc_00633655:
        mov dword ptr [ebp - 018h], edx
    loc_00633658:
        jbe loc_00633676
    loc_0063365a:
        mov eax, dword ptr [ebp + 08h]
    loc_0063365d:
        mov esi, dword ptr [ebx + 04h]
    loc_00633660:
        mov ecx, edx
    loc_00633662:
        lea edi, [eax + 01h]
    loc_00633665:
        mov eax, ecx
    loc_00633667:
        shr ecx, 02h
    loc_0063366a:
        rep movsd
    loc_0063366c:
        mov ecx, eax
    loc_0063366e:
        and ecx, 03h
    loc_00633671:
        rep movsb
    loc_00633673:
        mov esi, dword ptr [ebp - 014h]
    loc_00633676:
        mov eax, dword ptr [ebx + 04h]
    loc_00633679:
        test eax, eax
    loc_0063367b:
        je loc_00633697
    loc_0063367d:
        mov cl, byte ptr [eax - 01h]
    loc_00633680:
        dec eax
    loc_00633681:
        test cl, cl
    loc_00633683:
        je loc_0063368b
    loc_00633685:
        dec cl
    loc_00633687:
        mov byte ptr [eax], cl
    loc_00633689:
        jmp loc_00633697
    loc_0063368b:
        push eax
    loc_0063368c:
        call delete_no_track_object_00401cf0
    loc_00633691:
        mov edx, dword ptr [ebp - 018h]
    loc_00633694:
        add esp, 04h
    loc_00633697:
        mov ecx, dword ptr [ebp + 08h]
    loc_0063369a:
        mov dword ptr [ebx + 0ch], esi
    loc_0063369d:
        pop edi
    loc_0063369e:
        pop esi
    loc_0063369f:
        lea eax, [ecx + 01h]
    loc_006336a2:
        mov ecx, dword ptr [ebp - 0ch]
    loc_006336a5:
        mov dword ptr [ebx + 04h], eax
    loc_006336a8:
        mov dword ptr fs:[00h], ecx
    loc_006336af:
        mov byte ptr [eax - 01h], 00h
    loc_006336b3:
        mov byte ptr [eax + edx], 00h
    loc_006336b7:
        pop ebx
    loc_006336b8:
        mov esp, ebp
    loc_006336ba:
        pop ebp
    loc_006336bb:
        ret 04h
    }
}
// Main 006336C0, 79 bytes; retain published native homes.
__declspec(naked) void __fastcall detach_native_string_006336c0(void*, void*) {
    __asm {
    loc_006336c0:
        push ebx
    loc_006336c1:
        push ebp
    loc_006336c2:
        push esi
    loc_006336c3:
        mov esi, ecx
    loc_006336c5:
        push edi
    loc_006336c6:
        xor ebx, ebx
    loc_006336c8:
        mov edi, dword ptr [esi + 04h]
    loc_006336cb:
        cmp edi, ebx
    loc_006336cd:
        je loc_00633700
    loc_006336cf:
        cmp byte ptr [edi - 01h], bl
    loc_006336d2:
        je loc_00633700
    loc_006336d4:
        mov ebp, dword ptr [esi + 08h]
    loc_006336d7:
        cmp ebp, -03h
    loc_006336da:
        jbe loc_006336e1
    loc_006336dc:
        call throw_native_string_length_006d9d10
    loc_006336e1:
        cmp ebp, ebx
    loc_006336e3:
        jne loc_006336f8
    loc_006336e5:
        mov al, byte ptr [edi - 01h]
    loc_006336e8:
        mov dword ptr [esi + 04h], ebx
    loc_006336eb:
        dec al
    loc_006336ed:
        mov dword ptr [esi + 08h], ebx
    loc_006336f0:
        mov byte ptr [edi - 01h], al
    loc_006336f3:
        mov dword ptr [esi + 0ch], ebx
    loc_006336f6:
        jmp loc_00633700
    loc_006336f8:
        push ebp
    loc_006336f9:
        mov ecx, esi
    loc_006336fb:
        call grow_native_string_006335d0
    loc_00633700:
        mov esi, dword ptr [esi + 04h]
    loc_00633703:
        cmp esi, ebx
    loc_00633705:
        je loc_0063370a
    loc_00633707:
        mov byte ptr [esi - 01h], bl
    loc_0063370a:
        pop edi
    loc_0063370b:
        pop esi
    loc_0063370c:
        pop ebp
    loc_0063370d:
        pop ebx
    loc_0063370e:
        ret
    }
}
}
#pragma runtime_checks("", restore)
