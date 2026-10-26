#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_snapshot_objects.h"
#include "background_snapshot_compare.h"
#include "game_server_track_updates.h"
#include "graphics/renderer_clone_methods.h"
#include "game_server_phases.h"
#include "physics/model_damage_totals.h"
#include "runtime/main_loading_head.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& field(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
}
// Main 005BF3A0, 38 bytes.
void* __fastcall construct_weekend_descriptor_005bf3a0(void* object) {
    field(object,4)=0;
    field(object)=reinterpret_cast<U>(weekend_descriptor_table_006f7678);
    copy_weekend_configuration_0056e6b0(static_cast<std::uint8_t*>(object)+8,background_configuration_0055a680());
    return object;
}
// Main 005BF4B0, 25 bytes.
void* __fastcall construct_session_descriptor_005bf4b0(void* object) {
    field(object,4)=0;
    field(object)=reinterpret_cast<U>(session_descriptor_table_006f7684);
    capture_session_descriptor_005bf4d0(object);
    return object;
}
// Main 005BF4D0, 26 bytes. Read each unaligned source after the previous store.
void __fastcall capture_session_descriptor_005bf4d0(void* object) {
    field(object,8)=field(game_server_session_index_00bebde9);
    field(object,12)=field(game_server_session_index_00bebde9,8);
    field(object,16)=field(game_server_session_index_00bebde9,12);
}
// Main 005BF0C0, 91 bytes. The native forward DWORD copy allows overlap.
void __thiscall BackgroundCarSnapshotView::copy_car_005bf0c0(U index) {
    const U source=reinterpret_cast<U>(nr::physics::model_records_00acca30)+index*0x2214u;
    U from=source,to=reinterpret_cast<U>(this)+8;
    for (U count=0x885;count;--count,from+=4,to+=4)
        field(reinterpret_cast<void*>(to))=field(reinterpret_cast<void*>(from));
    const U flag_source=source?source+4:0;
    const U enabled=field(reinterpret_cast<void*>(flag_source));
    const U ignored=field(reinterpret_cast<void*>(flag_source),4);
    field<std::uint8_t>(this,0x221c)=enabled!=0;
    (void)ignored;
}
// Main 005C13B0 and 005C13E0, six bytes each.
const char* __fastcall weekend_descriptor_class_005c13b0(void*) { return weekend_descriptor_name_00752fc4; }
const char* __fastcall session_descriptor_class_005c13e0(void*) { return session_descriptor_name_00752fdc; }
// Main 0059BD30 and 0059BD40, ten bytes each.
void __fastcall publish_weekend_descriptor_0059bd30(void* service,void*,void* object) { field<void*>(service,7)=object; }
void __fastcall publish_session_descriptor_0059bd40(void* service,void*,void* object) { field<void*>(service,11)=object; }

#pragma optimize("gty", on)
// Main 005BF370..005BF397. Link the node before publishing the new head.
__declspec(noinline) void** __cdecl initialize_weekend_loading_005bf370() {
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[1] = reinterpret_cast<U>(weekend_loading_name_00752f44);
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[2] = reinterpret_cast<U>(create_background_track_005bf320);
    auto* const head = loading_info_head_005cfcea();
    const auto previous = *static_cast<void* volatile*>(head);
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[0] = reinterpret_cast<U>(previous);
    *static_cast<void* volatile*>(head) = weekend_loading_info_00ee1070;
    return head;
}

// Main 005BF360..005BF364.
void** __cdecl begin_weekend_loading_005bf360() {
    return initialize_weekend_loading_005bf370();
}

// Main 005BF480..005BF4A7.
__declspec(noinline) void** __cdecl initialize_session_loading_005bf480() {
    static_cast<volatile U*>(session_loading_info_00ee1044)[1] = reinterpret_cast<U>(session_loading_name_00752f5c);
    static_cast<volatile U*>(session_loading_info_00ee1044)[2] = reinterpret_cast<U>(create_background_session_005bf440);
    auto* const head = loading_info_head_005cfcea();
    const auto previous = *static_cast<void* volatile*>(head);
    static_cast<volatile U*>(session_loading_info_00ee1044)[0] = reinterpret_cast<U>(previous);
    *static_cast<void* volatile*>(head) = session_loading_info_00ee1044;
    return head;
}

// Main 005BF470..005BF474.
void** __cdecl begin_session_loading_005bf470() {
    return initialize_session_loading_005bf480();
}
#pragma optimize("", off)
}
