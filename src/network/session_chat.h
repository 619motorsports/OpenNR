#pragma once
#include <cstdint>

class messageQueue;

namespace nr2003::network {
extern std::uint8_t client_message_queue_00c067ec[];
extern std::uint8_t formatted_message_queue_00c06808[];
extern std::uint8_t message_queue_00c06824[];
extern char client_text_format_007522fc[];
extern char client_timestamp_format_00723544[];
extern char client_timestamp_format_0072353c[];
extern char client_timestamp_format_00723534[];
extern char client_timestamp_format_0072352c[];

std::uint32_t __cdecl submit_client_kind_0d_005bb380(const void*);
std::uint32_t __cdecl submit_client_kind_02_005bb3a0(const void*);
std::uint32_t __cdecl submit_client_kind_05_005bb3c0(const void*);
std::uint32_t __cdecl submit_client_timed_text_005bb420(const void*);
std::uint32_t __cdecl submit_client_local_text_005bb530(const void*);
std::uint32_t __cdecl format_client_text_005b5fc0(char*, std::int32_t, const char*, std::uint32_t, const char*);
std::uint8_t* __cdecl client_model_record_00574370(std::uint32_t);
std::uint8_t __cdecl client_entry_local_005743b0(std::uint32_t);
std::uint8_t __cdecl client_entries_dirty_005743d0();
void __cdecl clear_client_entries_dirty_005743e0();
messageQueue* __cdecl client_local_queue_0055c800();
messageQueue* __cdecl client_formatted_queue_0055c810();
messageQueue* __cdecl message_queue_0055c820();
std::uint32_t __cdecl initialize_static_queues_00559dc0();
void __cdecl release_static_queue_holders_00559e20();
std::int32_t __cdecl register_static_queue_exit_00559e10();
std::int32_t __cdecl initialize_static_queue_lifetime_00559db0();
}
