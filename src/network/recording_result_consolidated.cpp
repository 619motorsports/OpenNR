#include "recording_result_state.h"
#include "recording_grid_internal.h"
#include <intrin.h>
#include "session_chat.h"
#include "core/interface_startup.h"
#include "core/task_scheduler.h"
#include "core/game_server_model_prepare.h"
#include "physics/model_damage_totals.h"
#include "recording_session_results.h"
#include "core/random.h"
#include "physics/pit_lane_query.h"

// === src/network/recording_result_dispatch.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 005946B0, 178 bytes. The output remains captured across reset and both postprocessors.
void __cdecl build_recorded_results_005946b0(void*, RecordedGridView*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using namespace grid_detail;
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* output = pointer(incoming[0]);
    reset_recorded_results_00593fc0(output);
    const auto kind = incoming[4];
    switch (kind) {
    case 1: case 2: case 4: {
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_best_00594150(output, grid, low, high, 0, 0);
        break;
    }
    case 3: case 5: case 6: {
        const auto minimum = incoming[9];
        const auto mode = incoming[8];
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_best_00594150(output, grid, low, high, mode, static_cast<std::int32_t>(minimum));
        break;
    }
    case 7: {
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_race_00594340(output, grid, low, high, 0);
        break;
    }
    }
    const auto session = incoming[2];
    const auto sequence = incoming[3];
    word(output, 0x1ea) = session;
    const auto update_states = static_cast<std::uint8_t>(incoming[7]);
    word(output, 0x1ee) = sequence;
    if (update_states != 0) refresh_recorded_result_states_00594fd0(output);
    classify_recorded_results_00594f90(output);
    auto& version = *reinterpret_cast<volatile std::uint16_t*>(add(output, 0x206));
    version = static_cast<std::uint16_t>(version + 1u);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_result_state.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
// NR2003.exe 00538B30, six bytes. The existing startup slot remains its genuine storage boundary.
ClientRaceFlags* __cdecl client_race_interface_00538b30() {
    return *reinterpret_cast<ClientRaceFlags* volatile*>(core::startup_interface_slot_00be0e44);
}
// NR2003.exe 0053DDF0, 20 bytes. EAX returns the original output pointer after the one-byte store.
std::uint8_t* __thiscall ClientRaceFlags::read_flag_0053ddf0(std::uint8_t* output, std::int32_t identity) {
    const auto flag = recording_byte(address(this) + static_cast<std::uint32_t>(identity) + 0x137u);
    *static_cast<volatile std::uint8_t*>(output) = flag;
    return output;
}
// NR2003.exe 00594F10, 117 bytes. Both the flag and final packet use the caller's original argument word.
std::uint32_t __cdecl recorded_result_class_00594f10(std::uint32_t) {
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto server = core::in_server_005f8890();
    const auto identity = incoming[0];
    auto* output = reinterpret_cast<std::uint8_t*>(const_cast<std::uint32_t*>(incoming));
    std::uint8_t* flag;
    if (server) {
        auto* race = static_cast<core::ServerRaceFlags*>(nr::physics::race_interface_00538ae0());
        flag = race->read_flag_0053d5f0(output, static_cast<std::int32_t>(identity));
    } else {
        flag = client_race_interface_00538b30()->read_flag_0053ddf0(output, static_cast<std::int32_t>(identity));
    }
    if ((*static_cast<volatile std::uint8_t*>(flag) & 2u) != 0) return 0x1c;
    std::uint8_t* model;
    if (core::in_server_005f8890()) model = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(identity));
    else model = core::server_model_interface_00562f70(identity);
    if (model == nullptr) return 0x22;
    using Packet = void* (__thiscall*)(void*);
    const auto table = word(model);
    const auto callback = reinterpret_cast<Packet>(word(pointer(table + 4u)));
    incoming[0] = address(callback(model));
    return core::damage_packet_state_00547f90(pointer(incoming[0]));
}
// NR2003.exe 00594F90, 60 bytes. The callback can change the packed word before its late read.
void __cdecl classify_recorded_results_00594f90(void* results) {
    auto* packed = add(results, 4);
    for (std::uint32_t row = 0; row < 48; ++row) {
        const auto identity = recording_byte(address(packed) + 5u);
        if (identity != 0xffu) {
            const auto classification = recorded_result_class_00594f10(identity);
            const auto previous = word(packed);
            word(packed) = (((classification << 20u) ^ previous) & 0x3f00000u) ^ previous;
        }
        packed = add(packed, 10);
    }
}
// NR2003.exe 00594FD0, 175 bytes. Sample each identity again after the thread predicate.
void __cdecl refresh_recorded_result_states_00594fd0(void* results) {
    auto* original = results;
    auto identity_address = address(original) + 9u;
    for (std::uint32_t row = 0; row < 48; ++row) {
        if (recording_byte(identity_address) != 0xffu) {
            std::uint8_t* model;
            if (core::in_server_005f8890()) {
                const auto identity = recording_byte(identity_address);
                model = static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity), 0x1186));
            } else model = client_model_record_00574370(recording_byte(identity_address));
            recording_byte(identity_address - 1u) = model == nullptr ? 0 : recording_byte(address(model) + 0xa4u);
        }
        identity_address += 10u;
    }
    if (recording_byte(address(original) + 0x1e9u) != 0xffu) {
        std::uint8_t* model;
        if (core::in_server_005f8890()) {
            const auto identity = recording_byte(address(original) + 0x1e9u);
            model = static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity), 0x1186));
        } else model = client_model_record_00574370(recording_byte(address(original) + 0x1e9u));
        recording_byte(address(original) + 0x1e8u) = model == nullptr ? 0 : recording_byte(address(model) + 0xa4u);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_result_merge.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace merge_detail {
struct Pair { std::uint32_t low, high; };
double read_double(const Pair& pair) {
    double value;
    std::memcpy(&value, &pair, sizeof(value));
    return value;
}
void write_double(Pair& pair, double value) {
    std::memcpy(&pair, &value, sizeof(pair));
}
float read_float(const void* address) {
    return *reinterpret_cast<const volatile float*>(address);
}
}
// NR2003.exe 00594780, 451 bytes. The pointer list occupies the caller's original variable argument words.
void __cdecl merge_recorded_best_00594780(void*, std::int32_t, ...) {
    using namespace grid_detail;
    using namespace merge_detail;
    auto* arguments = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    reset_recorded_results_00593fc0(pointer(arguments[0]));
    std::uint8_t states[48]{};
    Pair times[48];
    std::uint32_t columns[48];
    const Pair maximum{maximum_low, maximum_high};
    for (std::uint32_t i = 0; i < 48; ++i) { times[i] = maximum; columns[i] = 0xffffffffu; }
    auto* list = arguments + 2;
    auto source = list[0];
    while (source != 0) {
        auto* state = pointer(source + 8u);
        for (std::uint32_t row = 0; row < 48; ++row) {
            const auto identity = recording_byte(address(state) + 1u);
            if (identity != 0xffu) {
                auto* model = add(nr::physics::model_records_00acca30, static_cast<std::uint32_t>(identity) * 0x2214u);
                if (recording_byte(address(model) + 0x59au) == 0 || recording_byte(address(state)) == recording_byte(address(model) + 0x122au)) {
                    const double sample = static_cast<double>(read_float(add(state, 0xfffffff8u)));
                    if (sample < read_double(times[identity])) {
                        const auto packed = word(add(state, 0xfffffffcu));
                        write_double(times[identity], sample);
                        columns[identity] = packed & 0x3ffu;
                        states[identity] = recording_byte(address(state));
                    }
                }
            }
            state = add(state, 10);
        }
        source = list[1];
        ++list;
    }
    std::int32_t last = -1, count = 0;
    const double maximum_value = read_double(maximum);
    for (std::int32_t i = 0; i < 48; ++i) {
        if (read_double(times[i]) < maximum_value) { last = i; ++count; }
    }
    const auto limit = static_cast<std::int32_t>(arguments[1]);
    if (limit < count) count = limit;
    if (count > 48) count = 48;
    if (count < 1) return;
    auto output = arguments[0];
    do {
        std::int32_t selected = -1;
        Pair best = maximum;
        for (std::int32_t i = 0; i <= last; ++i) {
            if (read_double(times[i]) < read_double(best)) { best = times[i]; selected = i; }
        }
        write_recorded_result_00594060(pointer(output), selected, states[selected], best.low, best.high, columns[selected], 0, 0, 0);
        --count;
        times[selected] = maximum;
        output += 10u;
    } while (count != 0);
    mirror_recorded_result_00594100(pointer(arguments[0]));
}
// NR2003.exe 00594950, 500 bytes. Each source pointer is followed by its live quota word.
void __cdecl merge_recorded_quotas_00594950(void*, std::int32_t, ...) {
    using namespace grid_detail;
    using namespace merge_detail;
    auto* arguments = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    reset_recorded_results_00593fc0(pointer(arguments[0]));
    std::uint8_t used[48]{};
    const Pair maximum{maximum_low, maximum_high};
    std::int32_t count = 0;
    auto* list = arguments + 2;
    auto source = list[0];
    while (source != 0) {
        auto limit = static_cast<std::int32_t>(arguments[1]);
        const auto quota_end = static_cast<std::int32_t>(list[1] + static_cast<std::uint32_t>(count));
        if (quota_end < limit) limit = quota_end;
        if (limit > 48) limit = 48;
        if (count < limit) {
            auto output = arguments[0] + static_cast<std::uint32_t>(count) * 10u;
            auto remaining = count;
            do {
                std::int32_t selected = -1;
                std::uint32_t column = 0xffffffffu;
                std::uint8_t state = 0;
                Pair best = maximum;
                auto* packed = pointer(source + 4u);
                for (std::uint32_t row = 0; row < 48; ++row) {
                    const auto identity = recording_byte(address(packed) + 5u);
                    if (identity != 0xffu && used[identity] == 0) {
                        const double sample = static_cast<double>(read_float(add(packed, 0xfffffffcu)));
                        if (sample < read_double(best)) {
                            const auto value = word(packed);
                            const auto fresh_state = recording_byte(address(packed) + 4u);
                            write_double(best, sample);
                            selected = identity;
                            column = value & 0x3ffu;
                            state = fresh_state;
                        }
                    }
                    packed = add(packed, 10);
                }
                if (selected == -1) break;
                write_recorded_result_00594060(pointer(output), selected, state, best.low, best.high, column, 0, 0, 0);
                ++count;
                ++remaining;
                output += 10u;
                used[selected] = 1;
            } while (remaining < limit);
        }
        source = list[2];
        list += 2;
    }
    if (count != 0) {
        Pair best = maximum;
        std::uint32_t selected = 0xffffffffu, column = 0xffffffffu;
        std::uint8_t state = 0;
        auto* packed = pointer(arguments[0] + 4u);
        for (std::int32_t i = 0; i < count; ++i) {
            const double sample = static_cast<double>(read_float(add(packed, 0xfffffffcu)));
            if (sample < read_double(best)) {
                state = recording_byte(address(packed) + 4u);
                selected = recording_byte(address(packed) + 5u);
                write_double(best, sample);
                column = word(packed) & 0x3ffu;
            }
            packed = add(packed, 10);
        }
        write_recorded_result_00594060(pointer(arguments[0] + 0x1e0u), selected, state, best.low, best.high, column, 0, 0, 0);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_result_fill.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
// NR2003.exe 005940D0, 36 bytes. Compare the identity byte against the full incoming word.
std::int32_t __cdecl find_recorded_row_005940d0(void* results,std::uint32_t identity) {
    auto at=address(results)+9u;
    for(std::int32_t row=0;row<48;++row,at+=10u)if(recording_byte(at)==identity)return row;
    return -1;
}
// NR2003.exe 00594B50, 133 bytes. The state provider precedes all row scans and argument reloads.
void __cdecl insert_missing_recorded_row_00594b50(void*,std::uint32_t) {
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto server=core::in_server_005f8890();
    const auto identity=arguments[1];
    std::uint8_t* model=server?static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity),0x1186u)):client_model_record_00574370(identity);
    const auto state=model==nullptr?0:word(model,0xa4);
    auto* output=pointer(arguments[0]);
    for(std::uint32_t row=0;row<48;++row){
        const auto existing=recording_byte(address(output)+9u);
        if(existing==0xffu){
            write_recorded_result_00594060(output,identity,state,0,0xc0000000u,0,0,0,0);return;
        }
        if(existing==static_cast<std::uint8_t>(identity) && recording_byte(address(output)+8u)==static_cast<std::uint8_t>(state))return;
        output=add(output,10);
    }
}
namespace fill_detail {
#pragma pack(push,1)
struct Candidate {std::uint32_t weight;std::uint8_t identity,state;};
#pragma pack(pop)
static_assert(sizeof(Candidate)==6);
std::int32_t uniform_weight(bool positive) {
    // Immutable native operands at 006F6CD8 (+99) and 006F6CD0 (-99).
    const double scale = positive ? 99.0 : -99.0;
    const auto draw = reinterpret_cast<double(__cdecl*)(std::uint32_t)>(&core::random_uniform_005f56b0);
    return static_cast<std::int32_t>(static_cast<std::int64_t>(draw(0) * scale));
}
double sample_weight(core::ModelPreparationWeights* model, std::uint32_t index) {
    const auto raw = &core::ModelPreparationWeights::sample_004f6e10;
    double (__thiscall core::ModelPreparationWeights::*fn)(std::uint32_t, std::uint32_t);
    std::memcpy(&fn, &raw, sizeof(fn));
    return (model->*fn)(index, 0);
}
std::int32_t sampled_weight(core::ModelPreparationWeights* model) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_three_halves_006ea494;
    const float a = static_cast<float>(sample_weight(model, 8) - track_one_006e97d8);
    const float b = static_cast<float>(sample_weight(model, 10) - track_one_006e97d8);
    const float c = static_cast<float>(sample_weight(model, 9) - track_one_006e97d8);
    const float d = static_cast<float>(sample_weight(model, 3) - track_one_006e97d8);
    const auto mode = word(core::model_weight_selection_00bdbd00);
    const std::uint32_t indices[6]{5, 6, 6, 6, 7, 4};
    const double extra = mode <= 5
        ? sample_weight(model, indices[mode]) - static_cast<double>(track_one_006e97d8)
        : static_cast<double>(track_zero_006ea454);
    constexpr float multiplier = 1.2f; // 0x3f99999a
    constexpr float scale = -320.0f;   // 0xc3a00000
    const double combined = ((extra + d) * track_three_halves_006ea494 + (static_cast<double>(c) + b) * multiplier + a) * scale;
    const auto result = static_cast<std::int32_t>(static_cast<std::int64_t>(combined));
    auto bonus = 50u - static_cast<std::uint32_t>(result);
    if (static_cast<std::int32_t>(bonus) < 0) bonus = 0;
    else if (static_cast<std::int32_t>(bonus) > 99) bonus = 99;
    return static_cast<std::int32_t>(bonus);
}
}
// NR2003.exe 00594BE0, 778 bytes. Candidate order and all random/store boundaries follow the native path.
void __cdecl fill_missing_recorded_rows_00594be0(void*,std::int32_t,std::uint32_t) {
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if(!core::in_server_005f8890())return;
    std::int32_t present=0;
    auto scan=arguments[0]+9u;
    for(std::uint32_t row=0;row<48;++row,scan+=10u)if(recording_byte(scan)!=0xffu)++present;
    fill_detail::Candidate candidates[48];std::int32_t count=0;
    for(std::uint32_t identity=0;identity<48;++identity){
        auto& entry=candidates[identity];entry.weight=0;entry.identity=entry.state=0;
        auto* detail=static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity),0x1186));
        auto* model=nr::physics::get_model_record_004f5970(identity);
        auto* active=nr::physics::get_model_record_004f5970(identity);
        if(recording_byte(address(active)+0x59a)==0 && recording_byte(address(nr::physics::get_model_record_004f5970(identity))+0x1182)==0)continue;
        const auto priority=*reinterpret_cast<volatile std::int16_t*>(add(detail,0xa0));
        if(priority==0 || model==*reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::selected_model_00760b38))continue;
        const auto previous=find_recorded_row_005940d0(pointer(arguments[0]),identity);
        if(previous!=-1){
            const auto results=arguments[0];
            const auto state=recording_byte(address(detail)+0xa4u);
            if(state==recording_byte(results+static_cast<std::uint32_t>(previous)*10u+8u))continue;
        }
        const auto sampled=recording_byte(address(detail)+0xacu);
        entry.identity=static_cast<std::uint8_t>(identity);entry.state=recording_byte(address(detail)+0xa4u);
        if(sampled!=0){
            entry.weight=static_cast<std::uint32_t>(static_cast<std::int32_t>(priority))+250u;
            entry.weight+=fill_detail::sampled_weight(reinterpret_cast<core::ModelPreparationWeights*>(add(model,0x16be)));
        }else {
            auto* current=nr::physics::get_model_record_004f5970(identity);
            if(recording_byte(address(current)+0x59a)==0 && recording_byte(address(nr::physics::get_model_record_004f5970(identity))+0x1182)!=0)
                entry.weight+=static_cast<std::uint32_t>(fill_detail::uniform_weight(true));
            else {
                const auto flag=static_cast<std::uint8_t>(arguments[2]);
                const auto random=fill_detail::uniform_weight(false);
                const auto base=flag?350u:static_cast<std::uint32_t>(*reinterpret_cast<volatile std::int16_t*>(add(detail,0xa0)));
                entry.weight=base-static_cast<std::uint32_t>(random);
            }
        }
        ++count;
    }
    const auto available=static_cast<std::int32_t>(arguments[1]-static_cast<std::uint32_t>(present));
    if(available<count)count=available;
    for(std::int32_t inserted=0;inserted<count;++inserted){
        std::int32_t selected=-1,weight=0;
        for(std::int32_t row=0;row<48;++row)if(static_cast<std::int32_t>(candidates[row].weight)>weight){weight=candidates[row].weight;selected=row;}
        if(selected==-1)return;
        insert_missing_recorded_row_00594b50(pointer(arguments[0]),candidates[selected].identity);
        candidates[selected].weight=0;candidates[selected].identity=candidates[selected].state=0;
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
