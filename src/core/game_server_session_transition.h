#pragma once
#include "game_server_receive.h"

namespace nr2003::core {
void __cdecl reset_server_context_phase_00544c50(std::uint8_t*);
void __cdecl reset_server_context_models_00544c70(std::uint8_t*);
void __cdecl reset_server_context_time_00544cf0(std::uint8_t*);
void __cdecl set_server_model_mode_00509bd0(std::uint32_t);
std::int32_t __cdecl server_session_laps_00509a00();
void __cdecl increment_server_ticks_00509a50();
std::uint32_t __cdecl server_ticks_00509a60();
void __cdecl finish_server_phase_two_005467e0();
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t);
std::uint8_t* __cdecl server_model_packet_00592db0(std::uint8_t*);
void* __cdecl server_simulation_interface_00538ad0();
void __cdecl initialize_server_model_packet_00547ee0(std::uint8_t*, std::uint32_t);
struct ServerSessionPacket {
    void __thiscall construct_0054b3c0(std::uint32_t);
    void __thiscall copy_0054b3e0(const void*);
    void __thiscall initialize_fields_0054b410();
};
struct ServerRaceFlags {
    std::uint8_t* __thiscall read_flag_0053d5f0(std::uint8_t*, std::int32_t);
};
struct ServerSessionAuxiliary { void __thiscall shift_ticks_005a0b20(std::uint32_t); };

struct ServerModelBank {
    void __thiscall begin_session_00578610();
    void __thiscall end_session_00578630();
    void* __thiscall attach_model_00578e60(std::uint32_t, void*);
    void __thiscall detach_model_00578f20(std::uint32_t);
};
struct ServerSessionLink {
    ServerSessionLink* __thiscall construct_00577e40(std::uint32_t,std::uint32_t,std::uint32_t);
    void __thiscall release_00577ee0();
};
struct ServerSessionPayload {
    ServerSessionPayload* __thiscall construct_00577830(std::uint32_t,std::uint32_t);
    void __thiscall release_00577860();
};
std::uint32_t __cdecl create_physical_contact_link_00578450(std::uint32_t,std::uint32_t,std::uint32_t);
ServerSessionLink* __cdecl allocate_session_link_00578530(std::uint32_t);
ServerSessionPayload* __cdecl create_session_payload_00577a80(std::uint32_t,std::uint32_t);
ServerSessionPayload* __cdecl allocate_session_payload_00577ab0(std::uint32_t);
void __cdecl recycle_session_link_00578550(std::uint8_t*);
void* __cdecl recycle_session_payload_00577ad0(ServerSessionPayload*);
void* __cdecl server_session_interface_00538ac0();
void* __cdecl server_named_interface_00538af0(std::uint32_t);
void __cdecl end_session_interfaces_00538d20();
void __cdecl begin_session_interfaces_00538cc0();
std::uint8_t __cdecl skip_server_session_0056e7b0(void*, std::uint32_t);
float __cdecl session_packet_value_005486a0(void*, std::uint32_t);
float __cdecl session_packet_value_00548c50(void*, std::uint32_t);
float __cdecl session_packet_value_00548910(void*);
float __cdecl session_packet_value_00548960(void*);
float __cdecl session_packet_value_005487f0(void*);
float __cdecl session_packet_value_00548360(void*);
float __cdecl session_packet_value_005488b0(void*);
float __cdecl session_packet_value_00548850(void*);
extern const float session_packet_third_006f49d0;
extern const float session_packet_sixty_third_006f5834;
extern const float session_packet_two_006ea4a0;
void __cdecl initialize_session_packets_00551800();
void __cdecl unlink_session_model_004f60c0(void*);
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t, void*, void*);
void __cdecl step_server_session_00545e80();
void __cdecl update_session_track_0050f2e0();
void __cdecl begin_session_track_0050f1c0();

extern volatile std::uint32_t server_interface_session_0074c6f4;

// Native providers and storage with unproven complete extents stay external.
struct ServerSessionEngine { void __thiscall begin_session_005a4100(std::uint32_t, std::uint32_t, void*); };
extern std::uint8_t session_packet_fields_006f56b8[];
extern std::uint8_t server_bank_counter_00d358f4[];
extern std::uint8_t server_bank_flag_00cb72f8[];
extern std::uint8_t server_session_interface_00be0e2c[];
extern std::uint8_t server_named_interfaces_00be0e58[];
extern std::uint8_t server_interface_mode_00be0e64[];
extern std::uint8_t server_selected_model_00c06926[];
extern std::uint8_t server_model_interfaces_00c12030[];
extern std::uint8_t server_simulation_interface_00be0e30[];
extern std::uint8_t server_model_bank_00c74e20[];
extern std::uint8_t server_session_engine_00e0ba38[];
extern std::uint8_t server_session_track_00be0d90[];
extern const double server_tick_scale_006ed6d0;
extern const double server_tick_scale_006f54c8;
}
