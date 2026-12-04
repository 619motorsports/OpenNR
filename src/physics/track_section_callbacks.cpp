#include "track_sections.h"
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl pure_call_006c45d0();
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
#if defined(NR2003_SERVER_FOREGROUND)
template <std::uint32_t Address>
constexpr auto* zero_at = nr2003::server::server_zero_state_00760000 + (Address - 0x760000);

#define FLAGGER_DATA(main, server) zero_at<0x##server>
volatile float flagger_rate_00720740 = 160.0f;
volatile float flagger_rate_00720744 = 160.0f;
volatile float flagger_rate_00720748 = 160.0f;
#else
#define FLAGGER_DATA(main, server) track_section_view_##main
#endif
}

// Both images use unchecked, signed array indices at these entrypoints.
std::uint32_t __cdecl start_finish_flagger_action_00412c60(std::int32_t index) {
    return reinterpret_cast<const volatile std::uint32_t*>(FLAGGER_DATA(00769668, 007686d8))[index];
}

// Each getter loads a single-precision cell directly into ST0.
float __cdecl start_finish_flagger_rate_00412c70() {
#if defined(NR2003_SERVER_FOREGROUND)
    return flagger_rate_00720740;
#else
    return *reinterpret_cast<const volatile float*>(track_section_view_00721740);
#endif
}

std::uint32_t __cdecl stop_go_flagger_action_00412c80(std::int32_t index) {
    return reinterpret_cast<const volatile std::uint32_t*>(FLAGGER_DATA(007697a0, 00768810))[index];
}

float __cdecl stop_go_flagger_rate_00412c90() {
#if defined(NR2003_SERVER_FOREGROUND)
    return flagger_rate_00720744;
#else
    return *reinterpret_cast<const volatile float*>(track_section_view_00721744);
#endif
}

std::uint32_t __cdecl pit_flagger_action_00412ca0(std::int32_t index) {
    return reinterpret_cast<const volatile std::uint32_t*>(FLAGGER_DATA(007697c0, 00768830))[index];
}

float __cdecl pit_flagger_rate_00412cb0() {
#if defined(NR2003_SERVER_FOREGROUND)
    return flagger_rate_00720748;
#else
    return *reinterpret_cast<const volatile float*>(track_section_view_00721748);
#endif
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#define FLAGGER_CALLBACK(main, server) server
#else
namespace nr::physics {
#define FLAGGER_CALLBACK(main, server) main
#endif
namespace {

using Table = const void* const volatile*;
using SlotZero = void (__thiscall*)(void*, std::uint32_t);
using RateGetter = float (__cdecl*)();

#pragma pack(push, 1)
template <class T> struct PackedField { T value; };
#pragma pack(pop)

template <class T>
T field(const std::uint8_t* object, std::size_t offset) {
    return reinterpret_cast<const volatile PackedField<T>*>(object + offset)->value;
}

Table table_of(void* object) {
    return *static_cast<Table const volatile*>(object);
}

// Slot zero takes float bits for animation and a word for texture selection.
void dispatch(void* receiver, Table table, std::uint32_t word) {
    reinterpret_cast<SlotZero>(const_cast<void*>(table[0]))(receiver, word);
}

void dispatch(void* receiver, std::uint32_t word) {
    dispatch(receiver, table_of(receiver), word);
}

constexpr std::uint32_t frame_on = 0x3f800000; // 1.0f

bool at_action(std::uint32_t action, const std::uint8_t* frame_address) {
    const auto threshold = static_cast<double>(static_cast<std::int32_t>(action));
    const auto frame = field<float>(frame_address, 0);
    // Ordered comparisons match the x87 invalid flag for NaN.
    return threshold <= frame && threshold >= frame;
}

std::uint32_t float_word(float value) {
    std::uint32_t word;
    std::memcpy(&word, &value, sizeof word);
    return word;
}

float action_frame(std::uint32_t action) {
    return static_cast<float>(static_cast<std::int32_t>(action));
}

void dispatch_rate(const std::uint8_t* row, Table table, RateGetter rate, const void* frame_address) {
    const double rate_value = rate();
    const double scaled = rate_value * field<float>(static_cast<const std::uint8_t*>(frame_address), 0);
    auto* const receiver = field<void*>(row, 0x10);
    dispatch(receiver, table, float_word(static_cast<float>(scaled)));
}

void select_frame(const std::uint8_t* row, void* selector, const std::uint8_t* selection) {
    dispatch(selector, field<std::uint32_t>(selection, 0));
    dispatch(field<void*>(row, 0x14), frame_on);
}

void retain(void* receiver) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    *count = *count + 1;
}

std::uint8_t release(void* receiver) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    const auto next = *count - 1;
    *count = next;
    return static_cast<std::int32_t>(next) <= 0;
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace {
#endif
// Main 00598270 / Server 00597D80.
void __fastcall FLAGGER_CALLBACK(update_start_finish_flagger_00598270, update_start_finish_flagger_00597d80)(
    void* receiver, void*, std::uint32_t) {
    const auto* row = static_cast<const std::uint8_t*>(receiver);
    const auto* frame = row + 0x3f;
    if (auto* animation = field<void*>(row, 0x10))
        dispatch_rate(row, table_of(animation), start_finish_flagger_rate_00412c70, frame);

    if (field<void*>(row, 0x20)) {
        if (at_action(start_finish_flagger_action_00412c60(0), frame) &&
            field<std::uint16_t>(row, 0x3c) == 0 && field<std::uint8_t>(row, 0x3e) == 0) {
            dispatch(field<void*>(row, 0x20), frame_on);
            return;
        }
        dispatch(field<void*>(row, 0x20), 0);
    }

    if (field<std::uint16_t>(row, 0x3c) == 0 && field<std::uint8_t>(row, 0x3e) != 0 &&
        at_action(start_finish_flagger_action_00412c60(0), frame)) {
        if (auto* animation = field<void*>(row, 0x10)) {
            const auto table = table_of(animation);
            const auto preset = action_frame(start_finish_flagger_action_00412c60(2));
            dispatch_rate(row, table, start_finish_flagger_rate_00412c70, &preset);
        }
    }

    auto* selector = field<void*>(row, 0x18);
    if (!selector)
        return;
    auto* gate = field<void*>(row, 0x14);
    if (!gate)
        return;

    const auto flags = field<std::uint16_t>(row, 0x3c);
    const std::uint8_t* selection;
    if (flags & 0x08)      selection = FLAGGER_DATA(00d95670, 00d946e0);
    else if (flags & 0x10) selection = FLAGGER_DATA(00d95674, 00d946e4);
    else if (flags & 0x01) selection = FLAGGER_DATA(00d95678, 00d946e8);
    else if (flags & 0x02) selection = FLAGGER_DATA(00d9566c, 00d946dc);
    else if (field<std::uint8_t>(row, 0x3e) & 0x03)
                           selection = FLAGGER_DATA(00d9567c, 00d946ec);
    else if (flags & 0x04) selection = FLAGGER_DATA(00d95668, 00d946d8);
    else {
        dispatch(gate, 0);
        return;
    }
    select_frame(row, selector, selection);
}

// Main 00598440 / Server 00597F50.
void __fastcall FLAGGER_CALLBACK(update_stop_go_flagger_00598440, update_stop_go_flagger_00597f50)(
    void* receiver, void*, std::uint32_t) {
    const auto* row = static_cast<const std::uint8_t*>(receiver);
    if (field<std::uint16_t>(row, 0x30) == 0) {
        if (auto* gate = field<void*>(row, 0x14)) {
            dispatch(gate, 0);
            return;
        }
    }
    if (auto* animation = field<void*>(row, 0x10))
        dispatch_rate(row, table_of(animation), stop_go_flagger_rate_00412c90, row + 0x32);
}

// Main 00598480 / Server 00597F90.
void __fastcall FLAGGER_CALLBACK(update_pit_flagger_00598480, update_pit_flagger_00597f90)(
    void* receiver, void*, std::uint32_t) {
    const auto* row = static_cast<const std::uint8_t*>(receiver);
    const auto* frame = row + 0x3e;
    if (auto* animation = field<void*>(row, 0x10))
        dispatch_rate(row, table_of(animation), pit_flagger_rate_00412cb0, frame);

    if (field<void*>(row, 0x20)) {
        if (at_action(pit_flagger_action_00412ca0(0), frame) && field<std::uint16_t>(row, 0x3c) == 0) {
            dispatch(field<void*>(row, 0x20), frame_on);
            return;
        }
        dispatch(field<void*>(row, 0x20), 0);
    }

    auto* selector = field<void*>(row, 0x18);
    if (!selector)
        return;
    auto* gate = field<void*>(row, 0x14);
    if (!gate)
        return;
    const auto flags = field<std::uint16_t>(row, 0x3c);
    if (flags & 0x04)
        select_frame(row, selector, FLAGGER_DATA(00d95684, 00d946f4));
    else if (flags & 0x10)
        select_frame(row, selector, FLAGGER_DATA(00d95688, 00d946f8));
    else
        dispatch(gate, 0);
}

// The three five-slot tables have identical reference-count and query semantics.
void __fastcall FLAGGER_CALLBACK(retain_start_finish_flagger_00599460, retain_start_finish_flagger_00598f70)(void* receiver, void*) {
    retain(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(release_start_finish_flagger_00599470, release_start_finish_flagger_00598f80)(void* receiver, void*) {
    return release(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_start_finish_flagger_00599480, query_start_finish_flagger_00598f90)(void*, void*, std::uint32_t) {
    return 0;
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_aux_start_finish_flagger_00599490, query_aux_start_finish_flagger_00598fa0)(void*, void*, std::uint32_t) {
    return 0;
}
void __fastcall FLAGGER_CALLBACK(retain_stop_go_flagger_005994a0, retain_stop_go_flagger_00598fb0)(void* receiver, void*) {
    retain(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(release_stop_go_flagger_005994b0, release_stop_go_flagger_00598fc0)(void* receiver, void*) {
    return release(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_stop_go_flagger_005994c0, query_stop_go_flagger_00598fd0)(void*, void*, std::uint32_t) {
    return 0;
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_aux_stop_go_flagger_005994d0, query_aux_stop_go_flagger_00598fe0)(void*, void*, std::uint32_t) {
    return 0;
}
void __fastcall FLAGGER_CALLBACK(retain_pit_flagger_005994e0, retain_pit_flagger_00598ff0)(void* receiver, void*) {
    retain(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(release_pit_flagger_005994f0, release_pit_flagger_00599000)(void* receiver, void*) {
    return release(receiver);
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_pit_flagger_00599500, query_pit_flagger_00599010)(void*, void*, std::uint32_t) {
    return 0;
}
std::uint8_t __fastcall FLAGGER_CALLBACK(query_aux_pit_flagger_00599510, query_aux_pit_flagger_00599020)(void*, void*, std::uint32_t) {
    return 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
} // namespace

extern const void* const flagger_view_006f5d48[] = {
    reinterpret_cast<const void*>(retain_start_finish_flagger_00598f70),
    reinterpret_cast<const void*>(release_start_finish_flagger_00598f80),
    reinterpret_cast<const void*>(update_start_finish_flagger_00597d80),
    reinterpret_cast<const void*>(query_start_finish_flagger_00598f90),
    reinterpret_cast<const void*>(query_aux_start_finish_flagger_00598fa0),
};
extern const void* const flagger_view_006f5d5c[] = {
    reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(pure_call_006c45d0),
};
extern const void* const flagger_view_006f5d64[] = {
    reinterpret_cast<const void*>(retain_stop_go_flagger_00598fb0),
    reinterpret_cast<const void*>(release_stop_go_flagger_00598fc0),
    reinterpret_cast<const void*>(update_stop_go_flagger_00597f50),
    reinterpret_cast<const void*>(query_stop_go_flagger_00598fd0),
    reinterpret_cast<const void*>(query_aux_stop_go_flagger_00598fe0),
};
extern const void* const flagger_view_006f5d78[] = {
    reinterpret_cast<const void*>(retain_pit_flagger_00598ff0),
    reinterpret_cast<const void*>(release_pit_flagger_00599000),
    reinterpret_cast<const void*>(update_pit_flagger_00597f90),
    reinterpret_cast<const void*>(query_pit_flagger_00599010),
    reinterpret_cast<const void*>(query_aux_pit_flagger_00599020),
};
#endif

#undef FLAGGER_CALLBACK
#undef FLAGGER_DATA
}
