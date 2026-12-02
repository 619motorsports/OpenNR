#pragma once
#include <cstdint>

namespace nr2003::core {
std::uint32_t __fastcall prepare_embedded_car_004f6190(void*);
std::uint32_t __fastcall update_embedded_car_004f6200(void*);
bool __fastcall embedded_car_false_004f6290(void*);
float __fastcall embedded_car_zero_004f62a0(void*);
void* __fastcall embedded_car_damage_004f62b0(void*);
void* __fastcall snapshot_embedded_car_damage_004f62c0(void*);
std::uint32_t __fastcall restore_embedded_car_damage_004f62d0(void*);
void* __fastcall embedded_car_position_004f62e0(void*);
void* __fastcall embedded_car_motion_004f6300(void*);
std::uint32_t __fastcall select_embedded_car_lane_0052e820(void*);

struct EmbeddedCarTable {
    decltype(&prepare_embedded_car_004f6190) prepare;
    decltype(&embedded_car_damage_004f62b0) damage;
    decltype(&snapshot_embedded_car_damage_004f62c0) snapshot_damage;
    decltype(&restore_embedded_car_damage_004f62d0) restore_damage;
    decltype(&update_embedded_car_004f6200) update;
    decltype(&embedded_car_false_004f6290) query_flag;
    decltype(&embedded_car_zero_004f62a0) query_scalar;
    decltype(&embedded_car_position_004f62e0) position;
    decltype(&embedded_car_motion_004f6300) motion;
    decltype(&select_embedded_car_lane_0052e820) select_lane;
};
extern const EmbeddedCarTable svcar_embedded_table_006f3dc4;

std::uint32_t __cdecl car_context_004233a0();
void* __cdecl map_car_configuration_00432cf0(const void*);
std::uint32_t __fastcall configure_embedded_car_0051a730(void*,void*,void*,std::uint32_t,std::uint32_t);
void* __cdecl restore_car_samples_005f6020(void*);
// Native FLOAT arguments use raw DWORD carriers.
void* __cdecl advance_car_samples_005f60c0(void*,std::uint32_t);
void* __cdecl apply_car_samples_005f6320(void*,std::uint32_t);
void* __fastcall car_aux_position_005a1430(void*);
void* __fastcall car_aux_motion_005a1440(void*);
void __cdecl build_embedded_car_packet_005a2040(void*);
std::uint32_t __cdecl car_configuration_flag_0055a770();

// Native views; no allocation extent or substitute owner is supplied.
extern std::uint8_t car_context_word_00871ad4[];
extern std::uint32_t car_configuration_map_00725ab8[];
extern std::uint8_t car_template_head_00727280[];
extern std::uint8_t car_packet_flag_00c0819c[];

// Shared packet query declarations; car_packet_queries.h adds their direct helpers.
std::uint32_t __cdecl car_packet_flag_00555120();
float __cdecl car_packet_x87_00554fa0();
std::uint32_t __cdecl car_packet_mode_00555060();
std::uint32_t __cdecl car_packet_value_005550c0();
std::uint32_t __cdecl car_packet_convert_005550a0();
std::uint32_t __cdecl car_packet_convert_00555080();
std::uint32_t __cdecl car_packet_convert_005a2250(std::uint32_t,std::uint32_t,std::uint32_t);
float __cdecl car_packet_x87_00554f10();
std::uint32_t __cdecl car_packet_mode_005a1de0();
}

namespace nr2003::server {
bool __fastcall embedded_car_false_004f5da0(void*);
float __fastcall embedded_car_zero_004f5db0(void*);

struct EmbeddedCarGeometry {
    std::uint32_t __thiscall initialize_0051a240(std::uint32_t, std::uint32_t, std::uint32_t);
};

void __cdecl build_embedded_car_packet_005a1b50(void*);
}
