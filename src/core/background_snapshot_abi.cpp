#pragma runtime_checks("", off)
#include "background_snapshot_objects.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "network/session_result_archive.h"
#include "graphics/renderer_clone_methods.h"
#include "runtime/rts.h"
#include "menus/view_object_initialize.h"
#include <intrin.h>

namespace nr2003::core {
// Main 005BF320..005BF350. Read the output only after allocation succeeds.
__declspec(noinline) void* __cdecl create_background_track_005bf320() {
    void* volatile allocation;
    if (menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x115) == 0) return nullptr;
    auto* const object = allocation;
    if (!object) return nullptr;
    auto* const initialized = construct_weekend_descriptor_005bf3a0(object);
    if (initialized) {
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(initialized) + 4u);
        *count = *count + 1u;
    }
    return initialized;
}

// Main 005BF440..005BF46D.
__declspec(noinline) void* __cdecl create_background_session_005bf440() {
    void* volatile allocation;
    if (menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x14) == 0) return nullptr;
    auto* const object = allocation;
    if (!object) return nullptr;
    auto* const initialized = construct_session_descriptor_005bf4b0(object);
    if (initialized) {
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(initialized) + 4u);
        *count = *count + 1u;
    }
    return initialized;
}

// Main 005BF3F0..005BF43B. Publish null before releasing a failed weekend descriptor.
__declspec(noinline) std::uint32_t __fastcall archive_weekend_descriptor_005bf3f0(void* object, void*, void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const archive = reinterpret_cast<network::SnapshotArchiveView*>(home[0]);
    const auto bytes = reinterpret_cast<std::uint32_t>(object) + 8u;
    if (archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes), 0xad) != 0) {
        auto* const service = acquire_background_state_service_0059b7a0();
        publish_weekend_descriptor_0059bd30(service, nullptr, object);
        return 1;
    }
    auto* const service = acquire_background_state_service_0059b7a0();
    publish_weekend_descriptor_0059bd30(service, nullptr, nullptr);
    network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(object));
    return 0;
}

// Main 005BF570..005BF5D8. Release before publishing a failed session descriptor.
__declspec(noinline) std::uint32_t __fastcall archive_session_descriptor_005bf570(void* object, void*, void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const archive = reinterpret_cast<network::SnapshotArchiveView*>(home[0]);
    const auto bytes = reinterpret_cast<std::uint32_t>(object);
    std::uint32_t complete = 1;
    if (archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 8u), 4) == 0 ||
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 12u), 4) == 0 ||
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 16u), 4) == 0) complete = 0;
    void* pending = object;
    if (!complete) {
        network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(object));
        pending = nullptr;
    }
    auto* const service = acquire_background_state_service_0059b7a0();
    publish_session_descriptor_0059bd40(service, nullptr, pending);
    return complete;
}

// Main 005C13C0..005C13DF. Capture the flag byte before replacing the table.
__declspec(noinline) void* __fastcall delete_weekend_descriptor_005c13c0(void* object, void*, std::uint32_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto deleting = *flag & 1u;
    *static_cast<volatile std::uint32_t*>(object) = reinterpret_cast<std::uint32_t>(menus::persistent_object_table_006e97e4);
    if (deleting) memory_free_005cfccc(object);
    return object;
}

// Main 005C13F0..005C140F. Keep the distinct session entry.
__declspec(noinline) void* __fastcall delete_session_descriptor_005c13f0(void* object, void*, std::uint32_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto deleting = *flag & 1u;
    *static_cast<volatile std::uint32_t*>(object) = reinterpret_cast<std::uint32_t>(menus::persistent_object_table_006e97e4);
    if (deleting) memory_free_005cfccc(object);
    return object;
}
}
