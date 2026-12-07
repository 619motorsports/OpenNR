#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "layout_file_list_interface.h"
#include "layout_multiline_events.h"
#include "layout_bitmap_observer.h"
#include <intrin.h>
namespace nr2003::menus {
namespace {
#pragma pack(push, 1)
struct FileListRangeWords { volatile std::uint32_t first; volatile std::uint32_t last; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(FileListRangeWords) == 8 && alignof(FileListRangeWords) == 1), "");
}
// Main 00606070..006060A2. Bind event view, register allocation, set child order to 10, and cache view.
std::uint32_t __fastcall bind_file_list_view_00606070(void* control, void*, void* view) {
    using Word = std::uint32_t;
    bind_layout_event_view_00609d10(control, nullptr, nr::platform::ptr_to_u32(view));
    register_layout_allocation_00609e60(control, nullptr);
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B7u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(child);
    using SetOrder = Word (__thiscall*)(void*, Word);
    const Word result = reinterpret_cast<SetOrder>(table[0x0Cu / 4u])(child, 0x0Au);
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(child) + 0xBFu) = view;
    return result;
}
// Main 00606920..00606936. Publication can change the method cell in the captured table.
__declspec(noinline) std::uint32_t __fastcall set_file_list_first_row_00606920(void* control, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    const Word table = *reinterpret_cast<const volatile Word*>(child);
    *reinterpret_cast<volatile Word*>(child + 0x5Fu) = requested;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, Word);
    return reinterpret_cast<Invalidate>(method)(reinterpret_cast<void*>(child), requested);
}
std::uint32_t __fastcall get_file_list_first_row_00606960(void* control, void*) {
    auto* cell = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(control) + 0x1B7);
    auto* row = *static_cast<void* volatile*>(cell);
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(row) + 0x5F);
}
// Main 00606970..00606999. The final mask preserves the native signed clamp and status bits.
__declspec(noinline) std::uint32_t* __fastcall get_file_list_row_range_00606970(void* control, void*, std::uint32_t*) {
    using Word = std::uint32_t;
    const Word slot = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(control) + 0x1B7u);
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
// Main 006072F0..006072F6.
std::uint32_t __fastcall get_file_list_state_006072f0(void* control, void*) {
    return *reinterpret_cast<const volatile std::uint8_t*>(static_cast<std::uint8_t*>(control) + 0x1D3u);
}
// Main 00607300..00607304.
std::uint32_t __fastcall mark_file_list_link_00607300(void* control, void*) {
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(control) + 0x25u) = 1u;
    return 0;
}
// Main 00606950..00606952. No-op virtual hook.
std::uint32_t __fastcall file_list_unused_00606950(void*, void*, std::uint32_t, std::uint32_t) {
    return 0;
}
// Main 00605F70..00605F74.
std::uint32_t __fastcall reject_file_list_action_00605f70(void*, void*, std::uint32_t) {
    return 0;
}
}
