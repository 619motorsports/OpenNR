#pragma once
#include <cstdint>

namespace nr2003::network {
extern std::uint8_t record_controller_packets_00bf4218[];
void __fastcall reset_record_controller_input_00540320(std::uint8_t*, void*);
void __fastcall reset_record_controller_modes_005404b0(std::uint8_t*, void*);
void __fastcall reset_record_controller_slots_005405b0(std::uint8_t*, void*);
void __fastcall queue_record_controller_configuration_005406e0(std::uint8_t*, void*);
void __fastcall prepare_record_controller_00540760(std::uint8_t*, void*);
void __fastcall reset_record_controller_position_00541080(std::uint8_t*, void*);
void __fastcall clear_record_controller_phase_005411b0(std::uint8_t*, void*);
}
