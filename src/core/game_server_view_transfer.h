#pragma once
#include "game_server_status_packets.h"

namespace nr2003::core {
std::uint8_t __cdecl queue_server_view_request_00625e90(std::int32_t, std::int32_t, const void*);
void __cdecl copy_server_view_received_00625f30(std::int32_t, std::uint32_t, const void*);

// Undefined native views. These declarations do not allocate storage.
extern std::uint8_t game_view_model_bank_00f9cd9c[];
extern std::uint8_t game_view_model_count_00f9cd98[];
extern std::uint8_t game_view_model_capacity_00f9cda0[];
extern std::uint8_t game_view_model_revision_00f9cd90[];
extern std::uint8_t game_view_secondary_service_00f95230[];
extern std::uint8_t game_view_primary_service_00f95218[];
extern std::uint8_t game_view_cleanup_00f9cdb4[];

// Method-only receiver views. No containing object layout is claimed.
struct GameViewModelService {
    void __thiscall stop_00636d60();
};
struct GameViewWorkerManager {
    void __thiscall stop_00661cd0();
};
struct GameViewTimer {
    std::uint32_t __thiscall remaining_0064dd90();
    void __thiscall advance_0064dc20();
};
struct GameViewQueue {
    void __thiscall process_0064cd10(std::uint32_t, std::uint32_t);
};
void __stdcall destroy_game_view_array_006c8126(void*, std::uint32_t, std::uint32_t, void*);
void __fastcall destroy_game_view_record_0062d1f0(void*, void*);
void __cdecl reset_game_view_state_00629b10();

std::uint8_t __cdecl game_view_discovery_blocked_00623660();
std::uint8_t __cdecl game_view_discovery_ready_00623670();
std::uint8_t __cdecl submit_game_view_discovery_006236c0(void*, std::int32_t);
std::uint8_t __cdecl game_view_reset_pending_00624280();
void __cdecl start_game_view_reset_006242b0();

extern std::uint8_t game_view_context_00f9caf4[];
extern std::uint16_t game_view_suffix_00756808[];
extern std::uint8_t game_view_first_key_00f78534[];
extern std::uint8_t game_view_second_key_00f78158[];
extern std::uint8_t game_view_third_key_00f99a5c[];
extern void* const game_view_completion_table_006fc5fc[2];
extern std::uint8_t game_view_worker_00f78168[];
extern std::uint8_t game_view_pending_sequence_00f7816c[];
extern std::uint8_t game_view_send_size_00f78174[];
extern std::uint8_t game_view_send_buffer_00f78178[];
extern std::uint8_t game_view_response_state_00f78278[];
extern std::uint8_t game_view_response_size_00f7827c[];
extern std::uint8_t game_view_response_buffer_00f78280[];

std::uint8_t __cdecl game_view_initial_connection_00623f40();
void __cdecl start_game_view_initial_connection_00623f60();
std::uint8_t __cdecl game_view_connection_pending_00624580();
void __cdecl stop_game_view_pending_connection_00624590();
void __cdecl process_game_view_discovery_00625b00();
void __cdecl game_view_transition_complete_0061d040(void*);
void* __cdecl concatenate_game_view_strings_00634a20(void*, const void*, const void*);
struct GameViewClient {
    void* __thiscall construct_00647350(void*);
    void __thiscall timeout_0064c8a0(std::uint32_t);
};
struct GameViewClientSlot {
    void* __thiscall replace_0062f230(void*);
};
struct GameViewWideString {
    void* __thiscall assign_00631250(const void*, std::uint32_t);
    void* __thiscall substring_0062e600(const void*, std::uint32_t, std::uint32_t);
    void __thiscall destroy_0062d780();
};
struct GameViewLookup {
    void* __thiscall find_0062eb70(void*, const void*);
};
struct GameViewIterator {
    void __thiscall copy_0062ee90(const void*, const void*);
};
struct GameViewWorker {
    void* __thiscall receive_0066a860(void*, void*, std::uint32_t, std::uint32_t);
    void __thiscall reset_00669dd0();
    std::uint32_t __thiscall send_0066aa00(const void*, std::uint32_t, void*);
};
struct GameViewChannel {
    void __thiscall release_0062bf50();
};
}
