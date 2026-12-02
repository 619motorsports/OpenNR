#include "bgcar_loading_init.h"
#include "background_state_acquire.h"
#include "network/session_transition.h"
#include "runtime/rts.h"
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
extern void *persistent_object_table_006e97e4[];
std::int32_t __cdecl mem_allocate_005cfce4(void **, std::uint32_t);
}
namespace nr2003::network {
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void **);
}
namespace nr2003::core {
extern const void *const recorded_base_table_006f5dec[];
extern const void *const server_recorded_table_006f5dc8[];

namespace {
const char bgcar_class_name_00752fa4[] = "BGCarDescriptor";

// Main 005BEF00: transfers the 0x15B8-byte BGCar payload from/to Archive.
std::uint32_t __fastcall archive_bgcar_descriptor_005bef00(void *object, void *,
                                                           Archive *archive) {
    auto *const bytes = static_cast<std::uint8_t *>(object);
    *reinterpret_cast<std::uint32_t *>(bytes + 0x0c) = 0;
    *reinterpret_cast<std::uint32_t *>(bytes + 0x10) = 0;
    *reinterpret_cast<std::uint32_t *>(bytes + 0x5b6) = 0;
    if (static_cast<int>(archive->transferBytes(bytes + 8, 0x15b8u)) == 0)
        return 0;
    return acquire_background_state_service_0059b7a0() != nullptr ? 1u : 0u;
}

// Main 005C06E0: returns BGCarDescriptor class name.
const char *__fastcall bgcar_descriptor_class_005c06e0(void *, void *) {
    return bgcar_class_name_00752fa4;
}

// Main 005C06F0: scalar deleting destructor for BGCarDescriptor.
void *__fastcall delete_bgcar_descriptor_005c06f0(void *object, void *,
                                                  std::uint32_t flags) {
    auto *const bytes = static_cast<std::uint8_t *>(object);
    network::release_session_object_holder_004ed160(
        reinterpret_cast<void **>(bytes + 0x13b7));
    for (std::size_t off = 0x11d3; off > 0x11c3; off -= 4)
        network::release_session_object_holder_004ed160(
            reinterpret_cast<void **>(bytes + off - 4));
    for (std::size_t off = 0x11be; off > 0x11ae; off -= 4)
        network::release_session_object_holder_004ed160(
            reinterpret_cast<void **>(bytes + off - 4));
    for (std::size_t off = 0x119e; off > 0x118e; off -= 4)
        network::release_session_object_holder_004ed160(
            reinterpret_cast<void **>(bytes + off - 4));
    *reinterpret_cast<const void **>(bytes) = menus::persistent_object_table_006e97e4;
    if ((flags & 1u) != 0)
        ::_memFree(object);
    return object;
}

// Main 006F7660: BGCarDescriptor primary vtable.
const void *const bgcar_primary_table_006f7660[3] = {
    reinterpret_cast<const void *>(&archive_bgcar_descriptor_005bef00),
    reinterpret_cast<const void *>(&bgcar_descriptor_class_005c06e0),
    reinterpret_cast<const void *>(&delete_bgcar_descriptor_005c06f0),
};
} // namespace

// Main 005BEDE0..005BEEA1, 194 bytes: allocates and initializes a 0x15C0-byte
// BGCarDescriptor PersistentObject.
::PersistentObject *__cdecl create_bgcar_descriptor_005bede0() {
    void *storage = nullptr;
    if (menus::mem_allocate_005cfce4(&storage, 0x15c0u) == 0 || storage == nullptr)
        return nullptr;
    auto *const bytes = static_cast<std::uint8_t *>(storage);
    std::memset(bytes, 0, 0x15c0u);
    *reinterpret_cast<const void **>(bytes) = menus::persistent_object_table_006e97e4;
    *reinterpret_cast<std::uint32_t *>(bytes + 4) = 0;
    *reinterpret_cast<std::uint32_t *>(bytes + 0x0c) = 0;
    *reinterpret_cast<std::uint32_t *>(bytes + 0x10) = 0;
    *reinterpret_cast<const void **>(bytes + 8) = recorded_base_table_006f5dec;
    for (std::size_t i = 0; i < 4; ++i)
        network::clear_session_object_holder_004ed0c0(
            reinterpret_cast<void **>(bytes + 0x118e + i * 4));
    for (std::size_t i = 0; i < 4; ++i)
        network::clear_session_object_holder_004ed0c0(
            reinterpret_cast<void **>(bytes + 0x11ae + i * 4));
    for (std::size_t i = 0; i < 4; ++i)
        network::clear_session_object_holder_004ed0c0(
            reinterpret_cast<void **>(bytes + 0x11c3 + i * 4));
    network::clear_session_object_holder_004ed0c0(
        reinterpret_cast<void **>(bytes + 0x13b7));
    *reinterpret_cast<const void **>(bytes + 8) = server_recorded_table_006f5dc8;
    *reinterpret_cast<const void **>(bytes) = bgcar_primary_table_006f7660;
    ++(*reinterpret_cast<std::uint32_t *>(bytes + 4));
    return static_cast<::PersistentObject *>(storage);
}

// Main 00752F24 is the registration name. The class getter uses a separate copy.
#pragma section(".data$bgcar_descriptor", read, write)
__declspec(allocate(".data$bgcar_descriptor")) alignas(4)
const char bgcar_descriptor_name_00752f24[16] = "BGCarDescriptor";

// NR2003.exe 005BEEC0..005BEEE7. The receiver link precedes head publication.
__declspec(noinline) void** __cdecl initialize_bgcar_loading_005beec0() {
    *reinterpret_cast<const char* volatile*>(bgcar_loading_info_00ee1058 + 4) = bgcar_descriptor_name_00752f24;
    *reinterpret_cast<BgCarLoadingFactory volatile*>(bgcar_loading_info_00ee1058 + 8) = create_bgcar_descriptor_005bede0;
    auto* head = loading_info_head_005cfcea();
    void* old_head = *static_cast<void* volatile*>(head);
    *reinterpret_cast<void* volatile*>(bgcar_loading_info_00ee1058) = old_head;
    *static_cast<void* volatile*>(head) = bgcar_loading_info_00ee1058;
    return head;
}

// NR2003.exe 005BEEB0..005BEEB4. The native wrapper is a direct tail jump.
void** __cdecl begin_bgcar_loading_005beeb0() {
    return initialize_bgcar_loading_005beec0();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
