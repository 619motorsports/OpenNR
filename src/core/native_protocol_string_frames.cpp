#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include "core/crt_formatted_output.h"
#include "graphics/startup_graphics_options.h"
#include <algorithm>
#include <iterator>
#include <windows.h>
#include <intrin.h>
#pragma intrinsic(_AddressOfReturnAddress, __movsd, __movsb)
#include "core/game_server_view_transfer.h"
#include "network/worker_packet_protocol_dependencies.h"

extern "C" {
extern char main_protocol_status_text_00759300[];
extern const std::int32_t main_protocol_status_run_starts[20];
extern const std::uint16_t main_protocol_status_run_indices[21];
extern const std::uint16_t main_protocol_status_string_offsets[319];
}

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

// Main 00630E20,234 bytes. Keep the count home live across the move provider.
__declspec(noinline) void* __fastcall erase_native_character_span_00630e20(
    void* receiver, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* const homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    auto word = [](std::uintptr_t address) -> volatile Word& {
        return *reinterpret_cast<volatile Word*>(address);
    };
    auto byte = [](std::uintptr_t address) -> volatile std::uint8_t& {
        return *reinterpret_cast<volatile std::uint8_t*>(address);
    };
    const auto initial_position = homes[1];
    const auto initial_length = word(self + 8u);
    if (initial_length < initial_position) throw_native_string_position_006d9f3c();
    const auto available = initial_length - initial_position;
    auto removed = homes[2];
    if (available < removed) {
        homes[2] = available;
        removed = available;
    }
    if (removed == 0) return receiver;
    const auto initial_data = word(self + 4u);
    if (initial_data != 0 && byte(initial_data - 1u) != 0)
        reserve_native_string_00630f30(receiver, nullptr, initial_length, 0);
    const auto data = word(self + 4u);
    if (data != 0) byte(data - 1u) = 0;
    const auto length = word(self + 8u);
    const auto position = homes[1];
    const auto destination = data + position;
    crt_move_006c5390(reinterpret_cast<void*>(destination),
        reinterpret_cast<void*>(destination + removed), (length - position) - removed);
    const auto current_removed = homes[2];
    const auto remaining = length - current_removed;
    if (remaining > 0xfffffffdu) throw_native_string_length_006d9d10();
    if (remaining < length) word(self + 8u) = remaining;
    if (data != 0) {
        const auto references = byte(data - 1u);
        if (references != 0) {
            if (remaining == 0) {
                word(self + 4u) = 0;
                word(self + 8u) = 0;
                word(self + 12u) = 0;
                byte(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                return receiver;
            }
            grow_native_string_006335d0(receiver, nullptr, remaining);
        } else {
            if (remaining == 0) {
                word(self + 8u) = 0;
                byte(data) = 0;
                return receiver;
            }
            if (word(self + 12u) < remaining)
                grow_native_string_006335d0(receiver, nullptr, remaining);
        }
    } else {
        if (remaining == 0) return receiver;
        if (word(self + 12u) < remaining)
            grow_native_string_006335d0(receiver, nullptr, remaining);
    }
    const auto current_data = word(self + 4u);
    word(self + 8u) = remaining;
    byte(current_data + remaining) = 0;
    return receiver;
}

namespace {
using WideWord = std::uint32_t;
template<class T = WideWord> volatile T& wide_field(std::uintptr_t address, WideWord offset = 0) {
    return *reinterpret_cast<volatile T*>(address + offset);
}
void copy_wide_blocks(std::uintptr_t destination, std::uintptr_t source, WideWord count) {
    for (WideWord words = count >> 1u; words != 0; --words) {
        const auto value = wide_field(source);
        wide_field(destination) = value;
        source += 4u;
        destination += 4u;
    }
    if ((count & 1u) != 0) {
        const auto value = wide_field<std::uint16_t>(source);
        wide_field<std::uint16_t>(destination) = value;
    }
}
struct WideTextScope {
    void* value;
    bool armed = true;
    ~WideTextScope() noexcept(false) {
        if (armed) reinterpret_cast<GameViewWideString*>(value)->destroy_0062d780();
    }
};
}

// Main 00633F80,6 bytes. ECX and the incoming scratch registers are not read.
WideWord __cdecl native_wide_string_limit_00633f80() {
    return 0x7ffffffdu;
}

// Main 0062C860,32 bytes. The copy is forward and returns the original destination.
__declspec(noinline) void* __cdecl copy_native_wide_words_0062c860(void*, const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto destination = homes[1];
    const auto count = homes[3];
    const auto source = homes[2];
    copy_wide_blocks(destination, source, count);
    return reinterpret_cast<void*>(destination);
}

// Main 0062D730,69 bytes. Only an overlapping higher destination copies backward.
__declspec(noinline) void* __cdecl move_native_wide_words_0062d730(void*, const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto destination = homes[1];
    const auto count = homes[3];
    const auto source = homes[2];
    const auto source_end = source + count * 2u;
    if (source < destination && destination < source_end) {
        auto input = source_end;
        auto output = destination + count * 2u;
        for (auto remaining = count; remaining != 0; --remaining) {
            const auto value = wide_field<std::uint16_t>(input - 2u);
            input -= 2u;
            output -= 2u;
            wide_field<std::uint16_t>(output) = value;
        }
    } else {
        copy_wide_blocks(destination, source, count);
    }
    return reinterpret_cast<void*>(destination);
}

// Main 00633F90 CFG spans246 bytes, including catch00633FEE and tail00634018.
// State0 covers the normal shared tail as well as the rounded allocation.
__declspec(noinline) WideWord __fastcall grow_native_wide_string_00633f90(void* receiver, void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = homes[1];
    volatile WideWord capacity = requested | 0x1fu;
    if (capacity > 0x7ffffffdu) capacity = requested;
    auto finish = [&]() -> WideWord {
        const auto length = wide_field(self, 8);
        if (length != 0) {
            const auto allocation = homes[1];
            auto source = wide_field(self, 4);
            auto output = allocation + 2u;
            for (auto remaining = length; remaining != 0; --remaining) {
                const auto value = wide_field<std::uint16_t>(source);
                wide_field<std::uint16_t>(output) = value;
                source += 2u;
                output += 2u;
            }
        }
        const auto old = wide_field(self, 4);
        if (old != 0) {
            const auto references = wide_field<std::uint8_t>(old - 1u);
            if (references == 0) delete_no_track_object_00401cf0(reinterpret_cast<void*>(old - 2u));
            else wide_field<std::uint8_t>(old - 1u) = static_cast<std::uint8_t>(references - 1u);
        }
        const auto allocation = homes[1];
        const auto data = allocation + 2u;
        wide_field(self, 12) = capacity;
        wide_field(self, 4) = data;
        wide_field<std::uint8_t>(data - 1u) = 0;
        wide_field<std::uint16_t>(data + length * 2u) = 0;
        return data;
    };
    try {
        auto elements = capacity + 2u;
        if (static_cast<std::int32_t>(elements) < 0) elements = 0;
        homes[1] = reinterpret_cast<WideWord>(allocate_no_track_object_00401d10(elements * 2u));
        return finish();
    } catch (...) {
        capacity = homes[1];
        auto elements = capacity + 2u;
        if (static_cast<std::int32_t>(elements) < 0) elements = 0;
        homes[1] = reinterpret_cast<WideWord>(allocate_no_track_object_00401d10(elements * 2u));
        return finish();
    }
}

// Main 00631310,294 bytes. AL is the result consumed by every retained caller.
__declspec(noinline) std::uint8_t __fastcall reserve_native_wide_string_00631310(
    void* receiver, void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = homes[1];
    if (requested > 0x7ffffffdu) throw_native_string_length_006d9d10();
    const auto replace = *reinterpret_cast<volatile std::uint8_t*>(homes + 2);
    if (replace != 0) wide_field(self, 8) = 0;
    else if (requested < wide_field(self, 8)) wide_field(self, 8) = requested;
    const auto data = wide_field(self, 4);
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references != 0) {
            if (requested != 0) {
                grow_native_wide_string_00633f90(receiver, nullptr, requested);
                return 1;
            }
            wide_field(self, 4) = 0;
            wide_field(self, 8) = 0;
            wide_field(self, 12) = 0;
            wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
            return 0;
        }
    }
    if (requested == 0) {
        if (replace != 0) {
            if (data != 0) {
                const auto references = wide_field<std::uint8_t>(data - 1u);
                if (references != 0) {
                    wide_field(self, 4) = 0;
                    wide_field(self, 12) = 0;
                    wide_field(self, 8) = 0;
                    wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                    return 0;
                }
                delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
            }
            wide_field(self, 4) = 0;
            wide_field(self, 12) = 0;
            wide_field(self, 8) = 0;
            return 0;
        }
        if (data != 0) {
            wide_field<std::uint16_t>(data) = 0;
            wide_field(self, 8) = 0;
        }
        return 0;
    }
    if (replace != 0) {
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= requested) return 1;
        if (data != 0) {
            const auto references = wide_field<std::uint8_t>(data - 1u);
            if (references != 0) {
                wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                wide_field(self, 4) = 0;
                wide_field(self, 8) = 0;
                wide_field(self, 12) = 0;
                grow_native_wide_string_00633f90(receiver, nullptr, requested);
                return 1;
            }
            delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        }
        wide_field(self, 4) = 0;
        wide_field(self, 8) = 0;
        wide_field(self, 12) = 0;
        grow_native_wide_string_00633f90(receiver, nullptr, requested);
        return 1;
    }
    if (wide_field(self, 12) < requested) grow_native_wide_string_00633f90(receiver, nullptr, requested);
    return 1;
}

// Main 00634090,82 bytes.
void __fastcall detach_native_wide_string_00634090(void* receiver, void*) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto data = wide_field(self, 4);
    if (data != 0 && wide_field<std::uint8_t>(data - 1u) != 0) {
        const auto length = wide_field(self, 8);
        if (length > 0x7ffffffdu) throw_native_string_length_006d9d10();
        if (length == 0) {
            const auto references = wide_field<std::uint8_t>(data - 1u);
            wide_field(self, 4) = 0;
            wide_field(self, 8) = 0;
            wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
            wide_field(self, 12) = 0;
        } else {
            grow_native_wide_string_00633f90(receiver, nullptr, length);
        }
    }
    const auto current_data = wide_field(self, 4);
    if (current_data != 0) wide_field<std::uint8_t>(current_data - 1u) = 0;
}

// Main 006312F0,19 bytes.
__declspec(noinline) void __fastcall terminate_native_wide_string_006312f0(void* receiver, void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto length = homes[1];
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = length;
    wide_field<std::uint16_t>(data + length * 2u) = 0;
}

// Main 00631250,160 bytes. The text home is loaded only after allocation/reset.
__declspec(noinline) void* __thiscall GameViewWideString::assign_00631250(const void*, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto length = homes[2];
    if (length > 0x7ffffffdu) throw_native_string_length_006d9d10();
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = 0;
    bool grow = true;
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references != 0) {
            if (length == 0) {
                wide_field(self, 4) = 0;
                wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
                wide_field(self, 8) = 0;
                wide_field(self, 12) = 0;
                return this;
            }
        } else {
            if (length == 0) {
                network::lower_protocol_0062e820(this, nullptr, 1);
                return this;
            }
            const auto capacity = wide_field(self, 12);
            if (capacity <= 0x1fu && capacity >= length) grow = false;
            else network::lower_protocol_0062e820(this, nullptr, 1);
        }
    } else {
        if (length == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= length) grow = false;
        else network::lower_protocol_0062e820(this, nullptr, 1);
    }
    if (grow) grow_native_wide_string_00633f90(this, nullptr, length);
    const auto output = wide_field(self, 4);
    if (length != 0) {
        const auto source = homes[1];
        copy_wide_blocks(output, source, length);
    }
    wide_field<std::uint16_t>(output + length * 2u) = 0;
    wide_field(self, 8) = length;
    return this;
}

// Main 0062E600,535 bytes. Self-substrings erase suffix, then prefix.
__declspec(noinline) void* __thiscall GameViewWideString::substring_0062e600(
    const void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(this);
    const auto initial_source = homes[1];
    auto position = homes[2];
    const auto source_length = wide_field(initial_source, 8);
    if (source_length < position) throw_native_string_position_006d9f3c();
    const auto requested = homes[3];
    const auto available = source_length - position;
    const auto selected = requested < available ? requested : available;
    const auto source = homes[1];
    if (self == source) {
        const auto current_position = homes[2];
        const auto length = wide_field(self, 8);
        const auto suffix = selected + current_position;
        if (length < suffix) throw_native_string_position_006d9f3c();
        const auto removed = length - suffix;
        if (removed != 0) {
            detach_native_wide_string_00634090(this, nullptr);
            const auto current_length = wide_field(self, 8);
            const auto data = wide_field(self, 4);
            move_native_wide_words_0062d730(reinterpret_cast<void*>(data + suffix * 2u),
                reinterpret_cast<void*>(data + (suffix + removed) * 2u), (current_length - suffix) - removed);
            const auto remaining = current_length - removed;
            if (reserve_native_wide_string_00631310(this, nullptr, remaining, 0) != 0) {
                const auto current_data = wide_field(self, 4);
                wide_field(self, 8) = remaining;
                wide_field<std::uint16_t>(current_data + remaining * 2u) = 0;
            }
        }
        const auto prefix_request = homes[2];
        const auto current_length = wide_field(self, 8);
        const auto prefix = current_length < prefix_request ? current_length : prefix_request;
        if (prefix == 0) return this;
        detach_native_wide_string_00634090(this, nullptr);
        const auto length_after_detach = wide_field(self, 8);
        const auto data = wide_field(self, 4);
        const auto remaining = length_after_detach - prefix;
        move_native_wide_words_0062d730(reinterpret_cast<void*>(data),
            reinterpret_cast<void*>(data + prefix * 2u), remaining);
        if (reserve_native_wide_string_00631310(this, nullptr, remaining, 0) != 0)
            terminate_native_wide_string_006312f0(this, nullptr, remaining);
        return this;
    }
    if (selected != 0 && selected == source_length) {
        auto data = wide_field(source, 4);
        if (data == 0) data = reinterpret_cast<WideWord>(game_view_empty_wide_text_006fc614);
        (void)wide_field<std::uint8_t>(data - 1u);
        position = homes[2];
    }
    if (native_wide_string_limit_00633f80() < selected) throw_native_string_length_006d9d10();
    const auto data = wide_field(self, 4);
    wide_field(self, 8) = 0;
    bool grow = true;
    if (data != 0 && wide_field<std::uint8_t>(data - 1u) != 0) {
        if (selected == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
    } else {
        if (selected == 0) {
            network::lower_protocol_0062e820(this, nullptr, 1);
            return this;
        }
        const auto capacity = wide_field(self, 12);
        if (capacity <= 0x1fu && capacity >= selected) grow = false;
        else network::lower_protocol_0062e820(this, nullptr, 1);
    }
    if (grow) grow_native_wide_string_00633f90(this, nullptr, selected);
    const auto current_source = homes[1];
    auto source_data = wide_field(current_source, 4);
    if (source_data == 0) source_data = reinterpret_cast<WideWord>(game_view_empty_wide_text_006fc614);
    source_data += position * 2u;
    const auto output = wide_field(self, 4);
    auto cursor = source_data;
    auto destination = output;
    for (auto remaining = selected; remaining != 0; --remaining) {
        const auto value = wide_field<std::uint16_t>(cursor);
        wide_field<std::uint16_t>(destination) = value;
        cursor += 2u;
        destination += 2u;
    }
    wide_field(self, 8) = selected;
    wide_field<std::uint16_t>(output + selected * 2u) = 0;
    return this;
}

// Main 00634A20,288 bytes. The temporary stays armed through its final free.
__declspec(noinline) void* __cdecl concatenate_game_view_strings_00634a20(void*, const void*, const void*) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto left = homes[2];
    alignas(4) std::uint8_t local[16];
    const auto self = reinterpret_cast<std::uintptr_t>(local);
    wide_field<std::uint8_t>(self) = wide_field<std::uint8_t>(left);
    wide_field(self, 4) = 0;
    wide_field(self, 8) = 0;
    wide_field(self, 12) = 0;
    reinterpret_cast<GameViewWideString*>(local)->substring_0062e600(
        reinterpret_cast<void*>(left), 0, 0xffffffffu);
    const auto right = homes[3];
    WideTextScope cleanup{local};
    const auto count = wide_field(right, 8);
    const auto length = wide_field(self, 8);
    if (~length <= count) throw_native_string_length_006d9d10();
    if (count != 0) {
        const auto current_length = wide_field(self, 8);
        const auto total = current_length + count;
        if (reserve_native_wide_string_00631310(local, nullptr, total, 0) != 0) {
            const auto current_right = homes[3];
            auto source_data = wide_field(current_right, 4);
            if (source_data == 0) source_data = reinterpret_cast<WideWord>(game_view_empty_wide_text_006fc614);
            const auto current_length_after_reserve = wide_field(self, 8);
            const auto data = wide_field(self, 4);
            copy_native_wide_words_0062c860(reinterpret_cast<void*>(data + current_length_after_reserve * 2u),
                reinterpret_cast<void*>(source_data), count);
            const auto current_data = wide_field(self, 4);
            wide_field(self, 8) = total;
            wide_field<std::uint16_t>(current_data + total * 2u) = 0;
        }
    }
    const auto output = homes[1];
    const auto allocator = wide_field<std::uint8_t>(self);
    wide_field<std::uint8_t>(output) = allocator;
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    reinterpret_cast<GameViewWideString*>(output)->substring_0062e600(local, 0, 0xffffffffu);
    const auto data = wide_field(self, 4);
    if (data != 0) {
        const auto references = wide_field<std::uint8_t>(data - 1u);
        if (references == 0) delete_no_track_object_00401cf0(reinterpret_cast<void*>(data - 2u));
        else wide_field<std::uint8_t>(data - 1u) = static_cast<std::uint8_t>(references - 1u);
    }
    cleanup.armed = false;
    return reinterpret_cast<void*>(output);
}

// Main 00634D20,364 bytes. Its only native unwind action calls the proven RET
// at00634D10; it does not own or release a partially constructed string.
__declspec(noinline) void __cdecl construct_native_character_copy_00634d20(void*, const void*) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto output = homes[1];
    if (output == 0) return;
    const auto source = homes[2];
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    wide_field<std::uint8_t>(output) = wide_field<std::uint8_t>(source);
    const auto length = wide_field(source, 8);
    if (output == source) {
        if (length != 0) throw_native_string_position_006d9f3c();
        const auto removed = 0u - length;
        if (removed == 0) return;
        detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
        const auto current_length = wide_field(output, 8);
        const auto data = wide_field(output, 4);
        crt_move_006c5390(reinterpret_cast<void*>(data + length),
            reinterpret_cast<void*>(data + length + removed), (current_length - removed) - length);
        const auto remaining = current_length - removed;
        if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
            terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        return;
    }
    if (length != 0) {
        auto data = wide_field(source, 4);
        if (data == 0) data = reinterpret_cast<WideWord>(protocol_native_view_006fc5f8);
        (void)wide_field<std::uint8_t>(data - 1u);
    }
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, length, 1) & 0xffu) != 0) {
        auto input = wide_field(source, 4);
        if (input == 0) input = reinterpret_cast<WideWord>(protocol_native_view_006fc5f8);
        const auto data = wide_field(output, 4);
        auto destination = data;
        for (WideWord count = length >> 2u; count != 0; --count) {
            const auto value = wide_field(input);
            wide_field(destination) = value;
            input += 4u;
            destination += 4u;
        }
        for (WideWord count = length & 3u; count != 0; --count) {
            const auto value = wide_field<std::uint8_t>(input++);
            wide_field<std::uint8_t>(destination++) = value;
        }
        wide_field(output, 8) = length;
        wide_field<std::uint8_t>(data + length) = 0;
    }
}

// Main 00640680,411 bytes. The allocator byte is the captured position's low byte.
__declspec(noinline) void* __fastcall construct_native_character_substring_00640680(
    const void* receiver, void*, void*, WideWord, WideWord) {
    auto* const homes = reinterpret_cast<volatile WideWord*>(_AddressOfReturnAddress());
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto output = homes[1];
    const auto allocator = static_cast<std::uint8_t>(homes[2]);
    const auto position = homes[2];
    wide_field<std::uint8_t>(output) = allocator;
    wide_field(output, 4) = 0;
    wide_field(output, 8) = 0;
    wide_field(output, 12) = 0;
    if (wide_field(self, 8) < position) throw_native_string_position_006d9f3c();
    const auto source_length = wide_field(self, 8);
    const auto requested = homes[3];
    const auto available = source_length - position;
    const auto count = requested < available ? requested : available;
    if (output == self) {
        const auto end = count + position;
        if (wide_field(output, 8) < end) throw_native_string_position_006d9f3c();
        const auto removed = wide_field(output, 8) - end;
        if (removed != 0) {
            detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
            const auto data = wide_field(output, 4);
            const auto length = wide_field(output, 8);
            crt_move_006c5390(reinterpret_cast<void*>(data + end),
                reinterpret_cast<void*>(data + end + removed), (length - end) - removed);
            const auto remaining = wide_field(output, 8) - removed;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        }
        const auto length = wide_field(output, 8);
        const auto prefix = length < position ? length : position;
        if (prefix != 0) {
            detach_native_string_006336c0(reinterpret_cast<void*>(output), nullptr);
            const auto data = wide_field(output, 4);
            const auto current_length = wide_field(output, 8);
            crt_move_006c5390(reinterpret_cast<void*>(data), reinterpret_cast<void*>(data + prefix),
                current_length - prefix);
            const auto remaining = wide_field(output, 8) - prefix;
            if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, remaining, 0) & 0xffu) != 0)
                terminate_native_string_00630f10(reinterpret_cast<void*>(output), nullptr, remaining);
        }
        return reinterpret_cast<void*>(output);
    }
    if (count != 0 && count == source_length) {
        auto data = wide_field(self, 4);
        if (data == 0) data = reinterpret_cast<WideWord>(protocol_native_view_006fc5f8);
        (void)wide_field<std::uint8_t>(data - 1u);
    }
    if ((reserve_native_string_00630f30(reinterpret_cast<void*>(output), nullptr, count, 1) & 0xffu) != 0) {
        auto input = wide_field(self, 4);
        if (input == 0) input = reinterpret_cast<WideWord>(protocol_native_view_006fc5f8);
        const auto current_position = homes[2];
        const auto data = wide_field(output, 4);
        input += current_position;
        auto destination = data;
        for (WideWord remaining = count >> 2u; remaining != 0; --remaining) {
            const auto value = wide_field(input);
            wide_field(destination) = value;
            input += 4u;
            destination += 4u;
        }
        for (WideWord remaining = count & 3u; remaining != 0; --remaining) {
            const auto value = wide_field<std::uint8_t>(input++);
            wide_field<std::uint8_t>(destination++) = value;
        }
        const auto current_data = wide_field(output, 4);
        wide_field(output, 8) = count;
        wide_field<std::uint8_t>(current_data + count) = 0;
    }
    return reinterpret_cast<void*>(output);
}
}

namespace nr2003::network {
// Main 00630D50, 37 bytes. Copy forward in four-byte groups, then copy the remaining bytes.
__declspec(noinline) void* __cdecl lower_protocol_00630d50(void*, const void*, std::uint32_t) {
    const auto* const homes = static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto count = homes[2];
    const auto destination = homes[0];
    if (count != 0) {
        const auto source = homes[1];
        const auto words = count >> 2u;
        __movsd(reinterpret_cast<unsigned long*>(destination),
            reinterpret_cast<const unsigned long*>(source), words);
        const auto bytes = words << 2u;
        __movsb(reinterpret_cast<unsigned char*>(destination + bytes),
            reinterpret_cast<const unsigned char*>(source + bytes), count & 3u);
    }
    return reinterpret_cast<void*>(destination);
}

extern std::uint8_t protocol_status_scratch_00f9d1a0[];

// Main 00696800 returns pointers into writable [00759300,0075B872).
// Misses at 00697250 format through 006C4F81 using 00759300 or 0071E860 into 00F9D1A0.
std::uint32_t __cdecl lower_protocol_00696800(std::uint32_t bits) {
    const auto status = static_cast<std::int32_t>(bits);
    const auto first = std::begin(main_protocol_status_run_starts);
    const auto upper = std::upper_bound(first, std::end(main_protocol_status_run_starts), status);
    if (upper != first) {
        const auto run = upper - first - 1;
        const auto delta = bits - static_cast<std::uint32_t>(first[run]);
        const std::uint32_t start = main_protocol_status_run_indices[run];
        const std::uint32_t end = main_protocol_status_run_indices[run + 1];
        if (delta < end - start) {
            return reinterpret_cast<std::uint32_t>(
                main_protocol_status_text_00759300 + main_protocol_status_string_offsets[start + delta]);
        }
    }

    auto* const scratch = reinterpret_cast<char*>(protocol_status_scratch_00f9d1a0);
    core::format_006c4f81(scratch, status >= -2999 && status <= -2900
        ? main_protocol_status_text_00759300 : graphics::bool_format_0071e860, status);
    return reinterpret_cast<std::uint32_t>(scratch);
}
}

#pragma runtime_checks("", restore)
