#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "core/background_configuration_file.h"
#include <intrin.h>
#include <cstddef>
#include "runtime/rts.h"

__declspec(dllimport) success __cdecl fileOpenRead(PapyFile**, const char*);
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

// Main 005BC0F0..005BC191, 162 bytes. The size output is the original public input home.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl prepare_background_transfer_005bc0f0(void*) {
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word input = home[0];
    const auto kind = *reinterpret_cast<const volatile std::uint8_t*>(input + 0x100u);
    const Word prepared = kind != 0
        ? prepare_named_background_file_0059c7d0(reinterpret_cast<const char*>(input))
        : prepare_named_background_replay_0059c820(reinterpret_cast<const char*>(input));
    const Word refreshed = refresh_background_driver_records_0059ce80();
    if (prepared != 1) return refreshed;
    auto* context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
    const Word mode = nr2003::network::context_mode_005c2d20(context);
    void* volatile payload;
    auto* size_output = const_cast<Word*>(home);
    Word code;
    if (mode == 1) {
        publish_local_background_header_0059cdd0(const_cast<void**>(&payload), size_output);
        code = 11;
    } else {
        publish_remote_background_payload_0059ce40(const_cast<void**>(&payload), size_output);
        code = 12;
    }
    const auto data = payload;
    const Word size = home[0];
    auto* current = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
    return nr2003::network::submit_external_transfer_005c3760(current, code, size, data, 0);
}
#pragma optimize("", on)
}

namespace nr2003::core {
struct NamedBackgroundRead {
    std::uint32_t status;
    char directory[64];
    char filename[64];
    void* configuration;
};
NR_ASSERT_LAYOUT_32((sizeof(NamedBackgroundRead) == 136 && offsetof(NamedBackgroundRead, directory) == 4
    && offsetof(NamedBackgroundRead, filename) == 68 && offsetof(NamedBackgroundRead, configuration) == 132), "");

// Main 0059C7D0..0059C81A, 75 bytes. Keep the status and request fields adjacent.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl prepare_named_background_file_0059c7d0(const char*) {
    auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto* path = reinterpret_cast<const char*>(homes[0]);
    NamedBackgroundRead packet;
    build_background_file_names_0059c990(packet.directory, packet.filename, 64, 64, path);
    packet.configuration = background_configuration_view_00da38a8;
    request_foreground_action_005f79a0(read_background_file_action_0059c630, &packet.status, packet.directory);
    return *reinterpret_cast<const volatile std::uint32_t*>(&packet.status);
}
#pragma optimize("", on)

// Main 0059C820..0059C86A, 75 bytes. The callback receives the original two-name packet.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl prepare_named_background_replay_0059c820(const char*) {
    auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto* path = reinterpret_cast<const char*>(homes[0]);
    NamedBackgroundRead packet;
    build_background_replay_names_0059ca90(packet.directory, packet.filename, 64, 64, path);
    packet.configuration = background_configuration_view_00da38a8;
    request_foreground_action_005f79a0(read_background_file_action_0059c630, &packet.status, packet.directory);
    return *reinterpret_cast<const volatile std::uint32_t*>(&packet.status);
}
#pragma optimize("", on)

// Main 0059C630..0059C7C7, 408 bytes. A failed final close takes the second close path.
#pragma optimize("", off)
__declspec(noinline) void __cdecl read_background_file_action_0059c630(void*, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word status = 0;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0) {
        const Word packet = homes[1];
        if (file_change_directory_005cfd14(reinterpret_cast<const char*>(packet)) != 0
                && file_change_directory_005cfd14(reinterpret_cast<const char*>(background_configuration_view_00751380)) != 0) {
            ::PapyFile* volatile file;
            if (fileOpenRead(const_cast<::PapyFile**>(&file), reinterpret_cast<const char*>(packet + 64u)) != 0) {
                bool okay = read_background_header_0059cbc0(background_configuration_view_00da386c, file) != 0;
                if (okay) okay = read_weekend_configuration_0056e700(background_configuration_view_00da9ae8, file) != 0;
                if (okay) okay = read_background_driver_list_00575050(
                    reinterpret_cast<Word*>(background_configuration_view_00da9ae4),
                    background_configuration_view_00da9b95, 0x3318u, file) != 0;
                if (okay) {
                    const Word drivers = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae4);
                    const auto current_file = file;
                    const Word players = nr::platform::ptr_to_u32(background_configuration_view_00da9b95) + drivers * 175u;
                    okay = read_background_player_records_0059cc60(reinterpret_cast<void*>(players),
                        9, background_configuration_view_00da386c, current_file) != 0;
                }
                if (okay) {
                    const Word optional = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da3898);
                    const Word count = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da3894);
                    const auto current_file = file;
                    okay = read_background_opponent_names_0048d890(current_file,
                        static_cast<std::int32_t>(count), optional != 0 ? 1u : 0u) != 0;
                }
                if (okay) {
                    const auto current_file = file;
                    const Word output = *reinterpret_cast<const volatile Word*>(packet + 128u);
                    okay = read_background_result_records_0059cd30(reinterpret_cast<void*>(output),
                        9, background_configuration_view_00da386c, current_file) != 0;
                }
                if (okay) {
                    const Word flags = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9b34);
                    const Word opponents = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da3898);
                    *reinterpret_cast<volatile Word*>(background_configuration_view_00da9ae0) = opponents;
                    *reinterpret_cast<volatile Word*>(background_configuration_view_00da9b34) = flags | 0x800u;
                    const Word configuration = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da3890);
                    *reinterpret_cast<volatile Word*>(background_configuration_view_00da9ad8) = configuration;
                    const Word players = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da3894);
                    *reinterpret_cast<volatile Word*>(background_configuration_view_00da9adc) = players;
                    const Word output = *reinterpret_cast<const volatile Word*>(packet + 128u);
                    *reinterpret_cast<volatile Word*>(output) = players;
                    if (file_close_005cfd08(reinterpret_cast<nr2003::core::PapyFile*>(file)) != 0) status = 1;
                }
                if (status == 0) file_close_005cfd08(reinterpret_cast<nr2003::core::PapyFile*>(file));
            }
        }
    }
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = status;
}
#pragma optimize("", on)
}

namespace nr2003::core {
namespace {
using Word = std::uint32_t;
#pragma optimize("", off)
__declspec(noinline) Word terminated_name_bytes(Word source) {
    Word remaining = 0xFFFFFFFFu;
    do {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source);
        ++source;
        --remaining;
        if (value == 0) break;
    } while (remaining != 0);
    return 0xFFFFFFFFu - remaining;
}

__declspec(noinline) void copy_terminated_name(Word destination, Word source) {
    std::uint8_t value;
    do {
        value = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
        ++source;
        ++destination;
    } while (value != 0);
}

__declspec(noinline) void copy_counted_name(Word destination, Word source, Word size) {
    Word words = size >> 2u;
    while (words != 0) {
        const Word value = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = value;
        source += 4u;
        destination += 4u;
        --words;
    }
    Word bytes = size & 3u;
    while (bytes != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
        ++source;
        ++destination;
        --bytes;
    }
}

__declspec(noinline) void build_background_names(const volatile Word* homes,
        Word prefix, Word separator, Word extension, Word terminator) {
    const Word directory = homes[0];
    const Word filename = homes[1];
    *reinterpret_cast<volatile std::uint8_t*>(directory) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(filename) = 0;
    const Word profile = nr::platform::ptr_to_u32(player_profile_name_jump_00411960());
    if (profile != 0) {
        const Word required = terminated_name_bytes(profile) + 7u;
        const Word capacity = homes[2] - 1u;
        if (static_cast<std::int32_t>(required) < static_cast<std::int32_t>(capacity)) {
            copy_terminated_name(directory, prefix);
            const Word source_size = terminated_name_bytes(profile);
            const Word end = directory + terminated_name_bytes(directory) - 1u;
            copy_counted_name(end, profile, source_size);
        }
    }
    const Word path = homes[4];
    const Word required = terminated_name_bytes(path) + 4u;
    const Word capacity = homes[3];
    if (static_cast<std::int32_t>(required) < static_cast<std::int32_t>(capacity)) {
        copy_terminated_name(filename, path);
        const Word separator_at = filename + terminated_name_bytes(filename) - 1u;
        const auto value = *reinterpret_cast<const volatile std::uint16_t*>(separator);
        *reinterpret_cast<volatile std::uint16_t*>(separator_at) = value;
        const Word category = nr::platform::ptr_to_u32(series_category_name_0056c0f0(-1));
        const Word source_size = terminated_name_bytes(category);
        const Word category_at = filename + terminated_name_bytes(filename) - 1u;
        copy_counted_name(category_at, category, source_size);
        const Word extension_at = filename + terminated_name_bytes(filename) - 1u;
        const Word suffix = *reinterpret_cast<const volatile Word*>(extension);
        *reinterpret_cast<volatile Word*>(extension_at) = suffix;
        const auto tail = *reinterpret_cast<const volatile std::uint8_t*>(terminator);
        *reinterpret_cast<volatile std::uint8_t*>(extension_at + 4u) = tail;
    }
}
#pragma optimize("", on)
}
}

// Main 0059C990, 250 bytes. Keep signed capacity gates and the native copy widths.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) void __cdecl build_background_file_names_0059c990(char*, char*, std::int32_t, std::int32_t, const char*) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    build_background_names(homes, nr::platform::ptr_to_u32(background_configuration_view_0075138c),
        nr::platform::ptr_to_u32(background_configuration_view_00751396),
        nr::platform::ptr_to_u32(background_configuration_view_00751398),
        nr::platform::ptr_to_u32(background_configuration_view_0075139c));
}
#pragma optimize("", on)
}

// Main 0059CA90, 250 bytes. Keep signed capacity gates and the native copy widths.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) void __cdecl build_background_replay_names_0059ca90(char*, char*, std::int32_t, std::int32_t, const char*) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    build_background_names(homes, nr::platform::ptr_to_u32(background_configuration_view_007513a0),
        nr::platform::ptr_to_u32(background_configuration_view_007513aa),
        nr::platform::ptr_to_u32(background_configuration_view_007513ac),
        nr::platform::ptr_to_u32(background_configuration_view_007513b0));
}
#pragma optimize("", on)
}

// Main 0059CBC0..0059CBE1, 34 bytes. Read file before destination.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_background_header_0059cbc0(void*, void*) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto file = reinterpret_cast<void*>(homes[1]);
    const auto output = reinterpret_cast<void*>(homes[0]);
    return nr::physics::rts_piff_read_chunk_1000d580(output, 0x5356474D, 0, 0x30, file) != 0;
}
#pragma optimize("", on)
}

// Main 0059CC60..0059CCD4, 117 bytes. Keep late file, count, and optional-record reads.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_background_player_records_0059cc60(
    void*, std::int32_t, void*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto* header = reinterpret_cast<const volatile Word*>(homes[2]);
    Word index = 0;
    Word count = header[10];
    if (static_cast<std::int32_t>(count) > 0) {
        Word record = homes[0];
        const auto limit = static_cast<std::int32_t>(homes[1]);
        do {
            if (static_cast<std::int32_t>(index) >= limit) break;
            const auto file = reinterpret_cast<void*>(homes[3]);
            if (read_player_result_record_00595190(reinterpret_cast<void*>(record), file) == 0) return 0;
            count = header[10];
            ++index;
            record += 0x208;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    if (header[11] != 0) {
        const auto file = reinterpret_cast<void*>(homes[3]);
        const Word records = homes[0];
        if (read_player_result_record_00595190(reinterpret_cast<void*>(records + index * 0x208), file) == 0) return 0;
    }
    return 1;
}
#pragma optimize("", on)
}

// Main 0059CD30..0059CD7C, 77 bytes. Capture the file once and reread the public limit each iteration.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_background_result_records_0059cd30(void*, std::int32_t, void*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word header = homes[2];
    Word count = *reinterpret_cast<const volatile Word*>(header + 40u);
    Word index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        Word record = homes[0] + 4u;
        const Word file = homes[3];
        do {
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(homes[1])) break;
            if (nr2003::network::read_recorded_grid_00544670(reinterpret_cast<void*>(record), nullptr,
                    reinterpret_cast<void*>(file)) == 0) return 0;
            count = *reinterpret_cast<const volatile Word*>(header + 40u);
            ++index;
            record += 0x1054u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return 1;
}
#pragma optimize("", on)
}

// Main 0059CE80..0059CEAD, 46 bytes. Reload the live count after each driver callback.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl refresh_background_driver_records_0059ce80() {
    using Word = std::uint32_t;
    Word count = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae4);
    Word index = 0;
    Word record = nr::platform::ptr_to_u32(background_configuration_view_00da9b95);
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            refresh_background_driver_00574020(reinterpret_cast<void*>(record));
            count = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae4);
            ++index;
            record += 175u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return count;
}
#pragma optimize("", on)
}

// Main 0056E700..0056E77D, 126 bytes. Peek overwrites the original file home with the chunk tag.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_weekend_configuration_0056e700(void*, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    volatile Word version;
    volatile std::int32_t size;
    const Word file = homes[1];
    if (nr::physics::rts_piff_peek_1000d4c0(const_cast<Word*>(homes + 1),
            const_cast<Word*>(&version), const_cast<std::int32_t*>(&size), reinterpret_cast<void*>(file)) != 1) return 0;
    if (homes[1] != 0x574b4e46u || version != 0 || size != 173) return 0;
    const Word output = homes[0];
    *reinterpret_cast<volatile std::uint8_t*>(output + 171u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(output + 172u) = 1;
    return nr::physics::rts_piff_read_chunk_1000d580(reinterpret_cast<void*>(output),
        0x574b4e46u, 0, 173, reinterpret_cast<void*>(file)) != 0;
}
#pragma optimize("", on)
}

// Main 00575050..005750C8, 121 bytes. The second public home carries the final status.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_background_driver_list_00575050(
        std::uint32_t*, void*, std::uint32_t, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word destination = homes[1];
    const Word capacity = homes[2];
    const Word file = homes[3];
    Word packet[4];
    packet[0] = 0;
    packet[1] = destination;
    packet[2] = capacity;
    packet[3] = file;
    auto* status = const_cast<Word*>(homes + 1);
    if (in_background_005f8870()) {
        request_foreground_action_005f79a0(read_background_driver_action_005750d0, status, packet);
    } else {
        read_background_driver_action_005750d0(status, packet);
    }
    const Word output = homes[0];
    const Word count = packet[0];
    *reinterpret_cast<volatile Word*>(output) = count;
    return homes[1];
}
#pragma optimize("", on)
}

// Main 005750D0..00575136, 103 bytes. Peek writes the tag into the actual second home.
namespace nr2003::core {
static nr::physics::RtsPiffParseEntry driver_parse_table_0074f620[1]{
    {0x44524E54u, read_background_driver_chunk_00575140}
};
#pragma optimize("", off)
__declspec(noinline) void __cdecl read_background_driver_action_005750d0(void*, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word packet = homes[1];
    const Word file = *reinterpret_cast<const volatile Word*>(packet + 12u);
    Word temporary[2];
    const Word peeked = nr::physics::rts_piff_peek_1000d4c0(
        const_cast<Word*>(homes + 1), temporary + 1,
        reinterpret_cast<std::int32_t*>(temporary), reinterpret_cast<void*>(file));
    Word status = 0;
    if (peeked != 0 && homes[1] == 0x44524C53u) {
        const Word current_file = *reinterpret_cast<const volatile Word*>(packet + 12u);
        status = nr::physics::rts_piff_parse_1000d630(reinterpret_cast<void*>(packet),
            driver_parse_table_0074f620,
            1, reinterpret_cast<void*>(current_file)) != 0 ? 1u : 0u;
    }
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = status;
}
#pragma optimize("", on)
}

// Main 00575140..00575207, 200 bytes. Preserve public header outputs and the 175-byte copy widths.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_background_driver_chunk_00575140(
        void*, std::uint32_t, std::uint32_t, std::int32_t, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word file = homes[4];
    const Word header = nr::physics::rts_piff_header_1000d530(
        const_cast<Word*>(homes + 1), const_cast<Word*>(homes + 2),
        reinterpret_cast<std::int32_t*>(const_cast<Word*>(homes + 3)), reinterpret_cast<void*>(file));
    if (header == 0 || homes[1] != 0x44524E54u || homes[3] != 175u) return 0;
    alignas(4) std::uint8_t record[175];
    if (file_read_exact_005cfdb6(reinterpret_cast<PapyFile*>(file), record, 175u) == 0) return 0;
    const Word index = *reinterpret_cast<const volatile Word*>(record + 168u);
    if (static_cast<std::int32_t>(index) < 0 || static_cast<std::int32_t>(index) >= 48) return 0;
    const Word packet = homes[0];
    const Word count = *reinterpret_cast<const volatile Word*>(packet);
    const Word capacity = *reinterpret_cast<const volatile Word*>(packet + 8u);
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) return 0;
    const Word base = *reinterpret_cast<const volatile Word*>(packet + 4u);
    const Word output = base + count * 175u;
    for (Word i = 0; i != 43u; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(record + i * 4u);
        *reinterpret_cast<volatile Word*>(output + i * 4u) = value;
    }
    const auto tail = *reinterpret_cast<const volatile std::uint16_t*>(record + 172u);
    *reinterpret_cast<volatile std::uint16_t*>(output + 172u) = tail;
    const auto last = *reinterpret_cast<const volatile std::uint8_t*>(record + 174u);
    *reinterpret_cast<volatile std::uint8_t*>(output + 174u) = last;
    const Word current_count = *reinterpret_cast<const volatile Word*>(packet);
    *reinterpret_cast<volatile Word*>(packet) = current_count + 1u;
    return 1;
}
#pragma optimize("", on)
}

// Main 0048D890..0048D89C, 13 bytes. Forward the original public argument slots.
namespace nr2003::core {
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __cdecl read_background_opponent_names_0048d890(
        void* file, std::int32_t count, std::uint32_t optional) {
    auto* home = static_cast<volatile std::uint32_t*>(&optional);
    const auto flag = *home;
    *home = flag;
    return read_opponent_names_0048d900(file, count, optional);
}
#pragma optimize("", on)
}

// Main 0048D900..0048D95A, 91 bytes. Read the optional flag byte after all counted records.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_opponent_names_0048d900(void*, std::int32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = homes[1];
    const Word file = homes[0];
    Word index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        Word record = nr::platform::ptr_to_u32(background_configuration_view_008cacc0);
        do {
            if (read_player_result_record_00595190(reinterpret_cast<void*>(record), reinterpret_cast<void*>(file)) == 0) return 0;
            ++index;
            record += 0x209u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    const auto optional = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    if (optional != 0 && read_player_result_record_00595190(background_configuration_view_008ca6b8,
            reinterpret_cast<void*>(file)) == 0) return 0;
    return 1;
}
#pragma optimize("", on)
}

// Main 00574020..005742D3, 692 bytes. The public input home becomes the phase word.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) void __cdecl refresh_background_driver_00574020(void*) {
    using Word = std::uint32_t;
    using Refresh = void (__thiscall*)(void*);
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word record = home[0];
    const Word initial_index = *reinterpret_cast<const volatile Word*>(record + 168u);
    home[0] = static_cast<Word>(game_background_phase_0055a5a0());
    const Word request = static_cast<Word>(game_background_request_0055a5c0());
    const Word client = nr::platform::ptr_to_u32(nr2003::network::client_model_records_00c72730) + initial_index * 206u;
    bool matched = false;
    if (*reinterpret_cast<const volatile std::uint8_t*>(client) != 0) {
        const Word cached = *reinterpret_cast<const volatile Word*>(client + 171u);
        const Word incoming = *reinterpret_cast<const volatile Word*>(record + 164u);
        matched = cached == incoming;
    }
    if (matched) {
        const Word cached_first = *reinterpret_cast<const volatile Word*>(client + 151u);
        const Word incoming_first = *reinterpret_cast<const volatile Word*>(record + 144u);
        bool changed = cached_first != incoming_first;
        if (!changed) {
            const Word cached_second = *reinterpret_cast<const volatile Word*>(client + 155u);
            const Word incoming_second = *reinterpret_cast<const volatile Word*>(record + 148u);
            changed = cached_second != incoming_second;
        }
        if (!changed) {
            const Word cached_third = *reinterpret_cast<const volatile Word*>(client + 163u);
            const Word incoming_third = *reinterpret_cast<const volatile Word*>(record + 156u);
            changed = cached_third != incoming_third;
        }
        if (changed) {
            const Word flag = *reinterpret_cast<const volatile Word*>(record + 148u);
            *reinterpret_cast<volatile std::uint8_t*>(client + 2u) = 1;
            *reinterpret_cast<volatile std::uint8_t*>(client + 3u) = flag != 0;
            *reinterpret_cast<volatile std::uint8_t*>(client + 4u) = 0;
            *reinterpret_cast<volatile std::uint8_t*>(client + 5u) = 0;
        }
    }
    for (Word index = 0; index != 43; ++index) {
        const Word value = *reinterpret_cast<const volatile Word*>(record + index * 4u);
        *reinterpret_cast<volatile Word*>(client + 7u + index * 4u) = value;
    }
    const auto tail_word = *reinterpret_cast<const volatile std::uint16_t*>(record + 172u);
    *reinterpret_cast<volatile std::uint16_t*>(client + 179u) = tail_word;
    const auto tail_byte = *reinterpret_cast<const volatile std::uint8_t*>(record + 174u);
    *reinterpret_cast<volatile std::uint8_t*>(client + 181u) = tail_byte;
    const Word lookup_index = *reinterpret_cast<const volatile Word*>(record + 168u);
    const Word model = nr::platform::ptr_to_u32(server_model_interface_00562f70(lookup_index));
    const Word phase = home[0];
    const auto enabled = *reinterpret_cast<const volatile std::uint8_t*>(record + 172u);
    *reinterpret_cast<volatile std::uint8_t*>(model + 1435u) = enabled;
    bool copy = false;
    if (matched) {
        if (static_cast<std::int32_t>(phase) > 1) {
            const Word index = *reinterpret_cast<const volatile Word*>(record + 168u);
            const Word selected = static_cast<Word>(selected_server_model_0055ab00());
            if (!(index == selected && (phase == 4 || phase == 5) && request == 3)) {
                const Word current = nr::platform::ptr_to_u32(server_model_interface_00562f70(index));
                const Word table = *reinterpret_cast<const volatile Word*>(current);
                const Word callback = *reinterpret_cast<const volatile Word*>(table);
                reinterpret_cast<Refresh>(callback)(reinterpret_cast<void*>(current));
                const Word recorded_index = *reinterpret_cast<const volatile Word*>(record + 168u);
                const Word recorded = nr::platform::ptr_to_u32(nr2003::network::recorded_model_at_005aa360(recorded_index));
                const Word recorded_table = *reinterpret_cast<const volatile Word*>(recorded);
                const Word recorded_callback = *reinterpret_cast<const volatile Word*>(recorded_table);
                reinterpret_cast<Refresh>(recorded_callback)(reinterpret_cast<void*>(recorded));
                const auto* context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
                copy = nr2003::network::context_mode_005c2d20(context) != 1;
            }
        }
    } else {
        if (static_cast<std::int32_t>(phase) > 1) {
            const Word index = *reinterpret_cast<const volatile Word*>(record + 168u);
            nr2003::network::reset_client_model_005631c0(index);
        }
        const Word index = *reinterpret_cast<const volatile Word*>(record + 168u);
        nr2003::network::reset_recorded_model_005aa3c0(index);
        const Word flag = *reinterpret_cast<const volatile Word*>(record + 148u);
        *reinterpret_cast<volatile std::uint8_t*>(client + 3u) = flag != 0;
        *reinterpret_cast<volatile std::uint8_t*>(client + 2u) = 1;
        *reinterpret_cast<volatile std::uint8_t*>(client + 4u) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(client + 5u) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(client) = 1;
        *reinterpret_cast<volatile std::uint8_t*>(client + 1u) = 1;
        if (static_cast<std::int32_t>(phase) > 1) {
            const Word current_index = *reinterpret_cast<const volatile Word*>(record + 168u);
            const Word current = nr::platform::ptr_to_u32(server_model_interface_00562f70(current_index));
            const Word table = *reinterpret_cast<const volatile Word*>(current);
            const Word callback = *reinterpret_cast<const volatile Word*>(table);
            reinterpret_cast<Refresh>(callback)(reinterpret_cast<void*>(current));
        }
        const Word recorded_index = *reinterpret_cast<const volatile Word*>(record + 168u);
        const Word recorded = nr::platform::ptr_to_u32(nr2003::network::recorded_model_at_005aa360(recorded_index));
        const Word recorded_table = *reinterpret_cast<const volatile Word*>(recorded);
        const Word recorded_callback = *reinterpret_cast<const volatile Word*>(recorded_table);
        reinterpret_cast<Refresh>(recorded_callback)(reinterpret_cast<void*>(recorded));
        const auto* valid_context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
        if (nr2003::network::valid_context_005c2cf0(valid_context)) {
            const auto* state_context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
            if (nr2003::network::context_state_005c2d40(state_context) == 2) {
                const auto* mode_context = *reinterpret_cast<std::uint8_t* volatile*>(&game_background_context_00c08194);
                copy = nr2003::network::context_mode_005c2d20(mode_context) != 1;
            }
        }
    }
    if (copy) {
        const Word before_lookup = *reinterpret_cast<const volatile Word*>(record + 168u);
        const Word current = nr::platform::ptr_to_u32(server_model_interface_00562f70(before_lookup));
        const Word after_lookup = *reinterpret_cast<const volatile Word*>(record + 168u);
        const Word auxiliary = nr::platform::ptr_to_u32(background_configuration_view_00c08874) + after_lookup * 812u;
        copy_session_model_00433cb0(after_lookup, reinterpret_cast<void*>(current + 1422u), reinterpret_cast<void*>(auxiliary));
    }
    *reinterpret_cast<volatile std::uint8_t*>(client + 6u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(nr2003::network::client_view_first_flag_00c74dd0) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(nr2003::network::client_view_second_flag_00c74e00) = 1;
}
#pragma optimize("", on)
}

// Main 00595190..005951B4, 37 bytes. Retain the complete nonzero status test.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl read_player_result_record_00595190(void*, void*) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto file = reinterpret_cast<void*>(homes[1]);
    const auto output = reinterpret_cast<void*>(homes[0]);
    return nr::physics::rts_piff_read_chunk_1000d580(output, 0x52455320, 0, 0x208, file) != 0;
}
#pragma optimize("", on)
}

#pragma runtime_checks("", restore)
