#pragma once
#include <cstdint>

namespace nr2003::core {
void __cdecl write_session_model_geometry_rows_00433b40(void*,std::uint32_t,std::uint32_t);
void* session_model_bank_record(void*, std::uint32_t);

// Main geometry operands and contact storage.
extern const std::uint32_t session_geometry_scale_006ee5e4;
extern const std::uint32_t session_geometry_dividend_006ee5e8;
extern const std::uint32_t session_mass_bias_006ee508;
extern const std::uint32_t session_height_divisor_006ee4e4;
extern const std::uint32_t session_contact_margin_006ee5dc;
// Four dispatch words and the trailing zero preceding the independent norm.
extern const std::uint32_t session_plane_table_006ee5ec[5];
extern const double session_plane_norm_006ee600;
extern const std::uint32_t session_plane_holder_table_006ee608[6];
extern const std::int32_t session_contact_parts_006ee520[16];
extern std::uint32_t session_contact_rows_00725b30[104];
}

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint32_t car_configuration_map_00724ab8[];

extern const std::uint32_t session_one_006e87d8;
extern const std::uint32_t session_four_006e8804;
extern const std::uint32_t session_half_006e944c;
extern const std::uint32_t session_zero_006e9454;
extern const std::uint32_t session_percent_006e94a4;
extern const std::uint32_t session_five_006e9514;
extern const std::uint32_t session_mass_bias_006ed508;
extern const std::uint32_t session_height_divisor_006ed4e4;
extern const std::uint32_t session_contact_margin_006ed5dc;
extern const std::uint32_t session_response_baseline_006ed5e0;
extern const std::uint32_t session_geometry_scale_006ed5e4;
extern const std::uint32_t session_geometry_dividend_006ed5e8;
extern const std::int32_t session_contact_parts_006ed520[16];
extern std::uint32_t session_contact_rows_00724b30[104];
extern const std::uint32_t session_plane_table_006ed5ec[5];
extern const double session_plane_norm_006ed600;
extern const std::uint32_t session_plane_holder_table_006ed608[6];

std::uint32_t __cdecl prepare_session_model_type_00433610(std::uint32_t);
void __cdecl release_selected_session_model_00432d30();
std::uint32_t __cdecl copy_selected_session_model_00432d90(
    std::uint32_t, std::uint32_t, std::uint32_t, void*);
void* __cdecl create_session_model_00433d80(
    std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);

void* session_model_bank_record(void*, std::uint32_t);
void __cdecl write_session_model_geometry_rows_00433b40(void*, std::uint32_t, std::uint32_t);
void __fastcall attach_selected_session_model_00578990(void*, void*, std::uint32_t, void*, const void*);

void* __cdecl initialize_model_reciprocals_005f5ab0(
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}

#if defined(NR2003_SERVER_FOREGROUND)
#define SESSION_MODEL_NAMESPACE nr2003::server
#define SESSION_MODEL_PROFILE(main, server) server
#else
#define SESSION_MODEL_NAMESPACE nr2003::core
#define SESSION_MODEL_PROFILE(main, server) main
#endif
