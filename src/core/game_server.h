#pragma once
#include "game_background.h"

namespace nr2003::core {

using ServerContextCallback = void (__cdecl*)(std::uint8_t*);
void __cdecl visit_server_state_contexts_00544de0(ServerContextCallback);
void __cdecl visit_server_socket_contexts_00544e20(ServerContextCallback);
std::int32_t __cdecl game_server_phase_00544e60();
void __cdecl set_game_server_phase_00544e70(std::int32_t);
void __cdecl copy_game_server_options_00544d50(std::uint8_t*, const std::uint32_t*);
void __cdecl activate_game_server_00547230();
void __cdecl reset_game_server_counter_00547240();
bool check_game_server_empty_contexts();

// Unproven storage extents remain external views, without substitute owners.
extern char game_server_begin_text_0074c8fc[];
extern char game_server_end_text_0074c900[];
extern std::uint8_t game_server_records_00be11a7[];
extern std::uint8_t game_server_phase_00bebd30[];
extern std::uint8_t game_server_phase_count_00bebd34[];
extern std::uint8_t game_server_session_00bebd38[];
extern std::uint8_t game_server_reset_00bebe46[];
extern std::uint8_t game_server_statistics_00bef2ea[];
extern std::uint8_t game_server_end_00bef364[];
extern std::uint8_t* volatile game_server_context_00bef36c;
extern std::uint8_t game_server_counter_00bef370[];
extern std::uint8_t game_server_active_0074c86c[];

void __cdecl bind_game_server_context_004fa760(std::uint8_t*);
std::int32_t __cdecl prepare_game_server_channel_005cf120(void*);
void __cdecl prepare_game_server_004f8d90();
void __cdecl prepare_game_server_discovery_00547350();
void __cdecl initialize_game_server_session_0056e680(void*);
void __cdecl initialize_server_phase_service_005a81b0();
void __cdecl update_game_server_views_004fadd0();
std::uint32_t __cdecl game_server_view_active_0061f420();
void __cdecl begin_game_server_view_00624780();
void __cdecl end_game_server_view_006248e0();
void __cdecl game_server_phase_one_00545760();
void __cdecl game_server_phase_two_00546200();
void __cdecl game_server_phase_three_00546720();
std::uint8_t __cdecl game_server_view_ready_0061d950();
void __cdecl advance_game_server_view_0061d820();
void __cdecl update_game_server_discovery_00547360();
void __cdecl update_game_server_00547750();
void __cdecl close_game_server_models_004f9cd0();
void __cdecl close_game_server_004f5a20();
void __cdecl update_game_server_socket_00547270(std::uint8_t*);
void __cdecl update_game_server_state_00546860(std::uint8_t*);
void __cdecl close_game_server_socket_00547250(std::uint8_t*);

bool __cdecl game_server_accepts_model_00509ab0();
bool __cdecl game_server_accepts_context_00509b00();
std::int32_t __cdecl game_server_phase_count_00544e90();
void __cdecl set_game_server_record_state_00544c20(std::uint8_t*, std::uint32_t);
void __cdecl mark_game_server_view_00625f00(std::int32_t);
std::int32_t __cdecl write_game_server_report_004fabc0(unsigned long, const char*);
struct ServerModelStatus {
    void __thiscall release_index_0053a550(std::uint32_t);
    std::uint8_t __thiscall session_flag_00539840(std::int32_t);
    std::uint8_t __thiscall flag_00539850();
};

extern std::uint8_t game_server_record_state_00be11a3[];
extern std::uint8_t game_server_view_sequence_00f99a6c[];
extern std::uint8_t game_server_view_records_00f78b84[];
extern char game_server_channel_number_0074c87c[17];
extern char game_server_channel_name_0074c890[17];
extern char game_server_name_format_00722324[3];
extern char game_server_prefix_format_0072231c[6];

}
