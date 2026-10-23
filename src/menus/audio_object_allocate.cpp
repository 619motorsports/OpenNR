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
namespace nr2003::menus {
// Main 00401D10, 29 bytes; retain published native homes.
__declspec(naked) void* __cdecl allocate_no_track_object_00401d10(std::uint32_t) {
    __asm {
    loc_00401d10:
        mov eax, dword ptr [esp + 04h]
    loc_00401d14:
        lea ecx, [esp + 04h]
    loc_00401d18:
        push eax
    loc_00401d19:
        push ecx
    loc_00401d1a:
        call mem_allocate_005cfce4
    loc_00401d1f:
        mov ecx, dword ptr [esp + 0ch]
    loc_00401d23:
        add esp, 08h
    loc_00401d26:
        neg eax
    loc_00401d28:
        sbb eax, eax
    loc_00401d2a:
        and eax, ecx
    loc_00401d2c:
        ret
    }
}
}
#pragma runtime_checks("", restore)
