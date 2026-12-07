#include "../platform/msvc_alias.h"
#if defined(NR2003_SERVER_TRACK_CONTROLLER)
#include "x87_trig.h"
#include "../runtime/rts_startup.h"
#else
#include "game_server_track_controller.h"
#include <intrin.h>
#include "crt_startup.h"
#include "game_server_status_packets.h"
#include "game_server_track_geometry.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#endif

#include <cstddef>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_TRACK_CONTROLLER)
namespace nr2003::server {

std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
void __cdecl pure_call_006c45d0();
std::int32_t __cdecl race_phase_00544970();
struct StartupTrackRules;
struct StartupModel;
struct StartupLapRecords;
StartupTrackRules* __cdecl race_interface_005385f0();
StartupModel* __cdecl model_interface_005385c0();
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords*, std::int32_t);
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
extern void* selected_model_0075fba8;

#define GRID_TABLE(main, server) server
#else
namespace nr2003::menus { void __cdecl pure_call_006c4ac0(); }

namespace nr2003::core {

void __cdecl memory_free_005cfccc(void*);
extern std::uint8_t main_zero_state_00761000[0x84f000];
bool compare_track_progress(const volatile float& left, const volatile float& right, const float& margin);

#define GRID_TABLE(main, server) main
#endif

using RuleMethod = const void*;
extern RuleMethod const GRID_TABLE(track_model_rules_methods_006ecb20, track_model_rules_methods_006ebb20)[17];
extern RuleMethod const GRID_TABLE(track_model_rule_methods_006ecb64, track_model_rule_methods_006ebb64)[2];
extern RuleMethod const GRID_TABLE(track_model_rule_base_methods_006ecb6c, track_model_rule_base_methods_006ebb6c)[2];
extern RuleMethod const GRID_TABLE(track_model_rules_base_methods_006ecb74, track_model_rules_base_methods_006ebb74)[6];

namespace {
constexpr int model_count = 48;
constexpr int missing = -1;
constexpr auto& live_rules_table = GRID_TABLE(track_model_rules_methods_006ecb20, track_model_rules_methods_006ebb20);
constexpr auto& live_row_table = GRID_TABLE(track_model_rule_methods_006ecb64, track_model_rule_methods_006ebb64);
constexpr auto& base_row_table = GRID_TABLE(track_model_rule_base_methods_006ecb6c, track_model_rule_base_methods_006ebb6c);
constexpr auto& base_rules_table = GRID_TABLE(track_model_rules_base_methods_006ecb74, track_model_rules_base_methods_006ebb74);

#if defined(NR2003_SERVER_TRACK_CONTROLLER)
constexpr std::uint32_t rules_address = 0x00769d68;
constexpr std::uint32_t zero_address = 0x00760000;

template<std::uint32_t Address>
std::uint8_t* server_cell() {
    NR_ASSERT_LAYOUT_32((Address >= zero_address && Address - zero_address < sizeof(server_zero_state_00760000)), "");
    return server_zero_state_00760000 + (Address - zero_address);
}
#endif

#pragma pack(push, 1)
struct ModelRule {
    RuleMethod const* methods;
    std::int32_t lane;
    std::int32_t position;
    std::uint8_t pinned;
};

struct GridEntry {
    std::uint8_t other[9];
    std::uint8_t model;
};

struct ModelRules {
    RuleMethod const* methods;
    std::int32_t grid[model_count][2];
    ModelRule models[model_count];
    std::int32_t lanes;
    void* configuration;
    std::int32_t lap_target;

    volatile ModelRule& model(int index) volatile {
        return *reinterpret_cast<volatile ModelRule*>(
            reinterpret_cast<std::uintptr_t>(models) + static_cast<std::uint32_t>(index) * sizeof(ModelRule));
    }

    std::int32_t volatile& grid_index(int position, int lane) volatile {
        const auto offset = static_cast<std::uint32_t>(position) * 8u
            + static_cast<std::uint32_t>(lane) * 4u;
        return *reinterpret_cast<std::int32_t volatile*>(reinterpret_cast<std::uintptr_t>(grid) + offset);
    }

    int active_lane_length(int lane) volatile {
        for (int i = model_count - 1; i >= 0; --i)
            if (grid_index(i, lane) != missing) return i + 1;
        return 0;
    }

    int length(int lane, int lane_count) volatile {
        return lane < lane_count ? active_lane_length(lane) : missing;
    }

    int length(int lane) volatile {
        return length(lane, lanes);
    }

    int at(int position, int lane) volatile {
        return lane >= 0 && lane < lanes ? grid_index(position, lane) : missing;
    }
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(ModelRule) == 0xd && offsetof(ModelRule, pinned) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(GridEntry) == 0xa), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelRules, grid) == 0x4 && offsetof(ModelRules, models) == 0x184), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelRules, lanes) == 0x3f4 && offsetof(ModelRules, configuration) == 0x3f8), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelRules, lap_target) == 0x3fc && sizeof(ModelRules) == 0x400), "");

template<class T>
T volatile& field(const volatile void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

// Table entries take the receiver in ECX. The __fastcall definitions ignore EDX.
template<class Result, class... Args>
Result rule_call(volatile ModelRules* rules, std::size_t slot, Args... args) {
    using Method = Result (__thiscall*)(volatile ModelRules*, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(rules->methods[slot]))(rules, args...);
}

template<class Result, class... Args>
Result interface_call(void* object, std::size_t slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(field<RuleMethod const*>(object, 0)[slot]))(object, args...);
}

#if defined(NR2003_SERVER_TRACK_CONTROLLER)
NR_ASSERT_LAYOUT_32((rules_address + offsetof(ModelRules, models) == 0x00769eec), "");
NR_ASSERT_LAYOUT_32((rules_address + offsetof(ModelRules, lanes) == 0x0076a15c), "");

std::uint8_t* rules_storage() {
    return server_cell<rules_address>();
}

const void* race_interface() {
    return race_interface_005385f0();
}

std::uint8_t* model_record(int index) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0)
        + static_cast<std::uint32_t>(index) * 0x2214u);
}

bool model_enabled(int index) {
    return field<std::uint8_t>(model_record(index), 0x1233) != 0;
}

int track_rules_mode() {
    return field<std::int32_t>(server_cell<0x0076a2a0>(), 0x3f54);
}

bool excluded_from_grid(int index) {
    return field<std::uint8_t>(server_cell<0x0076a2a0>(), 0x4061u + static_cast<std::uint32_t>(index)) != 0;
}

int model_fallback_mode() {
    // Only the -1 path of 00509670 is called here.
    race_phase_00544970();
    return field<std::int32_t>(server_cell<0x00beae61>(), 0);
}

int selected_model() {
    return field<std::int32_t>(static_cast<void* const volatile&>(selected_model_0075fba8), 0x5b2);
}

int model_laps(int index) {
    const auto* records = interface_call<StartupLapRecords*>(model_interface_005385c0(), 12);
    return lap_count_00543ed0(records, index);
}

bool compare_track_progress(const volatile float& left, const volatile float& right, const float& margin) {
    const auto sum = core::binding_add_float(core::binding_load_float(margin), right);
    // 00414B46 takes odd parity for C0 and C2, not unordered.
    return core::binding_compare_float(sum, left) == core::X87Order::less;
}

bool greater_progress(const volatile float& candidate, const float& best) {
    return core::binding_compare_float(core::binding_load_float(candidate), best) == core::X87Order::greater;
}

void free_rule(void* object) {
    ::_memFree(object);
}
#else
std::uint8_t* rules_storage() {
    return track_model_rules_0076acf8;
}

const void* race_interface() {
    return nr::physics::race_interface_00538ae0();
}

std::uint8_t* model_record(int index) {
    return nr::physics::get_model_record_004f5970(index);
}

bool model_enabled(int index) {
    const auto* enabled = main_zero_state_00761000 + (0x00acdc63 - 0x00761000) + index * 0x2214;
    return field<std::uint8_t>(enabled, 0) != 0;
}

int track_rules_mode() {
    return track_session_rules_00415210()->mode_00417fc0();
}

bool excluded_from_grid(int index) {
    return field<std::uint8_t>(track_session_rules_00415210(), 0x4061u + static_cast<std::uint32_t>(index)) != 0;
}

int model_fallback_mode() {
    return game_server_model_mode_00509b60(-1);
}

int selected_model() {
    return field<std::int32_t>(static_cast<void* const volatile&>(nr::physics::selected_model_00760b38), 0x5b2);
}

int model_laps(int index) {
    auto* records = interface_call<nr::physics::ModelLapRecords*>(nr::physics::model_interface_00538ab0(), 12);
    return records->lap_count_005443c0(index);
}

bool greater_progress(const volatile float& candidate, const float& best) {
    return candidate > best;
}

void free_rule(void* object) {
    memory_free_005cfccc(object);
}
#endif

volatile ModelRules& global_rules() {
    return *reinterpret_cast<volatile ModelRules*>(rules_storage());
}

void construct_model_rules_00413da0() {
    auto& rules = global_rules();
    for (auto& model : rules.models) {
        model.position = missing;
        model.lane = missing;
        model.methods = live_row_table;
        model.pinned = 0;
    }
    rules.lanes = 0;
    rules.methods = live_rules_table;
}

void destroy_model_rules(volatile ModelRules& rules) {
    rules.methods = base_rules_table;
    for (int i = model_count - 1; i >= 0; --i)
        rules.models[i].methods = base_row_table;
}

void __cdecl destroy_model_rules_00413df0() {
    destroy_model_rules(global_rules());
}

std::int32_t __fastcall reset_model_rule_00413ef0(volatile ModelRule* model, void*) {
    model->position = missing;
    model->lane = missing;
    return missing;
}

template<class T, void (*Destroy)(volatile T&)>
T* delete_rule(T* object, std::uint8_t flags) {
    Destroy(*object);
    if (flags & 1) free_rule(object);
    return object;
}

void destroy_model_rule(volatile ModelRule& model) {
    model.methods = base_row_table;
}

ModelRule* __fastcall delete_model_rule_00413f00(ModelRule* model, void*, std::uint8_t flags) {
    return delete_rule<ModelRule, destroy_model_rule>(model, flags);
}

ModelRule* __fastcall delete_model_rule_base_00413f20(ModelRule* model, void*, std::uint8_t flags) {
    return delete_rule<ModelRule, destroy_model_rule>(model, flags);
}

ModelRules* __fastcall delete_model_rules_00413f40(ModelRules* rules, void*, std::uint8_t flags) {
    return delete_rule<ModelRules, destroy_model_rules>(rules, flags);
}

ModelRules* __fastcall delete_model_rules_base_00413f80(ModelRules* rules, void*, std::uint8_t flags) {
    return delete_rule<ModelRules, destroy_model_rules>(rules, flags);
}

void __fastcall reset_grid_00413fc0(volatile ModelRules* rules, void*) {
    for (int i = 0; i < model_count; ++i) {
        rules->grid[i][0] = missing;
        rules->grid[i][1] = missing;
        auto& model = rules->models[i];
        reset_model_rule_00413ef0(&model, nullptr);
        model.pinned = 0;
    }
}

void __fastcall reconcile_grid_00414000(volatile ModelRules* rules, void*) {
    const auto lanes = interface_call<int>(rules->configuration, 1);
    for (int lane = 0; lane < lanes; ++lane) {
        for (int pos = rules->length(lane) - 1; pos >= 0; --pos) {
            const int model = rules->at(pos, lane);
            if (model >= 0 && !field<std::uint8_t>(race_interface(), 0x12c + model))
                rule_call<void>(rules, 4, model);
        }
    }
}

void __fastcall populate_grid_004140c0(volatile ModelRules* rules, void*, const GridEntry* entries) {
    int lane = 0;
    int pos = 0;
    for (int i = 0; i < model_count; ++i) {
        const auto index = entries[i].model;
        if (index == 0xff) break;
        if (!model_enabled(index)) break;
        rules->grid_index(pos, lane) = index;
        auto& model = rules->model(index);
        model.position = pos;
        model.lane = lane;
        model.pinned = 0;
        if (++lane >= rules->lanes) {
            lane = 0;
            ++pos;
        }
    }
}

int __fastcall grid_side_00414140(void*, void*, const GridEntry* entries, int index) {
    for (int i = 0; i < model_count; ++i)
        if (entries[i].model == index) return i & 1;
    return 0;
}

void __fastcall insert_model_rule_00414180(volatile ModelRules* rules, void*, int index,
                                         volatile ModelRule* input) {
    auto& model = rules->model(index);
    int lane = input->lane;
    if (model.position != missing) rule_call<void>(rules, 4, index);
    const auto lanes = rules->lanes;
    const auto pinned = input->pinned;
    if (pinned) {
        lane = rule_call<int>(rules, 12, lane);
        const auto pinned_lanes = rules->lanes;
        input->lane = lane;
        input->position = rules->length(lane, pinned_lanes);
    } else if (track_rules_mode() < 5) {
        int pos = rules->length(lane, lanes) - 1;
        while (pos >= 0) {
            const auto previous = rules->grid_index(pos, lane);
            if (previous == missing || !rules->model(previous).pinned) break;
            --pos;
        }
        if (input->position > pos + 1) input->position = pos + 1;
    }
    const int pos = input->position;
    lane = input->lane;
    for (int i = model_count - 1; i > pos; --i) {
        const auto previous = rules->grid_index(i - 1, lane);
        rules->grid_index(i, lane) = previous;
        if (previous != missing) rules->model(previous).position = i;
    }
    rules->grid_index(pos, lane) = index;
    model.lane = lane;
    model.position = pos;
    model.pinned = pinned;
}

void __fastcall remove_model_rule_00414310(volatile ModelRules* rules, void*, int index) {
    auto& model = rules->model(index);
    const auto lane = model.lane;
    const auto pos = model.position;
    if (pos == missing) return;
    for (int i = pos; i < model_count - 1; ++i) {
        const auto next = rules->grid_index(i + 1, lane);
        rules->grid_index(i, lane) = next;
        if (next != missing) rules->model(next).position = i;
    }
    rules->grid_index(model_count - 1, lane) = missing;
    reset_model_rule_00413ef0(&model, nullptr);
}

int __fastcall last_available_model_00414380(volatile ModelRules* rules, void*, int length, int lane) {
    for (int pos = length; pos > 0;) {
        --pos;
        if (!excluded_from_grid(rules->at(pos, lane))) return rules->at(pos, lane);
    }
    return lane == 1 || model_fallback_mode() == 3 ? selected_model() : missing;
}

int __fastcall previous_model_00414430(volatile ModelRules* rules, void*, int index) {
    if (index == missing) return missing;
    const auto pos = rules->model(index).position;
    if (pos == missing) return missing;
    const auto lane = rules->model(index).lane;
    if (lane == missing) return missing;
    const bool valid = index >= 0 && index < model_count;
    return rule_call<int>(rules, 7, valid ? pos : missing, valid ? lane : missing);
}

int __fastcall first_available_model_00414490(volatile ModelRules* rules, void*, int lane) {
    if (lane >= rules->lanes) return missing;
    for (int pos = 0; pos < rules->active_lane_length(lane); ++pos) {
        const auto at = [=] { return lane >= 0 ? rules->grid_index(pos, lane) : missing; };
        if (excluded_from_grid(at())) continue;
        const auto candidate = at();
        if (candidate != selected_model()) return at();
    }
    return missing;
}

std::uint8_t __fastcall model_is_pinned_00414530(volatile ModelRules* rules, void*, int index) {
    return rules->model(index).pinned;
}

void __fastcall pin_model_00414550(volatile ModelRules* rules, void*, int index) {
    auto& model = rules->model(index);
    model.pinned = 1;
    if (index != missing && model.position != missing && model.lane != missing)
        rule_call<void>(rules, 5, index, &model);
}

int __fastcall choose_grid_lane_00414590(volatile ModelRules* rules, void*, int tie) {
    const auto lanes = rules->lanes;
    if (lanes == 1) return 0;
    const auto first = rules->length(0, lanes);
    const auto second = rules->length(1, lanes);
    return first > second ? 0 : first < second ? 1 : tie;
}

int advance_laps(int laps, unsigned count) {
    return static_cast<int>(static_cast<unsigned>(laps) + count);
}

std::uint8_t __fastcall model_below_target_00414660(volatile ModelRules* rules, void*) {
    for (int i = 0; i < model_count; ++i) {
        if (field<std::uint8_t>(model_record(i), 0x59a)) {
            const auto laps = model_laps(i);
            if (laps != missing && advance_laps(laps, 1) < rules->lap_target) return 1;
        }
    }
    return 0;
}

void __fastcall reorder_by_laps_004146b0(volatile ModelRules* rules, void*) {
    int target_position = 1000;
    const auto lanes = rules->lanes;
    const auto first_length = rules->length(0, lanes);
    for (int pos = 0; pos < first_length; ++pos) {
        const auto model = rules->grid_index(pos, 0);
        if (model == missing) continue;
        const auto laps = model_laps(model);
        if (laps != missing && advance_laps(laps, 1) == rules->lap_target) {
            target_position = rules->model(model).position;
            break;
        }
    }

    int next = 0;
    for (int pos = 0; ; ++pos) {
        const auto current_lanes = rules->lanes;
        if (pos >= rules->length(0, current_lanes)) break;
        const auto index = rules->grid_index(pos, 0);
        if (index == missing) continue;
        const auto laps = model_laps(index);
        if (laps == missing) continue;

        auto& model = rules->model(index);
        const bool ahead = model.pinned && rules->length(1, current_lanes) > pos;
        const bool behind = model.pinned && rules->length(1, current_lanes) < pos;
        const auto target = rules->lap_target;
        if ((advance_laps(laps, 2) < target
                || (advance_laps(laps, 1) < target && model.position > target_position) || ahead) && !behind) {
            const bool pinned = model.pinned != 0;
            if (pinned) model.pinned = 0;
            volatile ModelRule move;
            move.pinned = model.pinned;
            move.methods = live_row_table;
            move.position = next;
            move.lane = 1;
            rule_call<void>(rules, 5, index, &move);
            move.methods = base_row_table;
            ++next;
            --pos;
            if (pinned) model.pinned = 1;
        }
    }
}

void __fastcall reorder_by_progress_00414920(volatile ModelRules* rules, void*) {
    for (int lane = 0; lane < rules->lanes; ++lane) {
        for (int next = 0; ; ++next) {
            const auto lanes = rules->lanes;
            if (next >= rules->length(lane, lanes)) break;
            int best = missing;
            float best_progress = 0.0f;
            const auto state = [](int index) { return field<void*>(model_record(index), 0x5ae); };
            for (int pos = next; pos < rules->length(lane, lanes); ++pos) {
                const auto index = rules->grid_index(pos, lane);
                if (index == missing || !model_record(index) || !state(index)) continue;
                if (greater_progress(field<float>(state(index), 0x3c), best_progress)) {
                    best = index;
                    const auto bits = field<std::uint32_t>(state(index), 0x3c);
                    std::memcpy(&best_progress, &bits, sizeof(best_progress));
                }
            }
            if (best != missing) {
                auto& model = rules->model(best);
                volatile ModelRule move{live_row_table, model.lane, next, model.pinned};
                rule_call<void>(rules, 5, best, &move);
                move.methods = base_row_table;
            }
        }
    }
}

void __fastcall reset_model_rules_00414ac0(volatile ModelRules* rules, void*) {
    rules->lap_target = 0;
    reset_grid_00413fc0(rules, nullptr);
}

std::uint8_t __fastcall progress_precedes_00414b10(void*, void*, const void* left, const void* right, float margin) {
    const auto left_rank = field<int>(left, 0x1a8a);
    const auto right_rank = field<int>(right, 0x1a8a);
    if (left_rank != right_rank) return left_rank > right_rank;
    const auto* right_state = field<void*>(right, 0x5ae);
    const auto* left_state = field<void*>(left, 0x5ae);
    return compare_track_progress(field<float>(left_state, 0x3c), field<float>(right_state, 0x3c), margin);
}
}

#pragma section(".rdata", read)
__declspec(allocate(".rdata")) RuleMethod const
GRID_TABLE(track_model_rules_methods_006ecb20, track_model_rules_methods_006ebb20)[17] = {
    reinterpret_cast<RuleMethod>(delete_model_rules_00413f40),
    reinterpret_cast<RuleMethod>(reset_model_rules_00414ac0),
    reinterpret_cast<RuleMethod>(populate_grid_004140c0),
    reinterpret_cast<RuleMethod>(reconcile_grid_00414000),
    reinterpret_cast<RuleMethod>(remove_model_rule_00414310),
    reinterpret_cast<RuleMethod>(insert_model_rule_00414180),
    reinterpret_cast<RuleMethod>(grid_side_00414140),
    reinterpret_cast<RuleMethod>(last_available_model_00414380),
    reinterpret_cast<RuleMethod>(previous_model_00414430),
    reinterpret_cast<RuleMethod>(first_available_model_00414490),
    reinterpret_cast<RuleMethod>(model_is_pinned_00414530),
    reinterpret_cast<RuleMethod>(pin_model_00414550),
    reinterpret_cast<RuleMethod>(choose_grid_lane_00414590),
    reinterpret_cast<RuleMethod>(model_below_target_00414660),
    reinterpret_cast<RuleMethod>(reorder_by_laps_004146b0),
    reinterpret_cast<RuleMethod>(reorder_by_progress_00414920),
    reinterpret_cast<RuleMethod>(progress_precedes_00414b10),
};

__declspec(allocate(".rdata")) RuleMethod const
GRID_TABLE(track_model_rule_methods_006ecb64, track_model_rule_methods_006ebb64)[2] = {
    reinterpret_cast<RuleMethod>(delete_model_rule_00413f00),
    reinterpret_cast<RuleMethod>(reset_model_rule_00413ef0),
};

__declspec(allocate(".rdata")) RuleMethod const
GRID_TABLE(track_model_rule_base_methods_006ecb6c, track_model_rule_base_methods_006ebb6c)[2] = {
    reinterpret_cast<RuleMethod>(delete_model_rule_base_00413f20),
    reinterpret_cast<RuleMethod>(reset_model_rule_00413ef0),
};

__declspec(allocate(".rdata")) RuleMethod const
GRID_TABLE(track_model_rules_base_methods_006ecb74, track_model_rules_base_methods_006ebb74)[6] = {
    reinterpret_cast<RuleMethod>(delete_model_rules_base_00413f80),
    reinterpret_cast<RuleMethod>(reset_grid_00413fc0),
    reinterpret_cast<RuleMethod>(GRID_TABLE(menus::pure_call_006c4ac0, pure_call_006c45d0)),
    reinterpret_cast<RuleMethod>(reconcile_grid_00414000),
    reinterpret_cast<RuleMethod>(GRID_TABLE(menus::pure_call_006c4ac0, pure_call_006c45d0)),
    reinterpret_cast<RuleMethod>(GRID_TABLE(menus::pure_call_006c4ac0, pure_call_006c45d0)),
};

void __cdecl cpp_initializer_00413d90() {
    construct_model_rules_00413da0();
    GRID_TABLE(register_exit_006c4f40, register_exit_006c4a50)(destroy_model_rules_00413df0);
}
#undef GRID_TABLE

#if defined(NR2003_SERVER_TRACK_CONTROLLER)
std::uint8_t* __cdecl get_track_model_rules_00413e20() {
    return rules_storage();
}
#else

#pragma runtime_checks("", off)
#pragma optimize("", off)

// Main 0051A830, 53 bytes. Capture the next word before publishing the previous one.
__declspec(noinline) void TrackFrameController::configure_0051a830(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    const auto first = home[0];
    const auto second = home[1];
    server_packet_field<std::uint32_t>(object, 0x470) = first;
    const auto third = home[2];
    server_packet_field<std::uint32_t>(object, 0x474) = second;
    const auto fourth = home[3];
    server_packet_field<std::uint32_t>(object, 0x478) = third;
    const auto fifth = home[4];
    server_packet_field<std::uint32_t>(object, 0x47c) = fourth;
    server_packet_field<std::uint32_t>(object, 0x480) = fifth;
}

// Main 00413E20, 6 bytes. This view does not establish the complete rules-object extent.
__declspec(noinline) std::uint8_t* __cdecl get_track_model_rules_00413e20() {
    return track_model_rules_0076acf8;
}

// Main 00401AB0, 94 bytes. The first output can overwrite the second input in the rules table.
void TrackFrameModel::read_rules_00401ab0() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(object, 0x5b2);
    auto* rules = get_track_model_rules_00413e20();
    const auto first = index < 48 ? server_packet_field<std::uint32_t>(rules, 0x188 + index * 13) : ~0u;
    server_packet_field<std::uint32_t>(object, 0x1afe) = first;
    rules = get_track_model_rules_00413e20();
    const auto second = index < 48 ? server_packet_field<std::uint32_t>(rules, 0x18c + index * 13) : ~0u;
    server_packet_field<std::uint32_t>(object, 0x1b02) = second;
}
#endif

}
