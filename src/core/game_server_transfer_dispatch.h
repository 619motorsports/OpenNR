#pragma once
#include "game_server_phases.h"

namespace nr2003::core {
extern std::uint8_t server_chat_context_00e0bed4[];
extern std::uint8_t server_model_options_00bebcc8[];
void __cdecl copy_server_model_options_00544c00(const void *);
struct ServerTransferModel {
  void __thiscall receive_time_0053b270(std::int32_t, std::uint32_t,
                                        std::uint32_t);
};

// These complete dispatcher branches still require their genuine handler
// providers.
void __cdecl receive_server_offer_004fa070(std::uint8_t *, void *);
void __cdecl receive_server_ready_004fa2c0(std::uint8_t *);
void __cdecl receive_server_model_004f8e00(void *);
void __cdecl receive_server_model_request_004f81c0(void *, std::uint8_t *,
                                                   void *);
void __cdecl receive_server_model_update_004f8b40(std::uint8_t *, void *);
void __cdecl receive_server_selection_004fa890(std::uint8_t *, std::uint32_t);
void __cdecl receive_server_mode_004fa910(std::uint8_t *, std::uint32_t);
void __cdecl receive_server_advance_004faa60(std::uint8_t *);
void __cdecl receive_server_restart_004faac0(std::uint8_t *);
void __cdecl receive_server_resume_004fab20(std::uint8_t *);
void __cdecl receive_server_finish_004fab70(std::uint8_t *);
void __cdecl receive_server_status_004fa350(std::uint8_t *, void *);
void __cdecl receive_server_chat_004f9fa0(std::uint8_t *, void *);
void __cdecl receive_server_model_data_004f8800(std::uint8_t *, std::uint32_t,
                                                void *);
std::uint32_t __cdecl decode_server_chat_005b6030(void *, void *, char *,
                                                  std::int32_t, const char *);
std::uint32_t __cdecl accept_server_command_005a6710(char *);
std::uint32_t __cdecl intercept_server_chat_005af770(std::uint32_t,
                                                     const void *);
std::uint32_t __cdecl find_server_chat_target_004fb0a0(void *, void *, void *,
                                                       char *, std::uint32_t);
void __cdecl report_server_chat_error_005a66c0(std::uint32_t);
void __cdecl receive_server_recording_0059bfa0(std::uint8_t *);
} // namespace nr2003::core

namespace nr2003::server {
void __cdecl receive_race_status_004f9e60(std::uint8_t *, void *);
void __cdecl copy_race_model_options_00544710(const void *);
} // namespace nr2003::server
