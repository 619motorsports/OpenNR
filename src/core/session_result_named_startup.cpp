#include "session_result_named_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"
#include "network/session_transfer_external.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_submit.h"
#include "game_server_model_damage_adjust.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "game_server_status_packets.h"
#include "game_server_track_reactions.h"
#include "short_model_reset.h"
#include "x87_trig.h"
#include "physics/coefficient_table.h"
#include "physics/model_damage_totals.h"
#include "physics/model_wear.h"
#include "physics/pit_lane_query.h"

#include <cstddef>
#include <type_traits>

#pragma STDC FENV_ACCESS ON

namespace nr2003::network {
static_assert(sizeof(MainNamedResultRow) == 0x247);
static_assert(offsetof(MainNamedResultRow, tick_interval) == 0x04);
static_assert(offsetof(MainNamedResultRow, next_tick) == 0x0c);
static_assert(offsetof(MainNamedResultRow, send_interval) == 0x14);
static_assert(offsetof(MainNamedResultRow, next_send) == 0x1c);
static_assert(offsetof(MainNamedResultRow, result_id) == 0x24);
static_assert(offsetof(MainNamedResultRow, stage) == 0x28);
static_assert(offsetof(MainNamedResultRow, revision) == 0x2c);
static_assert(sizeof(MainNamedResultRow::Clock) == 0xc);
static_assert(offsetof(MainNamedResultRow::Clock, value) == 4);
static_assert(offsetof(MainNamedResultRow, clocks) + 3 * sizeof(MainNamedResultRow::Clock) == 0x5a);
static_assert(offsetof(MainNamedResultRow, model_deadline) == 0x66);
static_assert(offsetof(MainNamedResultRow, sent_revision) == 0x1e7);

long double __cdecl result_model_time()
    __asm__("?model_time_00509a20@physics@nr@@YAXXZ");
long double __cdecl named_forward_distance(std::uint32_t, std::uint32_t)
    __asm__("?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");

namespace {
using IndexedResultSlot = void (MainNamedResultRow::*)(std::uint32_t);
using ResultSlot = void (MainNamedResultRow::*)();
static_assert(sizeof(IndexedResultSlot) == 4 && sizeof(ResultSlot) == 4);
constexpr std::uint32_t minus_one_high = 0xbff00000;
const double count_interval = 30.0;
const double fourth_clock_delay = 15.0;
const double stage_delay = 10.0, model_age = 1.0, group_delay = 5.0, zero_time = 0.0;

#pragma pack(push, 1)
template<class T> struct NamedField { T value; };
#pragma pack(pop)

template<class T, class P>
auto& named_field(P* row, std::uint32_t offset) {
    using Field = std::conditional_t<std::is_const_v<P>, const volatile NamedField<T>, volatile NamedField<T>>;
    return reinterpret_cast<Field*>(reinterpret_cast<std::uintptr_t>(row) + offset)->value;
}

void store_words(volatile MainNamedResultRow::DoubleWords& field, std::uint32_t high) {
    field.low = 0;
    field.high = high;
}

void schedule_from_model_time(MainNamedResultRow::DoubleWords* out, const void* interval) {
    core::binding_store_double(out, core::binding_add_double(result_model_time(), interval));
}

long double clock_value(MainNamedResultRow::Clock& clock) {
    using ClockQuery = long double (__thiscall*)(MainNamedResultRow::Clock*);
    auto* table = static_cast<volatile MainNamedResultRow::Clock&>(clock).table;
    return reinterpret_cast<ClockQuery>(*static_cast<ValueClockEntry const volatile*>(table))(&clock);
}

void schedule_named_clock(MainNamedResultRow::Clock& clock, const double& delay) {
    core::binding_store_double(&clock.value, core::binding_add_double(clock_value(clock), &delay));
}

bool clock_unset(const volatile MainNamedResultRow::Clock& clock) {
    return clock.value.low == 0 && clock.value.high == minus_one_high;
}

bool clock_due(MainNamedResultRow::Clock& clock) {
    using core::X87Order;
    if (core::binding_compare_double(clock_value(clock), &clock.value) == X87Order::greater) return true;
    const auto now = clock_value(clock);
    const auto remaining = core::binding_subtract_from_double(now, &clock.value);
    return core::binding_compare_double(remaining, &zero_time) == X87Order::equal;
}

void __cdecl schedule_result_tick(MainNamedResultRow* result) {
    schedule_from_model_time(&result->next_tick, &result->tick_interval);
    if (nr::physics::race_mode_005099b0() == 7 && core::game_server_model_mode_00509b60(-1) == 4 &&
        clock_unset(static_cast<volatile MainNamedResultRow*>(result)->clocks[3]))
        schedule_named_clock(result->clocks[3], fourth_clock_delay);
}

#pragma pack(push, 1)
struct NamedResultPacket {
    std::uint8_t result_id;
    std::uint16_t revision;
};
#pragma pack(pop)
static_assert(sizeof(NamedResultPacket) == 3);

struct LocalResultModel {
    void __thiscall dispatch_0052d310(std::uint32_t, std::uint32_t, const void*, std::uint32_t);
};

// Main 0052D310. The fourth stack word is consumed but not forwarded.
__declspec(noinline) void __thiscall LocalResultModel::dispatch_0052d310(
    std::uint32_t type, std::uint32_t size, const void* packet, std::uint32_t) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* receiver = *reinterpret_cast<void* const volatile*>(model + 0x13a3);
    auto* table = *static_cast<const std::uintptr_t* const*>(receiver);
    using Dispatch = void (__thiscall*)(void*, std::uint8_t*, std::uint32_t, std::uint32_t, const void*);
    reinterpret_cast<Dispatch>(table[3])(receiver, model, type, size, packet);
}

// Main 00539550. The context can change during a query, so read it again before sending.
__declspec(noinline) std::uint32_t __cdecl send_model_result_00539550(
    std::uint32_t index, std::uint32_t type, std::uint32_t size, const void* packet, std::uint32_t external) {
    auto* model = nr::physics::model_records_00acca30[index];
    if (!static_cast<const volatile std::uint8_t*>(model)[0x59a]) return 1;
    auto& context = *reinterpret_cast<std::uint8_t* volatile*>(model + 0x138f);
    if (!context) {
        reinterpret_cast<LocalResultModel*>(model)->dispatch_0052d310(type, size, packet, 0);
        return 1;
    }
    const auto packet_type = static_cast<std::uint8_t>(type);
    if (static_cast<std::uint8_t>(matching_context_transfer_005c37f0(context, packet_type, nullptr)) ||
        core::game_server_record_state_00544d20(context) != 3) {
        return 0;
    }
    if (external) return submit_external_transfer_005c3760(context, packet_type, size, packet, 0);
    return submit_context_transfer_005c38b0(context, packet_type, size, packet);
}

// Main 005365C0 and 00536510 use the live pit directory.
bool car_in_pit_lane(const void* position) {
    using core::X87Order;
    auto& map = nr::physics::pit_lane_map_00bdbd98;
    if (!position || map.count_00536160() <= 0) return false;
    const auto kind = named_field<std::uint32_t>(position, 0x50);
    for (std::int32_t i = 0; ; ) {
        if (kind == 2 || kind == 4) {
            const auto offset = static_cast<std::uint32_t>(i) * 0x394u;
            const auto direction = named_field<std::uint8_t>(&map, offset + 0x16);
            const auto in_segment = [&] {
                if (direction > 1) return false;
                const float distance = named_field<float>(position, 0x3c);
                const auto start = core::binding_compare_float(distance, named_field<float>(&map, offset + 0x17));
                if (start == X87Order::greater && direction == 1) return true;
                if (start != X87Order::greater && direction == 0) return false;
                const auto end = core::binding_compare_float(distance, named_field<float>(&map, offset + 0x1b));
                return end == X87Order::less || end == X87Order::equal;
            };
            if (in_segment()) {
                constexpr float zero = 0.0f;
                const auto side = core::binding_compare_float(named_field<float>(position, 0x40), zero);
                const bool left = named_field<std::uint8_t>(&map, offset + 0x14) != 0;
                if (side == (left ? X87Order::less : X87Order::greater)) return true;
            }
        }
        if (++i >= map.count_00536160()) return false;
    }
}

// Main 0053D8E0/20 and 0053D990/D0 share the signed bitmap addressing.
void set_race_result_bit(std::int32_t id, unsigned field, bool enabled) {
    auto* const race = nr::physics::race_interface_00538ae0();
    auto& word = named_field<std::uint32_t>(race, field + static_cast<std::uint32_t>(id / 32) * 4u);
    const auto mask = 1u << (static_cast<std::uint32_t>(id) & 31u);
    word = enabled ? word | mask : word & ~mask;
}

void publish_track_result(volatile MainNamedResultRow& row, bool second) {
    const auto index = row.result_id;
    named_field<std::uint8_t>(&row, 0x2d) |= 1;
    set_race_result_bit(static_cast<std::int32_t>(index), 0x9d8, true);
    if (second) set_race_result_bit(static_cast<std::int32_t>(row.result_id), 0x9dc, true);
}

std::uint8_t* next_linked_model(std::uint8_t* model) {
    auto* const cursor = core::server_active_model_head_00acca24;
    if (!model) return named_field<std::uint8_t*>(cursor, 0);
    const auto link = named_field<std::uintptr_t>(model, 4);
    auto* const next = link ? reinterpret_cast<std::uint8_t*>(link - 4u) : nullptr;
    return next == named_field<std::uint8_t*>(cursor, 0) ? nullptr : next;
}

bool model_age_passed(const void* model) {
    const auto* const race = nr::physics::race_interface_00538ae0();
    const auto index = named_field<std::uint32_t>(model, 0x5b2);
    volatile double stamp;
    core::binding_store_double(&stamp, core::binding_load_double(&named_field<double>(race, 0x5dc + index * 8u)));
    const auto now = result_model_time();
    return core::binding_add_double(core::binding_load_double(&stamp), &model_age) < now;
}

bool model_needs_timing(unsigned index) {
    using core::X87Order;
    const auto offset = index * 8u;
    const auto first = core::binding_load_double(&named_field<double>(nr::physics::race_interface_00538ae0(), 0x45c + offset));
    const auto last = core::binding_load_double(&named_field<double>(nr::physics::race_interface_00538ae0(), 0x15c + offset));
    const bool pending = last <= first;
    const auto& start = named_field<double>(nr::physics::race_interface_00538ae0(), 0x45c + offset);
    if (core::binding_compare_double(core::binding_load_double(&start), &zero_time) != X87Order::greater)
        return false;
    const auto& current = named_field<double>(nr::physics::race_interface_00538ae0(), 0x45c + offset);
    volatile double deadline;
    core::binding_store_double(&deadline, core::binding_add_double(core::binding_load_double(&current), &model_age));
    return core::binding_compare_double(result_model_time(), &deadline) == X87Order::greater && !pending;
}

bool within_result_range(const volatile MainNamedResultRow& row, float position, bool wraps) {
    using core::X87Order;
    const auto start = core::binding_compare_float(position, row.first_position);
    if (start == X87Order::greater && wraps) return true;
    if (start != X87Order::greater && !wraps) return false;
    const auto end = core::binding_compare_float(position, row.last_position);
    return end == X87Order::less || end == X87Order::equal;
}
}

// Main 0053C5C0.
void __thiscall MainNamedResultRow::reset_timing_0053c5c0() {
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    store_words(row.send_interval, 0);
    store_words(row.next_send, 0);
    store_words(row.tick_interval, 0);
    store_words(row.next_tick, 0);
    row.revision = 0;
}

// Main 0053C620.
void __thiscall MainNamedResultRow::reset_model_0053c620(std::uint32_t model) {
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    row.sent_revision[model] = 0;
    store_words(row.model_deadline[model], 0);
}

// Both entries tail-call the indexed reset slot.
void __thiscall MainNamedResultRow::reset_model_slot_0053c640(std::uint32_t model) {
    const auto target = static_cast<volatile MainNamedResultRow*>(this)->table[4];
    const auto method = __builtin_bit_cast(IndexedResultSlot, target);
    [[clang::musttail]] return (this->*method)(model);
}

void __thiscall MainNamedResultRow::reset_model_slot_0053c650(std::uint32_t model) {
    const auto target = static_cast<volatile MainNamedResultRow*>(this)->table[4];
    const auto method = __builtin_bit_cast(IndexedResultSlot, target);
    [[clang::musttail]] return (this->*method)(model);
}

// Main 0053C660.
void __thiscall MainNamedResultRow::reset_0053c660() {
    reset_timing_0053c5c0();
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    for (std::uint32_t model = 0; model != 48; ++model) {
        const auto target = row.table[4];
        (this->*__builtin_bit_cast(IndexedResultSlot, target))(model);
    }

    store_words(row.tick_interval, 0x3fd00000);
    store_words(row.send_interval, 0x3fe00000);
    for (auto& clock : row.clocks) store_words(clock.value, minus_one_high);
}

// Main 0053C6C0 is a no-argument return.
void __thiscall MainNamedResultRow::empty_0053c6c0() {}

// Main 0053C6D0. An equal or unordered clock does not advance the deadline.
void __thiscall MainNamedResultRow::count_model_0053c6d0(std::uint32_t model) {
    auto* deadline = &model_deadline[model];
    if (core::binding_compare_double(result_model_time(), deadline) != core::X87Order::greater) return;

    schedule_from_model_time(deadline, &count_interval);
    const auto race = reinterpret_cast<std::uintptr_t>(nr::physics::race_interface_00538ae0());
    auto& count = *reinterpret_cast<volatile std::uint32_t*>(race + 0x90c + 4 * model);
    count = count + 1;
}

// Main 0053C710. The stage callback inherits the caller's return address.
void __thiscall MainNamedResultRow::tick_0053c710() {
    schedule_result_tick(this);
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    if (row.stage == 2) {
        const auto target = row.table[11];
        const auto method = __builtin_bit_cast(ResultSlot, target);
        [[clang::musttail]] return (this->*method)();
    }
}

// Main 0053CDE0.
void __thiscall MainNamedResultRow::send_0053cde0() {
    schedule_from_model_time(&next_send, &send_interval);
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    const auto& models = nr::physics::model_records_00acca30;
    NamedResultPacket packet;
    for (std::uint32_t index = 0; index != 48; ++index) {
        if (!static_cast<const volatile std::uint8_t*>(models[index])[0x59a]) continue;
        const auto revision = row.revision;
        if (row.sent_revision[index] == revision) continue;
        packet = {static_cast<std::uint8_t>(row.result_id), revision};
        if (send_model_result_00539550(index, 0xc7, sizeof(packet), &packet, 0))
            row.sent_revision[index] = row.revision;
    }
}

// Main 0053C770 visits the live model list before publishing group timers.
void __thiscall MainNamedResultRow::update_0053c770() {
    using core::X87Order;
    auto& row = *static_cast<volatile MainNamedResultRow*>(this);
    const bool publish = (named_field<std::uint32_t>(nr::physics::race_configuration_00544bf0(), 0x4c) & 0x100000u) != 0;
    if (publish) {
        const auto index = row.result_id;
        row.revision = 0;
        set_race_result_bit(static_cast<std::int32_t>(index), 0x9d8, false);
        set_race_result_bit(static_cast<std::int32_t>(row.result_id), 0x9dc, false);
    }
    if (nr::physics::race_mode_005099b0() != 7 || core::game_server_model_mode_00509b60(-1) < 3) return;
    if (core::game_server_model_mode_00509b60(-1) == 3) {
        const auto& started = named_field<double>(nr::physics::race_interface_00538ae0(), 0xb5);
        volatile double threshold;
        core::binding_store_double(&threshold, core::binding_add_double(core::binding_load_double(&started), &stage_delay));
        if (core::binding_compare_double(result_model_time(), &threshold) == X87Order::less) return;
    }
    const bool wraps = core::binding_compare_float(row.first_position, row.last_position) == X87Order::greater;
    row.has_stage_candidates = core::game_server_model_mode_00509b60(-1) == 5 ||
                               core::game_server_model_mode_00509b60(-1) == 6;

    std::uint32_t other_models[48], damaged_models[48];
    unsigned other_count = 0, damaged_count = 0;
    float last_position = -1000.0f, last_speed = -1.0f, last_timed_position = -1000.0f;
    std::uint32_t last_model = UINT32_MAX, last_timed_model = UINT32_MAX;
    bool keep_group_clock = false;
    for (auto* model = next_linked_model(nullptr); model; model = next_linked_model(model)) {
        if (model == static_cast<void* volatile&>(nr::physics::selected_model_00760b38) || !model_age_passed(model)) continue;
        const auto* const position = named_field<void*>(model, 0x5ae);
        const float distance = named_field<float>(position, 0x3c);
        const float speed = named_field<float>(position, 0x44);
        if (!within_result_range(row, distance, wraps) || car_in_pit_lane(position)) continue;

        const long double rate = task_rate_005f7c50();
        const auto rate_scale = static_cast<const volatile nr::physics::CoefficientRecord&>(
            nr::physics::coefficient_records_0074aa70[64]).value; // 0074B080.
        const auto timer_scale = rate * rate_scale;
        const volatile float period = static_cast<float>(timer_scale * named_field<float>(core::track_pair_scale_006e9810, 0));
        const bool primary = position && named_field<std::uint32_t>(position, 0x50) == 1;
        const bool needs_timing = model_needs_timing(named_field<std::uint32_t>(model, 0x5b2));
        const auto gap = [&] {
            return named_forward_distance(__builtin_bit_cast(std::uint32_t, last_position),
                                          __builtin_bit_cast(std::uint32_t, distance));
        };
        if (primary) {
            if (needs_timing) {
                if (static_cast<long double>(distance) - last_timed_position < 20.0f) {
                    if (publish) publish_track_result(row, true);
                    count_model_0053c6d0(named_field<std::uint32_t>(model, 0x5b2));
                    count_model_0053c6d0(last_timed_model);
                }
                last_timed_position = distance;
                last_timed_model = named_field<std::uint32_t>(model, 0x5b2);
            }
            if ((static_cast<long double>(period) * 0.3333333432674408f > speed || needs_timing) &&
                static_cast<long double>(period) * 1.25f < last_speed && gap() / period < 2.0f) {
                if (publish) publish_track_result(row, true);
                count_model_0053c6d0(named_field<std::uint32_t>(model, 0x5b2));
            }
            const auto slow_speed = static_cast<long double>(period) * 0.2f;
            if (speed < slow_speed && last_speed < slow_speed && gap() < 50.0f) {
                keep_group_clock = true;
                if (clock_unset(row.clocks[1])) {
                    schedule_named_clock(clocks[1], group_delay);
                } else if (clock_due(clocks[1])) {
                    store_words(row.clocks[1].value, minus_one_high);
                    if (publish) publish_track_result(row, true);
                    count_model_0053c6d0(named_field<std::uint32_t>(model, 0x5b2));
                    count_model_0053c6d0(last_model);
                }
            }
        } else {
            other_models[other_count++] = named_field<std::uint32_t>(model, 0x5b2);
        }
        using DamageQuery = void* (__thiscall*)(void*);
        const auto* table = named_field<void**>(model, 0);
        if (static_cast<std::uint8_t>(core::damage_complete_00548310(reinterpret_cast<DamageQuery>(table[1])(model))))
            damaged_models[damaged_count++] = named_field<std::uint32_t>(model, 0x5b2);
        const auto index = named_field<std::uint32_t>(model, 0x5b2);
        auto* session = static_cast<core::SessionResetAccess*>(core::server_session_interface_00538ac0());
        if (static_cast<std::uint8_t>(session->query_0053b6a0(index))) {
            if (!primary) continue;
            if (!needs_timing) row.has_stage_candidates = 0;
        }
        if (primary) {
            last_model = named_field<std::uint32_t>(model, 0x5b2);
            last_position = distance;
            last_speed = speed;
        }
    }

    if (named_field<std::int32_t>(nr::physics::model_interface_00538ab0(), 0x127e) == 5 && other_count >= 6 && publish) {
        publish_track_result(row, false);
        for (unsigned i = 0; i < other_count; ++i) count_model_0053c6d0(other_models[i]);
    }
    if (!damaged_count)
        store_words(row.clocks[2].value, minus_one_high);
    else if (clock_unset(row.clocks[2]))
        schedule_named_clock(clocks[2], stage_delay);
    if (!clock_unset(row.clocks[2]) && clock_due(clocks[2])) {
        store_words(row.clocks[2].value, minus_one_high);
        if (publish) publish_track_result(row, false);
        for (unsigned i = 0; i < damaged_count; ++i) count_model_0053c6d0(damaged_models[i]);
    }
    if (!keep_group_clock) store_words(row.clocks[1].value, minus_one_high);
}

void __thiscall MainNamedResultRow::empty_0041b3e0() {}
void __thiscall MainNamedResultRow::empty_0041b3f0() {}
void __thiscall MainNamedResultRow::empty_index_0041b3a0(std::uint32_t) {}
void __thiscall MainNamedResultRow::empty_index_0041b3d0(std::uint32_t) {}

struct NamedResultMethods {
    ResultSlot first, second, reset, stop;
    IndexedResultSlot reset_model, first_reset_slot, second_reset_slot, first_indexed_empty;
    ResultSlot tick, send;
    IndexedResultSlot second_indexed_empty;
    ResultSlot update;
};
static_assert(sizeof(NamedResultMethods) == 12 * sizeof(void*));

// Main 006ECD38 stores direct method addresses.
extern const NamedResultMethods named_result_methods __asm__("?named_table_006ecd38@network@nr2003@@3QBIB") = {
    &MainNamedResultRow::empty_0041b3e0, &MainNamedResultRow::empty_0041b3f0,
    &MainNamedResultRow::reset_0053c660, &MainNamedResultRow::empty_0053c6c0,
    &MainNamedResultRow::reset_model_0053c620, &MainNamedResultRow::reset_model_slot_0053c640,
    &MainNamedResultRow::reset_model_slot_0053c650, &MainNamedResultRow::empty_index_0041b3a0,
    &MainNamedResultRow::tick_0053c710, &MainNamedResultRow::send_0053cde0,
    &MainNamedResultRow::empty_index_0041b3d0, &MainNamedResultRow::update_0053c770,
};
// Main 00414F50 and the named rows in 005BF660.
void initialize_named_result_rows(void* storage) {
    auto* rows = static_cast<volatile MainNamedResultRow*>(storage);
    for (unsigned i = 0; i < 26; ++i) {
        for (auto& clock : rows[i].clocks) clock.table = value_table_006eccf0;
        rows[i].table = named_table_006ecd38;
    }
}
}

namespace nr2003::core {
// Main 00414F40.
void __cdecl begin_named_results_00414f40() {
    initialize_named_results_00414f50();
}

// Main 00414F50.
void __cdecl initialize_named_results_00414f50() {
    network::initialize_named_result_rows(startup_named_source_00798a78);
}

}
