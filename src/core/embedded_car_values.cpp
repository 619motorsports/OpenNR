#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_track_updates.h"
#include "physics/model_damage_input.h"
#include "physics/model_damage_totals.h"
#include "physics/model_initialize.h"
#include "physics/model_wear.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include "network/session_protected_double.h"

#include <cstring>

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
using U=std::uint32_t;
volatile U& word(const void* p,U offset=0) {
    return *reinterpret_cast<volatile U*>(nr::platform::ptr_to_u32(p)+offset);
}

void* embedded_car_aux_record(const void* car) {
    const auto index = word(car, 0x5b2);
    const auto base = nr::platform::ptr_to_u32(nr::physics::model_aux_records_00b32e20);
    return reinterpret_cast<void*>(base + index * sizeof(nr::physics::model_aux_records_00b32e20[0]));
}
}

// Main 006F3DC4: ten consecutive function pointers in .rdata.
NR_ASSERT_LAYOUT_32((sizeof(EmbeddedCarTable) == 40), "");
const EmbeddedCarTable svcar_embedded_table_006f3dc4{
    prepare_embedded_car_004f6190,
    embedded_car_damage_004f62b0,
    snapshot_embedded_car_damage_004f62c0,
    restore_embedded_car_damage_004f62d0,
    update_embedded_car_004f6200,
    embedded_car_false_004f6290,
    embedded_car_zero_004f62a0,
    embedded_car_position_004f62e0,
    embedded_car_motion_004f6300,
    select_embedded_car_lane_0052e820,
};

// Main 004F6190. Reload the configuration pointer after copying its fields.
std::uint32_t __fastcall prepare_embedded_car_004f6190(void* car) {
    auto* const bytes = static_cast<std::uint8_t*>(car);
    const auto context = car_context_004233a0();
    const auto kind = word(car, 0x121a);
    word(car, 0x58e) = context;
    word(car, 0x592) = word(car, 0x1216);
    word(car, 0x596) = kind;

    const auto config = map_car_configuration_00432cf0(bytes + 0x58e);
    word(car, 0x58a) = nr::platform::ptr_to_u32(config);
    word(car, 0x582) = word(config, 0x1bc);
    word(car, 0x586) = word(config, 0x1c0);

    const auto live_config = reinterpret_cast<const void*>(word(car, 0x58a));
    const auto setup = word(live_config, 0x98);
    const auto id = word(live_config);
    return configure_embedded_car_0051a730(bytes + 0xc, reinterpret_cast<void*>(id), car, id, setup);
}

// Main 0051A730. Reload the template table and row length as the original does.
__declspec(noinline) std::uint32_t __fastcall configure_embedded_car_0051a730(
    void* storage, void*, void* owner, std::uint32_t template_index, std::uint32_t setup) {
    auto* const car = static_cast<std::uint8_t*>(storage);
    const auto& table = *reinterpret_cast<const std::uint8_t* const* volatile*>(car_template_head_00727280);
    *reinterpret_cast<void* volatile*>(car + 0x56e) = owner;
    word(car, 0x566) = template_index;
    *reinterpret_cast<const std::uint8_t* volatile*>(car + 0x56a) = table[template_index];
    std::memcpy(car + 0x444, table[template_index] + 0x44, 0x28);
    auto* const configuration = reinterpret_cast<network::ProtectedDoubleConfiguration*>(
        main_zero_state_00761000 + (0x00c03350 - 0x00761000));
    for (unsigned i = 0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(word(car, 0x444) + 2u); ++i) {
        word(car, 0x448 + i * 4) = *configuration->field_00557d60(0x66 + i);
    }
    const auto value = *configuration->field_00557d60(0x6e);
    word(car, 0x468) = value;
    word(car, 0x46c) = setup;
    return value;
}

// Main 0052E820. The second mode query reads live state.
std::uint32_t __fastcall select_embedded_car_lane_0052e820(void* car) {
    const auto selected = static_cast<void* const volatile&>(nr::physics::selected_model_00760b38);
    auto lane = static_cast<std::int32_t>(word(car, 0x1397));
    if (car == selected) {
        lane = 0x7fffffff;
    } else if (nr::physics::race_mode_005099b0() == 5 ||
               (nr::physics::race_mode_005099b0() == 7 && static_cast<std::int32_t>(word(car, 0x139b)) < 0)) {
        lane = 0;
    }
    const auto record = nr::platform::ptr_to_u32(nr::physics::pit_lane_record_004fff50(lane));
    word(car, 0x21e8) = record;
    return record;
}

bool __fastcall embedded_car_false_004f6290(void*) {
    return false;
}

float __fastcall embedded_car_zero_004f62a0(void*) {
    return static_cast<const volatile float&>(nr::physics::track_zero_006ea454);
}

void* __fastcall embedded_car_damage_004f62b0(void* car) {
    return nr::physics::get_model_damage_00567610(static_cast<int>(word(car, 0x5b2)));
}

void* __fastcall snapshot_embedded_car_damage_004f62c0(void* car) {
    return nr::physics::snapshot_model_damage_00567630(static_cast<int>(word(car, 0x5b2)));
}

void* __fastcall embedded_car_position_004f62e0(void* car) {
    return car_aux_position_005a1430(embedded_car_aux_record(car));
}

void* __fastcall embedded_car_motion_004f6300(void* car) {
    return car_aux_motion_005a1440(embedded_car_aux_record(car));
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
    return reinterpret_cast<void*>(nr::platform::ptr_to_u32(captured)+0x148u);
}
// Main 005A1430,16 bytes.
void* __fastcall car_aux_position_005a1430(void* record) {
    const auto flag=*reinterpret_cast<volatile std::uint8_t*>(nr::platform::ptr_to_u32(record)+0x324u);
    return flag&2?reinterpret_cast<void*>(nr::platform::ptr_to_u32(record)+4u):nullptr;
}
// Main 005A1440,19 bytes.
void* __fastcall car_aux_motion_005a1440(void* record) {
    const auto flag=*reinterpret_cast<volatile std::uint8_t*>(nr::platform::ptr_to_u32(record)+0x324u);
    return flag&4?reinterpret_cast<void*>(nr::platform::ptr_to_u32(record)+0xb4u):nullptr;
}
}
