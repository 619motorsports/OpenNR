#pragma once
#include "../platform/msvc_alias.h"

#include "crt_error.h"

namespace nr2003::core {

struct CrtErrorRecord { std::uint32_t code; const char* text; };
NR_ASSERT_LAYOUT_32((sizeof(CrtErrorRecord) == 8), "");
extern "C" CrtErrorRecord crt_error_table_0075da88[18];
extern const char crt_error_text_00700280[37];
extern const char crt_error_text_00700254[42];
extern const char crt_error_text_00700228[44];
extern const char crt_error_text_00700204[33];
extern const char crt_error_text_007001d8[44];
extern const char crt_error_text_007001a8[45];
extern const char crt_error_text_00700184[33];
extern const char crt_error_text_00700158[41];
extern const char crt_error_text_00700120[53];
extern const char crt_error_text_007000f8[38];
extern const char crt_error_text_007000c0[53];
extern const char crt_error_text_00700088[53];
extern const char crt_error_text_00700060[37];
extern const char crt_error_text_00700050[15];
extern const char crt_error_text_00700040[13];
extern const char crt_error_text_00700030[14];
extern const char crt_error_text_00758d60[3];
extern const char crt_error_text_00700020[15];
extern const char crt_error_text_007002a8[37];
extern const char crt_error_text_007002d0[3];
extern const char crt_error_text_007002d4[26];
extern const char crt_error_text_007002f0[4];
extern const char crt_error_text_007002f4[23];
extern const char crt_error_text_00700a64[19];
extern const char crt_error_text_00700a78[16];
extern const char crt_error_text_00700a88[12];
extern const char crt_error_text_00700a94[11];

extern FARPROC crt_message_box_api_00f9f55c;
extern FARPROC crt_active_window_api_00f9f560;
extern FARPROC crt_last_popup_api_00f9f564;
std::uint32_t __cdecl crt_strlen_006cbb00(const char*);
std::int32_t __cdecl crt_message_box_006d75b8(const char*, const char*, std::uint32_t);
extern "C" char* __cdecl crt_strcpy_006d3a20(char*, const char*);
extern "C" char* __cdecl crt_strcat_006d3a30(char*, const char*);
void check_crt_error_text();

}
