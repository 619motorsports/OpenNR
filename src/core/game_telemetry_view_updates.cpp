#include "../platform/msvc_alias.h"
#include "game_background.h"

#include <cstddef>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/main_model_render_selection.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
bool __cdecl primary_voice_connected_005b0050();
bool __cdecl telemetry_field_enabled_005b0410(std::int32_t);
bool __cdecl publish_telemetry_record_005b0490(std::uint8_t, std::int32_t, const void*, bool);

// Server 00722544/3C/34/2C: writable stock formats shared with chat decode.
char car_number_format_00722544[4] = "%3d";
char car_number_format_0072253c[7] = "  %01d";
char car_number_format_00722534[6] = " %02d";
char car_number_format_0072252c[5] = "%03d";
#else
#include "crt_formatted_output.h"
#include "game_server_session_transition.h"
#include "network/session_activation.h"
#include "network/session_chat.h"

namespace nr2003::core {
bool __cdecl primary_voice_connected_005b0540();
bool __cdecl telemetry_field_enabled_005b0900(std::int32_t);
bool __cdecl publish_telemetry_record_005b0980(std::uint8_t, std::int32_t, const void*, bool);
#endif

namespace {
using core::background_detail::background_field;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* rows = server_zero_state_00760000 + (0x00c717a0 - 0x00760000);
constexpr auto* dirty_flag = server_zero_state_00760000 + (0x00c73e70 - 0x00760000);
constexpr auto voice_connected = primary_voice_connected_005b0050;
constexpr auto field_enabled = telemetry_field_enabled_005b0410;
constexpr auto publish_record = publish_telemetry_record_005b0490;
constexpr auto lookup_model = model_render_record_00562a80;
constexpr auto format_text = format_006c4a91;
constexpr const char* number_formats[]{car_number_format_00722544,
    car_number_format_0072253c, car_number_format_00722534,
    car_number_format_0072252c};
constexpr char single_name_format[] = "%s";
#else
constexpr auto* rows = network::client_model_records_00c72730;
constexpr auto* dirty_flag = network::client_view_second_flag_00c74e00;
constexpr auto voice_connected = primary_voice_connected_005b0540;
constexpr auto field_enabled = telemetry_field_enabled_005b0900;
constexpr auto publish_record = publish_telemetry_record_005b0980;
constexpr auto lookup_model = server_model_interface_00562f70;
constexpr auto format_text = format_006c4f81;
constexpr const char* number_formats[]{network::client_timestamp_format_00723544,
    network::client_timestamp_format_0072353c, network::client_timestamp_format_00723534,
    network::client_timestamp_format_0072352c};
constexpr auto* single_name_format = game_server_name_format_00722324;
#endif

constexpr std::uint8_t view_field = 0x85;
constexpr std::uint8_t removal_field = 0x86;

struct ViewRecord {
    std::uint32_t flags;
    std::int32_t slot;
    std::uint32_t model_value;
    char car_number[4];
    char name[64];
    char secondary_text[32];
};
NR_ASSERT_LAYOUT_32((offsetof(ViewRecord, car_number) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRecord, name) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRecord, secondary_text) == 0x50), "");
NR_ASSERT_LAYOUT_32((sizeof(ViewRecord) == 0x70), "");

#pragma pack(push, 1)
struct PackedWord { std::uint32_t value; };
#pragma pack(pop)

std::uint32_t read_word(std::uint8_t* base, unsigned offset) {
    return background_field<PackedWord>(base, offset).value;
}

template<std::size_t N>
void copy_record_text(char (&output)[N], const char* input) {
    std::strncpy(output, input, N - 1);
    output[N - 1] = '\0';
}

bool publish_view(std::uint8_t* row, std::int32_t slot) {
    // Both binaries reload the model index after the 0x85 subscription check.
    auto* const model = static_cast<std::uint8_t*>(lookup_model(read_word(row, 0xaf)));
    const auto row_bits = background_field<std::uint8_t>(row, 0xb5);
    const auto model_state = read_word(model, 0x596);
    const auto row_state = background_field<std::uint8_t>(row, 0xb3);

    ViewRecord record;
    record.flags = ((row_bits & 3u) << 2) | (row_state ? 2u : 0u) | (model_state == 0 ? 1u : 0u);
    record.slot = slot;
    record.model_value = read_word(model, 0x592);

    const auto encoded_number = read_word(row, 0xa3);
    char number[6]; // The format may exceed three characters; only three are sent.
    if (encoded_number < 4000u)
        format_text(number, number_formats[encoded_number / 1000u], static_cast<int>(encoded_number % 1000u));
    else
        number[0] = '\0';
    copy_record_text(record.car_number, number);

    const auto* const first = reinterpret_cast<const char*>(row + 0x07);
    const auto* const last = reinterpret_cast<const char*>(row + 0x17);
    const auto* const alternate = reinterpret_cast<const char*>(row + 0x2b);
    char name[256];
    if (*alternate)
        format_text(name, single_name_format, alternate);
    else if (*first)
        format_text(name, "%s %s", first, last); // Main 0074F628 / Server 0074E690.
    else
        format_text(name, single_name_format, last);
    copy_record_text(record.name, name);
    copy_record_text(record.secondary_text, reinterpret_cast<const char*>(row + 0x77));
    return publish_record(view_field, sizeof(record), &record, true);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl update_game_background_views_00573f00() {
#else
void __cdecl update_game_background_views_005743f0() {
#endif
    auto& dirty = background_field<std::uint8_t>(dirty_flag, 0);
    if (!dirty || !voice_connected() || (!field_enabled(view_field) && !field_enabled(removal_field))) return;

    auto* row = rows;
    for (std::int32_t slot = 0; slot != 48; ++slot, row += 0xce) {
        auto& sent = background_field<std::uint8_t>(row, 6);
        if (sent) continue;

        auto& active = background_field<std::uint8_t>(row, 0);
        if (active && lookup_model(read_word(row, 0xaf)) && field_enabled(view_field)) {
            if (!publish_view(row, slot)) return;
        } else {
            if (sent || active || !field_enabled(removal_field)) continue;
            if (!publish_record(removal_field, sizeof(slot), &slot, true)) return;
        }
        sent = 1;
    }
    dirty = 0;
}
} // namespace nr2003::{core, server}
