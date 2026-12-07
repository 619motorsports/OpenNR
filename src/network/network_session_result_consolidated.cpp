#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "session_result_native_construction.h"
#include "session_results_table.h"
#include "recording_playback_reset.h"
#include "core/game_server_session_transition.h"
#include "core/short_model_reset.h"
#include "physics/model_wear.h"
#include "graphics/renderer_clone_methods.h"
#include "session_result_archive.h"
#include <intrin.h>
#include "core/background_state_acquire.h"
#include "menus/view_tables.h"

// === src/network/session_result_archive.cpp ===
namespace nr2003::network {

// Main 006F7690: one pointer per non-virtual member function.
NR_ASSERT_LAYOUT_32((sizeof(SessionResultSnapshotMethods) == 12), "");
const SessionResultSnapshotMethods snapshot_table_006f7690{
    &SessionResultSnapshot::transfer_005bfca0,
    &SessionResultSnapshot::class_name_005c1490,
    &SessionResultSnapshot::delete_005c14a0,
};
char snapshot_class_name_00752ff4[24] = "SVRaceControlDescriptor";

bool __cdecl snapshot_release_jump_005cff12(PersistentObject* object) {
    return PersistentObject::release(object);
}

std::uint32_t __thiscall SnapshotArchiveView::transfer_bytes_005cff5a(void* output, std::uint32_t bytes) {
    return static_cast<std::uint32_t>(reinterpret_cast<Archive*>(this)->transferBytes(output, bytes));
}

// Main 005BFCA0..005BFD45, 166 bytes. Capture the archive before all transfer callbacks.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __thiscall SessionResultSnapshot::transfer_005bfca0(Archive* volatile archive_home) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    auto* const archive = reinterpret_cast<SnapshotArchiveView*>(archive_home);
    const Word success =
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(self + 8u), 0x29456u) != 0 &&
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(self + 0x2945Eu), 0x16538u) != 0 &&
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(self + 0x3F996u), 0x10C0u) != 0 &&
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(self + 0x40A56u), 0x3F50u) != 0 &&
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(self + 0x449A6u), 0x3B36u) != 0 ? 1u : 0u;
    if (success == 0) snapshot_release_jump_005cff12(reinterpret_cast<PersistentObject*>(self));
    const Word publication = success != 0 ? self : 0u;
    auto* service = core::acquire_background_state_service_0059b7a0();
    reinterpret_cast<core::BackgroundStateAcquireView*>(service)->set_snapshot_0059bd50(
        reinterpret_cast<void*>(publication));
    return success;
}
#pragma optimize("", on)

// Main 005C1490, six bytes.
const char* __thiscall SessionResultSnapshot::class_name_005c1490() {
    return snapshot_class_name_00752ff4;
}

// Main 005C14A0, 32 bytes. Capture the flag byte before the table store.
#pragma runtime_checks("", off)
__declspec(noinline) void* __thiscall SessionResultSnapshot::delete_005c14a0(std::uint32_t) {
    const auto flag=*(reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress())+4);
    const auto receiver=reinterpret_cast<std::uintptr_t>(this);
    *reinterpret_cast<volatile std::uintptr_t*>(receiver)=
        reinterpret_cast<std::uintptr_t>(menus::persistent_object_table_006e97e4);
    if (flag&1u) menus::mem_free_005cfccc(reinterpret_cast<void*>(receiver));
    return reinterpret_cast<void*>(receiver);
}
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
