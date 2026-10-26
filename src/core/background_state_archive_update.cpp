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
static_assert(offsetof(BackgroundArchivePacket, archive) == 4
    && sizeof(BackgroundArchivePacket) == 0x403B);
}

// Main 0059B830..0059BA1A, 491 bytes. Keep the pending object adjacent to the archive.
#pragma optimize("", off)
__declspec(noinline) void __thiscall BackgroundStateUpdateView::update_archive_0059b830() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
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
    const Word self = reinterpret_cast<Word>(this);
    const Word track = reinterpret_cast<Word>(create_background_track_005bf320());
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
    const Word session = reinterpret_cast<Word>(create_background_session_005bf440());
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
    Word flags = reinterpret_cast<Word>(background_persistent_flags_00accfcb);
    for (Word index = 0; index != 48; ++index, flags += 0x2214u) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(flags - 1u) == 0) continue;
        if (*reinterpret_cast<const volatile std::uint8_t*>(flags) == 0) continue;
        auto* car = static_cast<BackgroundCarSnapshotView*>(create_background_car_005bef60());
        if (car == nullptr) return;
        car->copy_car_005bf0c0(index);
        home[0] = reinterpret_cast<Word>(car);
        if (nr::physics::rts_archive_transfer_persistent_10002000(
                archive, nullptr, reinterpret_cast<void**>(const_cast<Word*>(home))) == 0) {
            network::snapshot_release_jump_005cff12(reinterpret_cast<PersistentObject*>(car));
            return;
        }
    }
}
#pragma optimize("", on)

}
