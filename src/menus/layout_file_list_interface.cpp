#include "layout_file_list_interface.h"
#include "layout_multiline_events.h"
#include "layout_bitmap_observer.h"
#include <intrin.h>
namespace nr2003::menus {
namespace {
#pragma pack(push, 1)
struct FileListRangeWords { volatile std::uint32_t first; volatile std::uint32_t last; };
#pragma pack(pop)
static_assert(sizeof(FileListRangeWords) == 8 && alignof(FileListRangeWords) == 1);
}
// Public argument homes and partial register returns require these native boundaries.
__declspec(naked) std::uint32_t __fastcall bind_file_list_view_00606070(void*, void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	esi, ecx
        push	edi
        call bind_layout_event_view_00609d10
        mov	ecx, esi
        call register_layout_allocation_00609e60
        mov	eax, dword ptr [esi + 01b7h]
        push	0ah
        mov	esi, dword ptr [eax]
        mov	ecx, esi
        mov	edx, dword ptr [esi]
        call	dword ptr [edx + 0ch]
        mov	dword ptr [esi + 0bfh], edi
        pop	edi
        pop	esi
        ret	04h
    }
}
#pragma runtime_checks("", off)
// Main 00606920..00606936. Publication can change the method cell in the captured table.
__declspec(noinline) std::uint32_t __fastcall set_file_list_first_row_00606920(void* control, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    const Word table = *reinterpret_cast<const volatile Word*>(child);
    *reinterpret_cast<volatile Word*>(child + 0x5Fu) = requested;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, Word);
    return reinterpret_cast<Invalidate>(method)(reinterpret_cast<void*>(child), requested);
}
#pragma runtime_checks("", restore)
std::uint32_t __fastcall get_file_list_first_row_00606960(void* control, void*) {
    auto* cell = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(control) + 0x1B7);
    auto* row = *static_cast<void* volatile*>(cell);
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(row) + 0x5F);
}
#pragma runtime_checks("", off)
// Main 00606970..00606999. The final mask preserves the native signed clamp and status bits.
__declspec(noinline) std::uint32_t* __fastcall get_file_list_row_range_00606970(void* control, void*, std::uint32_t*) {
    using Word = std::uint32_t;
    const Word slot = *reinterpret_cast<const volatile Word*>(reinterpret_cast<Word>(control) + 0x1B7u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    const Word count = *reinterpret_cast<const volatile Word*>(child + 0x6Fu);
    const Word visible = *reinterpret_cast<const volatile Word*>(child + 0x63u);
    const Word difference = count - visible;
    const volatile Word mask = static_cast<Word>(static_cast<std::int32_t>(difference) <= 0) - 1u;
    const Word range = mask & difference;
    const Word address = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    auto* output = reinterpret_cast<FileListRangeWords*>(address);
    output->first = 0;
    output->last = range;
    return reinterpret_cast<Word*>(address);
}
#pragma runtime_checks("", restore)
__declspec(naked) std::uint32_t __fastcall get_file_list_state_006072f0(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 01d3h]
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall mark_file_list_link_00607300(void*, void*) {
    __asm {
        mov	byte ptr [ecx + 025h], 01h
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall file_list_unused_00606950(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall reject_file_list_action_00605f70(void*, void*, std::uint32_t) {
    __asm {
        xor	al, al
        ret	04h
    }
}
}
