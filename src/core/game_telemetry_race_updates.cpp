#if defined(NR2003_SERVER_FOREGROUND)
#include "x87_integer.h"
#else
#include "game_background.h"
#include "game_server.h"
#include "game_server_discovery_advertisement.h"
#include "game_server_track_updates.h"
#include "interface_startup.h"
#include "vehicle_state_startup.h"
#include "graphics/main_model_render_selection.h"
#include "physics/model_wear.h"
#include "physics/track_frame.h"
#endif

#include <cstddef>
#include <cstdint>
#include <cstring>

static_assert(sizeof(void*) == 4 && __LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_FOREGROUND)
#define RACE_PROFILE(main, server) server
#define RACE_SYMBOL(name, main, server) name##_##server
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct StartupRecords;
struct StartupInterface76a1b0;
extern StartupRecords* volatile records_interface_00bdfea8;
bool __cdecl in_server_005f83a0();
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl game_background_phase_0055a0b0();
std::uint8_t* __cdecl race_configuration_00544700();
const std::uint8_t* __cdecl background_configuration_0055a190();
std::uint8_t __cdecl model_frame_enabled_00551390();
float __cdecl track_length_0051692a();
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);

struct RaceParameters {
    std::uint32_t __thiscall read_word_005579f0(std::uint32_t index);
    float __thiscall read_float_00557950(std::uint32_t index);
};
#else
#define RACE_PROFILE(main, server) main
#define RACE_SYMBOL(name, main, server) name##_##main
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t active_background_session_00c081a2;
bool __cdecl in_server_005f8890();
#endif

bool __cdecl RACE_SYMBOL(primary_voice_connected, 005b0540, 005b0050)();
void __cdecl RACE_SYMBOL(poll_game_telemetry, 005b05c0, 005b00d0)();
bool __cdecl RACE_SYMBOL(telemetry_field_enabled, 005b0900, 005b0410)(std::int32_t);
bool __cdecl RACE_SYMBOL(publish_telemetry_record, 005b0980, 005b0490)(
    std::uint8_t, std::int32_t, const void*, bool);

namespace {

constexpr auto* race_state = RACE_PROFILE(main_zero_state_00761000, server_zero_state_00760000);
constexpr auto race_state_base = RACE_PROFILE(0x00761000, 0x00760000);
constexpr auto race_settings = RACE_PROFILE(0x00c055c0, 0x00c04630);
constexpr auto last_session = RACE_PROFILE(0x00c064d0, 0x00c05540);
constexpr auto last_model_frame_enabled = RACE_PROFILE(0x00c077d2, 0x00c06842);
constexpr auto last_race_running = RACE_PROFILE(0x00c07558, 0x00c065c8);
constexpr auto settings_pending = RACE_PROFILE(0x00bf6f34, 0x00bf5fa4);
constexpr auto summary_pending = RACE_PROFILE(0x00c081a1, 0x00c07211);
constexpr auto summary_record = RACE_PROFILE(0x00c08024, 0x00c07094);

constexpr auto* race_cell(std::uint32_t address) {
    return race_state + (address - race_state_base);
}

#pragma pack(push, 1)
template<class T> struct PackedValue { T value; };

struct SessionRecord {
    std::uint8_t active;
    char track[64];
    float track_length;
    char sessions[64];
    char options[32];
};
#pragma pack(pop)

struct PerCornerSettings {
    float value_00;
    float value_20;
    float value_32;
    std::uint32_t word_04;
    std::uint32_t word_12;
    float value_36;
    float value_94;
};

// Field labels without a recovered gameplay name are their decimal parameter indices.
struct SettingsRecord {
    PerCornerSettings corners[4];
    float value_64, value_99, value_41, value_67, value_68, value_59_percent;
    float value_100, value_42, value_45, value_46, value_61;
    float optional_104_to_109[6];
    float value_110, value_40, value_48, value_92;
};

static_assert(sizeof(SessionRecord) == 0xa5 && offsetof(SessionRecord, track_length) == 0x41 &&
              offsetof(SessionRecord, sessions) == 0x45 && offsetof(SessionRecord, options) == 0x85);
static_assert(sizeof(PerCornerSettings) == 0x1c && sizeof(SettingsRecord) == 0xc4 &&
              offsetof(SettingsRecord, value_64) == 0x70 &&
              offsetof(SettingsRecord, optional_104_to_109) == 0x9c);

template<class T>
T read_at(const void* bytes, std::uint32_t offset) {
    return reinterpret_cast<const volatile PackedValue<T>*>(
        static_cast<const std::uint8_t*>(bytes) + offset)->value;
}

volatile std::uint8_t& race_flag(std::uint32_t address) {
    return *static_cast<volatile std::uint8_t*>(race_cell(address));
}

#if defined(NR2003_SERVER_FOREGROUND)

// 005449A0 reads the subphase independently of 00544970.
std::int32_t server_race_subphase() {
    return read_at<std::int32_t>(race_cell(0x00beada4), 0);
}

// The six-byte table entries contain a packed descriptor pointer at +2.
using ReadParameter = std::uint32_t (__cdecl*)(std::uint32_t);

const void* parameter_descriptor(std::uint32_t index) {
    return read_at<const void*>(race_cell(0x00c041c0), index * 6 + 2);
}

} // namespace

// Server discovery formatters 005464D0 / 00546730. The capacity arguments are unused.
__declspec(noinline) void __cdecl format_server_discovery_sessions_005464d0(
    char* output, int, std::int32_t count, const void* entries) {
    output += format_006c4a91(output, "%d", count);
    auto* entry = static_cast<const std::uint8_t*>(entries);
    for (std::int32_t i = 0; i < count; ++i, entry += 8) {
        const auto kind = static_cast<std::uint32_t>(read_at<std::int16_t>(entry, 0)) - 2;
        const char code = kind < 6 ? "TCPQOR"[kind] : '?';
        const auto laps = read_at<std::int16_t>(entry, 2);
        if (laps != 0x7fff) {
            output += format_006c4a91(output, "%c%dL", code, laps);
        } else {
            const auto seconds = static_cast<std::int64_t>(read_at<float>(entry, 4));
            output += format_006c4a91(output, "%c%dS", code, static_cast<std::int32_t>(seconds));
        }
    }
}

__declspec(noinline) void __cdecl format_server_discovery_options_00546730(char* output, int, const void* options) {
    const auto flags = read_at<std::uint32_t>(options, 8);
    const char draft = (flags & 0x80000) ? ((flags & 0x20000000) ? 'B' : 'V')
                                        : ((flags & 0x20000000) ? 'D' : '-');
    const auto option_class = (read_at<std::uint32_t>(options, 0xc) & 3) + '1';
    const char weather = read_at<std::uint32_t>(options, 0x10) ? '-' : 'W';
    const char limited = (read_at<std::uint8_t>(options, 0xb) & 1) ? 'L' : '-';
    const char option_i = read_at<std::uint8_t>(options, 0x22) ? 'I' : '-';
    const char option_f = (read_at<std::uint8_t>(options, 0x20) & 1) ? 'F' : '-';
    format_006c4a91(output, "%d%c%c%c%c%c%c%c%c%c%c%c", (flags >> 22) & 3,
        (flags & 0x100000) ? 'Y' : '-', option_f, (flags & 0x2000000) ? 'A' : '-', option_i,
        (flags & 0x40000000) ? 'S' : '-', (flags & 0x60000) ? 'D' : '-', draft,
        (flags & 0x200000) ? 'M' : '-', limited, weather, option_class);
}

__declspec(noinline) std::uint32_t __thiscall RaceParameters::read_word_005579f0(std::uint32_t index) {
    const auto value = read_at<std::uint32_t>(this, index * 4);
    // Capture the live word before consulting its decoding descriptor.
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    const auto* descriptor = parameter_descriptor(index);
    return read_at<ReadParameter>(descriptor, 0x16)(value);
}

__declspec(noinline) float __thiscall RaceParameters::read_float_00557950(std::uint32_t index) {
    const auto value = read_at<std::uint32_t>(this, index * 4);
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    const auto* descriptor = parameter_descriptor(index);
    const auto bits = read_at<ReadParameter>(descriptor, 0x16)(value);
    if (!read_at<std::uint32_t>(descriptor, 0x12)) return __builtin_bit_cast(float, bits);

    std::int32_t rounded;
    if (read_at<std::uint16_t>(descriptor, 0) == 3) {
        const auto difference = static_cast<std::int32_t>(bits - read_at<std::uint32_t>(descriptor, 2));
        rounded = difference / read_at<std::int32_t>(descriptor, 0xa);
    } else {
        long double steps = __builtin_bit_cast(float, bits);
        steps -= read_at<float>(descriptor, 2);
        steps /= read_at<float>(descriptor, 0xa);
        steps += 0.1f;
        // 00557998 rounds to binary32 before the current-mode FISTP32.
        const volatile float rounded_steps = static_cast<float>(steps);
        std::uint32_t rounded_word;
        core::binding_store_rounded_integer(rounded_word, rounded_steps);
        rounded = static_cast<std::int32_t>(rounded_word);
    }

    if (read_at<std::uint16_t>(descriptor, 0) == 4) {
        long double result = rounded;
        result *= read_at<float>(descriptor, 0xa);
        result += read_at<float>(descriptor, 2);
        return static_cast<float>(result);
    }
    const auto step = read_at<std::uint32_t>(descriptor, 0xa);
    const auto lower = read_at<std::uint32_t>(descriptor, 2);
    return __builtin_bit_cast(float, step * static_cast<std::uint32_t>(rounded) + lower);
}

namespace {

#else
using RaceParameters = VehicleAuxiliaryParameters;
#endif

bool field_enabled(std::uint8_t field) {
    return RACE_SYMBOL(telemetry_field_enabled, 005b0900, 005b0410)(field);
}

bool publish(std::uint8_t field, std::int32_t size, const void* record) {
    return RACE_SYMBOL(publish_telemetry_record, 005b0980, 005b0490)(field, size, record, true);
}

std::int32_t server_race_phase() {
    return RACE_PROFILE(game_server_phase_00544e60, race_phase_00544970)();
}

void publish_session() {
    SessionRecord record{};
    const void* configuration;
    if (RACE_SYMBOL(in_server, 005f8890, 005f83a0)()) {
        record.active = server_race_phase() == 3 || (server_race_phase() == 2 &&
            RACE_PROFILE(game_server_phase_count_00544e90, server_race_subphase)() > 0);
        configuration = RACE_PROFILE(nr::physics::race_configuration_00544bf0, race_configuration_00544700)();
    } else {
#if defined(NR2003_SERVER_FOREGROUND)
        record.active = race_flag(0x00c07212);
#else
        record.active = static_cast<volatile std::uint8_t&>(active_background_session_00c081a2);
#endif
        configuration = RACE_SYMBOL(background_configuration, 0055a680, 0055a190)();
    }
    if (configuration) {
        const auto* bytes = static_cast<const std::uint8_t*>(configuration);
        for (std::uint32_t i = 0; i < sizeof(record.track) - 1; ++i) {
            const auto character = read_at<char>(bytes, i);
            if (!character) break;
            record.track[i] = character;
        }
        RACE_SYMBOL(format_server_discovery_sessions, 005469c0, 005464d0)(
            record.sessions, sizeof(record.sessions), read_at<std::int32_t>(bytes, 0x67), bytes + 0x6b);
        RACE_SYMBOL(format_server_discovery_options, 00546c20, 00546730)(
            record.options, sizeof(record.options), bytes + 0x44);
    }
    if (record.active) record.track_length = RACE_PROFILE(nr::physics::track_length_00516e1a, track_length_0051692a)();
    auto* const previous = race_cell(last_session);
    if (std::memcmp(previous, &record, sizeof(record)) != 0 && publish(0x80, sizeof(record), &record))
        std::memcpy(previous, &record, sizeof(record));
}

void publish_changed_byte(std::uint8_t field, std::uint8_t value, volatile std::uint8_t& previous) {
    if (previous != value && publish(field, sizeof(value), &value)) previous = value;
}

void publish_settings() {
    auto* const parameters = reinterpret_cast<RaceParameters*>(race_cell(race_settings));
    const auto real = [parameters](std::uint32_t index) {
        return parameters->RACE_SYMBOL(read_float, 00557e40, 00557950)(index);
    };
    const auto word = [parameters](std::uint32_t index) {
        return parameters->RACE_SYMBOL(read_word, 00557ee0, 005579f0)(index);
    };
    const auto integer = [word](std::uint32_t index) { return static_cast<std::int32_t>(word(index)); };

    SettingsRecord record;
#pragma clang loop unroll(disable)
    for (std::uint32_t i = 0; i < 4; ++i) {
        auto& corner = record.corners[i];
        corner.value_00 = real(i);
        corner.word_04 = word(i + 4);
        corner.word_12 = word(i + 12);
        corner.value_32 = real(i + 32);
        corner.value_20 = static_cast<float>(integer(i + 20));
        corner.value_94 = static_cast<float>(integer(i + 94));
        corner.value_36 = real(i + 36);
    }
    record.value_99 = real(99);
    record.value_67 = real(67);
    record.value_68 = real(68);
    record.value_59_percent = static_cast<float>(static_cast<long double>(integer(59)) * 0.01f);
    record.value_41 = real(41);
    record.value_100 = real(100);
    record.value_61 = static_cast<float>(integer(61));
    record.value_45 = real(45);
    record.value_46 = real(46);
    record.value_42 = real(42);
    record.value_40 = static_cast<float>(integer(40));
    record.value_64 = static_cast<float>(integer(64));
    record.value_48 = static_cast<float>(integer(48));
    record.value_92 = real(92);
    record.value_110 = real(110);
    const auto count = integer(101);
    for (std::int32_t i = 0; i < 6; ++i)
        record.optional_104_to_109[i] = i < count ? real(104 + i) : 0.0f;

    if (publish(0x83, sizeof(record), &record)) race_flag(settings_pending) = 0;
}

#pragma pack(push, 1)
struct LapRecord {
    std::uint32_t row, lap, flags;
    double time;
};
#pragma pack(pop)
static_assert(sizeof(LapRecord) == 0x14);

std::uint32_t lap_value(const void* receiver, std::uint32_t row, std::uint32_t lap) {
    const auto* grid = read_at<const void*>(receiver, 0x24);
    const auto shift = read_at<std::uint32_t>(grid, 8) & 31u;
    const auto* cells = read_at<const void*>(grid, 12);
    return read_at<std::uint32_t>(cells, ((row << shift) + lap) * 4u);
}

long double lap_time(const void* receiver, std::uint32_t row, std::uint32_t lap) {
    return static_cast<long double>(lap_value(receiver, row, lap) & 0x0fffffffu) * 0.001;
}

void publish_laps(void* receiver) {
    if (!read_at<const void*>(receiver, 0x24) ||
        !RACE_SYMBOL(primary_voice_connected, 005b0540, 005b0050)() ||
        !field_enabled(0x88) || !field_enabled(0x87)) return;
#if defined(NR2003_SERVER_FOREGROUND)
    const auto* records = records_interface_00bdfea8;
#else
    const auto* records = read_at<const void*>(startup_interface_slot_00be0e38, 0);
#endif
    if (!read_at<std::uint8_t>(records, 0xac971)) return;

    const auto last = read_at<std::int32_t>(read_at<const void*>(receiver, 0x24), 0x1c);
    if (last < 0) return;
    auto* cursor = reinterpret_cast<volatile PackedValue<std::uint32_t>*>(
        static_cast<std::uint8_t*>(receiver) + 0x28);
    for (std::uint32_t row = 0; row <= static_cast<std::uint32_t>(last); ++row, ++cursor) {
        for (auto lap = cursor->value + 1u; lap_time(receiver, row, lap) != 0; ++lap) {
            LapRecord record{row, lap, ((lap_value(receiver, row, lap) >> 31) & 1u) << 3, 0};
            record.flags |= ((lap_value(receiver, row, lap) >> 29) & 1u) << 2;
            record.flags |= ((lap_value(receiver, row, lap) >> 30) & 1u) << 1;
            record.flags |= (lap_value(receiver, row, lap) >> 28) & 1u;
            record.time = static_cast<double>(lap_time(receiver, row, lap));
            if (!publish(0x88, sizeof record, &record)) return;
            cursor->value = lap;
        }
    }
}

} // namespace

// Main 0055C830 / Server 0055C340. Poll before reading the peer's enabled fields.
void __cdecl RACE_SYMBOL(update_game_background, 0055c830, 0055c340)() {
    if (!RACE_SYMBOL(primary_voice_connected, 005b0540, 005b0050)()) return;
    RACE_SYMBOL(poll_game_telemetry, 005b05c0, 005b00d0)();
    if (field_enabled(0x80)) publish_session();
    if (field_enabled(0x81)) {
        const auto enabled = RACE_PROFILE(network::model_frame_enabled_00551880, model_frame_enabled_00551390)();
        publish_changed_byte(0x81, enabled, race_flag(last_model_frame_enabled));
    }
    if (field_enabled(0x82)) {
        const bool running = RACE_SYMBOL(in_server, 005f8890, 005f83a0)() ? server_race_phase() == 3
            : RACE_SYMBOL(game_background_phase, 0055a5a0, 0055a0b0)() == 5;
        publish_changed_byte(0x82, running, race_flag(last_race_running));
    }
    if (race_flag(settings_pending) && field_enabled(0x83)) publish_settings();
    // The summary is prepared elsewhere; this producer forwards all 40 bytes in place.
    if (race_flag(summary_pending) && field_enabled(0x84) && publish(0x84, 0x28, race_cell(summary_record)))
        race_flag(summary_pending) = 0;
}

// Main 0053C440 / Server 0053BF50.
#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall update_background_second_object_0053bf50(StartupInterface76a1b0* receiver) {
    publish_laps(receiver);
}
#else
void __thiscall BackgroundSecondObject::update_0053c440() {
    publish_laps(this);
}
#endif

} // namespace nr2003::core or nr2003::server

#undef RACE_SYMBOL
#undef RACE_PROFILE
