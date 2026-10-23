#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_track_updates.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
volatile U& word(const void* p,U offset=0) {
    return *reinterpret_cast<volatile U*>(reinterpret_cast<U>(p)+offset);
}
}
// Main 004233A0,20 bytes. Read the context even when the flag masks it out.
std::uint32_t __cdecl car_context_004233a0() {
    const U flag=car_configuration_flag_0055a770();
    const U context=word(car_context_word_00871ad4);
    return (flag&0xffu)?0:context;
}
// Main 00432CF0,23 bytes. Unsigned arithmetic retains the native wrap.
void* __cdecl map_car_configuration_00432cf0(const void* record) {
    const U kind=word(record,8);
    const U index=word(record);
    return reinterpret_cast<void*>(word(car_configuration_map_00725ab8,(index+kind*6u)*4u));
}
// Main 0055A770,15 bytes.
std::uint32_t __cdecl car_configuration_flag_0055a770() {
    return (word(background_configuration_0055a680(),0x4c)>>25u)&1u;
}
// Main 005F6020,79 bytes. Each load follows the preceding store, including overlaps.
void* __cdecl restore_car_samples_005f6020(void* record) {
    void* const captured=record;
    for (U i=0;i<38;++i) word(captured,i*4)=word(captured,0x98+i*4);
    for (U i=0;i<3;++i) word(captured,0x130+i*4)=word(captured,0x13c+i*4);
    for (U i=0;i<3;++i) word(captured,0x148+i*4)=word(captured,0x154+i*4);
    return reinterpret_cast<void*>(reinterpret_cast<U>(captured)+0x148u);
}
// Main 005A1430,16 bytes.
void* __fastcall car_aux_position_005a1430(void* record) {
    const auto flag=*reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<U>(record)+0x324u);
    return flag&2?reinterpret_cast<void*>(reinterpret_cast<U>(record)+4u):nullptr;
}
// Main 005A1440,19 bytes.
void* __fastcall car_aux_motion_005a1440(void* record) {
    const auto flag=*reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<U>(record)+0x324u);
    return flag&4?reinterpret_cast<void*>(reinterpret_cast<U>(record)+0xb4u):nullptr;
}
}
