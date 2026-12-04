#include "race_result_finalize.h"
#include "recording_grid_internal.h"
#include "communication.h"
#include "session_transfer_submit.h"
#include "core/race_result_retirement.h"
#include "core/game_server.h"
#include "core/game_server_status_packets.h"
#include "core/game_server_track_updates.h"
#include "core/game_server_session_transition.h"
#include "physics/model_wear.h"
#include "physics/pit_lane_query.h"
#include "menus/race_result_submission.h"
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
// Main 00539E90, 63 bytes. The native getter leaves ECX/EDX intact; retain their values across the source call.
void __cdecl apply_recorded_race_flags_00539e90(void* results) {
    auto row=address(results)+4u;
    for (std::uint32_t remaining=48;remaining!=0;--remaining,row+=10u) {
        const auto identity=recording_byte(row+5u);
        if (identity==0xff) continue;
        auto* race=nr::physics::race_interface_00538ae0();
        const auto flag=word(race,0x90cu+static_cast<std::uint32_t>(identity)*4u)<<26;
        const auto old=word(pointer(row));
        word(pointer(row))=((old^flag)&0x03ffffffu)^flag;
    }
}
namespace race_finalize_detail {
// Offsets are relative to the native frame after its three saved registers.
volatile std::uint32_t& slot(void* frame,std::uint32_t offset) { return word(frame,offset); }
void* at(void* frame,std::uint32_t offset) { return pointer(address(frame)+offset); }
std::uint32_t query(void* object,std::uint32_t offset) {
    using Query=std::uint32_t (__thiscall*)(void*);
    auto* table=pointer(word(object));
    return reinterpret_cast<Query>(word(table,offset))(object);
}
void build_race(void* object, void* output) {
    auto* const grid = reinterpret_cast<RecordedGridView*>(query(object, 0x30));
    rank_recorded_race_00594340(output, grid, maximum_low, maximum_high, 1u);
}
void finish_race(void* output) {
    refresh_recorded_result_states_00594fd0(output);
    core::retire_result_models_0053a3c0(output);
    classify_recorded_results_00594f90(output);
    apply_recorded_race_flags_00539e90(output);
    reinterpret_cast<core::ResultRaceTotals*>(nr::physics::race_interface_00538ae0())->copy_0053da40(output);
}
bool start_warning(void* frame, std::uint32_t code) {
    slot(frame, 0x28) = 1;
    recording_byte(address(frame) + 0x2cu) = 0;
    const auto error_id = core::server_error_code_0061cdf0(static_cast<std::int32_t>(code));
    auto* const buffer = static_cast<char*>(at(frame, 0x2c));
    format_network_message_00619640(buffer, 0x50, error_id, nullptr);
    core::write_game_server_report_004fabc0(1, buffer);
    slot(frame, 0x0c) = 0;
    return next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(at(frame, 0x0c))) != 0;
}
void send_warning(void* frame) {
    const auto length = static_cast<std::uint32_t>(std::strlen(static_cast<const char*>(at(frame, 0x2c)))) + 5u;
    submit_context_transfer_005c38b0(
        static_cast<std::uint8_t*>(pointer(slot(frame, 0x0c))), 0x41, length, at(frame, 0x28));
}
void warn_contexts(void* frame, std::uint32_t code) {
    if (!start_warning(frame, code)) return;
    do {
        auto* context = static_cast<std::uint8_t*>(pointer(slot(frame, 0x0c)));
        if (context_state_005c2d40(context) == 2) {
            context = static_cast<std::uint8_t*>(pointer(slot(frame, 0x0c)));
            if (context_mode_005c2d20(context) != 1) send_warning(frame);
        }
    } while (next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(at(frame, 0x0c))));
}
void select_host(void* frame) {
    slot(frame, 0xa0) = 0;
    slot(frame, 0x10) = 0;
    auto found = next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(at(frame, 0x10)));
    while (found != 0) {
        if (context_mode_005c2d20(static_cast<std::uint8_t*>(pointer(slot(frame, 0x10)))) == 1) break;
        found = next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(at(frame, 0x10)));
    }
    const auto current = slot(frame, 0x10);
    if (current == 0) return;
    const auto index = static_cast<std::uint32_t>(context_index_005c2e10(static_cast<std::uint8_t*>(pointer(current))));
    const auto model = word(core::game_server_records_00be11a7, index * 1004u);
    if (model != 0) slot(frame, 0xa0) = word(pointer(model), 0x11ee);
}
void submit_packet(void* frame, void* configuration) {
    slot(frame, 0x9c) = word(configuration, 0x40);
    slot(frame, 0xa4) = slot(frame, 0x20);
    slot(frame, 0xa8) = core::configuration_track_class_005956a0(configuration);
    slot(frame, 0xac) = slot(frame, 0x0c);
    menus::submit_race_result_packet_00625c80(at(frame, 0x9c));
}
bool long_enough(void* frame) {
    const auto laps = static_cast<std::int32_t>(slot(frame, 0x18));
    const float reference = *reinterpret_cast<const volatile float*>(core::track_reference_00b8fa5c);
    return !(static_cast<double>(laps) * static_cast<double>(reference) < 600.0);
}
void collect_rows(void* frame,void* results) {
    auto output=address(frame)+0xb4u;
    slot(frame,0x18)=word(results,0x1f6);
    slot(frame,0x1c)=0;
    slot(frame,0x0c)=0;
    slot(frame,0x14)=0;
    slot(frame,0x10)=address(results)+4u;
    do {
        const auto row=slot(frame,0x10);
        const auto identity=recording_byte(row+5u);
        if (identity==0xff || static_cast<std::int32_t>(slot(frame,0x0c))>=64) break;
        auto* model=nr::physics::get_model_record_004f5970(identity);
        if (recording_byte(address(model)+0x1233u)!=0 && recording_byte(address(model)+0x1232u)==0
            && word(model,0x11ee)!=0 && core::race_profile_allowed_004f94c0(model+0x1235)!=0) {
            const auto token=word(model,0x11ee);
            const auto current_row=slot(frame,0x10);
            word(pointer(output-4u))=token;
            const auto packed=word(pointer(current_row));
            const auto behind=slot(frame,0x18)-(packed&0x3ffu);
            const auto flag=packed>>26;
            const auto clean=(packed&0x03f00000u)==0;
            word(pointer(output+4u))=flag;
            const auto count=slot(frame,0x0c);
            word(pointer(output))=behind;
            recording_byte(output+8u)=clean;
            const auto retired=recording_byte(address(model)+0x1183u);
            output+=13u;
            slot(frame,0x0c)=count+1u;
            if (retired!=0) slot(frame,0x14)=slot(frame,0x14)+1u;
        }
        const auto row_index=slot(frame,0x1c)+1u;
        const auto next_row=slot(frame,0x10)+10u;
        slot(frame,0x1c)=row_index;
        slot(frame,0x10)=next_row;
    } while (static_cast<std::int32_t>(slot(frame,0x1c))<48);
}
void race_statistics(void* frame,void* results) {
    if (!core::game_server_view_active_0061f420()) return;
    auto* model_view=static_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0());
    if (recording_byte(address(model_view)+0x10327u)==0) return;
    model_view=static_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0());
    const auto configuration=query(model_view,0x54);
    slot(frame,0x24)=configuration;
    const auto selected=word(pointer(configuration),0x67);
    slot(frame,0x20)=static_cast<std::int32_t>(*reinterpret_cast<volatile std::int16_t*>(configuration+selected*8u+0x65u));
    collect_rows(frame,results);
    auto* limits=core::race_result_limits_004f8f50();
    auto* captured_configuration=pointer(slot(frame,0x24));
    const auto kind=core::configuration_track_class_005956a0(captured_configuration);
    if (recording_byte(address(limits)+0x44u+kind)==0xff && recording_byte(address(limits)+0x4cu)==0) {
        warn_contexts(frame,0x24);
        return;
    }
    if (static_cast<std::int32_t>(slot(frame,0x0c)-slot(frame,0x14))<4 || !long_enough(frame)) {
        warn_contexts(frame,0x25);
        return;
    }
    select_host(frame);
    submit_packet(frame,captured_configuration);
}
void __cdecl finalize_body(SessionResults* object,void* frame) {
    reinterpret_cast<RecordedGridView*>(query(object,0x30))->reset_00544240();
    reinterpret_cast<RecordedGridView*>(query(object,0x30))->recompute_005442c0();
    object->refresh_005398f0();
    if (query(object,0x3c)==7) {
        auto* output=object->row_00539860(query(object,0x34));
        build_race(object,output);
        word(output,0x1ea)=query(object,0x34);
        word(output,0x1ee)=query(object,0x38);
        finish_race(output);
        if (static_cast<std::int32_t>(query(object,0x40))>=6) race_statistics(frame,output);
    }
    const auto selected=query(object,0x34);
    recording_byte(address(object)+selected+0x1274u)=1;
    std::uint32_t count=0,index=0;
    auto maximum=query(object,0x50);
    if (static_cast<std::int32_t>(maximum)>0) {
        do {
            auto* configuration=pointer(query(object,0x54));
            const auto kind=*reinterpret_cast<volatile std::int16_t*>(address(configuration)+index*8u+0x6bu);
            bool eligible=kind==6;
            if (!eligible) {
                configuration=pointer(query(object,0x54));
                eligible=*reinterpret_cast<volatile std::int16_t*>(address(configuration)+index*8u+0x6bu)==5;
            }
            if (eligible) { slot(frame,0x7cu+count*4u)=index;++count; }
            ++index;
            maximum=query(object,0x50);
        } while (static_cast<std::int32_t>(index)<static_cast<std::int32_t>(maximum));
        if (static_cast<std::int32_t>(count)>0) {
            const auto current=query(object,0x34);
            const auto last=slot(frame,0x78u+count*4u);
            recording_byte(address(object)+0x127du)=1;
            if (current!=last) return;
            recording_byte(address(object)+0x127cu)=1;
            return;
        }
    }
    recording_byte(address(object)+0x127du)=1;
}
}
// Main 00539ED0, 1,251 bytes.
void __thiscall SessionResults::finalize_00539ed0() {
    alignas(4) std::uint8_t frame[0x3f0];
    race_finalize_detail::finalize_body(this, frame);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
