#include "game_server_session_configure.h"
#include "race_crash_providers.h"
#include "x87_integer.h"
#include "graphics/main_model_render_selection.h"
#include "network/server_context_lifecycle.h"
#include "physics/coefficient_table.h"

#include <cstring>

namespace nr2003::session_stage {
void __fastcall dispatch_position_0040bda0(void*, void*, std::uint8_t*, void*, void*, void*);
void __fastcall ignore_stage_lap_0040bdb0(void*, void*, std::uint8_t*);
}

namespace nr2003::server {
using Byte = std::uint8_t;
using Word = std::uint32_t;

extern Byte server_zero_state_00760000[0x84f000];
extern void* selected_model_0075fba8;
extern volatile std::int32_t race_results_pending_0074b8d4;
extern volatile float auxiliary_preparation_second_00747584;
extern volatile float auxiliary_preparation_first_00747588;
struct StartupSimulation;
extern StartupSimulation* volatile simulation_interface_00bdfea0;
struct StartupModel;
StartupModel* __cdecl model_interface_005385c0();
struct StageAuxiliaryControl {
    void __thiscall bind_00521360(Byte*, float, float, Byte);
    void __thiscall reset_00521510();
    long double __thiscall event_delay_00521310();
    void __thiscall apply_event_delay_00521290(Word);
    void __thiscall write_group_00523610(void*, Word, Byte);
};

Byte* __cdecl race_configuration_00544700();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl server_session_laps_00509510();
bool __cdecl next_enabled_model_004f5a80(void**);
Word __cdecl copy_session_model_00433cb0(Word, void*, void*);
float __cdecl track_length_0051692a();
void __cdecl initialize_session_packets_00551310();
void __cdecl initialize_race_interfaces_005387d0();
void __cdecl end_race_session_005093a0();
void __cdecl reset_race_model_auxiliaries();
void __cdecl reset_race_session_clock_005096e0(Word);
void __cdecl visit_state_contexts_005448f0(void (__cdecl*)(Byte*));
void __cdecl return_context_to_lobby_00544760(Byte*);
Word __cdecl interrupt_count_005f77e0();
void __thiscall reset_model_damage_packet_0054aed0(Byte*, Word);
void __cdecl reset_packed_damage_packet_005479f0(Byte*, Word);
void __fastcall prepare_race_track_model_00529780(void*, void*, void*);
void __fastcall read_practice_position_00409f10(void*, void*, Byte*, void*, void*, void*);
void __fastcall reset_garage_neighbor_events_0052afd0(Byte*);
void __thiscall publish_car_track_damage_event_0052dff0(Byte*, Word);
long double __thiscall neighbor_priority_0051c990(void*, Byte*, Byte*);
void __thiscall report_neighbor_0051ca80(void*, Byte*, Byte*);
void __thiscall classify_neighbor_0051cab0(void*, Byte*, Byte*);
void __thiscall report_short_neighbor_0051cb90(void*, Byte*, Byte*);
void __thiscall report_neighbor_pair_0051cbe0(void*, Byte*, Byte*);
void __thiscall mark_outputs_00408f50(void*, Word, Word, volatile Byte*, volatile Byte*);
Byte __thiscall accept_0051cca0(void*, Word, Word, Word, volatile Byte*);
Byte __thiscall false_0051ccb0(void*, Word, Word, Word);
Byte __thiscall false_00408f70(void*);
Byte __thiscall false_00408f80(void*);

namespace {
constexpr Word model_stride = 0x2214;
constexpr Word sample_stride = 0x32c;

#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)

Byte* cell(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

template<class T>
volatile T& field(void* base, Word offset = 0) {
    return reinterpret_cast<volatile Packed<T>*>(static_cast<Byte*>(base) + offset)->value;
}

template<class T>
volatile T& image(Word address) {
    return field<T>(cell(address));
}

using StageAction = void (__fastcall*)(void*, void*, Byte*);
using StageEvent = void (__fastcall*)(void*, void*, Byte*, Word, Word, const void*);
using StagePosition = void (__fastcall*)(void*, void*, Byte*, void*, void*, void*);
using StageFlag = Byte (__fastcall*)(void*, void*, Byte*);

struct TrackControllerMethods {
    StageAction enter;
    StageAction update;
    StageAction dispatch;
    StageEvent event;
    StagePosition pit_position;
    StagePosition dispatch_pit_position;
    StagePosition grid_position;
    StageAction lap;
    StageFlag flag;
    StageAction auxiliary;
};
static_assert(sizeof(TrackControllerMethods) == 0x28);

void __fastcall enter_default_track_controller_00508d70(void*, void*, Byte* model) {
    auto* const control = reinterpret_cast<StageAuxiliaryControl*>(model + 0x61f);
    control->bind_00521360(model, 1.0f, 1.0f, 0);
    control->reset_00521510();
    auto* const done_for_session = cell(0x00bce864);
    field<Word>(model, 0x18a6) = 0;
    field<Word>(model, 0x1886) = 0;
    field<Word>(model, 0x186a) = 0;
    field<Word>(model, 0x188a) = 0;
    field<Word>(model, 0x1872) = 0;
    field<void*>(model, 0x13a7) = done_for_session;
    using StateEntry = void (__thiscall*)(void*, Byte*);
    field<StateEntry>(field<void*>(done_for_session))(done_for_session, model);
}

// These stock callbacks return immediately with the matching stack layout.
void __fastcall update_default_track_controller_00508dd0(void*, void*, Byte*) {}
void __fastcall dispatch_default_track_controller_00508de0(void*, void*, Byte*) {}
void __fastcall event_default_track_controller_00508df0(void*, void*, Byte*, Word, Word, const void*) {}
void __fastcall grid_default_track_controller_00508e60(void*, void*, Byte*, void*, void*, void*) {}
Byte __fastcall flag_default_track_controller_00508e40(void*, void*, Byte*) { return 0; }
void __fastcall auxiliary_default_track_controller_00508e50(void*, void*, Byte*) {}

constexpr TrackControllerMethods default_track_controller_methods_006f3020{
    enter_default_track_controller_00508d70,
    update_default_track_controller_00508dd0,
    dispatch_default_track_controller_00508de0,
    event_default_track_controller_00508df0,
    read_practice_position_00409f10, // Identical to Server 00508E00.
    session_stage::dispatch_position_0040bda0,
    grid_default_track_controller_00508e60,
    session_stage::ignore_stage_lap_0040bdb0,
    flag_default_track_controller_00508e40,
    auxiliary_default_track_controller_00508e50,
};
constexpr char default_track_controller_name_007483c0[] = "None";

using StateAction = void (__thiscall*)(void*, Byte*);
using StateNeighbor = void (__thiscall*)(void*, Byte*, Byte*);
using StateFlag = Byte (__thiscall*)(void*, Byte*);

struct DoneForSessionMethods {
    StateAction enter, update, finish, on_lap, on_event;
    decltype(&neighbor_priority_0051c990) neighbor_priority;
    StateNeighbor report_neighbor, classify_neighbor, report_short_neighbor, report_neighbor_pair;
    StateFlag status, stopped, active;
    decltype(&mark_outputs_00408f50) mark_outputs;
    decltype(&accept_0051cca0) accept;
    decltype(&false_0051ccb0) secondary_accept;
    decltype(&false_00408f70) query_first, query_second;
};
static_assert(sizeof(DoneForSessionMethods) == 0x48);

// Server 0051CCC0: retire the current controller and publish completion damage.
void __thiscall enter_done_for_session_0051ccc0(void*, Byte* car) {
    const auto flags = field<Word>(car, 0x139f);
    field<void*>(car, 0x13b7) = nullptr;
    field<void*>(car, 0x1b91) = nullptr;
    field<Word>(car, 0x139f) = flags & ~0x200u;
    reset_garage_neighbor_events_0052afd0(car);
    auto* const stop = cell(0x00bd6968);
    if (!field<void*>(car, 0x13b7)) {
        field<void*>(car, 0x1b91) = stop;
        field<void*>(car, 0x13b7) = stop;
        field<void*>(car, 0x13b3) = stop;
        field<StateAction>(field<void*>(stop))(stop, car);
    } else {
        field<void*>(car, 0x13b7) = stop;
        field<Byte>(car, 0x16b9) = 1;
    }
    publish_car_track_damage_event_0052dff0(car, 1);
    field<Byte>(car, 0x1b32) = 0;
}

void __thiscall done_for_session_update_0051d150(void*, Byte*) {}
void __thiscall done_for_session_finish_0051d160(void*, Byte*) {}
void __thiscall done_for_session_lap_0051d170(void*, Byte*) {}
void __thiscall done_for_session_event_0051d180(void*, Byte*) {}
Byte __thiscall done_for_session_status_0051d190(void*, Byte*) { return 0; }
Byte __thiscall done_for_session_stopped_0051d1a0(void*, Byte*) { return 0; }
Byte __thiscall done_for_session_active_0051d1b0(void*, Byte*) { return 0; }

constexpr DoneForSessionMethods done_for_session_methods_006f3820{
    enter_done_for_session_0051ccc0,
    done_for_session_update_0051d150,
    done_for_session_finish_0051d160,
    done_for_session_lap_0051d170,
    done_for_session_event_0051d180,
    neighbor_priority_0051c990,
    report_neighbor_0051ca80,
    classify_neighbor_0051cab0,
    report_short_neighbor_0051cb90,
    report_neighbor_pair_0051cbe0,
    done_for_session_status_0051d190,
    done_for_session_stopped_0051d1a0,
    done_for_session_active_0051d1b0,
    mark_outputs_00408f50,
    accept_0051cca0,
    false_0051ccb0,
    false_00408f70,
    false_00408f80,
};
constexpr char done_for_session_name_0074aa88[] = "DoneForSession";

// Server 0051D1C0..0051D200 are five distinct native RET 4 entries.
void __thiscall non_ai_enter_0051d1c0(void*, Byte*) {}
void __thiscall non_ai_update_0051d1d0(void*, Byte*) {}
void __thiscall non_ai_finish_0051d1e0(void*, Byte*) {}
void __thiscall non_ai_lap_0051d1f0(void*, Byte*) {}
void __thiscall non_ai_event_0051d200(void*, Byte*) {}

bool controller_value_below(Byte* car, float limit) {
    auto* const controller = field<void*>(car, 0x13b3);
    using ControllerValue = long double (__thiscall*)(void*, Byte*);
    const auto query = field<ControllerValue>(field<void*>(controller), 0x34);
    const auto value = query(controller, car);
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
        : "t"(value), "m"(limit) : "st");
    return (status & 0x0500u) == 0x0100u;
}

Word __thiscall non_ai_status_0051cc00(void*, Byte* car) {
    return controller_value_below(car, 0.75f) || (field<Word>(car, 0x139f) & 0x200u) != 0;
}

Word __thiscall non_ai_stopped_0051cc40(void*, Byte* car) {
    const float limit = image<Word>(0x00bdad70) == 5 ? 0.2f : 0.4f;
    return field<Word>(field<void*>(car, 0x5ae), 0x50) == 1 && controller_value_below(car, limit);
}

Byte __thiscall non_ai_active_00409040(void*, Byte*) { return 1; }

struct NonAICarMethods {
    StateAction enter, update, finish, on_lap, on_event;
    decltype(&neighbor_priority_0051c990) neighbor_priority;
    StateNeighbor report_neighbor, classify_neighbor, report_short_neighbor, report_neighbor_pair;
    Word (__thiscall* status)(void*, Byte*);
    Word (__thiscall* stopped)(void*, Byte*);
    StateFlag active;
    decltype(&mark_outputs_00408f50) mark_outputs;
    decltype(&accept_0051cca0) accept;
    decltype(&false_0051ccb0) secondary_accept;
    decltype(&false_00408f70) query_first, query_second;
};
static_assert(sizeof(NonAICarMethods) == 0x48);

constexpr NonAICarMethods non_ai_car_methods_006f38f8{
    non_ai_enter_0051d1c0,
    non_ai_update_0051d1d0,
    non_ai_finish_0051d1e0,
    non_ai_lap_0051d1f0,
    non_ai_event_0051d200,
    neighbor_priority_0051c990,
    report_neighbor_0051ca80,
    classify_neighbor_0051cab0,
    report_short_neighbor_0051cb90,
    report_neighbor_pair_0051cbe0,
    non_ai_status_0051cc00,
    non_ai_stopped_0051cc40,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051cca0,
    false_0051ccb0,
    false_00408f70,
    false_00408f80,
};
constexpr char non_ai_car_name_0074aaac[] = "NonAICar";

// The two crash queries are distinct from each other and from 00409040.
// The native entries leave the upper bits of EAX unchanged.
__declspec(naked) Byte __thiscall crash_status_004090d0(void*, Byte*) {
    __asm {
        mov al, 1
        ret 4
    }
}

__declspec(naked) Byte __thiscall crash_stopped_004090e0(void*, Byte*) {
    __asm {
        mov al, 1
        ret 4
    }
}

struct CrashStateMethods {
    StateAction enter;
    decltype(&leave_crash_state) leave;
    StateAction finish;
    decltype(&update_crash_frame) update_frame;
    decltype(&update_crash_angles) update_angles;
    decltype(&neighbor_priority_0051c990) neighbor_priority;
    StateNeighbor report_neighbor, classify_neighbor, report_short_neighbor, report_neighbor_pair;
    StateFlag status, stopped, active;
    decltype(&mark_outputs_00408f50) mark_outputs;
    decltype(&accept_0051cca0) accept;
    decltype(&false_0051ccb0) secondary_accept;
    decltype(&false_00408f70) query_first, query_second;
};
static_assert(sizeof(CrashStateMethods) == 0x48);

constexpr CrashStateMethods crashing_methods_006f3868{
    enter_crashing,
    leave_crash_state,
    finish_crashing,
    update_crash_frame,
    update_crash_angles,
    neighbor_priority_0051c990,
    report_neighbor_0051ca80,
    classify_neighbor_0051cab0,
    report_short_neighbor_0051cb90,
    report_neighbor_pair_0051cbe0,
    crash_status_004090d0,
    crash_stopped_004090e0,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051cca0,
    false_0051ccb0,
    false_00408f70,
    false_00408f80,
};
constexpr char crashing_name_0074aa98[] = "Crashing";

constexpr CrashStateMethods crashed_methods_006f38b0{
    enter_crashed,
    leave_crash_state,
    finish_crashed,
    update_crash_frame,
    update_crash_angles,
    neighbor_priority_0051c990,
    report_neighbor_0051ca80,
    classify_neighbor_0051cab0,
    report_short_neighbor_0051cb90,
    report_neighbor_pair_0051cbe0,
    crash_status_004090d0,
    crash_stopped_004090e0,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051cca0,
    false_0051ccb0,
    false_00408f70,
    false_00408f80,
};
constexpr char crashed_name_0074aaa4[] = "Crashed";

// Server 00544780. The two 48-entry context clock banks are independent.
void __cdecl reset_context_model_clocks_00544780(Byte* context) {
    auto* const row = cell(0x00be0088 + 0x3ecu * context_index_005c2920(context));
    field<Word>(row) = 0;
    field<Word>(row, 4) = 0;
    for (Word i = 0; i != 48; ++i) {
        field<Word>(row, 9 + 4 * i) = 0xffffffffu;
        field<Word>(row, 0xc9 + 4 * i) = 0xffffffffu;
    }
}

void reset_race_model_packets() {
    alignas(Word) Byte damage[0x68];
    for (Word i = 0; i != 48; ++i) {
        auto* const model = cell(0x00acbaa0 + i * model_stride);
        if (!field<Byte>(model, 0x59a) && !field<Byte>(model, 0x1182)) continue;
        const auto index = field<Word>(model, 0x5b2);
        reset_model_damage_packet_0054aed0(damage, index);
        std::memcpy(model + 0x1327, damage, sizeof(damage));
        field<Word>(model, 0x1323) = interrupt_count_005f77e0();
        field<Word>(model, 0x131b) = 0;
        field<Word>(model, 0x131f) = 0;
        field<Word>(model, 0x131b) = 0xffffffffu;
        field<Word>(model, 0x131f) = 0xffffffffu;
        if (i == selected_model_index_0055a610()) {
            auto* const selected = static_cast<Byte*>(model_render_record_00562a80(i));
            reset_packed_damage_packet_005479f0(selected + 0x1493, i);
        }
    }
}

void rebuild_race_session_models() {
    using ResetModel = void (__thiscall*)(void*);
    void* cursor = nullptr;
    while (next_enabled_model_004f5a80(&cursor)) {
        auto* const model = static_cast<Byte*>(cursor);
        field<ResetModel>(field<void*>(model))(model);
        const auto index = field<Word>(model, 0x5b2);
        copy_session_model_00433cb0(index, model + 0x58e, cell(0x00b31f5c + index * sample_stride));
        const auto distance_factor = field<float>(model, 0x586);
        const auto flags = field<Word>(race_configuration_00544700(), 0x50);
        const auto distance = static_cast<long double>(track_length_0051692a()) * ((flags & 3u) + 1u);
        field<Word>(model, 0x550) = 0;
        field<float>(model, 0x54c) = static_cast<float>(distance * distance_factor * 0.001f);
    }
}

// Server 004018D0: use the Server's image-local session-stage objects.
void reset_track_controllers_004018d0() {
    void* cursor = nullptr;
    while (next_enabled_model_004f5a80(&cursor)) {
        auto* const model = static_cast<Byte*>(cursor);
        if (!field<Byte>(model, 0x59b)) continue;
        const bool selected = model == static_cast<void* volatile&>(selected_model_0075fba8);
        const auto mode = race_mode_005094c0();
        Word controller = 0x00b8e214;
        if (selected) {
            if (mode == 7) controller = 0x00760030;
        } else if (mode == 4) {
            controller = 0x00760064;
        } else if (mode == 5) {
            controller = 0x0076005c;
        } else if (mode == 7) {
            controller = 0x00760080;
        }
        field<void*>(model, 0x13a3) = cell(controller);
        auto* const stage = field<void*>(model, 0x13a3);
        field<StageAction>(field<void*>(stage))(stage, nullptr, model);
    }
}

// Server 0050ECD0: configure track preparation and link the mechanical timer once.
void initialize_race_track_0050ecd0() {
    image<Byte>(0x00bd6a28) = 0;
    auto* const configuration = race_configuration_00544700();
    const auto percent = field<Byte>(configuration, 0x50) & 4
        ? field<Byte>(configuration, 0x64) >> 1 : field<Byte>(configuration, 0x5f);
    const auto scale = static_cast<float>(static_cast<long double>(percent) * 0.01f);
    auxiliary_preparation_first_00747588 = scale;
    auxiliary_preparation_second_00747584 = scale;
    const auto flags = field<Word>(configuration, 0x4c);
    image<Word>(0x00bd9a9c) = 0;
    image<Word>(0x00bd9aa0) = 0;
    image<Byte>(0x00bd9a98) = static_cast<Byte>((flags >> 30) & 1);
    image<Word>(0x00bd9aa4) = 0;
    image<Word>(0x00bd9aa8) = race_mode_005094c0() == 7 && !field<Byte>(model_interface_005385c0(), 0x10327)
        ? static_cast<Word>(server_session_laps_00509510()) + 1u : 0u;

    void* cursor = nullptr;
    while (next_enabled_model_004f5a80(&cursor)) prepare_race_track_model_00529780(cursor, nullptr, cursor);
    if (!image<Byte>(0x00b9230c)) {
        constexpr auto coefficient = (0x00749e78 - 0x00749ae8) / sizeof(nr::physics::CoefficientRecord);
        const auto configured_interval = static_cast<volatile nr::physics::CoefficientRecord&>(
            coefficient_records_00749ad8[coefficient]).value;
        image<Word>(0x00b920a8) = static_cast<Word>(core::binding_truncate_integer(configured_interval));
        image<void*>(0x00b920b4) = image<void*>(0x00b92084);
        image<void*>(0x00b8ec5c) = cell(0x00b920a8);
        image<void*>(0x00b92084) = cell(0x00b8ec50);
        image<Byte>(0x00b9230c) = 1;
    }
    reset_track_controllers_004018d0();
}

// Server 0056E2C0 uses ordered float equality for the zero sentinels.
bool disabled_session(Byte* configuration, Word session) {
    auto* const row = configuration + 0x6d + 8 * session;
    const auto mode = field<std::uint16_t>(row);
    if (field<float>(row, 2) == 0.0f && mode == 0x7fff) return true;
    if (field<Word>(row, 2) == 0x4913a800u && mode == 0) return true;
    return field<float>(row, 2) == 0.0f && mode == 0;
}
} // namespace

// Server CRT 2074: 00508D10 jumps to these two stores at 00508D20.
void __cdecl cpp_initializer_00508d10() {
    auto* const controller = cell(0x00b8e214);
    field<const char*>(controller, 4) = default_track_controller_name_007483c0;
    field<const TrackControllerMethods*>(controller) = &default_track_controller_methods_006f3020;
}

// Server CRT 2206: 0051C8C0 jumps to the state constructor at 0051C8D0.
void __cdecl cpp_initializer_0051c8c0() {
    auto* const state = cell(0x00bce864);
    field<const char*>(state, 4) = done_for_session_name_0074aa88;
    field<Word>(state, 8) = 0;
    field<const DoneForSessionMethods*>(state) = &done_for_session_methods_006f3820;
}

// Server CRT 2207: 0051C8F0 jumps to the state constructor at 0051C900.
void __cdecl cpp_initializer_0051c8f0() {
    auto* const state = cell(0x00bce87c);
    field<const char*>(state, 4) = crashing_name_0074aa98;
    field<Word>(state, 8) = 1;
    field<const CrashStateMethods*>(state) = &crashing_methods_006f3868;
}

// Server CRT 2208: 0051C920 jumps to the state constructor at 0051C930.
void __cdecl cpp_initializer_0051c920() {
    auto* const state = cell(0x00bce824);
    field<const char*>(state, 4) = crashed_name_0074aaa4;
    field<Word>(state, 8) = 2;
    field<const CrashStateMethods*>(state) = &crashed_methods_006f38b0;
}

// Server CRT 2209: 0051C950 jumps to the state constructor at 0051C960.
void __cdecl cpp_initializer_0051c950() {
    auto* const state = cell(0x00bce838);
    field<const char*>(state, 4) = non_ai_car_name_0074aaac;
    field<Word>(state, 8) = 3;
    field<const NonAICarMethods*>(state) = &non_ai_car_methods_006f38f8;
}

// Server 00509140. End each disabled nonfinal session before selecting the next.
void __cdecl select_race_session_00509140(Word session) {
    for (;;) {
        if (session == 0) image<Byte>(0x00b8e260) = 0;
        image<Word>(0x00beae59) = session;
        image<std::int32_t>(0x00beae5d) = race_results_pending_0074b8d4;
        image<Word>(0x00beae65) = 0;
        reset_race_session_clock_005096e0(0);
        visit_state_contexts_005448f0(return_context_to_lobby_00544760);
        visit_state_contexts_005448f0(reset_context_model_clocks_00544780);
        reset_race_model_auxiliaries();
        initialize_session_packets_00551310();
        reset_race_model_packets();
        rebuild_race_session_models();

        // 00578120 begins the model bank stage; it clears its two shared counters too.
        image<Word>(0x00c73e90 + 0x6c14) = 0;
        image<Word>(0x00d34964) = 0;
        image<Byte>(0x00cb6368) = 0;
        image<Byte>(0x00c73e90 + 0x995c) = 0;
        if (image<std::uint16_t>(0x00beae13 + session * 8u) == 5) image<Byte>(0x00c7d7ec) = 1;
        (void)simulation_interface_00bdfea0; // 005385E0
        const auto key = image<Word>(0x00beade8); // 005446F0
        phase_four_provider_005a3c10(cell(0x00e0aaa8), nullptr, session, key, cell(0x00bdfe00));
        initialize_race_interfaces_005387d0();
        initialize_race_track_0050ecd0();

        auto* const configuration = race_configuration_00544700();
        const auto last = static_cast<std::int32_t>(field<Word>(configuration, 0x67) - 1u);
        if (static_cast<std::int32_t>(session) >= last ||
            !disabled_session(race_configuration_00544700(), session)) return;
        end_race_session_005093a0();
        ++session;
    }
}
}
