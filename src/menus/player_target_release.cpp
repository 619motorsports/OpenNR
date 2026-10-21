#include "player_target_reset.h"
#include "core/game_server_track_providers.h"
#include "core/background_state_release.h"

namespace nr2003::core {

// NR2003.exe 00458970..0045898B.
void __fastcall reset_player_target_bank_00458970(std::uint8_t* bank) {
    if (server_packet_field<std::uint8_t>(bank, 4)) save_player_target_bank_004589f0(bank);
    release_player_targets_00458a70(bank);
    server_packet_field<std::uint8_t>(bank, 5) = 0;
}

// NR2003.exe 00459630..00459646. Known callers consume only AL.
__declspec(noinline) std::uint8_t __fastcall player_target_class_valid_00459630(
    std::uint8_t*, void*, std::int32_t index) {
    return index >= 0 && index < 4;
}

// NR2003.exe 00459600..00459621.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::int32_t __fastcall player_target_class_count_00459600(std::uint8_t*) {
    // The native predicate accepts all four fixed indices and reads no state.
    return 4;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// NR2003.exe 00458AE0..00458B10.
void __fastcall release_player_target_rows_00458ae0(std::uint8_t* bank) {
    auto remaining = static_cast<std::uint32_t>(reinterpret_cast<TrackTargetBank*>(bank)->count_00459060());
    const auto last = remaining - 1u;
    if (static_cast<std::int32_t>(last) < 0) return;
    auto* slot = reinterpret_cast<std::uint8_t* volatile*>(bank + 0x55u + last * 4u);
    do {
        auto* row = *slot;
        if (row) {
            memory_free_005cfccc(row);
            *slot = nullptr;
        }
        --slot;
    } while (--remaining);
}

// NR2003.exe 00458F70..00459059.
void __fastcall release_player_target_resources_00458f70(std::uint8_t* bank) {
    auto remaining = static_cast<std::uint32_t>(reinterpret_cast<TrackTargetBank*>(bank)->count_00459060());
    const auto last = remaining - 1u;
    if (static_cast<std::int32_t>(last) < 0) return;
    auto* slot = reinterpret_cast<std::uint8_t* volatile*>(bank + 0x55u + last * 4u);
    auto release = [](std::uint8_t* row, std::uint32_t offset) {
        auto* resource = server_packet_field<std::uint8_t*>(row, offset);
        if (resource) {
            auto** table = server_packet_field<void**>(resource, 0);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[0])(resource, 1);
        }
        server_packet_field<std::uint8_t*>(row, offset) = nullptr;
    };
    do {
        if (*slot) {
            std::uint32_t group = 4;
            do {
                auto classes = static_cast<std::uint32_t>(player_target_class_count_00459600(bank));
                const auto last_class = classes - 1u;
                if (static_cast<std::int32_t>(last_class) >= 0) {
                    auto* pair = *slot + 0x120u + (group + last_class) * 0xFCu;
                    do {
                        for (std::uint32_t component = 0; component < 3; ++component) {
                            release(pair, 4);
                            release(pair, 0);
                            pair -= 0x54;
                        }
                    } while (--classes);
                }
                group -= 4u;
            } while (static_cast<std::int32_t>(group) >= 0);
            auto* row = *slot;
            release(row, 0x50);
            release(row, 0x28);
            release(row, 0);
        }
        --slot;
    } while (--remaining);
}
}
