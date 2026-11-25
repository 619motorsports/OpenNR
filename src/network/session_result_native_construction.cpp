#include "session_result_native_construction.h"
#include <intrin.h>
#include "session_results_table.h"
#include "recording_playback_reset.h"
#include "core/game_server_session_transition.h"
#include "core/short_model_reset.h"
#include "physics/model_wear.h"
#include "graphics/renderer_clone_methods.h"
namespace nr2003::network {
// Main 005433C0, 65 bytes. Argument homes remain live between the ordered stores.
__declspec(noinline) RecordedGridView* __thiscall RecordedGridView::initialize_005433c0(
    void*,void*,void*,std::int32_t,std::int32_t) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=reinterpret_cast<volatile std::uint32_t*>(this);
    const auto rows=home[0];
    const auto columns=home[1];
    output[3]=rows;
    output[5]=home[2];
    auto count=static_cast<std::int32_t>(home[4]);
    output[4]=columns;
    output[0]=home[3];
    output[1]=static_cast<std::uint32_t>(count);
    output[2]=0;
    if (count>1) {
        std::uint32_t depth=0;
        do {
            ++depth;
            count/=2;
        } while (count>1);
        output[2]=depth;
    }
    return this;
}

// Main 005BF660, 242 bytes. Table stores retain their order around both calls.
void* __thiscall SessionResultSnapshot::construct_005bf660() {
    using U=std::uint32_t;
    const U base=reinterpret_cast<U>(this);
    const auto store=[base](U offset,U value) {
        *reinterpret_cast<volatile U*>(base+offset)=value;
    };
    store(4,0);
    store(0,reinterpret_cast<U>(menus::persistent_object_table_006e97e4));
    *reinterpret_cast<volatile std::uint8_t*>(base+0x128e)=0;
    store(8,reinterpret_cast<U>(&session_result_base_table_006ecc20));
    reinterpret_cast<RecordedGridView*>(base+0x1033a)->initialize_005433c0(
        reinterpret_cast<void*>(base+0x1037e),reinterpret_cast<void*>(base+0x2837e),
        reinterpret_cast<void*>(base+0x2867e),48,0x200);
    store(8,reinterpret_cast<U>(&session_result_concrete_table_006f77b8));
    store(0x2945e,reinterpret_cast<U>(session_interface_table_006f7780));
    store(0x3f996,reinterpret_cast<U>(simulation_base_table_006f7750));
    const U values=reinterpret_cast<U>(value_table_006eccf0);
    for (U row=0;row<48;++row) store(0x3fdc6+row*12,values);
    for (U row=0;row<48;++row) store(0x40006+row*12,values);
    store(0x3f996,reinterpret_cast<U>(simulation_table_006f7710));
    store(0x40a56,reinterpret_cast<U>(race_base_table_006f76e0));
    for (U row=0;row<12;++row) store(0x40a7b+row*12,values);
    store(0x40b13,values);
    store(0x40a56,reinterpret_cast<U>(race_table_006f76a0));
    for (U row=0;row<26;++row) {
        const U offset=0x449a6+row*0x247;
        store(offset+0x36,values);
        store(offset+0x42,values);
        store(offset+0x4e,values);
        store(offset+0x5a,values);
        store(offset,reinterpret_cast<U>(named_table_006ecd38));
    }
    store(0,reinterpret_cast<U>(&snapshot_table_006f7690));
    capture_005bf760();
    return this;
}

// Main 005BF760, 670 bytes. Interface getters remain between their native copy epochs.
#pragma runtime_checks("", off)
__declspec(noinline) void* __thiscall SessionResultSnapshot::capture_005bf760() {
    using U=std::uint32_t;
    __declspec(align(8)) volatile U receiver=reinterpret_cast<U>(this);
    const U model_target=reinterpret_cast<U>(this)+8;
    const U model=reinterpret_cast<U>(nr::physics::model_interface_00538ab0());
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
    const U session=reinterpret_cast<U>(core::server_session_interface_00538ac0());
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

