#include "../platform/msvc_alias.h"
#include "network/rts_ring.h"
#include "network/server_context_lifecycle.h"
#include "server_flag_rule_common.h"
#include "x87_trig.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
struct StartupModel;
struct StartupSession;
struct StartupTrackRules;
StartupModel* __cdecl model_interface_005385c0();
StartupSession* __cdecl server_session_interface_005385d0();
StartupTrackRules* __cdecl race_interface_005385f0();
std::uint8_t* __cdecl race_configuration_00544700();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();
long double __cdecl track_pair_forward_wrap_005168ba(std::uint32_t, std::uint32_t);
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession*, void*, std::uint32_t);
extern void* active_model_head_00acba94;
extern void* selected_model_0075fba8;
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t server_zero_state_00760000[0x84f000];

struct NamedResultMethods;
#pragma pack(push, 1)
struct NamedResultTimeWords { std::uint32_t low, high; };

struct StartupNamedRecord797ae8 {
    const NamedResultMethods* methods;
    NamedResultTimeWords tick_interval, next_tick, send_interval, next_send;
    std::uint32_t id, stage;
    std::uint16_t revision;
    float first_position, last_position;
    StartupFlagTimer clocks[4];
    NamedResultTimeWords model_deadline[48];
    std::uint8_t has_stage_candidates;
    std::uint16_t sent_revision[48];

    void __thiscall empty_0041b3e0();
    void __thiscall empty_0041b3f0();
    void __thiscall empty_0041b3a0(std::uint32_t);
    void __thiscall empty_0041b3d0(std::uint32_t);
    void __thiscall reset_timing_0053c0d0();
    void __thiscall reset_model_0053c130(std::uint32_t);
    void __thiscall forward_reset_0053c150(std::uint32_t);
    void __thiscall forward_reset_0053c160(std::uint32_t);
    void __thiscall reset_0053c170();
    void __thiscall stop_0053c1d0();
    void __thiscall count_model_0053c1e0(std::uint32_t);
    void __thiscall tick_0053c220();
    void __thiscall update_0053c280();
    void __thiscall send_0053c8f0();
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(StartupNamedRecord797ae8) == 0x247), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupNamedRecord797ae8, revision) == 0x2c), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupNamedRecord797ae8, clocks) == 0x36), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupNamedRecord797ae8, model_deadline) == 0x66), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupNamedRecord797ae8, has_stage_candidates) == 0x1e6), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupNamedRecord797ae8, sent_revision) == 0x1e7), "");
extern StartupNamedRecord797ae8 startup_named_source_00797ae8[26];

using NamedAction = void (StartupNamedRecord797ae8::*)();
using NamedIndexedAction = void (StartupNamedRecord797ae8::*)(std::uint32_t);
struct NamedResultMethods {
    NamedAction first, second, reset, stop;
    NamedIndexedAction reset_model, first_reset_slot, second_reset_slot, first_indexed_empty;
    NamedAction tick, send;
    NamedIndexedAction second_indexed_empty;
    NamedAction update;
};
NR_ASSERT_LAYOUT_32((sizeof(NamedResultMethods) == 12 * sizeof(void*)), "");

namespace {
using Row = StartupNamedRecord797ae8;
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using namespace nr2003::core;

constexpr Word minus_one_high = 0xbff00000u;
constexpr double zero = 0.0, one = 1.0, group_delay = 5.0, stage_delay = 10.0;
constexpr double fourth_clock_delay = 15.0, count_interval = 30.0;
constexpr float short_gap = 20.0f, traffic_gap = 50.0f, gap_periods = 2.0f;
constexpr float third_speed = 0.3333333432674408f, fast_speed = 1.25f, slow_speed = 0.2f;
constexpr float units_per_second = 60.0f;
constexpr float timer_scale = __builtin_bit_cast(float, 0x3c4b4aedu);

#pragma pack(push, 1)
// Server constructors 00415130, 00415170, 004151B0 and 004151F0 install
// the primary table at +0 and the clock table at +0x8b. The arrays stride 0x9b.
struct CompactNamedResult {
    const void* methods;
    NamedResultTimeWords tick_interval, next_tick, send_interval, next_send;
    std::byte untouched_24[0x08];
    std::uint16_t revision;
    std::byte untouched_2e[0x08];
    std::uint16_t pending_revision, state_38;
    Byte state_3a;
    Index initial_value;
    std::byte untouched_3f[0x4c];
    StartupFlagTimer clock;
    float current_value;
};

template<class T> struct Cell { T value; };
struct NamedResultPacket { Byte id; std::uint16_t revision; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(CompactNamedResult) == 0x9b), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, tick_interval) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, next_tick) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, send_interval) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, next_send) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, revision) == 0x2c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, pending_revision) == 0x36), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, state_38) == 0x38), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, state_3a) == 0x3a), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, initial_value) == 0x3b), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, clock) == 0x8b), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, clock) + offsetof(StartupFlagTimer, time_words) == 0x8f), "");
NR_ASSERT_LAYOUT_32((offsetof(CompactNamedResult, current_value) == 0x97), "");
NR_ASSERT_LAYOUT_32((sizeof(NamedResultPacket) == 3), "");

template<class T, class P> auto& field(P* base, Word offset) {
    using Packed = std::conditional_t<std::is_const_v<P>, const volatile Cell<T>, volatile Cell<T>>;
    return reinterpret_cast<Packed*>(reinterpret_cast<std::uintptr_t>(base) + offset)->value;
}

void set_time_words(volatile NamedResultTimeWords& time, Word high) {
    time.low = 0;
    time.high = high;
}

// Server 0053C0D0 is shared by the compact and long records.
template<class Record> void reset_result_timing(volatile Record& row) {
    set_time_words(row.send_interval, 0);
    set_time_words(row.next_send, 0);
    set_time_words(row.tick_interval, 0);
    set_time_words(row.next_tick, 0);
    row.revision = 0;
}

void clear_clock(volatile StartupFlagTimer& clock) {
    clock.time_words[0] = 0;
    clock.time_words[1] = minus_one_high;
}

bool clock_unset(const volatile StartupFlagTimer& clock) {
    return clock.time_words[0] == 0 && clock.time_words[1] == minus_one_high;
}

long double clock_value(StartupFlagTimer& clock) {
    const auto* table = static_cast<volatile StartupFlagTimer&>(clock).methods;
    return (*static_cast<const volatile StartupFlagClock*>(table))(&clock);
}

void schedule_clock(StartupFlagTimer& clock, const double& delay) {
    binding_store_double(clock.time_words, binding_add_double(clock_value(clock), &delay));
}

bool clock_due(StartupFlagTimer& clock) {
    if (binding_compare_double(clock_value(clock), clock.time_words) == X87Order::greater) return true;
    const auto remaining = binding_subtract_from_double(clock_value(clock), clock.time_words);
    return binding_compare_double(remaining, &zero) == X87Order::equal;
}

void set_result_bit(Word id, Word field_offset, bool enabled) {
    auto& bits = field<Word>(race_interface_005385f0(), field_offset +
                             static_cast<Word>(static_cast<Index>(id) / 32) * 4);
    const auto mask = 1u << (id & 31u);
    bits = enabled ? bits | mask : bits & ~mask;
}

void publish(volatile Row& row, bool second) {
    const auto id = row.id;
    field<Byte>(&row, 0x2d) |= 1;
    set_result_bit(id, 0x9d8, true);
    if (second) set_result_bit(row.id, 0x9dc, true);
}

Byte* next_model(Byte* model) {
    auto& head = static_cast<void* volatile&>(active_model_head_00acba94);
    if (!model) return static_cast<Byte*>(head);
    const auto link = field<std::uintptr_t>(model, 4);
    auto* next = link ? reinterpret_cast<Byte*>(link - 4) : nullptr;
    return next == head ? nullptr : next;
}

X87Order compare_extended(long double left, long double right) {
    if (left < right) return X87Order::less;
    if (left > right) return X87Order::greater;
    if (left == right) return X87Order::equal;
    return X87Order::unordered;
}

bool model_old_enough(const Byte* model) {
    auto* race = race_interface_005385f0();
    const auto index = field<Word>(model, 0x5b2);
    volatile double stamp;
    binding_store_double(&stamp, binding_load_double(&field<double>(race, 0x5dc + index * 8)));
    const auto now = race_clock_00509530();
    return compare_extended(binding_add_double(binding_load_double(&stamp), &one), now) == X87Order::less;
}

bool needs_timing(Word index) {
    const auto offset = index * 8;
    const auto first = binding_load_double(&field<double>(race_interface_005385f0(), 0x45c + offset));
    const auto last = binding_load_double(&field<double>(race_interface_005385f0(), 0x15c + offset));
    const auto order = compare_extended(last, first);
    const auto& started = field<double>(race_interface_005385f0(), 0x45c + offset);
    if (binding_compare_double(binding_load_double(&started), &zero) != X87Order::greater) return false;
    const auto& again = field<double>(race_interface_005385f0(), 0x45c + offset);
    volatile double deadline;
    binding_store_double(&deadline, binding_add_double(binding_load_double(&again), &one));
    return binding_compare_double(race_clock_00509530(), &deadline) == X87Order::greater &&
           order != X87Order::less && order != X87Order::equal;
}

bool within_range(const volatile Row& row, float position, bool wraps) {
    const auto first = binding_compare_float(position, row.first_position);
    if (wraps && first == X87Order::greater) return true;
    if (!wraps && first != X87Order::greater) return false;
    const auto last = binding_compare_float(position, row.last_position);
    return last == X87Order::less || last == X87Order::equal;
}

long double forward_gap(float from, float to) {
    return track_pair_forward_wrap_005168ba(__builtin_bit_cast(Word, from), __builtin_bit_cast(Word, to));
}

// Server 00539060, restricted to the zero fifth argument at 0053C939.
__declspec(noinline) bool send_result(Word lane, Word kind, const NamedResultPacket* packet) {
    auto* const model = rule_model_records_00acbaa0 + lane * 0x2214u;
    if (!field<Byte>(model, 0x59a)) return true;
    auto& live_context = field<Byte*>(model, 0x138f);
    auto* const context = live_context;
    if (!context) {
        // 0052CE20 forwards only model, type, size and payload to slot 3.
        using Dispatch = void (__thiscall*)(void*, Byte*, Word, Word, const void*);
        auto* controller = field<void*>(model, 0x13a3);
        auto* table = field<Dispatch*>(controller, 0);
        table[3](controller, model, kind, sizeof(*packet), packet);
        return true;
    }
    auto* const queue = context + 0xb6;
    for (int i = 0; auto* entry = ::ringbufPeekNFromTail(queue, i); ++i)
        if (field<Byte>(entry, 0x21) == static_cast<Byte>(kind)) return false;
    // 00544830 reads the phase from the Server context-record bank.
    const auto index = static_cast<Word>(context_index_005c2920(live_context));
    constexpr auto context_phases = 0x00be0213u - 0x00760000u;
    if (field<Index>(server_zero_state_00760000, context_phases + index * 0x3ecu) != 3) return false;
    return submit_context_transfer_005c33c0(live_context, static_cast<Byte>(kind), sizeof(*packet), packet);
}
} // namespace

void __thiscall Row::empty_0041b3e0() {}
void __thiscall Row::empty_0041b3f0() {}
void __thiscall Row::empty_0041b3a0(Word) {}
void __thiscall Row::empty_0041b3d0(Word) {}
void __thiscall Row::stop_0053c1d0() {}

void __thiscall Row::reset_timing_0053c0d0() {
    reset_result_timing(*static_cast<volatile Row*>(this));
}

void __thiscall Row::reset_model_0053c130(Word lane) {
    auto& row = *static_cast<volatile Row*>(this);
    row.sent_revision[lane] = 0;
    set_time_words(row.model_deadline[lane], 0);
}

void __thiscall Row::forward_reset_0053c150(Word lane) {
    const auto method = static_cast<volatile Row*>(this)->methods->reset_model;
    [[clang::musttail]] return (this->*method)(lane);
}

void __thiscall Row::forward_reset_0053c160(Word lane) {
    const auto method = static_cast<volatile Row*>(this)->methods->reset_model;
    [[clang::musttail]] return (this->*method)(lane);
}

void __thiscall Row::reset_0053c170() {
    reset_timing_0053c0d0();
    auto& row = *static_cast<volatile Row*>(this);
    for (Word lane = 0; lane != 48; ++lane) (this->*row.methods->reset_model)(lane);
    set_time_words(row.tick_interval, 0x3fd00000);
    set_time_words(row.send_interval, 0x3fe00000);
    for (auto& clock : row.clocks) clear_clock(clock);
}

void __thiscall Row::count_model_0053c1e0(Word lane) {
    auto* deadline = &model_deadline[lane];
    if (binding_compare_double(race_clock_00509530(), deadline) != X87Order::greater) return;
    binding_store_double(deadline, binding_add_double(race_clock_00509530(), &count_interval));
    auto& count = field<Word>(race_interface_005385f0(), 0x90c + lane * 4);
    count = count + 1;
}

void __thiscall Row::tick_0053c220() {
    binding_store_double(&next_tick, binding_add_double(race_clock_00509530(), &tick_interval));
    auto& row = *static_cast<volatile Row*>(this);
    if (race_mode_005094c0() == 7 && game_server_model_mode_00509670(-1) == 4 && clock_unset(row.clocks[3]))
        schedule_clock(clocks[3], fourth_clock_delay);
    if (row.stage == 2) {
        const auto method = row.methods->update;
        [[clang::musttail]] return (this->*method)();
    }
}

void __thiscall Row::update_0053c280() {
    auto& row = *static_cast<volatile Row*>(this);
    const bool publish_bits = (field<Word>(race_configuration_00544700(), 0x4c) & 0x100000u) != 0;
    if (publish_bits) {
        const auto id = row.id;
        row.revision = 0;
        set_result_bit(id, 0x9d8, false);
        set_result_bit(row.id, 0x9dc, false);
    }
    if (race_mode_005094c0() != 7 || game_server_model_mode_00509670(-1) < 3) return;
    if (game_server_model_mode_00509670(-1) == 3) {
        const auto& started = field<double>(race_interface_005385f0(), 0xb5);
        volatile double deadline;
        binding_store_double(&deadline, binding_add_double(binding_load_double(&started), &stage_delay));
        if (binding_compare_double(race_clock_00509530(), &deadline) == X87Order::less) return;
    }

    const bool wraps = binding_compare_float(row.first_position, row.last_position) == X87Order::greater;
    row.has_stage_candidates = game_server_model_mode_00509670(-1) == 5 || game_server_model_mode_00509670(-1) == 6;
    Word other[48], damaged[48];
    unsigned other_count = 0, damaged_count = 0;
    float last_position = -1000.0f, last_speed = -1.0f, last_timed_position = -1000.0f;
    Word last_lane = UINT32_MAX, last_timed_lane = UINT32_MAX;
    bool keep_group_clock = false;

    for (auto* model = next_model(nullptr); model; model = next_model(model)) {
        if (model == static_cast<void* volatile&>(selected_model_0075fba8) || !model_old_enough(model)) continue;
        const auto* pose = field<const Byte*>(model, 0x5ae);
        const float position = field<float>(pose, 0x3c);
        const float speed = field<float>(pose, 0x44);
        Index range;
        if (!within_range(row, position, wraps) || select_directional_rule_range(pose, range)) continue;

        float period;
        binding_store_float(&period, binding_multiply_float(
            binding_multiply_float(static_cast<long double>(task_get_rate_005f7760()), units_per_second), timer_scale));
        const bool primary = pose && field<Word>(pose, 0x50) == 1;
        const bool timed = needs_timing(field<Word>(model, 0x5b2));
        if (primary) {
            if (timed) {
                if (binding_compare_float(binding_subtract_float(position, last_timed_position), short_gap) == X87Order::less) {
                    if (publish_bits) publish(row, true);
                    count_model_0053c1e0(field<Word>(model, 0x5b2));
                    count_model_0053c1e0(last_timed_lane);
                }
                last_timed_position = position;
                last_timed_lane = field<Word>(model, 0x5b2);
            }
            if ((binding_compare_float(binding_multiply_float(period, third_speed), speed) == X87Order::greater || timed) &&
                binding_compare_float(binding_multiply_float(period, fast_speed), last_speed) == X87Order::less &&
                binding_compare_float(binding_divide_float(forward_gap(last_position, position), period), gap_periods) == X87Order::less) {
                if (publish_bits) publish(row, true);
                count_model_0053c1e0(field<Word>(model, 0x5b2));
            }
            const auto slower = binding_multiply_float(period, slow_speed);
            if (compare_extended(speed, slower) == X87Order::less &&
                compare_extended(last_speed, slower) == X87Order::less &&
                binding_compare_float(forward_gap(last_position, position), traffic_gap) == X87Order::less) {
                keep_group_clock = true;
                if (clock_unset(row.clocks[1])) {
                    schedule_clock(clocks[1], group_delay);
                } else if (!clock_unset(row.clocks[1]) && clock_due(clocks[1])) {
                    clear_clock(row.clocks[1]);
                    if (publish_bits) publish(row, true);
                    count_model_0053c1e0(field<Word>(model, 0x5b2));
                    count_model_0053c1e0(last_lane);
                }
            }
        } else {
            other[other_count++] = field<Word>(model, 0x5b2);
        }

        using DamageQuery = const void* (__thiscall*)(Byte*);
        const auto* table = field<DamageQuery*>(model, 0);
        if ((field<Word>(table[1](model), 0xc) & 0x3fu) == 0x3fu) // 00547E20
            damaged[damaged_count++] = field<Word>(model, 0x5b2);
        const auto index = field<Word>(model, 0x5b2);
        if (static_cast<Byte>(query_session_lane_0053b1b0(server_session_interface_005385d0(), nullptr, index))) {
            if (!primary) continue;
            if (!timed) row.has_stage_candidates = 0;
        }
        if (primary) {
            last_lane = field<Word>(model, 0x5b2);
            last_position = position;
            last_speed = speed;
        }
    }

    if (field<Index>(model_interface_005385c0(), 0x127e) == 5 && other_count >= 6 && publish_bits) {
        publish(row, false);
        for (unsigned i = 0; i != other_count; ++i) count_model_0053c1e0(other[i]);
    }
    if (!damaged_count) clear_clock(row.clocks[2]);
    else if (clock_unset(row.clocks[2])) schedule_clock(clocks[2], stage_delay);
    if (!clock_unset(row.clocks[2]) && clock_due(clocks[2])) {
        clear_clock(row.clocks[2]);
        if (publish_bits) publish(row, false);
        for (unsigned i = 0; i != damaged_count; ++i) count_model_0053c1e0(damaged[i]);
    }
    if (!keep_group_clock) clear_clock(row.clocks[1]);
    // The direct 0053C120 call returns -1 unconditionally; 00538600 is unreachable.
}

void __thiscall Row::send_0053c8f0() {
    binding_store_double(&next_send, binding_add_double(race_clock_00509530(), &send_interval));
    auto& row = *static_cast<volatile Row*>(this);
    for (Word lane = 0; lane != 48; ++lane) {
        if (!field<Byte>(rule_model_records_00acbaa0, lane * 0x2214u + 0x59a)) continue;
        const auto revision = row.revision;
        if (row.sent_revision[lane] == revision) continue;
        const NamedResultPacket packet{static_cast<Byte>(field<Byte>(&row, 0x24)), revision};
        if (send_result(lane, 0xc7, &packet)) row.sent_revision[lane] = row.revision;
    }
}

void __thiscall reset_compact_named_result_0053c970(void* receiver) {
    auto& row = *static_cast<volatile CompactNamedResult*>(receiver);
    reset_result_timing(row);

    const float initial = static_cast<float>(row.initial_value);
    row.tick_interval.high = 0x3fe00000;
    row.pending_revision = 0;
    row.state_38 = 0;
    row.current_value = initial;
    row.state_3a = 0;
    row.tick_interval.low = 0;
    clear_clock(row.clock);
}

// Server 006EBD38, direct methods in stock slot order.
extern const NamedResultMethods named_result_methods_006ebd38 = {
    &Row::empty_0041b3e0, &Row::empty_0041b3f0, &Row::reset_0053c170, &Row::stop_0053c1d0,
    &Row::reset_model_0053c130, &Row::forward_reset_0053c150, &Row::forward_reset_0053c160,
    &Row::empty_0041b3a0, &Row::tick_0053c220, &Row::send_0053c8f0,
    &Row::empty_0041b3d0, &Row::update_0053c280,
};

void __cdecl cpp_initializer_00414f40() {
    auto& rows = static_cast<volatile Row (&)[26]>(startup_named_source_00797ae8);
    for (auto& row : rows) {
        for (auto& clock : row.clocks) clock.methods = startup_flag_timer_methods_006ebcf0;
        row.methods = &named_result_methods_006ebd38;
    }
}
} // namespace nr2003::server
