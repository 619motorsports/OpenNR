#include "core/background_configuration_file.h"
#include <intrin.h>
#include "core/game_background.h"
#include "core/game_server_configuration.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_configure.h"
#include "core/game_server_session_step.h"
#include "core/player_directory.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_update.h"
#include "network/communication.h"
#include "network/recording_playback_reset.h"
#include "network/recording_result_state.h"
#include "network/record_controller_finish.h"
#include "network/session_activation.h"
#include "network/session_transfer_external.h"
#include "physics/rts_piff_read.h"
#include "physics/rts_piff_read_chunk.h"
#include "physics/track_path_file.h"
#include "physics/model_damage_totals.h"

#pragma runtime_checks("", off)

// Main 00544670..005446C8, 89 bytes. Keep foreground home-address and background value packets distinct.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall read_recorded_grid_00544670(void* object, void*, void*) {
    using Word = std::uint32_t;
    auto* const home = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word packet[3];
    if (core::in_background_005f8870()) {
        const Word input = home[0];
        packet[2] = reinterpret_cast<Word>(object);
        packet[1] = input;
        core::request_foreground_action_005f79a0(read_recorded_grid_action_005446d0, packet, packet + 1);
    } else {
        read_recorded_grid_body_005445e0(object, nullptr, packet, const_cast<Word*>(home));
    }
    return *reinterpret_cast<const volatile Word*>(packet);
}
#pragma optimize("", on)
}

// Main 005446D0..005446E4, 21 bytes. Read second home before first, then both payload words.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void __cdecl read_recorded_grid_action_005446d0(void*, void*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word payload = homes[1];
    const Word output = homes[0];
    const Word input = *reinterpret_cast<const volatile Word*>(payload);
    const Word object = *reinterpret_cast<const volatile Word*>(payload + 4u);
    read_recorded_grid_body_005445e0(reinterpret_cast<void*>(object), reinterpret_cast<void*>(output),
        reinterpret_cast<void*>(output), reinterpret_cast<void*>(input));
}
#pragma optimize("", on)
}

// Main 005445E0..00544660, 129 bytes. Reload the original output home after all callbacks.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void __fastcall read_recorded_grid_body_005445e0(void* object, void*, void*, void*) {
    using Word = std::uint32_t;
    auto* const homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* const view = static_cast<RecordedGridView*>(object);
    view->reset_00544240();
    const Word file_cell = homes[1];
    volatile Word header[3];
    const Word file = *reinterpret_cast<const volatile Word*>(file_cell);
    if (nr::physics::rts_piff_peek_1000d4c0(
            const_cast<Word*>(header), const_cast<Word*>(header + 2),
            reinterpret_cast<std::int32_t*>(const_cast<Word*>(header + 1)),
            reinterpret_cast<void*>(file)) != 0 && header[0] == 0x4C505442u) {
        view->clear_00543410();
        const Word current_file = *reinterpret_cast<const volatile Word*>(file_cell);
        if (nr::physics::rts_piff_parse_1000d630(view,
                reinterpret_cast<nr::physics::RtsPiffParseEntry*>(core::background_configuration_view_0074c85c),
                1, reinterpret_cast<void*>(current_file)) != 0) {
            view->recompute_005442c0();
            const Word output = homes[0];
            *reinterpret_cast<volatile Word*>(output) = 1;
            return;
        }
    }
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = 0;
}
#pragma optimize("", on)
}

// Main 00544790, 30 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) std::uint32_t __cdecl read_recorded_grid_chunk_00544790(void*,std::uint32_t,std::uint32_t,std::int32_t,void*) {
 __asm {
 L00544790:
  mov eax, dword ptr [esp + 014h]
 L00544794:
  mov ecx, dword ptr [esp + 010h]
 L00544798:
  mov edx, dword ptr [esp + 0ch]
 L0054479c:
  push eax
 L0054479d:
  mov eax, dword ptr [esp + 0ch]
 L005447a1:
  push ecx
 L005447a2:
  mov ecx, dword ptr [esp + 0ch]
 L005447a6:
  push edx
 L005447a7:
  push eax
 L005447a8:
  call nr2003::network::read_recorded_grid_chunk_body_005446f0
 L005447ad:
  ret
 }
}
}

// Main 005446F0..0054478D, 158 bytes. The four original homes are backend output cells.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall read_recorded_grid_chunk_body_005446f0(
    void* object, void*, std::uint32_t, std::uint32_t, std::int32_t, void*) {
    using Word = std::uint32_t;
    auto* const homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* const file = reinterpret_cast<void*>(homes[3]);
    const Word self = reinterpret_cast<Word>(object);
    const Word row_bytes = *reinterpret_cast<const volatile Word*>(self + 4u) << 2;
    if (nr::physics::rts_piff_header_1000d530(
            const_cast<Word*>(homes), const_cast<Word*>(homes + 1),
            reinterpret_cast<std::int32_t*>(const_cast<Word*>(homes + 2)), file) == 0)
        return 0;
    if (nr::physics::rts_file_read_int32_10006780(file, const_cast<Word*>(homes + 3)) == 0)
        return 0;
    const Word payload = homes[2];
    const Word index = homes[3];
    const Word count = *reinterpret_cast<const volatile Word*>(self);
    const Word remaining = payload - 4u;
    homes[2] = remaining;
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count)) return 0;
    const Word bytes = static_cast<std::int32_t>(remaining) < static_cast<std::int32_t>(row_bytes)
        ? remaining : row_bytes;
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 4u);
    const Word base = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word destination = base + 4u * (stride * index);
    if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile*>(file),
            reinterpret_cast<void*>(destination), bytes) == 0) return 0;
    const Word unread = homes[2];
    if (static_cast<std::int32_t>(unread) > static_cast<std::int32_t>(row_bytes) &&
        nr::physics::rts_file_seek_current_10006800(file,
            static_cast<std::int32_t>(unread - row_bytes)) == 0) return 0;
    return 1;
}
#pragma optimize("", on)
}

#pragma runtime_checks("", restore)
