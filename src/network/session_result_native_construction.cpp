#include "../platform/ptr32.h"
#include "session_result_native_construction.h"
#include "session_results_table.h"
#include "recording_playback_reset.h"
#include "core/game_server_session_transition.h"
#include "core/short_model_reset.h"
#include "physics/model_wear.h"
#include "graphics/renderer_clone_methods.h"
#include "session_result_archive.h"
#include <intrin.h>
#include "core/background_state_acquire.h"
#include "menus/view_tables.h"

namespace nr2003::network {
// Main 005BF660, 242 bytes. Table stores retain their order around both calls.
void* __thiscall SessionResultSnapshot::construct_005bf660() {
    using U=std::uint32_t;
    const U base=nr::platform::ptr_to_u32(this);
    const auto store=[base](U offset,U value) {
        *reinterpret_cast<volatile U*>(base+offset)=value;
    };
    store(4,0);
    store(0,nr::platform::ptr_to_u32(menus::persistent_object_table_006e97e4));
    *reinterpret_cast<volatile std::uint8_t*>(base+0x128e)=0;
    store(8,nr::platform::ptr_to_u32(&session_result_base_table_006ecc20));
    reinterpret_cast<RecordedGridView*>(base+0x1033a)->initialize_005433c0(
        reinterpret_cast<void*>(base+0x1037e),reinterpret_cast<void*>(base+0x2837e),
        reinterpret_cast<void*>(base+0x2867e),48,0x200);
    store(8,nr::platform::ptr_to_u32(&session_result_concrete_table_006f77b8));
    store(0x2945e,nr::platform::ptr_to_u32(session_interface_table_006f7780));
    store(0x3f996,nr::platform::ptr_to_u32(simulation_base_table_006f7750));
    const U values=nr::platform::ptr_to_u32(value_table_006eccf0);
    for (U row=0;row<48;++row) store(0x3fdc6+row*12,values);
    for (U row=0;row<48;++row) store(0x40006+row*12,values);
    store(0x3f996,nr::platform::ptr_to_u32(simulation_table_006f7710));
    store(0x40a56,nr::platform::ptr_to_u32(race_base_table_006f76e0));
    for (U row=0;row<12;++row) store(0x40a7b+row*12,values);
    store(0x40b13,values);
    store(0x40a56,nr::platform::ptr_to_u32(race_table_006f76a0));
    initialize_named_result_rows(reinterpret_cast<void*>(base + 0x449a6));
    store(0,nr::platform::ptr_to_u32(&snapshot_table_006f7690));
    capture_005bf760();
    return this;
}

// Main 005BF760, 670 bytes. Interface getters remain between their native copy epochs.
#pragma runtime_checks("", off)
__declspec(noinline) void* __thiscall SessionResultSnapshot::capture_005bf760() {
    using U=std::uint32_t;
    __declspec(align(8)) volatile U receiver=nr::platform::ptr_to_u32(this);
    const U model_target=nr::platform::ptr_to_u32(this)+8;
    const U model=nr::platform::ptr_to_u32(nr::physics::model_interface_00538ab0());
    reinterpret_cast<SessionInterfaceCopy*>(model_target)->model_005c1aa0(reinterpret_cast<void*>(model));
    const auto copy_word=[](U target,U source) {
        *reinterpret_cast<volatile U*>(target)=*reinterpret_cast<const volatile U*>(source);
    };
    const auto copy_byte=[](U target,U source) {
        *reinterpret_cast<volatile std::uint8_t*>(target)=
            *reinterpret_cast<const volatile std::uint8_t*>(source);
    };
    copy_word(model_target+0x10328,model+0x10328);
    copy_word(model_target+0x1032c,model+0x1032c);
    *reinterpret_cast<volatile std::uint16_t*>(model_target+0x10330)=
        *reinterpret_cast<const volatile std::uint16_t*>(model+0x10330);
    for (U offset=0x10332;offset<0x290c6;offset+=4) copy_word(model_target+offset,model+offset);
    for (U offset=0x290c6;offset<0x290f6;++offset) copy_byte(model_target+offset,model+offset);
    for (U offset=0x290f6;offset<0x29276;offset+=4) copy_word(model_target+offset,model+offset);
    for (U offset=0x29276;offset<0x29456;++offset) copy_byte(model_target+offset,model+offset);
    const U session=nr::platform::ptr_to_u32(core::server_session_interface_00538ac0());
    const U base=receiver;
    const U session_target=base+0x2945e;
    reinterpret_cast<SessionInterfaceCopy*>(session_target)->session_005c1bc0(reinterpret_cast<void*>(session));
    for (U offset=0x28;offset<0x278;offset+=4) copy_word(session_target+offset,session+offset);
    for (U offset=0x278;offset<0x3c8;++offset) copy_byte(session_target+offset,session+offset);
    for (U offset=0x3c8;offset<0x16538;offset+=4) copy_word(session_target+offset,session+offset);
    auto* simulation=core::server_simulation_interface_00538ad0();
    reinterpret_cast<SessionInterfaceCopy*>(base+0x3f996)->simulation_005c14c0(simulation);
    auto* race=nr::physics::race_interface_00538ae0();
    reinterpret_cast<SessionInterfaceCopy*>(base+0x40a56)->race_005c16d0(race);
    void* result;
    for (U index=0;index<26;++index) {
        auto* named=core::server_named_interface_00538af0(index);
        result=reinterpret_cast<SessionInterfaceCopy*>(base+0x449a6+index*0x247)->named_005c19c0(named);
    }
    return result;
}
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)

