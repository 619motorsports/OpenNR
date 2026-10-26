#pragma once
#include "background_state_update.h"
#include <cstdint>

namespace nr2003::core {
extern void* const weekend_descriptor_table_006f7678[3];
extern void* const session_descriptor_table_006f7684[3];
extern char weekend_descriptor_name_00752fc4[22];
extern char session_descriptor_name_00752fdc[22];
void* __fastcall construct_weekend_descriptor_005bf3a0(void*);
void* __fastcall construct_session_descriptor_005bf4b0(void*);
void __fastcall capture_session_descriptor_005bf4d0(void*);
std::uint32_t __fastcall archive_weekend_descriptor_005bf3f0(void*,void*,void*);
std::uint32_t __fastcall archive_session_descriptor_005bf570(void*,void*,void*);
const char* __fastcall weekend_descriptor_class_005c13b0(void*);
const char* __fastcall session_descriptor_class_005c13e0(void*);
void* __fastcall delete_weekend_descriptor_005c13c0(void*,void*,std::uint32_t);
void* __fastcall delete_session_descriptor_005c13f0(void*,void*,std::uint32_t);
void __fastcall publish_weekend_descriptor_0059bd30(void*,void*,void*);
void __fastcall publish_session_descriptor_0059bd40(void*,void*,void*);
extern std::uint32_t weekend_loading_info_00ee1070[3];
extern std::uint32_t session_loading_info_00ee1044[3];
extern char weekend_loading_name_00752f44[22];
extern char session_loading_name_00752f5c[22];
void** __cdecl initialize_weekend_loading_005bf370();
void** __cdecl begin_weekend_loading_005bf360();
void** __cdecl initialize_session_loading_005bf480();
void** __cdecl begin_session_loading_005bf470();
}
