#include "../platform/msvc_alias.h"
#include "background_state_acquire.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <new>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
const std::uint8_t* __cdecl background_configuration_0055a190();
void __cdecl copy_weekend_configuration_0056e1c0(std::uint8_t*, const std::uint8_t*);
void __cdecl pure_call_006c45d0();

namespace {
struct SnapshotHeader {
    const void* methods;
    std::uint32_t references;
};
struct TrackSnapshot {
    SnapshotHeader header;
    std::uint8_t configuration[0xad];
};
struct SessionSnapshot {
    SnapshotHeader header;
    std::uint32_t session_index;
    std::int32_t race_phase;
    std::int32_t elapsed_ticks;
};
struct SnapshotMethods {
    std::uint32_t (__fastcall* transfer)(void*, void*, Archive*);
    const char* (__fastcall* class_name)(void*, void*);
    void* (__fastcall* destroy)(void*, void*, std::uint32_t);
};
NR_ASSERT_LAYOUT_32((sizeof(SnapshotHeader) == 8 && sizeof(SnapshotMethods) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(SnapshotMethods, destroy) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackSnapshot, configuration) == 8 && sizeof(TrackSnapshot) <= 0x115), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionSnapshot, session_index) == 8 && sizeof(SessionSnapshot) == 0x14), "");

#pragma pack(push, 1)
template<class T> struct ArenaField { T value; };
#pragma pack(pop)

// 0059B840 and 0059B850 store unaligned pointers in the service prefix.
void publish_snapshot(std::size_t offset, void* snapshot) {
    auto* service = acquire_background_state_service_0059b2b0();
    auto* slot = reinterpret_cast<std::uint8_t*>(service) + offset;
    reinterpret_cast<volatile ArenaField<void*>*>(slot)->value = snapshot;
}

// 005BEF00: publish null before releasing the failed object.
std::uint32_t __fastcall archive_track_005bef00(void* object, void*, Archive* archive) {
    auto& track = *static_cast<TrackSnapshot*>(object);
    if (archive->transferBytes(track.configuration, sizeof(track.configuration)) != 0) {
        publish_snapshot(7, object);
        return 1;
    }
    publish_snapshot(7, nullptr);
    PersistentObject::release(static_cast<PersistentObject*>(object));
    return 0;
}

// 005BF080: stop at the first failed word. Release before publishing null.
std::uint32_t __fastcall archive_session_005bf080(void* object, void*, Archive* archive) {
    auto& session = *static_cast<SessionSnapshot*>(object);
    const bool complete = archive->transferBytes(&session.session_index, sizeof(session.session_index)) != 0 &&
                          archive->transferBytes(&session.race_phase, sizeof(session.race_phase)) != 0 &&
                          archive->transferBytes(&session.elapsed_ticks, sizeof(session.elapsed_ticks)) != 0;
    if (!complete) {
        PersistentObject::release(static_cast<PersistentObject*>(object));
        object = nullptr;
    }
    publish_snapshot(11, object);
    return complete;
}

constexpr char track_class_0075202c[] = "WeekendInfoDescriptor";
constexpr char session_class_00752044[] = "SessionInfoDescriptor";
const char* __fastcall track_class_name_005c0ec0(void*, void*) { return track_class_0075202c; }
const char* __fastcall session_class_name_005c0ef0(void*, void*) { return session_class_00752044; }
}

void* __fastcall delete_persistent_object_00401d60(void*, void*, std::uint32_t);
extern const void* const persistent_object_table_006e87e4[3] = {
    reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(delete_persistent_object_00401d60),
};

// The base and both derived deleting destructors restore the same base table.
void* __fastcall delete_persistent_object_00401d60(void* object, void*, std::uint32_t flags) {
    static_cast<volatile SnapshotHeader*>(object)->methods = persistent_object_table_006e87e4;
    if (flags & 1u) ::_memFree(object);
    return object;
}

namespace {
void* __fastcall delete_track_005c0ed0(void* object, void*, std::uint32_t flags) {
    return delete_persistent_object_00401d60(object, nullptr, flags);
}
void* __fastcall delete_session_005c0f00(void* object, void*, std::uint32_t flags) {
    return delete_persistent_object_00401d60(object, nullptr, flags);
}

const SnapshotMethods track_methods_006f6678{
    archive_track_005bef00, track_class_name_005c0ec0, delete_track_005c0ed0,
};
const SnapshotMethods session_methods_006f6684{
    archive_session_005bf080, session_class_name_005c0ef0, delete_session_005c0f00,
};

template<class T>
T read_session_word(std::uint32_t address) {
    return reinterpret_cast<const volatile ArenaField<T>*>(
        server_zero_state_00760000 + (address - 0x00760000u))->value;
}
}

// 005BEE30 / 005BEEB0: the allocation is larger than the archived payload.
void* __cdecl create_background_track_005bee30() {
    void* allocation;
    if (::_memAlloc(&allocation, 0x115) == 0 || !allocation) return nullptr;
    auto* track = ::new (allocation) TrackSnapshot;
    auto& header = static_cast<volatile TrackSnapshot*>(track)->header;
    header.references = 0;
    header.methods = &track_methods_006f6678;
    copy_weekend_configuration_0056e1c0(track->configuration, background_configuration_0055a190());
    header.references = header.references + 1u;
    return track;
}

// 005BEF50 / 005BEFC0 / 005BEFE0: skip 00BEAE5D. It is not archived here.
void* __cdecl create_background_session_005bef50() {
    void* allocation;
    if (::_memAlloc(&allocation, 0x14) == 0 || !allocation) return nullptr;
    auto* session = ::new (allocation) SessionSnapshot;
    auto* capture = static_cast<volatile SessionSnapshot*>(session);
    capture->header.references = 0;
    capture->header.methods = &session_methods_006f6684;
    capture->session_index = read_session_word<std::uint32_t>(0x00beae59);
    capture->race_phase = read_session_word<std::int32_t>(0x00beae61);
    capture->elapsed_ticks = read_session_word<std::int32_t>(0x00beae65);
    capture->header.references = capture->header.references + 1u;
    return session;
}

namespace {
struct LoadingEntry {
    PersistentLoadingInfo* previous;
    const char* name;
    void* (__cdecl* factory)();
};
NR_ASSERT_LAYOUT_32((sizeof(LoadingEntry) == 12), "");

constexpr char track_loading_name_00751fac[] = "WeekendInfoDescriptor";
constexpr char session_loading_name_00751fc4[] = "SessionInfoDescriptor";

// 005BEE80 / 005BEF90: fill the node before changing the shared RTS head.
void register_loading(volatile LoadingEntry& entry, const char* name, void* (__cdecl* factory)()) {
    entry.name = name;
    entry.factory = factory;
    PersistentLoadingInfo* volatile* head = core::LoadingHeadAccess::getHead();
    entry.previous = *head;
    *head = reinterpret_cast<PersistentLoadingInfo*>(const_cast<LoadingEntry*>(&entry));
}
}

void __cdecl cpp_initializer_005bee70() {
    auto& entry = *reinterpret_cast<volatile LoadingEntry*>(
        server_zero_state_00760000 + (0x00ee00e0u - 0x00760000u));
    register_loading(entry, track_loading_name_00751fac, create_background_track_005bee30);
}

void __cdecl cpp_initializer_005bef80() {
    auto& entry = *reinterpret_cast<volatile LoadingEntry*>(
        server_zero_state_00760000 + (0x00ee00b4u - 0x00760000u));
    register_loading(entry, session_loading_name_00751fc4, create_background_session_005bef50);
}
}
