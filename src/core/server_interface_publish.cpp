#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace nr2003::server {

// The receivers belong to their Server constructors. This unit owns only the lists and slots.
struct StartupModel;
struct StartupSession;
struct StartupSimulation;
struct StartupTrackRules;
struct StartupRecords;
struct StartupBackground;
struct StartupInterface76a1b0;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
struct StartupInterface86ae78;
struct StartupInterface7a5968;
struct StartupPairRecord7a5830;
struct StartupPairRecord7a5cd0;
struct StartupNamedRecord797ae8;
struct StartupNamedRecord7bd4a0;

extern StartupModel startup_model_0076e690;
extern StartupSession startup_session_007a6f60;
extern StartupSimulation startup_simulation_007a5e98;
extern StartupTrackRules startup_track_rules_0076a2a0;
extern StartupRecords startup_records_007be460;
extern StartupBackground startup_background_0079b628;
extern StartupInterface76a1b0 startup_interface_0076a1b0;
extern StartupInterface86aea0 startup_interface_0086aea0;
extern StartupInterface7a5a08 startup_interface_007a5a08;
extern StartupInterface86ae78 startup_interface_0086ae78;
extern StartupInterface7a5968 startup_interface_007a5968;
extern StartupPairRecord7a5830 startup_pair_source_007a5830[2];
extern StartupPairRecord7a5cd0 startup_pair_source_007a5cd0[2];
extern StartupNamedRecord797ae8 startup_named_source_00797ae8[26];
extern StartupNamedRecord7bd4a0 startup_named_source_007bd4a0[26];

StartupPairRecord7a5830* volatile startup_pairs_0086ae70[2];
StartupPairRecord7a5cd0* volatile startup_pairs_0079b620[2];
StartupNamedRecord797ae8* volatile startup_named_0086ae08[26];
StartupNamedRecord7bd4a0* volatile startup_named_007a5e20[26];

StartupModel* volatile model_interface_00bdfe98;
StartupSession* volatile session_interface_00bdfe9c;
StartupSimulation* volatile simulation_interface_00bdfea0;
StartupTrackRules* volatile track_rules_interface_00bdfea4;
StartupRecords* volatile records_interface_00bdfea8;
StartupInterface76a1b0* volatile startup_slot_00bdfeac;
StartupBackground* volatile background_interface_00bdfeb0;
StartupInterface86aea0* volatile startup_slot_00bdfeb4;
StartupInterface7a5a08* volatile startup_slot_00bdfeb8;
StartupInterface86ae78* volatile startup_slot_00bdfebc;
StartupPairRecord7a5830* volatile* volatile startup_slot_00bdfec0;
StartupPairRecord7a5cd0* volatile* volatile startup_slot_00bdfec4;
StartupNamedRecord797ae8* volatile* volatile startup_slot_00bdfec8;
StartupNamedRecord7bd4a0* volatile* volatile startup_slot_00bdfecc;
StartupInterface7a5968* volatile startup_slot_00bdfed0;

// server.exe 005385D0, six bytes.
StartupSession* __cdecl server_session_interface_005385d0() {
    return session_interface_00bdfe9c;
}

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl game_background_phase_0055a0b0();
std::uint8_t* __cdecl background_recorder_00538630();
std::uint32_t __cdecl mode_0056ddc0();
std::int32_t __cdecl task_get_rate_005f7760();

float startup_scalar_0074b754 = 10.0f;
float startup_scalar_0074b758 = 10.0f;
std::uint32_t published_interface_session_0074b760 = UINT32_MAX;
extern const float startup_scalar_threshold_006e944c = 0.5f;

namespace {
template<class Record>
Record* record_at(Record* base, std::uint32_t index, std::uint32_t stride) {
    // The constructors establish byte strides without establishing the record layouts here.
    return reinterpret_cast<Record*>(reinterpret_cast<std::uintptr_t>(base) + index * stride);
}
}

// Server 00539F70 writes two unaligned word arrays.
std::uint32_t __fastcall initialize_startup_model_00539f70(StartupModel* model) {
    constexpr std::uint32_t unset = 0x7ffffffe;
    constexpr std::uint32_t initial = 0x7f;
    auto* cell = reinterpret_cast<unsigned char*>(model) + 0x28e76;
    for (unsigned i = 0; i < 48; ++i, cell += 4) std::memcpy(cell, &unset, sizeof unset);
    for (unsigned i = 0; i < 100; ++i, cell += 4) std::memcpy(cell, &initial, sizeof initial);
    return initial;
}

__declspec(noinline) void __cdecl publish_interfaces_005384e0(
    StartupModel* model, StartupSession* session, StartupSimulation* simulation,
    StartupTrackRules* track_rules, StartupRecords* records, StartupInterface76a1b0* interface_76a1b0,
    StartupBackground* background, StartupInterface86aea0* interface_86aea0,
    StartupInterface7a5a08* interface_7a5a08, StartupInterface86ae78* interface_86ae78,
    StartupPairRecord7a5830* volatile* first_pair, StartupPairRecord7a5cd0* volatile* second_pair,
    StartupNamedRecord797ae8* volatile* first_named, StartupNamedRecord7bd4a0* volatile* second_named,
    StartupInterface7a5968* interface_7a5968) {
    session_interface_00bdfe9c = session;
    simulation_interface_00bdfea0 = simulation;
    track_rules_interface_00bdfea4 = track_rules;
    records_interface_00bdfea8 = records;
    startup_slot_00bdfeac = interface_76a1b0;
    background_interface_00bdfeb0 = background;
    startup_slot_00bdfeb4 = interface_86aea0;
    startup_slot_00bdfeb8 = interface_7a5a08;
    startup_slot_00bdfebc = interface_86ae78;
    startup_slot_00bdfec0 = first_pair;
    startup_slot_00bdfec4 = second_pair;
    startup_slot_00bdfec8 = first_named;
    model_interface_00bdfe98 = model;
    startup_slot_00bdfecc = second_named;
    startup_slot_00bdfed0 = interface_7a5968;
    initialize_startup_model_00539f70(model);
    if (startup_scalar_0074b754 < startup_scalar_threshold_006e944c) startup_scalar_0074b754 = 0.5f;
    if (startup_scalar_0074b758 < startup_scalar_threshold_006e944c) startup_scalar_0074b758 = 0.5f;
}

void __cdecl begin_00415220() {
    for (std::uint32_t i = 0; i < 2; ++i)
        startup_pairs_0086ae70[i] = record_at(startup_pair_source_007a5830, i, 0x9b);
    for (std::uint32_t i = 0; i < 2; ++i)
        startup_pairs_0079b620[i] = record_at(startup_pair_source_007a5cd0, i, 0x9b);
    for (std::uint32_t i = 0; i < 26; ++i) {
        startup_named_0086ae08[i] = record_at(startup_named_source_00797ae8, i, 0x247);
        startup_named_007a5e20[i] = record_at(startup_named_source_007bd4a0, i, 0x9b);
    }
    publish_interfaces_005384e0(&startup_model_0076e690, &startup_session_007a6f60,
        &startup_simulation_007a5e98, &startup_track_rules_0076a2a0, &startup_records_007be460,
        &startup_interface_0076a1b0, &startup_background_0079b628, &startup_interface_0086aea0,
        &startup_interface_007a5a08, &startup_interface_0086ae78, startup_pairs_0086ae70,
        startup_pairs_0079b620, startup_named_0086ae08, startup_named_007a5e20, &startup_interface_007a5968);
}

namespace {

template<unsigned Slot>
void call_background_interface(void* receiver) {
    using Method = void (__thiscall*)(void*);
    (*static_cast<const Method* volatile*>(receiver))[Slot](receiver);
}

template<unsigned Slot>
void visit_background_interfaces() {
    for (unsigned i = 0; i != 26; ++i) call_background_interface<Slot>(startup_slot_00bdfecc[i]);
    for (unsigned i = 0; i != 2; ++i) call_background_interface<Slot>(startup_slot_00bdfec0[i]);
    if constexpr (Slot == 1) {
        for (unsigned i = 0; i != 2; ++i) call_background_interface<Slot>(startup_slot_00bdfec4[i]);
    }
    call_background_interface<Slot>(startup_slot_00bdfed0);
    call_background_interface<Slot>(background_interface_00bdfeb0);
    call_background_interface<Slot>(startup_slot_00bdfeb8);
    call_background_interface<Slot>(startup_slot_00bdfebc);
    call_background_interface<Slot>(startup_slot_00bdfeb4);
    call_background_interface<Slot>(startup_slot_00bdfeac);
    call_background_interface<Slot>(records_interface_00bdfea8);
}

} // namespace

// Server 00538BF0 reloads the receiver after each call.
void __cdecl reset_background_interfaces_00538bf0() {
    visit_background_interfaces<1>();
}

// server.exe 00538C90: initialize background interfaces (vtable slot 2) and record live session index.
void __cdecl stage_provider_00538c90() {
    call_background_interface<2>(records_interface_00bdfea8);
    call_background_interface<2>(startup_slot_00bdfeac);
    call_background_interface<2>(startup_slot_00bdfeb4);
    call_background_interface<2>(startup_slot_00bdfeb8);
    call_background_interface<2>(startup_slot_00bdfebc);
    call_background_interface<2>(background_interface_00bdfeb0);
    call_background_interface<2>(startup_slot_00bdfed0);
    for (unsigned i = 0; i != 2; ++i) call_background_interface<2>(startup_slot_00bdfec0[i]);
    for (unsigned i = 0; i != 2; ++i) call_background_interface<2>(startup_slot_00bdfec4[i]);
    for (unsigned i = 0; i != 26; ++i) call_background_interface<2>(startup_slot_00bdfecc[i]);
    // 00566D70 -> 0055A1B0 reads DWORD [0x00C05848] into [0x0074B760].
    std::uint32_t session_index = 0;
    std::memcpy(&session_index,
                server_zero_state_00760000 + (0x00c05848u - 0x00760000u),
                sizeof(session_index));
    static_cast<volatile std::uint32_t&>(published_interface_session_0074b760) = session_index;
}

// Server 00538D40 skips the two player interfaces.
void __cdecl finalize_background_interfaces_00538d40() {
    visit_background_interfaces<3>();
}

namespace {

double read_interface_clock(const void* receiver, std::uint32_t offset) {
    double value = 0.0;
    std::memcpy(&value, static_cast<const std::uint8_t*>(receiver) + offset, sizeof(value));
    return value;
}

// server.exe 00524460 -> 00522010: update non-dedicated auxiliary clock and timer at 00BD01A0.
void step_non_dedicated_auxiliary_00524460(double view_clock) {
    auto* const aux = server_zero_state_00760000 + (0x00bd01a0u - 0x00760000u);
    const auto rate = task_get_rate_005f7760();
    std::memcpy(aux + 0xbd, &view_clock, sizeof(view_clock));
    if (rate > 0) {
        const float dt = 1.0f / static_cast<float>(rate);
        std::memcpy(aux + 0xaf, &dt, sizeof(dt));
        float timer = 0.0f;
        std::memcpy(&timer, aux + 0xc5, sizeof(timer));
        if (timer > 0.0f) {
            timer -= dt;
            std::memcpy(aux + 0xc5, &timer, sizeof(timer));
        }
    }
}

} // namespace

// server.exe 00538EA0 (444 bytes): advance background interfaces whose clock >= live view clock.
void __cdecl phase_four_provider_00538ea0() {
    double view_clock = 0.0;
    // 00566DE0 -> 0055A270 loads double [0x00C05854].
    std::memcpy(&view_clock,
                server_zero_state_00760000 + (0x00c05854u - 0x00760000u),
                sizeof(view_clock));

    if (!(read_interface_clock(startup_slot_00bdfecc[0], 0x0c) < view_clock)) {
        for (unsigned i = 0; i != 26; ++i)
            call_background_interface<8>(startup_slot_00bdfecc[i]);
    }
    if (!(read_interface_clock(startup_slot_00bdfec0[0], 0x0c) < view_clock)) {
        for (unsigned i = 0; i != 2; ++i)
            call_background_interface<8>(startup_slot_00bdfec0[i]);
    }
    if (!(read_interface_clock(startup_slot_00bdfec4[0], 0x0c) < view_clock)) {
        for (unsigned i = 0; i != 2; ++i)
            call_background_interface<8>(startup_slot_00bdfec4[i]);
    }
    if (!(read_interface_clock(startup_slot_00bdfed0, 0x0c) < view_clock))
        call_background_interface<8>(startup_slot_00bdfed0);
    if (!(read_interface_clock(startup_slot_00bdfebc, 0x0c) < view_clock))
        call_background_interface<8>(startup_slot_00bdfebc);
    if (!(read_interface_clock(background_interface_00bdfeb0, 0x0c) < view_clock))
        call_background_interface<8>(background_interface_00bdfeb0);
    if (!(read_interface_clock(startup_slot_00bdfeb8, 0x0c) < view_clock))
        call_background_interface<8>(startup_slot_00bdfeb8);
    if (!(read_interface_clock(startup_slot_00bdfeb4, 0x0c) < view_clock))
        call_background_interface<8>(startup_slot_00bdfeb4);
    if (!(read_interface_clock(startup_slot_00bdfeac, 0x0c) < view_clock))
        call_background_interface<8>(startup_slot_00bdfeac);
    if (!(read_interface_clock(records_interface_00bdfea8, 0x0c) < view_clock))
        call_background_interface<8>(records_interface_00bdfea8);
    if (!(read_interface_clock(background_interface_00bdfeb0, 0x1c) < view_clock))
        call_background_interface<9>(background_interface_00bdfeb0);

    if (static_cast<std::uint8_t>(mode_0056ddc0()) == 0) {
        double refreshed_clock = 0.0;
        std::memcpy(&refreshed_clock,
                    server_zero_state_00760000 + (0x00c05854u - 0x00760000u),
                    sizeof(refreshed_clock));
        step_non_dedicated_auxiliary_00524460(refreshed_clock);
    }
}

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace {

// Indexed receivers have a 0x9b stride.
#pragma pack(push, 1)
struct BackgroundModelVptr {
    std::uintptr_t table;
};
#pragma pack(pop)

__forceinline void reset_background_model_interface(void* receiver, std::uint32_t index) {
    using Reset = void (__fastcall*)(void*, void*, std::uint32_t);
    const auto table = static_cast<const volatile BackgroundModelVptr*>(receiver)->table;
    const auto reset = *reinterpret_cast<const volatile Reset*>(table + 0x14u);
    reset(receiver, reinterpret_cast<void*>(table), index);
}

} // namespace

// Server 00538DD0 captures the index between the first getter and vptr reads.
__declspec(noinline) void __cdecl reset_background_model_interfaces_00538dd0(std::uint32_t) {
    if (game_background_phase_0055a0b0() != 4) return;

    void* const first = records_interface_00bdfea8;
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const std::uint32_t index = home[0];
    reset_background_model_interface(first, index);
    reset_background_model_interface(startup_slot_00bdfeac, index);
    reset_background_model_interface(startup_slot_00bdfeb4, index);
    reset_background_model_interface(startup_slot_00bdfeb8, index);
    reset_background_model_interface(background_recorder_00538630(), index);
    reset_background_model_interface(startup_slot_00bdfebc, index);
    reset_background_model_interface(startup_slot_00bdfed0, index);

    for (std::uint32_t current = 0; current != 2; ++current)
        reset_background_model_interface(startup_slot_00bdfec4[current], index);
    for (std::uint32_t current = 0; current != 2; ++current)
        reset_background_model_interface(startup_slot_00bdfec0[current], index);
    for (std::uint32_t current = 0; current != 26; ++current)
        reset_background_model_interface(startup_slot_00bdfecc[current], index);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// The stock cleanup target is exactly one RET (C3).
void __cdecl end_005385b0() {}

void __cdecl end_004152e0() {
    end_005385b0();
}

} // namespace nr2003::server
