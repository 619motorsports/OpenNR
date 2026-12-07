#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "game_server_transfer_dispatch.h"
#include "background_configuration_file.h"
#include "background_state_acquire.h"
#include "game_server.h"
#include "game_server_discovery_storage.h"
#include "game_server_lobby.h"
#include "game_server_model_prepare.h"
#include "game_server_session_transition.h"
#include "game_server_status_packets.h"
#include "profile_series.h"
#include "race_result_retirement.h"
#include "series_flag.h"
#include "network/communication.h"
#include "network/server_activation.h"
#include "network/session_chat.h"
#include "network/session_protected_double.h"
#include "network/session_transfer_external.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include "physics/model_wear.h"
#include <cstring>
#include <intrin.h>

namespace nr::physics {
extern void* selected_model_00760b38;
std::uint8_t* __cdecl get_model_record_004f5970(std::int32_t);
bool __cdecl next_enabled_model_004f5f70(void**);
}
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];
std::int32_t __cdecl game_server_phase_00544e60();
std::int32_t __cdecl series_car_count_0056c940(std::int32_t);
ProfileCar* __cdecl series_car_0056c9f0(std::int32_t);
std::uint32_t __cdecl configuration_track_capacity_00595640(void*);
std::uint32_t __cdecl game_server_sequence_00544be0();
char* __cdecl series_directory_0056c0c0(std::int32_t);
bool __cdecl game_server_accepts_context_00509b00();
bool __cdecl game_server_accepts_model_00509ab0();
bool __cdecl in_server_005f8890();
std::uint32_t __cdecl advance_server_generation_00544b90();
std::int32_t __cdecl set_background_session_row_0055a6d0(std::int32_t);
void* __cdecl server_session_interface_00538ac0();
}
namespace nr2003::network {
std::int32_t __cdecl interrupt_count_005f7cd0();
std::int32_t __cdecl task_rate_005f7c50();
bool __cdecl next_socket_context_005c2d60(std::uint8_t**);
std::int32_t __cdecl set_record_controller_stage_0055a720(std::int32_t);
}

namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint8_t* context(std::uint32_t value) {return static_cast<std::uint8_t*>(pointer(value));}
struct Scratch {
    std::uint32_t cursor,error,model,text,number,number_high,flags,output;
    char decoded[256],formatted[256];
};
NR_ASSERT_LAYOUT_32((sizeof(Scratch)==0x220), "");
NR_ASSERT_LAYOUT_32((offsetof(Scratch,decoded)==32 && offsetof(Scratch,formatted)==288), "");
using Event=void (__fastcall*)(void*,void*,std::uint32_t);
using network::context_index_005c2e10;
using network::submit_context_transfer_005c38b0;

std::uint32_t __cdecl submit_word(std::uint8_t* target, std::uint32_t identifier, std::uint32_t size, const void* payload) {
    return submit_context_transfer_005c38b0(target, static_cast<std::uint8_t>(identifier), size, payload);
}

void __cdecl event_cf(void* object, void* table, std::uint8_t* current, std::uint32_t extra) {
    const auto index = static_cast<std::uint32_t>(context_index_005c2e10(current));
    auto* record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 0x3ecu);
    auto* model = field<void*>(record);
    const auto identity = field<std::uint32_t>(model, 0x122e);
    using EventCf = void (__thiscall*)(void*, std::uint32_t, std::uint32_t);
    field<EventCf>(table, 0x3c)(object, identity, extra);
}

void __cdecl dispatch_body(Scratch* scratch,volatile std::uint32_t* arguments) {
    const auto identifier=arguments[1];
    const auto code=identifier&255u;
    if (code>0xd3) return;
    const auto size=arguments[2];
    auto* payload=pointer(arguments[3]);
    switch (code) {
    case 0: receive_server_offer_004fa070(context(arguments[0]),pointer(arguments[3]));return;
    case 1: receive_server_ready_004fa2c0(context(arguments[0]));return;
    case 2:
        if (network::context_mode_005c2d20(context(arguments[0]))==1)
            receive_server_model_004f8e00(pointer(arguments[3]));
        return;
    case 3: receive_server_model_request_004f81c0(&scratch->output,context(arguments[0]),pointer(arguments[3]));return;
    case 4: receive_server_model_update_004f8b40(context(arguments[0]),pointer(arguments[3]));return;
    case 5: network::attach_server_transports_004fa790(context(arguments[0]),pointer(arguments[3]));return;
    case 6: receive_server_selection_004fa890(context(arguments[0]),field<std::uint32_t>(pointer(arguments[3])));return;
    case 7: receive_server_advance_004faa60(context(arguments[0]));return;
    case 8: receive_server_restart_004faac0(context(arguments[0]));return;
    case 9: receive_server_resume_004fab20(context(arguments[0]));return;
    case 10: receive_server_finish_004fab70(context(arguments[0]));return;
    case 11: receive_server_status_004fa350(context(arguments[0]),pointer(arguments[3]));return;
    case 13: copy_server_model_options_00544c00(pointer(arguments[3]));return;
    case 14: receive_server_mode_004fa910(context(arguments[0]),field<std::uint32_t>(pointer(arguments[3])));return;
    case 0x40: {
        field<std::uint32_t>(&scratch->number_high)=UINT32_MAX;
        field<std::uint32_t>(&scratch->number)=0;
        if (!decode_server_chat_005b6030(&scratch->number,&scratch->flags,scratch->decoded,256,static_cast<char*>(payload))) return;
        field<std::uint32_t>(server_chat_context_00e0bed4)=arguments[0];
        if (static_cast<std::uint8_t>(accept_server_command_005a6710(scratch->decoded))) return;
        if (static_cast<std::uint8_t>(intercept_server_chat_005af770(size,payload))) return;
        auto* text=scratch->decoded;
        for (;;) {
            const auto byte=field<std::uint8_t>(text);
            if (byte!=' ' && byte!='\t') break;
            ++text;
        }
        if (field<std::uint8_t>(text)=='/') {
            if (!find_server_chat_target_004fb0a0(&scratch->model,&scratch->text,&scratch->error,text+1,1)) {
                report_server_chat_error_005a66c0(field<std::uint32_t>(&scratch->error));return;
            }
            const auto flags=field<std::uint32_t>(&scratch->flags)|16u;
            auto* message=static_cast<const char*>(pointer(field<std::uint32_t>(&scratch->text)));
            if (!network::format_client_text_005b5fc0(scratch->formatted,256,reinterpret_cast<char*>(&scratch->number),flags,message)) return;
            const auto send_identifier=arguments[1];
            std::uint32_t remaining=UINT32_MAX;
            auto* scan=scratch->formatted;
            while (remaining) {--remaining;if (!field<std::uint8_t>(scan++)) break;}
            auto* model=pointer(field<std::uint32_t>(&scratch->model));
            auto* owner=context(field<std::uint32_t>(model,0x138f));
            submit_word(owner,send_identifier,~remaining,scratch->formatted);
            return;
        }
        [[fallthrough]];
    }
    case 0x41: {
        const auto broadcast_identifier=arguments[1];
        field<std::uint32_t>(&scratch->cursor)=0;
        while (network::next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(&scratch->cursor))) {
            auto* current=context(field<std::uint32_t>(&scratch->cursor));
            if (current!=context(arguments[0]) && network::context_state_005c2d40(current)==2)
                submit_word(context(field<std::uint32_t>(&scratch->cursor)),broadcast_identifier,size,payload);
        }
        return;
    }
    case 0x42: receive_server_chat_004f9fa0(context(arguments[0]),pointer(arguments[3]));return;
    case 0x45: receive_server_model_data_004f8800(context(arguments[0]),arguments[2],pointer(arguments[3]));return;
    case 0xcc: case 0xcd: case 0xce: case 0xcf: {
        auto* object=server_simulation_interface_00538ad0();
        const auto extra=code==0xcf?arguments[3]:0;
        auto* current=context(arguments[0]);
        auto* table=field<void*>(object);
        if (code==0xcf) {event_cf(object,table,current,extra);return;}
        const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(current));
        auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
        auto* model=field<void*>(record);
        const auto identity=field<std::uint32_t>(model,0x122e);
        field<Event>(table,0x30+(code-0xcc)*4u)(object,nullptr,identity);
        return;
    }
    case 0xd0: {
        auto* packet=pointer(arguments[3]);
        const auto high=field<std::uint32_t>(packet,4);
        const auto low=field<std::uint32_t>(packet);
        const auto index=static_cast<std::int32_t>(field<std::int16_t>(packet,8));
        auto* object=static_cast<ServerTransferModel*>(nr::physics::model_interface_00538ab0());
        object->receive_time_0053b270(index,low,high);
        return;
    }
    case 0xd1: {
        auto* packet=pointer(arguments[3]);
        static_cast<ModelDamageReceiver*>(server_simulation_interface_00538ad0())->receive_0053eed0(packet);return;
    }
    case 0xd3: receive_server_recording_0059bfa0(context(arguments[0]));return;
    default: return;
    }
}
}

// Main 005A74F0..005A7A58, 1,385 bytes.
void __cdecl dispatch_server_transfer_005a74f0(std::uint8_t* current, std::uint32_t identifier, std::uint32_t size, std::uint32_t payload) {
    Scratch scratch{};
    volatile std::uint32_t arguments[4] = {
        nr::platform::ptr_to_u32(current),
        identifier,
        size,
        payload,
    };
    dispatch_body(&scratch, arguments);
}

// Main 00544C00..00544C14, 21 bytes. The native copy advances forward through overlapping input.
void __cdecl copy_server_model_options_00544c00(const void* source) {
    __movsd(reinterpret_cast<unsigned long*>(server_model_options_00bebcc8),static_cast<const unsigned long*>(source),24);
}

// Main 0053B270..0053B294, 37 bytes.
__declspec(noinline) void __thiscall ServerTransferModel::receive_time_0053b270(std::int32_t index, std::uint32_t low, std::uint32_t high) {
    field<std::uint8_t>(this, 0x290c6 + static_cast<std::uint32_t>(index)) = 1;
    std::uint32_t words[2] = {low, high};
    double incoming = 0.0;
    std::memcpy(&incoming, words, sizeof(incoming));
    const double now = reinterpret_cast<double (__cdecl*)()>(nr::physics::model_time_00509a20)();
    field<double>(this, 0x290f6 + static_cast<std::uint32_t>(index) * 8u) = now - incoming;
}

// Main 004F8E00..004F8EEE, 239 bytes: validates enabled models against incoming
// result limits and copies the 77-byte limit block into race_result_limits_00bebdf9.
void __cdecl receive_server_model_004f8e00(void *payload) {
    auto *const limits = static_cast<const std::uint8_t *>(payload);
    void *model = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&model)) {
        if (!field<std::uint8_t>(model, 0x1233) || field<std::uint8_t>(model, 0x1232))
            continue;
        if (mode_0056e2b0()) {
            auto *const owner = context(field<std::uint32_t>(model, 0x138f));
            if (network::valid_context_005c2cf0(owner) &&
                network::context_mode_005c2d20(owner) == 1)
                continue;
        }
        if (!game_server_view_active_0061f420())
            continue;
        for (std::uint32_t i = 0; i < 4; ++i) {
            const auto min_val = limits[0x44 + i];
            const auto cur_val = field<std::uint8_t>(model, 0x121e + i);
            if (min_val != 0xffu && cur_val < min_val)
                return;
            const auto max_val = limits[0x48 + i];
            if (max_val != 0xffu && cur_val > max_val)
                return;
        }
        const auto min_rating = limits[0x4c];
        if (min_rating != 0 && field<std::uint16_t>(model, 0x1228) < min_rating)
            return;
    }
    __movsd(reinterpret_cast<unsigned long *>(race_result_limits_00bebdf9),
            reinterpret_cast<const unsigned long *>(limits), 0x13);
    race_result_limits_00bebdf9[0x4c] = limits[0x4c];
}

// Main 004F8B40..004F8C7B, 316 bytes: applies an incoming model update packet
// and marks all connected clients dirty for that model slot.
void __cdecl receive_server_model_update_004f8b40(std::uint8_t *, void *payload) {
    auto *const packet = static_cast<const std::uint8_t *>(payload);
    const auto slot = field<std::uint32_t>(const_cast<std::uint8_t *>(packet), 0xa8);
    auto *const record = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(slot));
    if (!field<std::uint8_t>(record, 0x59a))
        return;
    __movsd(reinterpret_cast<unsigned long *>(static_cast<std::uint8_t *>(record) + 0x1186),
            reinterpret_cast<const unsigned long *>(packet), 9);
    const auto car_class = field<std::int32_t>(const_cast<std::uint8_t *>(packet), 0x94);
    if (allows_class_0056c150(car_class, -1)) {
        field<std::int32_t>(record, 0x121a) = car_class;
        field<std::uint32_t>(record, 0x1216) =
            field<std::uint32_t>(const_cast<std::uint8_t *>(packet), 0x90);
    }
    field<std::uint32_t>(record, 0x121e) =
        field<std::uint32_t>(const_cast<std::uint8_t *>(packet), 0x98);

    std::uint8_t *cursor = nullptr;
    while (network::next_state_context_005c2db0(&cursor)) {
        const auto client_index = network::context_index_005c2e10(cursor);
        auto *const entry = game_server_records_00be11a7 - 0x18f + client_index * 0x3ecu;
        const auto cur_slot = field<std::uint32_t>(const_cast<std::uint8_t *>(packet), 0xa8);
        const auto bit = std::uint32_t{1} << (cur_slot & 0x1fu);
        const auto word = cur_slot >> 5u;
        field<std::uint32_t>(entry, 0x19b + word * 4u) &= ~bit;
        field<std::uint32_t>(entry, 0x19f) &= 0xfffeffffu;
        if ((field<std::uint32_t>(entry, 0x1a3 + word * 4u) & bit) == 0)
            field<std::uint32_t>(entry, 0x1a3 + word * 4u) |= bit;
    }
}

namespace {
std::uint8_t* main_state_at(std::uint32_t address) {
    return main_zero_state_00761000 + (address - 0x00761000u);
}

// Main 005BF4F0: restores session index/generation/stage/clock from a recording descriptor.
void restore_recording_session_005bf4f0(std::uint8_t* descriptor) {
    const auto index = field<std::int32_t>(descriptor, 8);
    if (in_server_005f8890()) {
        field<std::int32_t>(main_state_at(0x00bebde9)) = index;
        field<std::uint32_t>(main_state_at(0x00bebded)) = advance_server_generation_00544b90();
        field<std::uint32_t>(main_state_at(0x00bebdf1)) = field<std::uint32_t>(descriptor, 0x0c);
        field<std::uint32_t>(main_state_at(0x00bebdf5)) = field<std::uint32_t>(descriptor, 0x10);
        return;
    }
    network::set_selected_session_mode_index_0055a6c0(static_cast<std::uint32_t>(index));
    set_background_session_row_0055a6d0(game_server_mode_00544bb0());
    network::set_record_controller_stage_0055a720(field<std::int32_t>(descriptor, 0x0c));
    const auto rate = network::task_rate_005f7c50();
    const double seconds = rate != 0
        ? static_cast<double>(field<std::int32_t>(descriptor, 0x10) / rate)
        : 0.0;
    *reinterpret_cast<volatile double*>(main_state_at(0x00c081a0)) = seconds;
}

// Main 0059BE50: restores recording snapshot session/models from background state service.
void restore_background_recording_0059be50(std::uint8_t* service) {
    if (auto* session_desc = field<std::uint8_t*>(service, 0x0b))
        restore_recording_session_005bf4f0(session_desc);
    // Unlink any flagged active models from the circular active model list at 00ACCA24.
    for (;;) {
        auto* const head = field<std::uint8_t*>(main_state_at(0x00acca24));
        auto* current = head;
        std::uint8_t* target = nullptr;
        while (current != nullptr) {
            if (field<std::uint8_t>(current, 0x59b) != 0) {
                target = current;
                break;
            }
            const auto next_link = field<std::uintptr_t>(current, 4);
            current = next_link ? reinterpret_cast<std::uint8_t*>(next_link - 4u) : nullptr;
            if (current == head)
                break;
        }
        if (target == nullptr)
            break;
        const auto next_link = field<std::uintptr_t>(target, 4);
        auto* const next_model = next_link ? reinterpret_cast<std::uint8_t*>(next_link - 4u) : nullptr;
        if (next_model == target) {
            field<std::uint8_t*>(main_state_at(0x00acca24)) = nullptr;
        } else {
            if (target == head)
                field<std::uint8_t*>(main_state_at(0x00acca24)) = next_model;
            const auto prev_link = field<std::uintptr_t>(target, 8);
            auto* const prev_model = prev_link ? reinterpret_cast<std::uint8_t*>(prev_link - 4u) : nullptr;
            if (next_model != nullptr)
                field<std::uintptr_t>(next_model, 8) = prev_model ? reinterpret_cast<std::uintptr_t>(prev_model) + 4u : 0;
            if (prev_model != nullptr)
                field<std::uintptr_t>(prev_model, 4) = next_model ? reinterpret_cast<std::uintptr_t>(next_model) + 4u : 0;
        }
        --field<std::int32_t>(main_state_at(0x00acca28));
        field<std::uintptr_t>(target, 4) = 0;
    }
}

// Main 004F80F0: checks if remote player slots remain below max_players (00B6E93C).
bool server_has_remote_slot_004f80f0() {
    std::int32_t pending_count = 0;
    std::int32_t reserved_count = 0;
    std::uint8_t* cursor = nullptr;
    while (network::next_socket_context_005c2d60(&cursor)) {
        if (network::context_mode_005c2d20(cursor) != 2)
            continue;
        const auto state = network::context_state_005c2d40(cursor);
        if (state == 1) {
            ++pending_count;
        } else if (state == 2) {
            const auto idx = network::context_index_005c2e10(cursor);
            auto* const model = field<std::uint8_t*>(game_server_records_00be11a7 + idx * 0x3ecu);
            if (model != nullptr && (field<std::uint8_t>(model, 0x1234) & 2u) != 0)
                ++reserved_count;
        }
    }
    const auto max_players = field<std::int32_t>(main_state_at(0x00b6e93c));
    return pending_count < (max_players - reserved_count);
}

// Main 004F5E10: finds the first unused model slot in model_records_00acca30.
bool find_free_model_slot_004f5e10(void** out_model) {
    auto* const base = main_state_at(0x00acca30);
    for (std::uint32_t i = 0; i < 47; ++i) {
        auto* const slot = base + i * 0x2214u;
        if (field<std::uint8_t>(slot, 0x59a + 0xbe8) == 0 &&
            field<std::uint8_t>(slot, 0x59a) == 0) {
            *out_model = slot;
            return true;
        }
    }
    *out_model = nullptr;
    return false;
}

// Main 00411990..00411A4A: populates the 0xAF-byte model summary from an incoming request packet.
void copy_request_summary_00411990(std::uint8_t* dst, const std::uint8_t* src) {
    std::memset(dst, 0, 0xaf);
    std::memcpy(dst, src, 36);
    std::strncpy(reinterpret_cast<char*>(dst + 0x24),
                 reinterpret_cast<const char*>(src + 0x24), 0x43);
    field<std::uint32_t>(dst, 0x68) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0x68);
    field<std::uint32_t>(dst, 0x6c) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0x6c);
    std::strncpy(reinterpret_cast<char*>(dst + 0x70),
                 reinterpret_cast<const char*>(src + 0x70), 0x1f);
    field<std::uint32_t>(dst, 0x9c) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0xb0);
    field<std::uint32_t>(dst, 0x90) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0xb4);
    field<std::uint32_t>(dst, 0x94) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0xb8);
    field<std::uint32_t>(dst, 0x98) = field<std::uint32_t>(const_cast<std::uint8_t*>(src), 0xbc);
    field<std::uint16_t>(dst, 0xa2) = field<std::uint16_t>(const_cast<std::uint8_t*>(src), 0xc0);
    field<std::uint16_t>(dst, 0xa0) = field<std::uint16_t>(const_cast<std::uint8_t*>(src), 0xc2);
    field<std::uint8_t>(dst, 0xac) = field<std::uint8_t>(const_cast<std::uint8_t*>(src), 0xe4);
    field<std::uint8_t>(dst, 0xad) = field<std::uint8_t>(const_cast<std::uint8_t*>(src), 0xe5);
}

// Main 004F5A30: checks active models for a duplicate car number (+0x1222 vs req+0xB0)
// or case-insensitive car filename (+0x11F6 vs req+0x70).
void check_duplicate_model_request_004f5a30(bool* dup_number, bool* dup_file, const std::uint8_t* req) {
    *dup_number = false;
    *dup_file = false;
    const auto req_number = field<std::int32_t>(const_cast<std::uint8_t*>(req), 0xb0);
    const char* const req_file = reinterpret_cast<const char*>(req + 0x70);
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* const existing = static_cast<std::uint8_t*>(cursor);
        if (field<std::uint8_t>(existing, 0x1233) == 0)
            continue;
        if (field<std::int32_t>(existing, 0x1222) == req_number)
            *dup_number = true;
        if (req_file[0] != '\0' &&
            ::_stricmp(reinterpret_cast<const char*>(existing + 0x11f6), req_file) == 0)
            *dup_file = true;
    }
}

bool match_admin_password_004f9290(std::uint8_t* ctx, const std::uint8_t* req) {
    if (network::valid_context_005c2cf0(ctx) && network::context_mode_005c2d20(ctx) == 1)
        return true;
    const char* const admin_pw = reinterpret_cast<const char*>(race_result_limits_00bebdf9 + 0x20);
    if (admin_pw[0] == '\0')
        return false;
    return std::strcmp(admin_pw, reinterpret_cast<const char*>(req + 0xc4)) == 0;
}
} // namespace

// Main 0059BFA0..0059BFDA, 59 bytes: restores recording state and acknowledges
// transfer code 0xD3 if no matching transfer is already queued.
void __cdecl receive_server_recording_0059bfa0(std::uint8_t* ctx) {
    if (auto* service = reinterpret_cast<std::uint8_t*>(acquire_background_state_service_0059b7a0()))
        restore_background_recording_0059be50(service);
    if (!network::matching_context_transfer_005c37f0(ctx, 0xd3, nullptr))
        network::submit_external_transfer_005c3760(ctx, 0xd3, 0, nullptr, 0);
}

// Main 004F8A20..004F8B30: constructs an AI join request from a ProfileCar
// and registers it via receive_server_model_request_004f81c0 with ctx == nullptr.
bool add_ai_model_004f8a20(ProfileCar* car, std::int32_t* out_slot) {
    if (car == nullptr || out_slot == nullptr)
        return false;
    std::uint8_t req[0xe6]{};
    std::strncpy(reinterpret_cast<char*>(req + 0x00), reinterpret_cast<const char*>(car->data_29), 0x0f);
    std::strncpy(reinterpret_cast<char*>(req + 0x10), reinterpret_cast<const char*>(car->data_29 + 0x10), 0x13);
    std::strncpy(reinterpret_cast<char*>(req + 0x70), car->filename, 0x1f);
    const char* const series_dir = series_directory_0056c0c0(-1);
    if (series_dir != nullptr)
        std::strncpy(reinterpret_cast<char*>(req + 0x90), series_dir, 0x1f);
    const std::int32_t car_number = car->value_dd;
    const std::uint32_t car_make = car->value_d1;
    std::int32_t car_class = car->class_d5;
    if (!allows_class_0056c150(car_class, -1)) {
        car_class = first_nonzero_class_004233c0();
        if (car_class < 0)
            car_class = 1;
    }
    std::memcpy(req + 0xb0, &car_number, sizeof(car_number));
    std::memcpy(req + 0xb4, &car_make, sizeof(car_make));
    std::memcpy(req + 0xb8, &car_class, sizeof(car_class));
    const std::uint16_t rate_word = 0x00fau;
    std::memcpy(req + 0xc2, &rate_word, sizeof(rate_word));
    req[0xe4] = 1u;
    req[0xe5] = 1u;

    void* model = nullptr;
    receive_server_model_request_004f81c0(&model, nullptr, req);
    if (model == nullptr)
        return false;
    *out_slot = field<std::int32_t>(model, 0x5b2);
    return true;
}

// Main 004016A0 / 004F8920: spawns the Pace Car AI model (class 0, is_ai = 1,
// is_driver = 0) and initializes its weights and selected_model_00760b38.
void spawn_pace_car_004016a0() {
    std::uint8_t req[0xe6]{};
    std::strncpy(reinterpret_cast<char*>(req + 0x00), "Pace", 0x0f);
    std::strncpy(reinterpret_cast<char*>(req + 0x10), "Car", 0x0f);
    const char* const series_dir = series_directory_0056c0c0(-1);
    if (series_dir != nullptr)
        std::strncpy(reinterpret_cast<char*>(req + 0x90), series_dir, 0x1f);
    const std::int32_t car_number = -1;
    std::memcpy(req + 0xb0, &car_number, sizeof(car_number));
    req[0xe4] = 1u;
    req[0xe5] = 0u;

    void* model = nullptr;
    receive_server_model_request_004f81c0(&model, nullptr, req);
    if (model == nullptr)
        return;
    auto* const model_bytes = static_cast<std::uint8_t*>(model);
    auto* const weights = reinterpret_cast<ModelPreparationWeights*>(model_bytes + 0x16be);
    weights->initialize_004f76b0(model_bytes, 0xffffffffu, "Pace", "Car");
    weights->set_component_004f7a20(9, 0x43020000u, 0);
    weights->set_component_004f7a20(10, 0x42340000u, 0);
    weights->set_component_004f7a20(1, 0x40400000u, 0);
    field<std::uint32_t>(model_bytes, 0x21ec) = 0u;
    nr::physics::selected_model_00760b38 = model_bytes;
}

// Main 004F9840..004F992B: spawns the Pace Car (004016A0) and up to cfg[0x66]
// (0x00BEBD9E) AI opponent models from the active series roster.
void spawn_ai_opponents_004f9840() {
    spawn_pace_car_004016a0();

    auto* const cfg = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    if (cfg == nullptr)
        return;
    // Stock 004F984C..004F985D: Testing Session (session_count == 1 && type == 2) has no AI.
    if (field<std::uint32_t>(cfg, 0x67) == 1u && field<std::uint16_t>(cfg, 0x6b) == 2u)
        return;

    const std::int32_t target_opps = static_cast<std::int32_t>(field<std::uint8_t>(cfg, 0x66));
    if (target_opps <= 0)
        return;

    std::int32_t spawned = 0;
    for (std::int32_t i = 0; i < series_car_count_0056c940(3) && spawned < target_opps; ++i) {
        ProfileCar* const car = series_car_0056c9f0(i);
        if (car == nullptr)
            continue;
        if (car->category != 0 && car->category != 1)
            continue;
        std::int32_t slot = -1;
        if (!add_ai_model_004f8a20(car, &slot) || slot < 0)
            continue;
        auto* const model = nr::physics::get_model_record_004f5970(slot);
        if (model != nullptr) {
            auto* const weights = reinterpret_cast<ModelPreparationWeights*>(model + 0x16be);
            weights->initialize_004f76b0(
                model, static_cast<std::uint32_t>(car->value_dd),
                reinterpret_cast<const char*>(car->data_29),
                reinterpret_cast<const char*>(car->data_29 + 0x10));
            weights->configure_004f7820(car);
            field<std::uint32_t>(model, 0x21ec) = 0u;
        }
        ++spawned;
    }
}

// Main 004FA070..004FA2BE, 591 bytes: validates client permissions and track
// capacity for an incoming server offer, broadcasting an error or applying config.
void __cdecl receive_server_offer_004fa070(std::uint8_t* ctx, void* payload) {
    if (game_server_phase_00544e60() != 1)
        return;
    const auto caller_idx = network::context_index_005c2e10(ctx);
    auto* const caller_model = field<std::uint8_t*>(game_server_records_00be11a7 + caller_idx * 0x3ecu);
    if (caller_model == nullptr || (field<std::uint8_t>(caller_model, 0x1234) & 1u) == 0)
        return;

    auto* const config = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    if (field<std::uint8_t>(config, 0x66) != 0) {
        for (std::int32_t i = 0; i < series_car_count_0056c940(3); ++i) {}
    }

    std::int32_t active_clients = 0;
    std::uint8_t* cursor = nullptr;
    while (network::next_state_context_005c2db0(&cursor)) {
        const auto idx = network::context_index_005c2e10(cursor);
        auto* const model = field<std::uint8_t*>(game_server_records_00be11a7 + idx * 0x3ecu);
        if (network::context_state_005c2d40(cursor) != 2 || model == nullptr ||
            field<std::uint8_t>(model, 0x1233) == 0)
            continue;
        if (network::context_mode_005c2d20(cursor) != 1 &&
            (field<std::uint8_t>(model, 0x1234) & 2u) == 0 &&
            race_profile_allowed_004f94c0(model + 0x1235) == 0) {
            report_server_model_004f9e70(cursor, 2, 0x7de, nullptr);
            set_game_server_record_state_00544c20(cursor, 1);
            field<std::uint32_t>(model, 0x1393) = 0x86du;
        }
        ++active_clients;
    }

    const auto capacity = configuration_track_capacity_00595640(main_state_at(0x00bebd38));
    const auto link_mode = field<std::uint8_t>(main_state_at(0x00bebd9e));
    if (active_clients + static_cast<std::int32_t>(link_mode) > capacity) {
        struct { std::uint32_t level; char text[80]; } notice{2, {}};
        const std::int32_t msg_id = (link_mode != 0) ? 0x83c : 0x83b;
        network::format_network_message_00619640(notice.text, 0x50, msg_id, nullptr);
        std::uint8_t* send_cursor = nullptr;
        while (network::next_state_context_005c2db0(&send_cursor)) {
            if (network::context_state_005c2d40(send_cursor) == 2) {
                const auto len = static_cast<std::uint32_t>(std::strlen(notice.text)) + 5u;
                submit_context_transfer_005c38b0(send_cursor, 0x41, len, &notice);
            }
        }
        return;
    }

    auto* const offer = static_cast<const std::uint32_t*>(payload);
    if (offer[0] != 0 && offer[0] != game_server_sequence_00544be0())
        return;

    // Stock 004FA1EB: spawn AI opponents from the active series roster before applying config.
    spawn_ai_opponents_004f9840();

    if ((field<std::uint8_t>(main_state_at(0x00bebd9c)) & 1u) != 0) {
        auto* const sim = static_cast<std::uint8_t*>(server_simulation_interface_00538ad0());
        const auto extra_len = offer[1];
        std::memcpy(sim + 0x24, offer + 2, extra_len);
        auto* const vtable = *reinterpret_cast<void** const*>(sim);
        using ApplyExtra = void(__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<ApplyExtra>(vtable[0x2c / 4])(sim, extra_len);
    }
    apply_received_server_configuration_004f9990();
}

// Main 004F81C0..004F87F0: validates incoming client join/model request,
// allocates a model slot, sets admin/reserved flags, and replies with code 0x80 or 0x81.
void __cdecl receive_server_model_request_004f81c0(void* out_model, std::uint8_t* ctx, void* payload) {
    *static_cast<void**>(out_model) = nullptr;
    auto* const req = static_cast<const std::uint8_t*>(payload);
    std::uint8_t* client_entry = nullptr;
    if (ctx != nullptr) {
        const auto idx = network::context_index_005c2e10(ctx);
        client_entry = (game_server_records_00be11a7 - 0x18f) + idx * 0x3ecu;
    }

    std::uint32_t error_id = 0;
    const char* error_arg = nullptr;
    auto reject = [&]() {
        if (ctx != nullptr) {
            char formatted[128]{};
            char packet_text[80]{};
            network::format_network_message_00619640(formatted, 0x80, static_cast<int>(error_id), error_arg);
            std::strncpy(packet_text, formatted, 0x50);
            packet_text[0x4f] = '\0';
            submit_context_transfer_005c38b0(ctx, 0x81, 0x50, packet_text);
            set_game_server_record_state_00544c20(ctx, 1);
        }
    };

    const bool is_admin_pw = match_admin_password_004f9290(ctx, req);
    if (req[0xe4] == 0 && !is_admin_pw && req[0xe5] != 0 && game_server_view_active_0061f420()) {
        const auto idx = network::context_index_005c2e10(ctx);
        if (field<std::uint8_t>(game_server_records_00be11a7 + idx * 0x3ecu, 0xd4) == 0) {
            error_id = server_error_code_0061cdf0(0x11);
            reject();
            return;
        }
    }

    const char* const current_series = series_directory_0056c0c0(-1);
    if (std::strcmp(current_series, reinterpret_cast<const char*>(req + 0x90)) != 0) {
        error_id = 0x836;
        error_arg = current_series;
        reject();
        return;
    }
    const auto req_class = field<std::int32_t>(const_cast<std::uint8_t*>(req), 0xb8);
    if (!allows_class_0056c150(req_class, -1) || (req[0xe4] == 0 && req_class == 0)) {
        error_id = 0x837;
        error_arg = reinterpret_cast<const char*>(req + 0x70);
        reject();
        return;
    }

    if (req[0xe4] == 0 && ctx != nullptr && network::valid_context_005c2cf0(ctx) &&
        network::context_mode_005c2d20(ctx) == 2 && !server_has_remote_slot_004f80f0()) {
        error_id = 0x7e3;
        reject();
        return;
    }

    if (!game_server_accepts_model_00509ab0() && !is_admin_pw) {
        error_id = 0x463;
        reject();
        return;
    }

    void* model = nullptr;
    if (!find_free_model_slot_004f5e10(&model)) {
        error_id = 0x7e3;
        reject();
        return;
    }

    auto* const model_bytes = static_cast<std::uint8_t*>(model);
    const auto model_slot = field<std::int32_t>(model_bytes, 0x5b2);
    auto* const iface = nr::physics::model_interface_00538ab0();
    auto* const vtable = *reinterpret_cast<void** const*>(iface);
    using ReserveSlot = std::uint32_t(__thiscall*)(void*, std::int32_t, std::uint32_t);
    if (reinterpret_cast<ReserveSlot>(vtable[0x58 / 4])(iface, model_slot, is_admin_pw ? 1u : 0u) == 0x7ffffffeu) {
        error_id = 0x7e3;
        reject();
        return;
    }

    // Stock 004F84FF..004F8544: reject duplicate AI car numbers/filenames; clear colliding human filename/number.
    bool dup_number = false;
    bool dup_file = false;
    if (req[0xe5] != 0) {
        check_duplicate_model_request_004f5a30(&dup_number, &dup_file, req);
        if ((dup_number || dup_file) && req[0xe4] != 0) {
            static_cast<ServerModelStatus*>(iface)->release_index_0053a550(static_cast<std::uint32_t>(model_slot));
            return;
        }
    }

    std::memcpy(model_bytes + 0x1235, req, 0xe6);
    copy_request_summary_00411990(model_bytes + 0x1186, req);
    if (dup_number || dup_file) {
        std::memset(model_bytes + 0x11f6, 0, 32);
        if (dup_number)
            field<std::int32_t>(model_bytes, 0x1222) = model_slot + 300;
    }

    if (ctx != nullptr && network::context_mode_005c2d20(ctx) == 1)
        set_game_background_index_0055ab30(model_slot);
    activate_server_model_004f5ab0(model_bytes, 0);

    field<std::uint8_t>(model_bytes, 0x1234) &= ~3u;
    if (ctx != nullptr) {
        set_game_server_record_state_00544c20(ctx, 2);
        field<std::uint8_t>(client_entry, 0x196) = 0;
        if (network::context_index_005c2e10(ctx) == 1) {
            field<std::uint8_t>(model_bytes, 0x1234) |= 3u;
            field<std::int32_t>(main_state_at(0x00b6e944)) = model_slot;
        } else if (is_admin_pw) {
            field<std::uint8_t>(model_bytes, 0x1234) |= 3u;
            field<std::uint8_t>(client_entry, 0x196) = 1;
            field<std::int32_t>(client_entry, 0x197) = network::interrupt_count_005f7cd0();
        }
        if (submit_context_transfer_005c38b0(ctx, 0x80, 0xaf, model_bytes + 0x1186) == 0) {
            static_cast<ServerModelStatus*>(iface)->release_index_0053a550(static_cast<std::uint32_t>(model_slot));
            error_id = 0x7e4;
            reject();
            return;
        }
    }

    mark_server_model_removed_004f7fe0(ctx, static_cast<std::uint32_t>(model_slot));
    field<std::uint8_t*>(model_bytes, 0x138f) = ctx;
    if (client_entry != nullptr) {
        field<void*>(client_entry, 0x18f) = model_bytes;
        field<std::uint8_t>(client_entry, 0x193) = 0;
        field<std::uint8_t>(client_entry, 0x194) = 0;
        field<std::uint8_t>(client_entry, 0x195) = 0;
        field<std::uint8_t>(client_entry, 0x196) = 0;
        field<std::uint32_t>(model_bytes, 0x1393) = 0;
        field<std::uint32_t>(client_entry, 0x19b) = 0xffffffffu;
        field<std::uint32_t>(client_entry, 0x19f) = 0xffffffffu;
        field<std::uint32_t>(client_entry, 0x1a3) = 0xffffffffu;
        field<std::uint32_t>(client_entry, 0x1a7) = 0xffffffffu;
        for (std::int32_t i = 0; i < 0x30; ++i) {
            if (i == model_slot)
                continue;
            auto* const other = nr::physics::get_model_record_004f5970(i);
            if (field<std::uint8_t>(other, 0x59a) != 0) {
                const auto word = static_cast<std::uint32_t>(i) >> 5u;
                const auto bit = std::uint32_t{1} << (static_cast<std::uint32_t>(i) & 0x1fu);
                field<std::uint32_t>(client_entry, 0x19b + word * 4u) &= ~bit;
                field<std::uint32_t>(client_entry, 0x19f) &= 0xfffeffffu;
            }
        }
        field<std::uint8_t>(client_entry, 0x189) = 0;
        field<std::uint8_t>(client_entry, 0x18a) = 0;
        reset_server_context_models_00544c70(ctx);
    }
    *static_cast<void**>(out_model) = model_bytes;
}
}
