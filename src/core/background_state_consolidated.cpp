#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "background_state_acquire.h"
#include "menus/view_object_initialize.h"
#include <cstdint>
#include <intrin.h>
#include "background_state_release.h"

// === src/core/background_state_acquire.cpp ===
#pragma runtime_checks("", off)

namespace nr2003::core {
// Main 0059B690..0059B6CD, 62 bytes. Leave both trailing snapshot words untouched.
BackgroundStateServicePrefix* __thiscall BackgroundStateAcquireView::initialize_0059b690() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    auto write32 = [](std::uint8_t* ptr, std::uint32_t value) {
        *reinterpret_cast<volatile std::uint32_t*>(ptr) = value;
    };
    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    write32(base + 0x03, 0);
    write32(base + 0x07, 0);
    write32(base + 0x0B, 0);
    write32(base + 0x0F, 0);
    auto* first_tree = base + 0x13;
    write32(first_tree + 0x00, 0);
    write32(first_tree + 0x04, 0);
    write32(first_tree + 0x08, 0);
    write32(first_tree + 0x0C, 0);
    write32(base + 0x17, nr::platform::ptr_to_u32(first_tree));
    auto* second_tree = base + 0x27;
    write32(base + 0x23, 0);
    write32(second_tree + 0x00, 0);
    write32(second_tree + 0x04, 0);
    write32(second_tree + 0x08, 0);
    write32(second_tree + 0x0C, 0);
    write32(base + 0x2B, nr::platform::ptr_to_u32(second_tree));
    return reinterpret_cast<BackgroundStateServicePrefix*>(this);
}

// Main 0059B7A0..0059B7D9.
BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b7a0() {
    auto* service = *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0);
    if (service != nullptr) return service;
    void* allocated = nullptr;
    if (menus::mem_allocate_005cfce4(&allocated, 0x3Fu) != 0 && allocated != nullptr) {
        service = reinterpret_cast<BackgroundStateAcquireView*>(allocated)->initialize_0059b690();
    } else {
        service = nullptr;
    }
    *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0) = service;
    return service;
}
#pragma runtime_checks("", restore)

// Main 0059BD50..0059BD59, 10 bytes. Read the original pointer home before publication.
__declspec(noinline) void __thiscall BackgroundStateAcquireView::set_snapshot_0059bd50(void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto snapshot = home[0];
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x37) = snapshot;
}
}
#pragma runtime_checks("", restore)

// === src/core/background_state_update.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_state_update.h"
#include "background_state_acquire.h"
#include "background_state_tree_lifecycle.h"
#include "crt_startup.h"
#include "game_background.h"
#include "menus/bff_tree.h"
#include "network/communication.h"
#include "network/session_result_archive.h"
#include "network/session_transfer_submit.h"
#include "network/socket_startup.h"

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
void release(void* p) { network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(p)); }
}

// Main 0059B650, 60 bytes. Acquire again after the context queries.
void __cdecl update_game_states_0059b650() {
    if (acquire_background_state_service_0059b7a0() == nullptr) return;
    if (!network::valid_context_005c2cf0(game_background_context_00c08194)) return;
    if (network::context_mode_005c2d20(game_background_context_00c08194) != 1) return;
    reinterpret_cast<BackgroundStateUpdateView*>(acquire_background_state_service_0059b7a0())->update_phase_0059ba20();
}

// Main 0059BAE0, 365 bytes. Re-read each tree count after external calls.
void __thiscall BackgroundStateUpdateView::clear_0059bae0() {
    const std::uint32_t offsets[]={7u,11u,55u,59u};
    for (const auto offset : offsets) {
        auto* object=field<void*>(this,offset);
        if (object != nullptr) {
            release(object);
            field(this,offset)=0;
        }
    }
    while (field<std::int32_t>(this,15)>0) {
        auto* root=field<menus::ResourceNodeBase*>(this,27);
        auto* node=root ? menus::bff_minimum_0045b2b0(root) : reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+19);
        release(field<void*>(node,16));
        if (field(this,15)==0) break;
        menus::bff_successor_0045b280(node);
        const auto count=field(this,15);
        field(this,15)=count-1u;
        reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+19)->remove_10012af0(node);
        field(node,8)=0;
        field(node,12)=0;
        field(node,4)=0;
        background_tree_pool_0059d450();
        background_tree_pool_0059d450();
        memory_free_005cfccc(node);
    }
    while (field<std::int32_t>(this,35)>0) {
        auto* root=field<menus::ResourceNodeBase*>(this,47);
        auto* node=root ? menus::bff_minimum_0045b2b0(root) : reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+39);
        release(field<void*>(node,16));
        if (field(this,35)==0) break;
        menus::bff_successor_0045b280(node);
        const auto count=field(this,35);
        field(this,35)=count-1u;
        reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+39)->remove_10012af0(node);
        field(node,8)=0;
        field(node,12)=0;
        field(node,4)=0;
        background_tree_pool_0059d480();
        const auto guard=background_tree_guard_00fa9bd5;
        if ((guard&1u)==0) {
            background_tree_guard_00fa9bd5=guard|1u;
            register_exit_006c4f40(background_tree_exit_0059d4b0);
        }
        memory_free_005cfccc(node);
    }
    auto* name=field<void*>(this,3);
    if (name != nullptr) {
        memory_free_005cfccc(name);
        field(this,3)=0;
    }
    field<std::uint8_t>(this,0)=0;
    field<std::uint8_t>(this,1)=0;
    field<std::uint8_t>(this,2)=0;
    network::submit_context_transfer_005c38b0(game_background_context_00c08194,8,0,nullptr);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/background_state_archive_update.cpp ===
#pragma runtime_checks("", off)
#include "background_state_update.h"
#include "crt_heap_startup.h"
#include "game_background.h"
#include "game_server_track_updates.h"
#include "task_scheduler.h"
#include "profile_series.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_external.h"
#include "network/session_result_archive.h"
#include "physics/rts_persistent_archive_lifecycle.h"
#include "physics/rts_persistent_transfer.h"
#include "physics/rts_archive_hash_insert.h"
#include <intrin.h>
#include <cstddef>

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct BackgroundArchivePacket {
    volatile std::uint32_t object;
    std::uint8_t archive[0x4037];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(BackgroundArchivePacket, archive) == 4
    && sizeof(BackgroundArchivePacket) == 0x403B), "");
}

// Main 0059B830..0059BA1A, 491 bytes. Keep the pending object adjacent to the archive.
#pragma optimize("", off)
__declspec(noinline) void __thiscall BackgroundStateUpdateView::update_archive_0059b830() {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    const bool writing = *reinterpret_cast<const volatile std::uint8_t*>(self) != 0;
    if (!writing) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(self + 1u) == 0) return;
        if (*reinterpret_cast<const volatile std::uint8_t*>(self + 2u) != 0) return;
    }
    const auto* directory = file_home_directory_005cfd1a();
    if (file_change_directory_005cfd14(directory) == 0) return;
    BackgroundArchivePacket packet;
    auto* bytes = packet.archive;
    *reinterpret_cast<volatile Word*>(bytes) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(bytes + 4u) = 0;
    *reinterpret_cast<volatile Word*>(bytes + 5u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(bytes + 9u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(bytes + 10u) = 1;
    *reinterpret_cast<volatile Word*>(bytes + 11u) = 1;
    for (Word index = 0; index != 0x1000u; ++index)
        *reinterpret_cast<volatile Word*>(bytes + 15u + index * 4u) = 0;
    auto* first = reinterpret_cast<BackgroundArchiveTreeView*>(bytes + 0x400Fu);
    auto* second = reinterpret_cast<BackgroundArchiveTreeView*>(bytes + 0x4023u);
    first->initialize_first_0059d380();
    second->initialize_second_0059d430();
    const Word name = *reinterpret_cast<const volatile Word*>(self + 3u);
    auto* archive = reinterpret_cast<nr::physics::RtsArchiveLifecycle*>(bytes);
    if (archive->open_name_10001b60(reinterpret_cast<const char*>(name), writing ? 1u : 0u) == 1) {
        bool clear = true;
        if (writing) {
            write_objects_0059bc50(archive);
            archive->close_10001cb0();
        } else {
            do {
                packet.object = 0;
            } while (nr::physics::rts_archive_transfer_persistent_10002000(archive, nullptr,
                reinterpret_cast<void**>(const_cast<Word*>(&packet.object))) == 1);
            *reinterpret_cast<volatile std::uint8_t*>(self + 2u) = 1;
            archive->close_10001cb0();
            const Word track = *reinterpret_cast<const volatile Word*>(self + 7u);
            if (track != 0) {
                auto* comparison = reinterpret_cast<BackgroundTrackCompareView*>(track + 8u);
                const auto* configuration = background_configuration_0055a680();
                if (comparison->matches_0056e810(configuration)) {
                    auto* context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
                    if ((network::matching_context_transfer_005c37f0(context, 0xD3, nullptr) & 0xFFu) == 0) {
                        context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
                        clear = network::submit_external_transfer_005c3760(context, 0xD3, 0, nullptr, 0) == 0;
                    }
                }
            }
        }
        if (clear) clear_0059bae0();
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(bytes + 9u) != 0)
        archive->close_10001cb0();
    reinterpret_cast<nr::physics::RtsArchiveHashView*>(bytes + 15u)->free_table_100022f0();
    if (*reinterpret_cast<const volatile Word*>(bytes + 0x402Fu) != 0)
        second->clear_second_0059d3a0();
    *reinterpret_cast<volatile Word*>(bytes + 0x4023u) = 0;
    *reinterpret_cast<volatile Word*>(bytes + 0x402Fu) = 0;
    first->clear_first_0059ceb0();
}

// Main 0059BA20..0059BA3C, 29 bytes. Only phase five updates the archive.
__declspec(noinline) void __thiscall BackgroundStateUpdateView::update_phase_0059ba20() {
    if (game_background_phase_0055a5a0() == 5) update_archive_0059b830();
}
#pragma optimize("", on)

// Main 0059BC50..0059BD25, 214 bytes. The public archive slot becomes the object output.
#pragma optimize("", off)
__declspec(noinline) void __thiscall BackgroundStateUpdateView::write_objects_0059bc50(void*) {
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word self = nr::platform::ptr_to_u32(this);
    const Word track = nr::platform::ptr_to_u32(create_background_track_005bf320());
    auto* archive = reinterpret_cast<void*>(home[0]);
    *reinterpret_cast<volatile Word*>(self + 7u) = track;
    if (track != 0) {
        home[0] = track;
        if (nr::physics::rts_archive_transfer_persistent_10002000(
                archive, nullptr, reinterpret_cast<void**>(const_cast<Word*>(home))) == 0) {
            const Word current = *reinterpret_cast<const volatile Word*>(self + 7u);
            network::snapshot_release_jump_005cff12(reinterpret_cast<PersistentObject*>(current));
            *reinterpret_cast<volatile Word*>(self + 7u) = 0;
            return;
        }
    }
    const Word session = nr::platform::ptr_to_u32(create_background_session_005bf440());
    *reinterpret_cast<volatile Word*>(self + 11u) = session;
    if (session != 0) {
        home[0] = session;
        if (nr::physics::rts_archive_transfer_persistent_10002000(
                archive, nullptr, reinterpret_cast<void**>(const_cast<Word*>(home))) == 0) {
            const Word current = *reinterpret_cast<const volatile Word*>(self + 11u);
            network::snapshot_release_jump_005cff12(reinterpret_cast<PersistentObject*>(current));
            *reinterpret_cast<volatile Word*>(self + 11u) = 0;
            return;
        }
    }
    Word flags = nr::platform::ptr_to_u32(background_persistent_flags_00accfcb);
    for (Word index = 0; index != 48; ++index, flags += 0x2214u) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(flags - 1u) == 0) continue;
        if (*reinterpret_cast<const volatile std::uint8_t*>(flags) == 0) continue;
        auto* car = static_cast<BackgroundCarSnapshotView*>(create_background_car_005bef60());
        if (car == nullptr) return;
        car->copy_car_005bf0c0(index);
        home[0] = nr::platform::ptr_to_u32(car);
        if (nr::physics::rts_archive_transfer_persistent_10002000(
                archive, nullptr, reinterpret_cast<void**>(const_cast<Word*>(home))) == 0) {
            network::snapshot_release_jump_005cff12(reinterpret_cast<PersistentObject*>(car));
            return;
        }
    }
}
#pragma optimize("", on)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/background_state_release.cpp ===
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 0059B7E0..0059B806. Clear the actual slot only after both native calls.
void __cdecl release_background_state_service_0059b7e0() {
    auto* captured = *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0);
    if (captured != nullptr) {
        reinterpret_cast<BackgroundStateReleaseView*>(captured)->release_contents_0059b6d0();
        memory_free_005cfccc(captured);
        *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0) = nullptr;
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
