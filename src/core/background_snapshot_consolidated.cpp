#include "../platform/ptr32.h"
#include "background_snapshot_objects.h"

// === src/core/background_snapshot_objects.cpp ===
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
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p)+offset);
}
}
// Main 005BF3A0, 38 bytes.
void* __fastcall construct_weekend_descriptor_005bf3a0(void* object) {
    field(object,4)=0;
    field(object)=nr::platform::ptr_to_u32(weekend_descriptor_table_006f7678);
    copy_weekend_configuration_0056e6b0(static_cast<std::uint8_t*>(object)+8,background_configuration_0055a680());
    return object;
}
// Main 005BF4B0, 25 bytes.
void* __fastcall construct_session_descriptor_005bf4b0(void* object) {
    field(object,4)=0;
    field(object)=nr::platform::ptr_to_u32(session_descriptor_table_006f7684);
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
    const U source=nr::platform::ptr_to_u32(nr::physics::model_records_00acca30)+index*0x2214u;
    U from=source,to=nr::platform::ptr_to_u32(this)+8;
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
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[1] = nr::platform::ptr_to_u32(weekend_loading_name_00752f44);
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[2] = nr::platform::ptr_to_u32(create_background_track_005bf320);
    auto* const head = loading_info_head_005cfcea();
    const auto previous = *static_cast<void* volatile*>(head);
    static_cast<volatile U*>(weekend_loading_info_00ee1070)[0] = nr::platform::ptr_to_u32(previous);
    *static_cast<void* volatile*>(head) = weekend_loading_info_00ee1070;
    return head;
}

// Main 005BF360..005BF364.
void** __cdecl begin_weekend_loading_005bf360() {
    return initialize_weekend_loading_005bf370();
}

// Main 005BF480..005BF4A7.
__declspec(noinline) void** __cdecl initialize_session_loading_005bf480() {
    static_cast<volatile U*>(session_loading_info_00ee1044)[1] = nr::platform::ptr_to_u32(session_loading_name_00752f5c);
    static_cast<volatile U*>(session_loading_info_00ee1044)[2] = nr::platform::ptr_to_u32(create_background_session_005bf440);
    auto* const head = loading_info_head_005cfcea();
    const auto previous = *static_cast<void* volatile*>(head);
    static_cast<volatile U*>(session_loading_info_00ee1044)[0] = nr::platform::ptr_to_u32(previous);
    *static_cast<void* volatile*>(head) = session_loading_info_00ee1044;
    return head;
}

// Main 005BF470..005BF474.
void** __cdecl begin_session_loading_005bf470() {
    return initialize_session_loading_005bf480();
}
#pragma optimize("", off)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/background_snapshot_abi.cpp ===
#pragma runtime_checks("", off)
#include "background_snapshot_objects.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "network/session_result_archive.h"
#include "graphics/renderer_clone_methods.h"
#include "runtime/rts.h"
#include "menus/view_object_initialize.h"
#include <intrin.h>

namespace nr2003::core {
// Main 005BF320..005BF350. Read the output only after allocation succeeds.
__declspec(noinline) void* __cdecl create_background_track_005bf320() {
    void* volatile allocation;
    if (menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x115) == 0) return nullptr;
    auto* const object = allocation;
    if (!object) return nullptr;
    auto* const initialized = construct_weekend_descriptor_005bf3a0(object);
    if (initialized) {
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(nr::platform::ptr_to_u32(initialized) + 4u);
        *count = *count + 1u;
    }
    return initialized;
}

// Main 005BF440..005BF46D.
__declspec(noinline) void* __cdecl create_background_session_005bf440() {
    void* volatile allocation;
    if (menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x14) == 0) return nullptr;
    auto* const object = allocation;
    if (!object) return nullptr;
    auto* const initialized = construct_session_descriptor_005bf4b0(object);
    if (initialized) {
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(nr::platform::ptr_to_u32(initialized) + 4u);
        *count = *count + 1u;
    }
    return initialized;
}

// Main 005BF3F0..005BF43B. Publish null before releasing a failed weekend descriptor.
__declspec(noinline) std::uint32_t __fastcall archive_weekend_descriptor_005bf3f0(void* object, void*, void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const archive = reinterpret_cast<network::SnapshotArchiveView*>(home[0]);
    const auto bytes = nr::platform::ptr_to_u32(object) + 8u;
    if (archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes), 0xad) != 0) {
        auto* const service = acquire_background_state_service_0059b7a0();
        publish_weekend_descriptor_0059bd30(service, nullptr, object);
        return 1;
    }
    auto* const service = acquire_background_state_service_0059b7a0();
    publish_weekend_descriptor_0059bd30(service, nullptr, nullptr);
    network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(object));
    return 0;
}

// Main 005BF570..005BF5D8. Release before publishing a failed session descriptor.
__declspec(noinline) std::uint32_t __fastcall archive_session_descriptor_005bf570(void* object, void*, void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const archive = reinterpret_cast<network::SnapshotArchiveView*>(home[0]);
    const auto bytes = nr::platform::ptr_to_u32(object);
    std::uint32_t complete = 1;
    if (archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 8u), 4) == 0 ||
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 12u), 4) == 0 ||
        archive->transfer_bytes_005cff5a(reinterpret_cast<void*>(bytes + 16u), 4) == 0) complete = 0;
    void* pending = object;
    if (!complete) {
        network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(object));
        pending = nullptr;
    }
    auto* const service = acquire_background_state_service_0059b7a0();
    publish_session_descriptor_0059bd40(service, nullptr, pending);
    return complete;
}

// Main 005C13C0..005C13DF. Capture the flag byte before replacing the table.
__declspec(noinline) void* __fastcall delete_weekend_descriptor_005c13c0(void* object, void*, std::uint32_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto deleting = *flag & 1u;
    *static_cast<volatile std::uint32_t*>(object) = nr::platform::ptr_to_u32(menus::persistent_object_table_006e97e4);
    if (deleting) memory_free_005cfccc(object);
    return object;
}

// Main 005C13F0..005C140F. Keep the distinct session entry.
__declspec(noinline) void* __fastcall delete_session_descriptor_005c13f0(void* object, void*, std::uint32_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto deleting = *flag & 1u;
    *static_cast<volatile std::uint32_t*>(object) = nr::platform::ptr_to_u32(menus::persistent_object_table_006e97e4);
    if (deleting) memory_free_005cfccc(object);
    return object;
}
}
#pragma runtime_checks("", restore)

// === src/core/background_snapshot_data.cpp ===
namespace nr2003::core {
char weekend_descriptor_name_00752fc4[22]="WeekendInfoDescriptor";
char session_descriptor_name_00752fdc[22]="SessionInfoDescriptor";
char weekend_loading_name_00752f44[22]="WeekendInfoDescriptor";
char session_loading_name_00752f5c[22]="SessionInfoDescriptor";
void* const weekend_descriptor_table_006f7678[3]={
    reinterpret_cast<void*>(archive_weekend_descriptor_005bf3f0),
    reinterpret_cast<void*>(weekend_descriptor_class_005c13b0),
    reinterpret_cast<void*>(delete_weekend_descriptor_005c13c0)};
void* const session_descriptor_table_006f7684[3]={
    reinterpret_cast<void*>(archive_session_descriptor_005bf570),
    reinterpret_cast<void*>(session_descriptor_class_005c13e0),
    reinterpret_cast<void*>(delete_session_descriptor_005c13f0)};
}
