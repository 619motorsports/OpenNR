#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#include "svcar_descriptor.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "game_server_session_initialize.h"
#include "game_server_session_shutdown.h"
#include "network/context_protocol.h"
#include "network/context_protected_values.h"
#include "network/session_result_archive.h"
#include "menus/view_object_initialize.h"
#include "graphics/renderer_clone_methods.h"
#include <intrin.h>
#include <cstring>

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)

template<class T = std::uint32_t>
volatile T& car_field(void* object, unsigned offset) {
    auto* const address = static_cast<std::uint8_t*>(object) + offset;
    return reinterpret_cast<volatile Packed<T>*>(address)->value;
}
std::uint32_t* load_car_cell(void* record, unsigned offset) {
#ifndef _WIN32
    return nr::platform::u32_to_ptr<std::uint32_t>(car_field<std::uint32_t>(record, offset));
#else
    return car_field<std::uint32_t*>(record, offset);
#endif
}

void store_car_cell(void* record, unsigned offset, std::uint32_t* cell) {
#ifndef _WIN32
    car_field<std::uint32_t>(record, offset) = nr::platform::ptr_to_u32(cell);
#else
    car_field<std::uint32_t*>(record, offset) = cell;
#endif
}
}

// Main 005BEF60. A successful factory owns one reference.
void* __cdecl create_background_car_005bef60() {
    void* allocation;
    if (!menus::mem_allocate_005cfce4(&allocation, 0x221d) || !allocation) return nullptr;
    auto* const object = construct_svcar_descriptor_005befe0(allocation);
    if (object) ++car_field(object, 4);
    return object;
}

// Main 005BEFE0. The first three protected cells belong to the float pool.
void* __fastcall construct_svcar_descriptor_005befe0(void* object) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    car_field(object, 4) = 0;
    car_field<const void*>(object, 0) = menus::persistent_object_table_006e97e4;
    car_field(object, 0x10) = 0;
    car_field(object, 0x0c) = 0;

    auto* const storage = bytes + 0x4b8;
    auto* const pool = &network::protected_pool_00f6eafc;
    network::initialize_protected_storage_004f67d0(storage);
    store_car_cell(storage, 8, network::allocate_protected_cell_004f6900(pool));
    store_car_cell(storage, 0, network::allocate_protected_cell_004f6900(pool));
    store_car_cell(storage, 4, network::allocate_protected_cell_004f6900(pool));
    network::refill_key_004f68c0(storage, nullptr, load_car_cell(storage, 8), 4);
    *static_cast<volatile std::uint32_t*>(load_car_cell(storage, 0)) =
        *static_cast<const volatile std::uint32_t*>(load_car_cell(storage, 8));
    auto* const input = load_car_cell(storage, 0);
    auto* const output = load_car_cell(storage, 4);
    network::xor_bytes_00425e80(storage, nullptr, output, input, &network::protected_mask_00f72118, 4);
    network::initialize_protected_lock_005f5870(storage + 0x0c, 0x20);
    initialize_session_float_record_004f6320(bytes + 0x4e8);
    construct_protected_double_record_004f6560(bytes + 0x520);

    car_field(object, 0x1323) = 0xffffffffu;
    car_field(object, 0x1327) = 0xffffffffu;
    std::memset(bytes + 0x132f, 0, 0x68);
    car_field<const void*>(object, 8) = &svcar_embedded_table_006f3dc4;
    car_field<std::uint8_t>(object, 0x221c) = 0;
    car_field<const void*>(object, 0) = svcar_descriptor_table_006f766c;
    car_field(object, 0x1a7e) = 0;
    return object;
}

// Main 005BF290. Copy cached fields forward before transferring the car.
std::uint32_t __fastcall archive_svcar_descriptor_005bf290(void* object, void*, void* archive_arg) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    if (auto* const cache = car_field<std::uint8_t*>(object, 0x1a7e)) {
        for (unsigned offset = 0; offset != 0x98; offset += 4)
            car_field(object, 0x19e6 + offset) = car_field(cache, offset);
    }
#ifndef _WIN32
    auto* const archive = static_cast<network::SnapshotArchiveView*>(archive_arg);
#else
    (void)archive_arg;
    auto* const home = static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    auto* const archive = reinterpret_cast<network::SnapshotArchiveView*>(*home);
#endif
    car_field(object, 0x0c) = 0;
    car_field(object, 0x10) = 0;
    if (!archive->transfer_bytes_005cff5a(bytes + 8, 0x2214) ||
        !archive->transfer_bytes_005cff5a(bytes + 0x221c, 1)) return 0;
    car_field<std::uint8_t*>(object, 0x1a7e) = bytes + 0x19e6;
    return publish_svcar_descriptor_0059bd70(acquire_background_state_service_0059b7a0(), nullptr, object) != 0;
}

// Main 005C1330. Release all three records before changing the method table.
void* __fastcall delete_svcar_descriptor_005c1330(void* object, void*, std::uint32_t flags_arg) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    auto* const pool = &network::protected_double_pool_00f6f108;
    constexpr unsigned cell_offsets[]{0x528, 0x520, 0x524};
    for (const auto offset : cell_offsets)
        return_background_double_cell_0040c120(pool, nullptr, load_car_cell(object, offset));
    network::destroy_protected_lock_005f5880(bytes + 0x52c);
    destroy_session_float_record_0054f880(bytes + 0x4e8);
    destroy_session_float_record_0054f880(bytes + 0x4b8);
#ifndef _WIN32
    const auto flags = flags_arg;
#else
    (void)flags_arg;
    const auto flags = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress())[4];
#endif
    car_field<const void*>(object, 0) = menus::persistent_object_table_006e97e4;
    if (flags & 1u) memory_free_005cfccc(object);
    return object;
}
// Main 0059BD70..0059BDD0, 97 bytes. Pass the original key home to insertion.
__declspec(noinline) std::uint32_t __fastcall publish_svcar_descriptor_0059bd70(void* object,void*,void*) {
    using U=std::uint32_t;
    const U self=nr::platform::ptr_to_u32(object);
    auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U tree=self+0xFu;
    const U sentinel=self+0x13u;
    U cursor=*reinterpret_cast<volatile U*>(self+0x1Bu);
    U candidate=0;
    if (cursor) {
        const U requested=home[0];
        do {
            const U key=*reinterpret_cast<volatile U*>(cursor+0x10u);
            if (key<requested) cursor=*reinterpret_cast<volatile U*>(cursor+0xCu);
            else {
                candidate=cursor;
                cursor=*reinterpret_cast<volatile U*>(cursor+8u);
            }
        } while (cursor);
        if (candidate && requested>=*reinterpret_cast<volatile U*>(candidate+0x10u) && candidate!=sentinel) return 1;
    }
    U output=self;
    auto* returned=insert_background_car_tree_0059cf40(
        reinterpret_cast<void*>(tree),&output,&output,const_cast<const U*>(home));
    return *reinterpret_cast<volatile U*>(returned)!=sentinel;
}
}
