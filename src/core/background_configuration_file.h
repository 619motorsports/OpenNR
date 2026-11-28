#pragma once
#include <cstdint>
#include "game_server_transfer_dispatch.h"
namespace nr2003::core {
// Borrowed native views; no complete storage extent is claimed.
extern std::uint8_t background_configuration_view_00da38a8[];
extern std::uint8_t background_configuration_view_00751380[];
extern std::uint8_t background_configuration_view_00da386c[];
extern std::uint8_t background_configuration_view_00da9ae8[];
extern std::uint8_t background_configuration_view_00da9b95[];
extern std::uint8_t background_configuration_view_00da9ae4[];
extern std::uint8_t background_configuration_view_00da3898[];
extern std::uint8_t background_configuration_view_00da3894[];
extern std::uint8_t background_configuration_view_00da9b34[];
extern std::uint8_t background_configuration_view_00da9ae0[];
extern std::uint8_t background_configuration_view_00da3890[];
extern std::uint8_t background_configuration_view_00da9ad8[];
extern std::uint8_t background_configuration_view_00da9adc[];
extern std::uint8_t background_configuration_view_0075138c[];
extern std::uint8_t background_configuration_view_00751396[];
extern std::uint8_t background_configuration_view_00751398[];
extern std::uint8_t background_configuration_view_0075139c[];
extern std::uint8_t background_configuration_view_007513a0[];
extern std::uint8_t background_configuration_view_007513aa[];
extern std::uint8_t background_configuration_view_007513ac[];
extern std::uint8_t background_configuration_view_007513b0[];
extern std::uint8_t background_configuration_view_00da3854[];
extern std::uint8_t background_configuration_view_00da3850[];
extern std::uint8_t background_configuration_view_00da385c[];
extern std::uint8_t background_configuration_view_00da3858[];
extern std::uint8_t background_configuration_view_00da3860[];
extern std::uint8_t background_configuration_view_00da3864[];
extern std::uint8_t background_configuration_view_00da3868[];
extern std::uint8_t background_configuration_view_0074f620[];
extern std::uint8_t background_configuration_view_008cacc0[];
extern std::uint8_t background_configuration_view_008ca6b8[];
extern std::uint8_t background_configuration_view_00c08874[];
extern std::uint8_t background_configuration_view_0074c85c[];
extern std::uint8_t background_configuration_view_00c08768[];
extern std::uint8_t background_configuration_view_00c0876c[];
std::uint32_t __cdecl prepare_background_transfer_005bc0f0(void*);
std::uint32_t __cdecl prepare_named_background_file_0059c7d0(const char*);
std::uint32_t __cdecl prepare_named_background_replay_0059c820(const char*);
void __cdecl read_background_file_action_0059c630(void*,void*);
void __cdecl build_background_file_names_0059c990(char*,char*,std::int32_t,std::int32_t,const char*);
void __cdecl build_background_replay_names_0059ca90(char*,char*,std::int32_t,std::int32_t,const char*);
std::uint32_t __cdecl read_background_header_0059cbc0(void*,void*);
std::uint32_t __cdecl read_background_player_records_0059cc60(void*,std::int32_t,void*,void*);
std::uint32_t __cdecl read_background_result_records_0059cd30(void*,std::int32_t,void*,void*);
std::uint32_t __cdecl refresh_background_driver_records_0059ce80();
void __cdecl publish_local_background_header_0059cdd0(void**,std::uint32_t*);
void __cdecl publish_remote_background_payload_0059ce40(void**,std::uint32_t*);
std::uint32_t __cdecl read_weekend_configuration_0056e700(void*,void*);
std::uint32_t __cdecl read_background_driver_list_00575050(std::uint32_t*,void*,std::uint32_t,void*);
void __cdecl read_background_driver_action_005750d0(void*,void*);
std::uint32_t __cdecl read_background_driver_chunk_00575140(void*,std::uint32_t,std::uint32_t,std::int32_t,void*);
std::uint32_t __cdecl read_background_opponent_names_0048d890(void*,std::int32_t,std::uint32_t);
std::uint32_t __cdecl read_opponent_names_0048d900(void*,std::int32_t,std::uint32_t);
void __cdecl refresh_background_driver_00574020(void*);
void __cdecl apply_received_server_configuration_004f9990();
void __cdecl clear_server_model_preparation_004facb0();
char* __cdecl player_profile_name_jump_00411960();
char* __cdecl player_profile_name_00445ed0();
char* __cdecl query_player_profile_name_00445e50(void*);
std::uint32_t __cdecl read_player_result_record_00595190(void*,void*);
void* __cdecl background_model_interface_00538b40();
void* __cdecl background_auxiliary_interface_00538b60();
void* __cdecl background_named_interface_00538b70(std::uint32_t);
void* __cdecl background_player_interface_00538b80(std::uint32_t);
void* __cdecl background_record_interface_00538b90(std::uint32_t);
}
namespace nr2003::network {
std::uint32_t __fastcall read_recorded_grid_00544670(void*,void*,void*);
void __cdecl read_recorded_grid_action_005446d0(void*,void*);
void __fastcall read_recorded_grid_body_005445e0(void*,void*,void*,void*);
std::uint32_t __cdecl read_recorded_grid_chunk_00544790(void*,std::uint32_t,std::uint32_t,std::int32_t,void*);
std::uint32_t __fastcall read_recorded_grid_chunk_body_005446f0(void*,void*,std::uint32_t,std::uint32_t,std::int32_t,void*);
void __cdecl reset_client_model_005631c0(std::uint32_t);
void* __cdecl recorded_model_at_005aa360(std::uint32_t);
void __cdecl reset_recorded_model_005aa3c0(std::uint32_t);
void __cdecl unlink_client_model_00563730(void*);
void __cdecl reset_model_packet_00563080(void*,std::uint32_t);
void __cdecl reset_background_model_interfaces_005392c0(std::uint32_t);
void* __cdecl set_model_reference_00563070(void*);
}
