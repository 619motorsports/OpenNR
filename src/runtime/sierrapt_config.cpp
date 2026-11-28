#include <winsock2.h>

#include "sierrapt_config.h"
#include "sierrapt_patch_file.h"
#include "sierra_transport_status.h"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <clocale>
#include <cstdarg>
#include <commctrl.h>
#include <commdlg.h>
#include <cstdio>
#include <cstring>
#include <io.h>
#include <mbstring.h>
#include <new>
#include <type_traits>
#include <utility>
#include <winspool.h>

extern "C" IMAGE_DOS_HEADER __ImageBase;

extern "C" int __cdecl SP_MessageBox(HWND owner, const char* text, const char* caption, UINT type);

// These names also identify the pointers in C++ exception records.
class CObject {
public:
    const void* methods;
};
class CException : public CObject {
public:
    int autoDelete;
};
class CSimpleException : public CException {
public:
    DWORD reserved;
    BOOL loaded, available;
    char message[0x80];
    UINT resource;
};
class CResourceException : public CSimpleException {};
class CUserException : public CSimpleException {};
class CMemoryException : public CSimpleException {};
class CNotSupportedException : public CSimpleException {};
static_assert(sizeof(CSimpleException) == 0x98);

namespace sierra_pt {

extern void* const framework_updater_vtable_10069b6c[39];
extern void* const framework_app_vtable_1006c120[39];
extern void* const framework_win_thread_vtable_1006c1e8[31];

// These prefixes also form the startup interface.
struct FrameworkThread {
    DWORD reserved[2];
    void* activeModule;
};
struct FrameworkModule {
    DWORD reserved;
    FrameworkApp* app;
};

struct FrameworkTlsSlot {
    using Factory = void* (__cdecl*)();

    DWORD index;
    void* __thiscall get_1005f242(Factory create);
};
void* __cdecl framework_create_module_thread_1005ec84();

void* __cdecl crt_allocate_1004bd78(std::uint32_t size);
void* __cdecl framework_allocate_1005c1eb(std::uint32_t size);
std::uint32_t __cdecl crt_heap_size_1004c7d4(void* memory);
void* __cdecl crt_expand_1004c819(void* memory, std::uint32_t size);
void __cdecl crt_free_1004be04(void* memory);
[[noreturn]] void __cdecl throw_framework_memory_exception_10057a85();
FrameworkThread* __cdecl framework_thread_1005f489();
void* __cdecl framework_module_thread_1005f6e6();
FrameworkModule* __cdecl framework_module_1005f6c0();
void __cdecl crt_lock_1004cefe(int);
void __cdecl crt_unlock_1004cf5f(int);
extern BYTE crt_multibyte_type_10083940[257];
extern int crt_multibyte_enabled_1008383c;
extern BYTE crt_multibyte_case_10083840[256];
extern UINT crt_multibyte_page_10083824;
extern LCID crt_multibyte_locale_10083a44;
int __cdecl crt_map_string_10050767(LCID, DWORD, const char*, int, char*, int, UINT, int);

void* framework_shared_object_10082f04;
void* framework_shared_object_10082f08;

namespace {

template<class T>
T load_framework_field(const void* object, std::size_t offset)
{
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

template<class T>
void store_framework_field(void* object, std::size_t offset, T value)
{
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof value);
}

template<class Method>
Method framework_method(void* object, std::size_t offset)
{
    return reinterpret_cast<Method>(
        load_framework_field<void* const*>(object, 0)[offset / sizeof(void*)]);
}

void release_framework_object(void* object, std::size_t slot)
{
    using Delete = void* (__thiscall*)(void*, unsigned);
    framework_method<Delete>(object, slot)(object, 1);
}

// 0x1005EDCF / 0x1005EDED. Framework records do not use the CRT heap.
template<class T>
T* allocate_framework_record()
{
    auto* memory = LocalAlloc(LPTR, sizeof(T));
    if (!memory) throw_framework_memory_exception_10057a85();
    return ::new (memory) T;
}

using FrameworkDelete = void* (__fastcall*)(void*, void*, unsigned);

void delete_framework_record(void* object)
{
    using Delete = void* (__thiscall*)(void*, unsigned);
    framework_method<Delete>(object, 0)(object, 1);
}

// 0x1006C270: the list owns the value array separately from this record.
void* __fastcall delete_tls_array_1005f0f3(void* object, void*, unsigned flags)
{
    if (flags & 1) LocalFree(object);
    return object;
}

FrameworkDelete const tlsArrayMethods_1006c270[]{delete_tls_array_1005f0f3};

struct FrameworkTlsArray {
    FrameworkDelete const* methods;
    FrameworkTlsArray* next;
    int count;
    void** values;
};

struct FrameworkTlsEntry {
    DWORD flags;
    HINSTANCE owner;
};

struct FrameworkTlsManager {
    DWORD key;
    int capacity;
    int nextSlot;
    int used;
    FrameworkTlsEntry* entries;
    FrameworkTlsArray* threads;
    DWORD linkOffset;
    CRITICAL_SECTION lock;

    int allocate_slot_1005ee9a();
    void free_slot_1005efac(int index);
    void set_1005f009(int index, void* value);
    void assign_owner_1005f10f(HINSTANCE owner);
    void delete_values_1005f150(FrameworkTlsArray* thread, HINSTANCE owner);
    void delete_thread_values_1005f1e9(HINSTANCE owner, BOOL allThreads);
    void destroy_1005ee43();

    FrameworkTlsArray* current() const
    {
        return static_cast<FrameworkTlsArray*>(TlsGetValue(key));
    }

    void* value_at(int index) const
    {
        const auto* thread = current();
        return thread && index < thread->count ? thread->values[index] : nullptr;
    }
};
static_assert(sizeof(FrameworkTlsArray) == 0x10 && offsetof(FrameworkTlsArray, next) == 4);
static_assert(sizeof(FrameworkTlsEntry) == 8);
static_assert(sizeof(FrameworkTlsManager) == 0x34 && offsetof(FrameworkTlsManager, lock) == 0x1c);

alignas(FrameworkTlsManager) std::byte tlsManagerStorage_10082f14[sizeof(FrameworkTlsManager)];
FrameworkTlsManager* tlsManager_10082f10;
DWORD tlsReferences_10082f0c;
volatile BYTE tlsExitStatus_10081318;
FrameworkTlsSlot threadStateSlot_10082f4c;

FrameworkTlsManager* construct_tls_manager_1005ee01()
{
    auto* manager = ::new (tlsManagerStorage_10082f14) FrameworkTlsManager{};
    manager->nextSlot = 1;
    manager->linkOffset = 4;
    manager->key = TlsAlloc();
    if (manager->key == TLS_OUT_OF_INDEXES) throw_framework_memory_exception_10057a85();
    InitializeCriticalSection(&manager->lock);
    return manager;
}

int FrameworkTlsManager::allocate_slot_1005ee9a()
{
    EnterCriticalSection(&lock);
    int slot = nextSlot;
    if (slot >= capacity || (entries[slot].flags & 1)) {
        for (slot = 1; slot < capacity && (entries[slot].flags & 1); ++slot) {}
        if (slot >= capacity) {
            constexpr UINT flags = GMEM_MOVEABLE | GMEM_DDESHARE;
            const int newCapacity = capacity + 0x20;
            HGLOBAL block;
            if (entries) {
                block = GlobalHandle(entries);
                GlobalUnlock(block);
                block = GlobalReAlloc(block, newCapacity * sizeof(*entries), flags);
            } else {
                block = GlobalAlloc(flags, newCapacity * sizeof(*entries));
            }
            if (!block) {
                GlobalLock(GlobalHandle(entries));
                LeaveCriticalSection(&lock);
                throw_framework_memory_exception_10057a85();
            }
            auto* const grown = static_cast<FrameworkTlsEntry*>(GlobalLock(block));
            std::memset(grown + capacity, 0, (newCapacity - capacity) * sizeof(*entries));
            entries = grown;
            capacity = newCapacity;
        }
    }
    if (slot >= used) used = slot + 1;
    entries[slot].flags |= 1;
    nextSlot = slot + 1;
    LeaveCriticalSection(&lock);
    return slot;
}

void FrameworkTlsManager::free_slot_1005efac(int index)
{
    EnterCriticalSection(&lock);
    for (auto* thread = threads; thread; thread = thread->next) {
        if (index >= thread->count) continue;
        if (auto* value = thread->values[index]) delete_framework_record(value);
        thread->values[index] = nullptr;
    }
    entries[index].flags &= ~1u;
    LeaveCriticalSection(&lock);
}

void FrameworkTlsManager::set_1005f009(int index, void* value)
{
    auto* thread = current();
    if (!thread) {
        thread = allocate_framework_record<FrameworkTlsArray>();
        thread->methods = tlsArrayMethods_1006c270;
        EnterCriticalSection(&lock);
        thread->next = threads;
        threads = thread;
        LeaveCriticalSection(&lock);
    } else if (index < thread->count || !value) {
        thread->values[index] = value;
        return;
    }

    const auto bytes = used * sizeof(*thread->values);
    thread->values = static_cast<void**>(thread->values
        ? LocalReAlloc(thread->values, bytes, LMEM_MOVEABLE)
        : LocalAlloc(LMEM_FIXED, bytes));
    if (!thread->values) throw_framework_memory_exception_10057a85();
    std::memset(thread->values + thread->count, 0, (used - thread->count) * sizeof(*thread->values));
    thread->count = used;
    TlsSetValue(key, thread);
    thread->values[index] = value;
}

void FrameworkTlsManager::assign_owner_1005f10f(HINSTANCE owner)
{
    EnterCriticalSection(&lock);
    for (int i = 1; i < used; ++i) {
        auto& entry = entries[i];
        if (!entry.owner && (entry.flags & 1)) entry.owner = owner;
    }
    LeaveCriticalSection(&lock);
}

void FrameworkTlsManager::delete_values_1005f150(FrameworkTlsArray* thread, HINSTANCE owner)
{
    bool empty = true;
    for (int i = 1; i < thread->count; ++i) {
        if (owner && entries[i].owner != owner) {
            if (thread->values[i]) empty = false;
        } else {
            if (auto* value = thread->values[i]) delete_framework_record(value);
            thread->values[i] = nullptr;
        }
    }
    if (!empty) return;

    EnterCriticalSection(&lock);
    auto** link = &threads;
    while (*link && *link != thread) link = &(*link)->next;
    if (*link) *link = thread->next;
    LeaveCriticalSection(&lock);
    LocalFree(thread->values);
    delete_framework_record(thread);
    // The native routine clears the calling thread's TLS cell even on the all-thread route.
    TlsSetValue(key, nullptr);
}

void FrameworkTlsManager::delete_thread_values_1005f1e9(HINSTANCE owner, BOOL allThreads)
{
    EnterCriticalSection(&lock);
    if (allThreads) {
        for (auto* thread = threads; thread;) {
            auto* const next = thread->next;
            delete_values_1005f150(thread, owner);
            thread = next;
        }
    } else if (auto* thread = current()) {
        delete_values_1005f150(thread, owner);
    }
    LeaveCriticalSection(&lock);
}

void FrameworkTlsManager::destroy_1005ee43()
{
    if (key != TLS_OUT_OF_INDEXES) TlsFree(key);
    for (auto* thread = threads; thread;) {
        auto* const next = thread->next;
        delete_values_1005f150(thread, nullptr);
        thread = next;
    }
    if (entries) {
        const auto block = GlobalHandle(entries);
        GlobalUnlock(block);
        GlobalFree(block);
    }
    DeleteCriticalSection(&lock);
}

// 0x1005F2B9 reads an existing slot without allocating a key, index, or value.
void* existing_tls_value(const FrameworkTlsSlot& slot)
{
    if (!slot.index || !tlsManager_10082f10) return nullptr;
    return tlsManager_10082f10->value_at(slot.index);
}

// 0x1005F2E6 clears the index even after the manager has shut down.
void destroy_tls_slot(FrameworkTlsSlot& slot)
{
    if (slot.index && tlsManager_10082f10) tlsManager_10082f10->free_slot_1005efac(slot.index);
    slot.index = 0;
}

DWORD frameworkLockReady_10082f50[17];
CRITICAL_SECTION frameworkLockGuard_10082f98;
CRITICAL_SECTION frameworkLocks_10082fb0[17];
DWORD frameworkLocksDisabled_10083148;
DWORD frameworkLocksStarted_1008314c;

// 0x1005F950 skips framework locks on pre-4 Win32s.
void initialize_module_locks()
{
    if (frameworkLocksStarted_1008314c) return;
    frameworkLocksStarted_1008314c = 1;
#pragma warning(suppress: 4996)
    const DWORD version = GetVersion();
    frameworkLocksDisabled_10083148 = (version & 0x80000000u) && LOBYTE(version) < 4;
    if (!frameworkLocksDisabled_10083148) InitializeCriticalSection(&frameworkLockGuard_10082f98);
}

void destroy_module_locks_1005f995()
{
    if (!frameworkLocksStarted_1008314c) return;
    --frameworkLocksStarted_1008314c;
    if (frameworkLocksDisabled_10083148) return;
    DeleteCriticalSection(&frameworkLockGuard_10082f98);
    for (unsigned i = 0; i < 17; ++i) {
        if (!frameworkLockReady_10082f50[i]) continue;
        DeleteCriticalSection(&frameworkLocks_10082fb0[i]);
        --frameworkLockReady_10082f50[i];
    }
}

} // namespace

void WINAPI enter_framework_lock_1005f9e3(int index)
{
    initialize_module_locks();
    if (frameworkLocksDisabled_10083148) return;
    auto& ready = frameworkLockReady_10082f50[index];
    auto& lock = frameworkLocks_10082fb0[index];
    if (!ready) {
        EnterCriticalSection(&frameworkLockGuard_10082f98);
        if (!ready) {
            InitializeCriticalSection(&lock);
            ++ready;
        }
        LeaveCriticalSection(&frameworkLockGuard_10082f98);
    }
    EnterCriticalSection(&lock);
}

void WINAPI leave_framework_lock_1005fa53(int index)
{
    if (!frameworkLocksDisabled_10083148) LeaveCriticalSection(&frameworkLocks_10082fb0[index]);
}

namespace {

struct FrameworkThreadStorage {
    FrameworkThread prefix;
    std::byte beforeLastSentMessage[0x34 - sizeof(FrameworkThread)];
    MSG lastSentMessage;
    std::byte rest[0x118 - 0x34 - sizeof(MSG)];
};
struct FrameworkModuleStorage {
    FrameworkModule prefix;
    std::byte rest[0x1070 - sizeof(FrameworkModule)];
    FrameworkTlsSlot threadSlot;
};
struct alignas(void*) FrameworkModuleThreadStorage {
    std::byte fields[0x3c];
};
static_assert(sizeof(FrameworkThreadStorage) == 0x118);
static_assert(sizeof(MSG) == 0x1c && offsetof(FrameworkThreadStorage, lastSentMessage) == 0x34);
static_assert(sizeof(FrameworkModuleThreadStorage) == 0x3c);
static_assert(sizeof(FrameworkModuleStorage) == 0x1074);
static_assert(offsetof(FrameworkModuleStorage, threadSlot) == 0x1070);

std::atomic<FrameworkModule*> defaultModule_10082f48{nullptr};

void* __fastcall delete_thread_state_1005f3fa(void* object, void*, unsigned flags);
void* __fastcall delete_base_module_1005f522(void* object, void*, unsigned flags);
void* __fastcall delete_module_thread_1005f5d1(void* object, void*, unsigned flags);
void* __fastcall delete_default_module_1005f75a(void* object, void*, unsigned flags);

FrameworkDelete const threadStateMethods_1006c280[]{delete_thread_state_1005f3fa};
FrameworkDelete const baseModuleMethods_1006c288[]{delete_base_module_1005f522};
FrameworkDelete const moduleThreadMethods_1006c290[]{delete_module_thread_1005f5d1};
FrameworkDelete const defaultModuleMethods_1006c298[]{delete_default_module_1005f75a};

// 0x1005F415 and the current-thread branch of 0x1005C568 share this cleanup.
bool release_thread_state_object(void* thread)
{
    if (auto* object = load_framework_field<void*>(thread, 0xcc)) {
        using Close = void (__thiscall*)(void*);
        framework_method<Close>(object, 0x58)(object);
        if ((object = load_framework_field<void*>(thread, 0xcc))) release_framework_object(object, 4);
        return true;
    }
    return false;
}

void* __fastcall delete_thread_state_1005f3fa(void* object, void*, unsigned flags)
{
    store_framework_field(object, 0, threadStateMethods_1006c280 + 0);
    release_thread_state_object(object);
    if (auto cursor = load_framework_field<HCURSOR>(object, 0x30)) DestroyCursor(cursor);
    if (auto cursor = load_framework_field<HCURSOR>(object, 0x2c)) DestroyCursor(cursor);
    if (auto* memory = load_framework_field<void*>(object, 0x0c)) crt_free_1004be04(memory);
    if (flags & 1) LocalFree(object);
    return object;
}

// 0x1005E4B4 / 0x1005F3E3. Offsets +04 and +08 are distinct state.
void* __cdecl create_framework_thread_1005e4b4()
{
    auto* const record = allocate_framework_record<FrameworkThreadStorage>();
    store_framework_field(record, 0, threadStateMethods_1006c280 + 0);
    store_framework_field(record, 0xd4, DWORD{0xffffffff});
    store_framework_field(record, 0x104, DWORD{0xffffffff});
    return &record->prefix;
}

void destroy_base_module_1005f53d(void* object)
{
    store_framework_field(object, 0, baseModuleMethods_1006c288 + 0);
    auto& slot = static_cast<FrameworkModuleStorage*>(object)->threadSlot;
    try {
        if (auto* owned = load_framework_field<void*>(object, 0x1044)) delete_framework_record(owned);
        if (auto* owned = load_framework_field<void*>(object, 0x106c)) {
            using Remove = void (__thiscall*)(void*, void*);
            framework_method<Remove>(owned, 0x0c)(owned, static_cast<std::byte*>(object) + 0x1048);
            if ((owned = load_framework_field<void*>(object, 0x106c))) release_framework_object(owned, 4);
        }
    } catch (...) {
        destroy_tls_slot(slot);
        throw;
    }
    destroy_tls_slot(slot);
}

void* __fastcall delete_base_module_1005f522(void* object, void*, unsigned flags)
{
    destroy_base_module_1005f53d(object);
    if (flags & 1) LocalFree(object);
    return object;
}

void* __fastcall delete_default_module_1005f75a(void* object, void*, unsigned flags)
{
    return delete_base_module_1005f522(object, nullptr, flags);
}

FrameworkModule* construct_base_module_1005f4bf(FrameworkModuleStorage* record, BYTE dll)
{
    store_framework_field(record, 0, baseModuleMethods_1006c288 + 0);
    store_framework_field(record, 0x14, dll);
    store_framework_field(record, 0x20, DWORD{0x14});
    store_framework_field(record, 0x28, DWORD{0x1c});
    store_framework_field(record, 0x30, DWORD{1});
    store_framework_field(record, 0x1040, DWORD{0x18});
    store_framework_field(record, 0x104c, DWORD{0xffffffff});
    return &record->prefix;
}

FrameworkModule* create_default_module_1005f732()
{
    auto* const record = allocate_framework_record<FrameworkModuleStorage>();
    auto* const module = construct_base_module_1005f4bf(record, 1);
    store_framework_field(module, 0, defaultModuleMethods_1006c298 + 0);
    return module;
}

// 0x1005F304 checks the process cell again under framework lock 0x10.
template<class T>
T* get_process_cell_1005f304(std::atomic<T*>& cell, T* (__cdecl* create)()) {
    auto* value = cell.load(std::memory_order_acquire);
    if (!value) {
        enter_framework_lock_1005f9e3(0x10);
        try {
            value = cell.load(std::memory_order_relaxed);
            if (!value) {
                value = create();
                cell.store(value, std::memory_order_release);
            }
        } catch (...) {
            leave_framework_lock_1005fa53(0x10);
            throw;
        }
        leave_framework_lock_1005fa53(0x10);
    }
    return value;
}

int __cdecl module_thread_memory_handler_1005c1d1(std::size_t)
{
    throw_framework_memory_exception_10057a85();
}

// 10057D00 prepends a CRT block with a single pointer before its entries.
std::byte* allocate_framework_block_10057d00(void*& blocks, std::uint32_t count, std::uint32_t stride)
{
    auto* const block = static_cast<std::byte*>(framework_allocate_1005c1eb(sizeof(void*) + count * stride));
    store_framework_field(block, 0, blocks);
    blocks = block;
    return block;
}

// 0x10057D20. Pointer maps and lists share the same CRT block chain.
void free_framework_blocks(void* block)
{
    while (block) {
        auto* const next = load_framework_field<void*>(block, 0);
        crt_free_1004be04(block);
        block = next;
    }
}

struct FrameworkMapEntry {
    FrameworkMapEntry* next;
    void* key;
    void* value;
};

struct FrameworkPointerMap {
    const void* methods;
    FrameworkMapEntry** buckets;
    DWORD bucketCount;
    int count;
    FrameworkMapEntry* freeEntries;
    void* blocks;
    int entriesPerBlock;
};

struct FrameworkHandleMap {
    FrameworkDelete const* methods;
    FrameworkPointerMap permanent;
    FrameworkPointerMap temporary;
    const void* runtimeClass;
    std::size_t handleOffset;
    int handleCount;
};

static_assert(sizeof(FrameworkMapEntry) == 0x0c && sizeof(FrameworkPointerMap) == 0x1c);
static_assert(sizeof(FrameworkHandleMap) == 0x48);
static_assert(offsetof(FrameworkHandleMap, permanent) == 0x04);
static_assert(offsetof(FrameworkHandleMap, temporary) == 0x20);
static_assert(offsetof(FrameworkHandleMap, handleOffset) == 0x40);

// 0x10057F6F. The first cursor is -1. A null next cursor ends the walk.
void* next_framework_map_value(const FrameworkPointerMap& map, FrameworkMapEntry*& position)
{
    auto* entry = position;
    if (entry == reinterpret_cast<FrameworkMapEntry*>(UINTPTR_MAX)) {
        for (DWORD i = 0; i < map.bucketCount; ++i) {
            entry = map.buckets[i];
            if (entry) break;
        }
    }
    position = entry->next;
    if (!position) {
        const auto bucket = (reinterpret_cast<std::uintptr_t>(entry->key) >> 4) % map.bucketCount;
        for (auto i = bucket + 1; i < map.bucketCount; ++i) {
            position = map.buckets[i];
            if (position) break;
        }
    }
    return entry->value;
}

// 0x10057DBE retains the bucket count and block size for the next use.
void remove_all_framework_map_entries(FrameworkPointerMap& map)
{
    if (map.buckets) {
        crt_free_1004be04(map.buckets);
        map.buckets = nullptr;
    }
    map.count = 0;
    map.freeEntries = nullptr;
    free_framework_blocks(map.blocks);
    map.blocks = nullptr;
}

} // namespace

void __fastcall clear_framework_temporary_map_1005cd34(void* object)
{
    auto* const map = static_cast<FrameworkHandleMap*>(object);
    if (!map) return;
    if (map->temporary.count) {
        auto* position = reinterpret_cast<FrameworkMapEntry*>(UINTPTR_MAX);
        do {
            auto* const wrapper = next_framework_map_value(map->temporary, position);
            auto* const handles = static_cast<std::byte*>(wrapper) + map->handleOffset;
            store_framework_field(handles, 0, static_cast<void*>(nullptr));
            if (map->handleCount == 2) store_framework_field(handles, 4, static_cast<void*>(nullptr));
            if (wrapper) release_framework_object(wrapper, 4);
        } while (position);
    }
    remove_all_framework_map_entries(map->temporary);
}

namespace {

struct FrameworkMapRuntimeClass {
    const char* name;
    int size;
    unsigned schema;
    void* (__cdecl* create)();
    const FrameworkMapRuntimeClass* base;
    FrameworkMapRuntimeClass* next;
};
static_assert(sizeof(FrameworkMapRuntimeClass) == 0x18);

const FrameworkMapRuntimeClass objectClass_1006c2b0{"CObject", 4, 0xffff, nullptr, nullptr, nullptr};
const FrameworkMapRuntimeClass pointerMapClass_1006c3a0{
    "CMapPtrToPtr", sizeof(FrameworkPointerMap), 0xffff, nullptr, &objectClass_1006c2b0, nullptr
};

const FrameworkMapRuntimeClass* __fastcall pointer_map_runtime_class_1005fae4(void*)
{
    return &pointerMapClass_1006c3a0;
}

// The native base serialization slot returns without reading the archive.
void __fastcall serialize_pointer_map_10001370(void*, void*, void*) {}

struct FrameworkPointerMapMethods {
    decltype(&pointer_map_runtime_class_1005fae4) runtimeClass;
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
};

void* __fastcall delete_pointer_map_10057d5d(void* object, void*, unsigned flags);
const FrameworkPointerMapMethods pointerMapMethods_1006c3cc{
    pointer_map_runtime_class_1005fae4, delete_pointer_map_10057d5d, serialize_pointer_map_10001370
};

void destroy_pointer_map_10057de9(FrameworkPointerMap& map)
{
    map.methods = &pointerMapMethods_1006c3cc;
    remove_all_framework_map_entries(map);
}

void* __fastcall delete_pointer_map_10057d5d(void* object, void*, unsigned flags)
{
    destroy_pointer_map_10057de9(*static_cast<FrameworkPointerMap*>(object));
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

void* __fastcall delete_handle_map_10048d60(void* object, void*, unsigned flags);
FrameworkDelete const handleMapMethods_1006c278[]{delete_handle_map_10048d60};

struct DestroyPointerMap {
    FrameworkPointerMap& map;
    ~DestroyPointerMap() noexcept(false) { destroy_pointer_map_10057de9(map); }
};

void* __fastcall delete_handle_map_10048d60(void* object, void*, unsigned flags)
{
    auto& map = *static_cast<FrameworkHandleMap*>(object);
    map.methods = handleMapMethods_1006c278;
    {
        const DestroyPointerMap destroyPermanent{map.permanent};
        const DestroyPointerMap destroyTemporary{map.temporary};
        clear_framework_temporary_map_1005cd34(object);
    }
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

} // namespace

// 0x1005CC10 builds both maps without allocating bucket tables.
void* __fastcall construct_framework_handle_map_1005cc10(
    void* storage, void*, const void* runtimeClass, std::size_t handleOffset, int handleCount)
{
    return ::new (storage) FrameworkHandleMap{
        handleMapMethods_1006c278,
        {&pointerMapMethods_1006c3cc, nullptr, 17, 0, nullptr, nullptr, 10},
        {&pointerMapMethods_1006c3cc, nullptr, 7, 0, nullptr, nullptr, 4},
        runtimeClass, handleOffset, handleCount
    };
}

// 0x1005DD20 gives the allocating code room by shrinking or dropping the reserve.
int __cdecl shrink_framework_reserve_1005dd20(std::uint32_t requested)
{
    auto* const thread = framework_thread_1005f489();
    auto* const buffer = thread ? load_framework_field<void*>(thread, 0x0c) : nullptr;
    if (!buffer) throw_framework_memory_exception_10057a85();
    const auto size = crt_heap_size_1004c7d4(buffer);
    const auto needed = requested + 4u;
    if (size <= needed) {
        crt_free_1004be04(load_framework_field<void*>(thread, 0x0c));
        store_framework_field(thread, 0x0c, static_cast<void*>(nullptr));
    } else {
        crt_expand_1004c819(load_framework_field<void*>(thread, 0x0c), size - needed);
    }
    return 1;
}

namespace {

using FrameworkAllocationHandler = int (__cdecl*)(std::uint32_t);
FrameworkAllocationHandler frameworkAllocationHandler_1007e304 = module_thread_memory_handler_1005c1d1;

} // namespace

FrameworkAllocationHandler WINAPI set_framework_allocation_handler_1005c1d9(FrameworkAllocationHandler handler)
{
    return std::exchange(frameworkAllocationHandler_1007e304, handler);
}

void* __cdecl framework_allocate_1005c1eb(std::uint32_t size)
{
    do {
        if (auto* const memory = crt_allocate_1004bd78(size)) return memory;
        const auto handler = frameworkAllocationHandler_1007e304;
        if (!handler || !handler(size)) return nullptr;
    } while (true);
}

struct FrameworkFixedPool {
    std::uint32_t stride;
    std::uint32_t count;
    void* blocks;
    void* first_free;
    CRITICAL_SECTION lock;

    FrameworkFixedPool* __thiscall initialize_10048e5e(std::uint32_t bytes, std::uint32_t entries);
    void __thiscall destroy_10048e86();
    void* __thiscall allocate_10048ec2();
    void __thiscall release_10048f51(void*);
};
static_assert(sizeof(FrameworkFixedPool) == 0x28 && offsetof(FrameworkFixedPool, lock) == 0x10);

FrameworkFixedPool* __thiscall FrameworkFixedPool::initialize_10048e5e(std::uint32_t bytes, std::uint32_t entries) {
    first_free = nullptr;
    blocks = nullptr;
    stride = bytes;
    count = entries;
    InitializeCriticalSection(&lock);
    return this;
}

void __thiscall FrameworkFixedPool::destroy_10048e86() {
    EnterCriticalSection(&lock);
    free_framework_blocks(blocks);
    blocks = nullptr;
    first_free = nullptr;
    LeaveCriticalSection(&lock);
    DeleteCriticalSection(&lock);
}

void* __thiscall FrameworkFixedPool::allocate_10048ec2() {
    EnterCriticalSection(&lock);
    if (!first_free) {
        std::byte* block;
        try {
            block = allocate_framework_block_10057d00(blocks, count, stride);
        } catch (...) {
            LeaveCriticalSection(&lock);
            throw;
        }
        for (auto i = count; i != 0; --i) {
            auto* const entry = block + 4 + (i - 1) * stride;
            store_framework_field(entry, 0, first_free);
            first_free = entry;
        }
    }
    auto* const entry = first_free;
    first_free = load_framework_field<void*>(entry, 0);
    LeaveCriticalSection(&lock);
    return entry;
}

void __thiscall FrameworkFixedPool::release_10048f51(void* entry) {
    if (!entry) return;
    EnterCriticalSection(&lock);
    store_framework_field(entry, 0, first_free);
    first_free = entry;
    LeaveCriticalSection(&lock);
}

FrameworkFixedPool window_handle_pool_10082b28;
FrameworkFixedPool cstring_pool_64_10082ce8;
FrameworkFixedPool cstring_pool_128_10082cc0;
FrameworkFixedPool cstring_pool_256_10082c98;
FrameworkFixedPool cstring_pool_512_10082c70;
FrameworkFixedPool framework_pool_10082e78;
FrameworkFixedPool framework_pool_10082e50;
FrameworkFixedPool framework_pool_10082ea8;
FrameworkFixedPool framework_pool_10082ed8;
volatile BYTE pool_guard_10081320, pool_guard_10082d18, pool_guard_10082ea0, pool_guard_10082ed0;

namespace {
template<FrameworkFixedPool& Pool, volatile BYTE* Guard, BYTE Bit>
void __cdecl destroy_fixed_pool() {
    if constexpr (Guard != nullptr) {
        const auto flags = *Guard;
        if (flags & Bit) return;
        *Guard = flags | Bit;
    }
    Pool.destroy_10048e86();
}

template<FrameworkFixedPool& Pool, volatile BYTE* Guard = nullptr, BYTE Bit = 0>
void initialize_fixed_pool(std::uint32_t stride) {
    Pool.initialize_10048e5e(stride, 0x40);
    crt_atexit_10049414(destroy_fixed_pool<Pool, Guard, Bit>);
}

struct CStringData {
    LONG references;
    std::int32_t length;
    std::int32_t capacity;
};
static_assert(sizeof(CStringData) == 0xc);

CStringData& cstring_header(char* text)
{
    return *(reinterpret_cast<CStringData*>(text) - 1);
}
}

void __cdecl initialize_handle_pool_1005e474() { initialize_fixed_pool<window_handle_pool_10082b28, &pool_guard_10081320, 1>(0x3c); }
void __cdecl initialize_cstring_pool_1005bab4() { initialize_fixed_pool<cstring_pool_64_10082ce8>(0x50); }
void __cdecl initialize_cstring_pool_1005bae3() { initialize_fixed_pool<cstring_pool_128_10082cc0>(0x90); }
void __cdecl initialize_cstring_pool_1005bb15() { initialize_fixed_pool<cstring_pool_256_10082c98>(0x110); }
void __cdecl initialize_cstring_pool_1005bb47() { initialize_fixed_pool<cstring_pool_512_10082c70>(0x210); }
void __cdecl initialize_framework_pool_1005e7bc() { initialize_fixed_pool<framework_pool_10082e78, &pool_guard_10082d18, 1>(0x10); }
void __cdecl initialize_framework_pool_1005e7fc() { initialize_fixed_pool<framework_pool_10082e50, &pool_guard_10082d18, 2>(8); }
void __cdecl initialize_framework_pool_1005e842() { initialize_fixed_pool<framework_pool_10082ea8, &pool_guard_10082ea0, 1>(8); }
void __cdecl initialize_framework_pool_1005e90d() { initialize_fixed_pool<framework_pool_10082ed8, &pool_guard_10082ed0, 1>(8); }

struct EmptyCString {
    CStringData header;
    char data[4];
} empty_cstring_1007e2f4{{-1, 0, 0}, {}};
char* empty_cstring_chars_1007e2ec = empty_cstring_1007e2f4.data;
CStringData* empty_cstring_data_1007e2f0 = &empty_cstring_1007e2f4.header;

namespace {
struct StringPool {
    FrameworkFixedPool* pool;
    std::int32_t capacity;
};
const StringPool cstring_pools[]{
    {&cstring_pool_64_10082ce8, 64},
    {&cstring_pool_128_10082cc0, 128},
    {&cstring_pool_256_10082c98, 256},
    {&cstring_pool_512_10082c70, 512}
};

// 1005BB79 allocates ANSI text and leaves room for its terminator.
void allocate_cstring_1005bb79(char*& text, int length) {
    if (!length) {
        text = empty_cstring_chars_1007e2ec;
        return;
    }
    FrameworkFixedPool* pool = nullptr;
    auto capacity = length;
    for (const auto& size_class : cstring_pools) {
        if (length > size_class.capacity) continue;
        pool = size_class.pool;
        capacity = size_class.capacity;
        break;
    }
    auto* const header = static_cast<CStringData*>(pool ? pool->allocate_10048ec2() :
        framework_allocate_1005c1eb(static_cast<std::uint32_t>(length) + 0xd));
    header->capacity = capacity;
    header->references = 1;
    auto* const data = reinterpret_cast<char*>(header + 1);
    data[length] = '\0';
    header->length = length;
    text = data;
}
}

// The startup literals take the ordinary text path of 1005BD36.
void construct_framework_literal(char*& text, const char* literal) {
    text = empty_cstring_chars_1007e2ec;
    if (const auto length = lstrlenA(literal)) {
        allocate_cstring_1005bb79(text, length);
        std::memmove(text, literal, length);
    }
}

// 1005BD0C checks the shared empty header and does not clear the receiver.
void destroy_framework_string_1005bd0c(char* const volatile& text) {
    auto* header = reinterpret_cast<CStringData*>(text - sizeof(CStringData));
    if (header == empty_cstring_data_1007e2f0 || InterlockedDecrement(&header->references) > 0) return;
    header = reinterpret_cast<CStringData*>(text - sizeof(CStringData));
    for (const auto& size_class : cstring_pools) {
        if (header->capacity != size_class.capacity) continue;
        size_class.pool->release_10048f51(header);
        return;
    }
    crt_free_1004be04(header);
}

// SierraPt 1005C0B7..1005C14E. Keep the old text until the new buffer is ready.
namespace {
char* prepare_cstring_buffer(char*& text, int length)
{
    auto* const previous = text;
    const auto& header = cstring_header(previous);
    if (header.references > 1 || length > header.capacity) {
        const auto oldLength = header.length;
        allocate_cstring_1005bb79(text, length < oldLength ? oldLength : length);
        std::memmove(text, previous, static_cast<std::size_t>(oldLength) + 1);
        cstring_header(text).length = oldLength;
        destroy_framework_string_1005bd0c(previous);
    }
    cstring_header(text).length = length;
    text[length] = '\0';
    return text;
}

void finish_cstring_buffer(char*& text)
{
    if (cstring_header(text).references > 1) {
        auto* const shared = text;
        const auto length = cstring_header(shared).length;
        destroy_framework_string_1005bd0c(text);
        text = empty_cstring_chars_1007e2ec;
        allocate_cstring_1005bb79(text, length);
        std::memmove(text, shared, static_cast<std::size_t>(length) + 1);
    }
    const auto length = lstrlenA(text);
    cstring_header(text).length = length;
    text[length] = '\0';
}
}

namespace {

// 0x10057CDC removes a queued pointer, then frees the list's blocks when empty.
void* pop_framework_pointer(void* list)
{
    auto* head = load_framework_field<void*>(list, 4);
    auto* next = load_framework_field<void*>(head, 0);
    auto* value = load_framework_field<void*>(head, 8);
    store_framework_field(list, 4, next);
    store_framework_field(next ? next : list, next ? 4 : 8, static_cast<void*>(nullptr));
    store_framework_field(head, 0, load_framework_field<void*>(list, 0x10));
    auto count = load_framework_field<DWORD>(list, 0x0c) - 1;
    store_framework_field(list, 0x0c, count);
    store_framework_field(list, 0x10, head);
    if (!count) {
        std::memset(static_cast<std::byte*>(list) + 4, 0, 0x10);
        free_framework_blocks(load_framework_field<void*>(list, 0x14));
        store_framework_field(list, 0x14, static_cast<void*>(nullptr));
    }
    return value;
}

void* __fastcall delete_module_thread_1005f5d1(void* object, void*, unsigned flags)
{
    // 0x1005F5EC releases five owned maps before draining the pointer list.
    store_framework_field(object, 0, moduleThreadMethods_1006c290 + 0);
    for (std::size_t offset = 0x14; offset <= 0x24; offset += 4) {
        if (auto* owned = load_framework_field<void*>(object, offset)) delete_framework_record(owned);
    }
    while (auto* list = load_framework_field<void*>(object, 0x38)) {
        if (!load_framework_field<DWORD>(list, 0x0c)) break;
        crt_free_1004be04(pop_framework_pointer(list));
    }
    for (std::size_t offset = 0x30; offset <= 0x38; offset += 4) {
        if (auto* owned = load_framework_field<void*>(object, offset)) release_framework_object(owned, 4);
    }
    if (flags & 1) LocalFree(object);
    return object;
}

void* module_thread(FrameworkModule* module)
{
    auto* const storage = reinterpret_cast<FrameworkModuleStorage*>(module);
    return storage->threadSlot.get_1005f242(framework_create_module_thread_1005ec84);
}

// 0x1004C68B duplicates the name on the private CRT heap.
char* duplicate_app_name(const char* name)
{
    if (!name) return nullptr;
    auto* const copy = static_cast<char*>(crt_allocate_1004bd78(
        static_cast<std::uint32_t>(std::strlen(name) + 1)));
    if (copy) std::strcpy(copy, name);
    return copy;
}

// 0x1005DCEA uses the lock count, without a separate GlobalFlags error test.
void release_global_memory(HGLOBAL memory)
{
    for (auto count = GlobalFlags(memory) & GMEM_LOCKCOUNT; count; --count) {
        GlobalUnlock(memory);
    }
    GlobalFree(memory);
}

// 0x1005B5CE leaves the most-derived method table alone.
void* __fastcall construct_command_target_1005b5ce(void* object)
{
    store_framework_field(object, 0x04, DWORD{1});
    store_framework_field(object, 0x08, DWORD{0});
    store_framework_field(object, 0x0c, DWORD{0});
    store_framework_field(object, 0x10, DWORD{0});
    store_framework_field(object, 0x14, DWORD{1});
    store_framework_field(object, 0x18, DWORD{0});
    return object;
}

// 0x1005B5E8 passes the address of the embedded interface at +0x10.
void __fastcall destroy_command_target_1005b5e8(void* object)
{
    if (const auto* methods = load_framework_field<void* const*>(object, 0x10)) {
        using Release = void (__thiscall*)(void*);
        reinterpret_cast<Release>(methods[0x1c / sizeof(void*)])(
            static_cast<std::byte*>(object) + 0x10);
    }
}

// 0x1005ECD1 calls 0x1005B5CE, installs the CWinThread table, then calls 0x1005ED0E.
void construct_win_thread(FrameworkApp& app)
{
    construct_command_target_1005b5ce(&app);
    app.methods = framework_win_thread_vtable_1006c1e8;
    store_framework_field(&app, 0x4c, DWORD{0});
    store_framework_field(&app, 0x50, DWORD{0});
    try {
        store_framework_field(&app, 0x1c, DWORD{0});
        store_framework_field(&app, 0x20, DWORD{0});
        store_framework_field(&app, 0x28, DWORD{0});
        store_framework_field(&app, 0x2c, DWORD{0});
        auto* const message = ::new (app.frameworkStorage + (0x30 - sizeof app.methods)) MSG;
        message->message = WM_NULL;
        store_framework_field(&app, 0x64, DWORD{0});
        auto* const point = ::new (app.frameworkStorage + (0x5c - sizeof app.methods)) POINT;
        GetCursorPos(point);
        store_framework_field(&app, 0x58, DWORD{0});
        store_framework_field(&app, 0x54, DWORD{0});
        store_framework_field(&app, 0x24, DWORD{1});
    } catch (...) {
        destroy_command_target_1005b5e8(&app);
        throw;
    }
}

// 0x1005FE17 gets the current module again via 0x1005F6E6.
void destroy_win_thread(void* object)
{
    store_framework_field(object, 0, framework_win_thread_vtable_1006c1e8);
    try {
        if (const auto handle = load_framework_field<HANDLE>(object, 0x28)) CloseHandle(handle);
        auto* const thread = framework_module_thread_1005f6e6();
        if (load_framework_field<void*>(thread, 4) == object) {
            store_framework_field(thread, 4, static_cast<void*>(nullptr));
        }
    } catch (...) {
        destroy_command_target_1005b5e8(object);
        throw;
    }
    destroy_command_target_1005b5e8(object);
}

} // namespace

// 0x1005F242 assigns an index once, then looks up the calling thread's value.
void* __thiscall FrameworkTlsSlot::get_1005f242(Factory create)
{
    if (!index) {
        if (!tlsManager_10082f10) tlsManager_10082f10 = construct_tls_manager_1005ee01();
        index = tlsManager_10082f10->allocate_slot_1005ee9a();
    }
    if (auto* value = tlsManager_10082f10->value_at(index)) return value;
    auto* const value = create();
    tlsManager_10082f10->set_1005f009(index, value);
    return value;
}

// 0x1005EC84 / 0x1005F5B2 constructs the record used by the current module.
void* __cdecl framework_create_module_thread_1005ec84()
{
    auto* const record = allocate_framework_record<FrameworkModuleThreadStorage>();
    store_framework_field(record, 0, moduleThreadMethods_1006c290 + 0);
    store_framework_field(record, 0x0c, DWORD{0x54});
    store_framework_field(record, 0x28, &module_thread_memory_handler_1005c1d1);
    return record;
}

FrameworkThread* __cdecl framework_thread_1005f489()
{
    return static_cast<FrameworkThread*>(threadStateSlot_10082f4c.get_1005f242(
        create_framework_thread_1005e4b4));
}

FrameworkModule* __cdecl framework_module_1005f6c0()
{
    if (auto* module = load_framework_field<FrameworkModule*>(framework_thread_1005f489(), 4)) {
        return module;
    }
    return get_process_cell_1005f304(defaultModule_10082f48, create_default_module_1005f732);
}

void* __cdecl framework_module_thread_1005f6e6()
{
    return module_thread(framework_module_1005f6c0());
}

struct FrameworkWindowMethods;

struct FrameworkWindow {
    const FrameworkWindowMethods* methods;
    std::byte commandTarget[0x18];
    HWND hwnd;
    HWND owner;
    DWORD flags;
    WNDPROC superProc;
    int modalResult;
    DWORD field30;
    void* controlContainer;
    void* controlSite;
};
static_assert(sizeof(FrameworkWindow) == 0x3c);
static_assert(offsetof(FrameworkWindow, hwnd) == 0x1c);
static_assert(offsetof(FrameworkWindow, flags) == 0x24);
static_assert(offsetof(FrameworkWindow, superProc) == 0x28);
static_assert(offsetof(FrameworkWindow, modalResult) == 0x2c);
static_assert(offsetof(FrameworkWindow, controlContainer) == 0x34);
static_assert(offsetof(FrameworkWindow, controlSite) == 0x38);

FrameworkWindow insert_after_top_10082c10;
FrameworkWindow insert_after_bottom_10082bd0;
FrameworkWindow insert_after_topmost_10082b90;
FrameworkWindow insert_after_notopmost_10082b50;
volatile BYTE insert_after_exit_bits_10082c0c;
extern const char window_class_name_1006b774[] = "AfxWnd42s";

// CCmdTarget routing and CWnd creation.
BOOL __fastcall route_command_1005b71a(void*, void*, UINT, int, void*, void*);
const void* __fastcall window_message_map_10059afe(void*);
BOOL __fastcall create_window_ex_100592f2(
    void*, void*, DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, void*);
BOOL WINAPI register_framework_window_classes_1005b045(DWORD);
void __fastcall window_help_10059a1c(void*, void*, DWORD, UINT);
BOOL __fastcall window_command_1005a124(void*, void*, WPARAM, LPARAM);
BOOL __fastcall window_notify_1005a1b0(void*, void*, WPARAM, LPARAM, LRESULT*);
BOOL __fastcall dispatch_window_message_10059b88(void*, void*, UINT, WPARAM, LPARAM, LRESULT*);
BOOL __fastcall window_child_notify_1005a54a(void*, void*, UINT, WPARAM, LPARAM, LRESULT*);

// Static MFC maps store two pointers and have 0x18-byte entries on x86.
struct FrameworkMessageMap {
    const void* base;
    const void* entries;
};
struct FrameworkMessageEntryFields {
    UINT message, code, first, last;
    std::uintptr_t signature;
};
constexpr std::size_t frameworkMessageEntrySize = sizeof(FrameworkMessageEntryFields) + sizeof(void*);
static_assert(sizeof(FrameworkMessageMap) == 8);
static_assert(offsetof(FrameworkMessageEntryFields, signature) == 0x10);
static_assert(frameworkMessageEntrySize == 0x18);

// 10059B04..10059B44: dd5ef94bd2d0a196776d9058a1c71c449965f9d458fa6d17bcc111eb56030f95
const void* WINAPI find_message_entry_10059b04(const void* entries, UINT message, UINT code, UINT id)
{
    for (auto* entry = static_cast<const std::byte*>(entries);; entry += frameworkMessageEntrySize) {
        if (!load_framework_field<std::uintptr_t>(entry, offsetof(FrameworkMessageEntryFields, signature))) {
            return nullptr;
        }
        if (load_framework_field<UINT>(entry, offsetof(FrameworkMessageEntryFields, message)) == message
            && load_framework_field<UINT>(entry, offsetof(FrameworkMessageEntryFields, code)) == code
            && id >= load_framework_field<UINT>(entry, offsetof(FrameworkMessageEntryFields, first))
            && id <= load_framework_field<UINT>(entry, offsetof(FrameworkMessageEntryFields, last))) {
            return entry;
        }
    }
}

namespace {
struct OleCommandEntry {
    const GUID* group;
    UINT command;
    UINT mappedId;
};
struct OleCommandMap {
    const OleCommandMap* base;
    const OleCommandEntry* entries;
};

template<class R, class... Args>
R invoke_command_handler(std::uintptr_t handler, void* target, Args... args)
{
    return reinterpret_cast<R (__thiscall*)(void*, Args...)>(handler)(target, args...);
}

// 1005B613..1005B71A. The entry signature determines the stack arguments.
BOOL dispatch_command_entry_1005b613(void* target, UINT id, const void* entry, void* extra, void* info)
{
    const auto handler = load_framework_field<std::uintptr_t>(entry, sizeof(FrameworkMessageEntryFields));
    if (info) {
        store_framework_field(info, 0, target);
        store_framework_field(info, 4, handler);
        return TRUE;
    }

    const auto signature = load_framework_field<std::uintptr_t>(entry, offsetof(FrameworkMessageEntryFields, signature));
    switch (signature) {
    case 0x02: return invoke_command_handler<BOOL>(handler, target, id);
    case 0x0c: invoke_command_handler<void>(handler, target); return TRUE;
    case 0x0d: invoke_command_handler<void>(handler, target, id); return TRUE;
    case 0x23: return invoke_command_handler<BOOL>(handler, target);
    case 0x26:
    case 0x27: {
        auto* const header = load_framework_field<NMHDR*>(extra, 4);
        auto* const result = load_framework_field<LRESULT*>(extra, 0);
        if (signature == 0x27)
            return invoke_command_handler<BOOL>(handler, target, header, result);
        invoke_command_handler<void>(handler, target, header, result);
        return TRUE;
    }
    case 0x28:
    case 0x29: {
        auto* const header = load_framework_field<NMHDR*>(extra, 4);
        auto* const result = load_framework_field<LRESULT*>(extra, 0);
        if (signature == 0x29)
            return invoke_command_handler<BOOL>(handler, target, id, header, result);
        invoke_command_handler<void>(handler, target, id, header, result);
        return TRUE;
    }
    case 0x2c:
    case 0x2d: {
        if (signature == 0x2d)
            invoke_command_handler<void>(handler, target, extra, id);
        else
            invoke_command_handler<void>(handler, target, extra);
        const auto handled = !load_framework_field<BOOL>(extra, 0x1c);
        store_framework_field(extra, 0x1c, FALSE);
        return handled;
    }
    case 0x2e: invoke_command_handler<void>(handler, target, extra); return TRUE;
    case 0x2f: return invoke_command_handler<BOOL>(handler, target, extra);
    default: return FALSE;
    }
}
} // namespace

// 1005B71A..1005B829. Event and OLE commands bypass the window message map.
BOOL __fastcall route_command_1005b71a(void* target, void*, UINT id, int notification, void* extra, void* info)
{
    if (notification == -2) {
        auto* const manager = load_framework_field<void*>(framework_module_1005f6c0(), 0x1038);
        using Route = BOOL (__thiscall*)(void*, void*, UINT, void*, void*);
        return framework_method<Route>(manager, 4)(manager, target, id, extra, info);
    }
    if (notification == -3) {
        const auto* const group = load_framework_field<const GUID*>(extra, 0x30);
        using GetMap = const OleCommandMap* (__thiscall*)(void*);
        for (auto* map = framework_method<GetMap>(target, 0x2c)(target); map; map = map->base) {
            for (auto* row = map->entries; row->command && row->mappedId; ++row) {
                if (row->command != id || (group
                    ? !row->group || std::memcmp(group, row->group, sizeof(GUID)) != 0
                    : row->group != nullptr)) continue;
                store_framework_field(extra, 4, row->mappedId);
                return TRUE;
            }
        }
        return FALSE;
    }

    const auto code = notification == -1 ? UINT(-1) : LOWORD(notification);
    const auto message = notification == -1 || !HIWORD(notification) ? WM_COMMAND : HIWORD(notification);
    using GetMap = const FrameworkMessageMap* (__thiscall*)(void*);
    for (auto* map = framework_method<GetMap>(target, 0x28)(target);
         map; map = static_cast<const FrameworkMessageMap*>(map->base)) {
        if (const auto* entry = find_message_entry_10059b04(map->entries, message, code, id)) {
            return dispatch_command_entry_1005b613(target, id, entry, extra, info);
        }
    }
    return FALSE;
}

namespace {

struct WindowMessageCacheSlot {
    UINT message;
    const void* entry;
    const void* map;
};
constexpr std::size_t windowMessageCacheSize = 512;
constexpr int windowMessageCacheLock = 7;
// The native table occupies the zero-filled range 10081328..10082B28.
WindowMessageCacheSlot window_message_cache_10081328[windowMessageCacheSize];
static_assert(sizeof(window_message_cache_10081328) == 0x1800);

} // namespace

// Lookup block 10059C23..10059D31: 340b88d71fb6e466b8ac815a396819070c3adec07b08e29cb348da7a9f8a3ef8
const void* lookup_window_message_entry_10059c23(void* window, UINT message)
{
    using GetMap = const void* (__thiscall*)(void*);
    const auto* const start = framework_method<GetMap>(window, 0x28)(window);
    const auto bucket = (reinterpret_cast<std::uintptr_t>(start) ^ message) & (windowMessageCacheSize - 1);
    enter_framework_lock_1005f9e3(windowMessageCacheLock);
    auto& slot = window_message_cache_10081328[bucket];
    if (slot.message == message && slot.map == start) {
        const auto* const entry = slot.entry;
        leave_framework_lock_1005fa53(windowMessageCacheLock);
        return entry;
    }

    slot.message = message;
    slot.map = start;
    constexpr UINT registeredMessageBase = 0xc000;
    const void* match = nullptr;
    for (auto* map = start; map;
         map = load_framework_field<const void*>(map, offsetof(FrameworkMessageMap, base))) {
        const auto* const entries = load_framework_field<const void*>(map, offsetof(FrameworkMessageMap, entries));
        if (message < registeredMessageBase) {
            match = find_message_entry_10059b04(entries, message, 0, 0);
        } else {
            // Registered entries store the address of the live message ID in the signature field.
            auto* candidate = find_message_entry_10059b04(entries, registeredMessageBase, 0, 0);
            while (candidate) {
                const auto* const id = load_framework_field<const UINT*>(
                    candidate, offsetof(FrameworkMessageEntryFields, signature));
                if (*id == message) {
                    match = candidate;
                    break;
                }
                candidate = find_message_entry_10059b04(
                    static_cast<const std::byte*>(candidate) + frameworkMessageEntrySize, registeredMessageBase, 0, 0);
            }
        }
        if (match) break;
    }
    slot.entry = match; // Null entries cache misses too.
    leave_framework_lock_1005fa53(windowMessageCacheLock);
    return match;
}

namespace {
// SierraPt 1005A5A5..1005A68D. Reflect only the messages in the CWnd base.
BOOL reflect_window_message(void* window, UINT message, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    constexpr UINT reflected = 0xbc00;
    constexpr UINT legacyControlColor = 0x19;
    switch (message) {
    case WM_NOTIFY: {
        struct Notify { LRESULT* result; NMHDR* header; };
        Notify notify{result, reinterpret_cast<NMHDR*>(lparam)};
        const auto code = static_cast<int>((reflected + WM_NOTIFY) << 16 | LOWORD(notify.header->code));
        return route_command_1005b71a(window, nullptr, 0, code, &notify, nullptr);
    }
    case WM_COMMAND: {
        const auto code = static_cast<int>((reflected + WM_COMMAND) << 16 | HIWORD(wparam));
        if (!route_command_1005b71a(window, nullptr, 0, code, nullptr, nullptr)) return FALSE;
        if (result) *result = TRUE;
        return TRUE;
    }
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_DELETEITEM:
    case WM_VKEYTOITEM:
    case WM_CHARTOITEM:
    case WM_COMPAREITEM:
    case WM_HSCROLL:
    case WM_VSCROLL:
    case WM_PARENTNOTIFY:
        return dispatch_window_message_10059b88(window, nullptr, reflected + message, wparam, lparam, result);
    default:
        if (message < WM_CTLCOLORMSGBOX || message > WM_CTLCOLORSTATIC) return FALSE;
        struct ControlColor { HWND unused; HDC dc; UINT kind; } color;
        color.dc = reinterpret_cast<HDC>(wparam);
        color.kind = message - WM_CTLCOLORMSGBOX;
        const auto handled = dispatch_window_message_10059b88(
            window, nullptr, reflected + legacyControlColor, 0, reinterpret_cast<LPARAM>(&color), result);
        return *result != 0 ? handled : FALSE;
    }
}
}

// SierraPt 1005A54A..1005A5A5. A hosted control uses its native message route.
BOOL __fastcall window_child_notify_1005a54a(void* object, void*, UINT message, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    const auto& window = *static_cast<const FrameworkWindow*>(object);
    if (!window.controlSite) return reflect_window_message(object, message, wparam, lparam, result);
    const auto value = SendMessageA(window.hwnd, message + 0x2000, wparam, lparam);
    if (message >= WM_CTLCOLORMSGBOX && message <= WM_CTLCOLORSTATIC && !value) return FALSE;
    if (result) *result = value;
    return TRUE;
}

// 1006B868: the second fastcall parameter leaves EDX unused, matching x86 thiscall.
struct FrameworkWindowMethods {
    using Map = const void* (__fastcall*)(void*);
    using Test = BOOL (__fastcall*)(void*);
    using TestArg = BOOL (__fastcall*)(void*, void*, void*);
    using Hook = void (__fastcall*)(void*);
    using Message = LRESULT (__fastcall*)(void*, void*, UINT, WPARAM, LPARAM);
    using MessageHandled = decltype(&dispatch_window_message_10059b88);

    Map runtimeClass;                                                                 // 00
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
    decltype(&route_command_1005b71a) onCmdMsg;
    Hook finalRelease;                                                                // 10
    TestArg commandTargetTest;
    TestArg commandTargetDefault;
    std::uintptr_t (__fastcall* commandTargetView)(void*);
    std::uintptr_t (__fastcall* commandTargetOwner)(void*);                            // 20
    HRESULT (__fastcall* noTypeInfo)(void*, void*, LCID, void**);
    Map messageMap;
    Map oleCommandMap;
    Map dispatchMap;                                                                  // 30
    Map connectionMap;
    Map interfaceMap;
    Map eventSinkMap;
    Test canExit;                                                                     // 40
    TestArg commandTargetQuery1;
    TestArg commandTargetQuery2;
    TestArg commandTargetQuery3;
    Hook preSubclass;                                                                 // 50
    BOOL (__fastcall* create)(void*, void*, LPCSTR, LPCSTR, DWORD, const RECT*, FrameworkWindow*, UINT, void*);
    Test destroyWindow;
    BOOL (__fastcall* preCreate)(void*, void*, CREATESTRUCTA*);
    void (__fastcall* calcWindowRect)(void*, void*, RECT*, UINT);                      // 60
    INT_PTR (__fastcall* toolHitTest)(void*, void*, POINT, TOOLINFOA*);
    TestArg preTranslateInput;
    decltype(&window_help_10059a1c) winHelp;
    Test continueModal;                                                               // 70
    void (__fastcall* endModal)(void*, void*, int);
    decltype(&window_command_1005a124) onCommand;
    decltype(&window_notify_1005a1b0) onNotify;
    WNDPROC* (__fastcall* super)(void*);                                               // 80
    decltype(&serialize_pointer_map_10001370) doDataExchange;
    Test disable;
    Test enable;
    BOOL (__fastcall* preTranslate)(void*, void*, MSG*);                               // 90
    std::uintptr_t (__fastcall* containerQuery)(void*, void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    Message windowProc;
    MessageHandled onWndMsg;
    Message defWindowProc;                                                            // A0
    Hook postNcDestroy;
    MessageHandled onChildNotify;
    Test canActivate;
    std::uintptr_t (__fastcall* helpMode)(void*);                                      // B0
    TestArg windowDefault;
};
static_assert(sizeof(FrameworkWindowMethods) == 0xb8);
static_assert(offsetof(FrameworkWindowMethods, destroy) == 0x04);
static_assert(offsetof(FrameworkWindowMethods, create) == 0x54);
static_assert(offsetof(FrameworkWindowMethods, destroyWindow) == 0x58);
static_assert(offsetof(FrameworkWindowMethods, super) == 0x80);
static_assert(offsetof(FrameworkWindowMethods, windowProc) == 0x98);
static_assert(offsetof(FrameworkWindowMethods, onWndMsg) == 0x9c);
static_assert(offsetof(FrameworkWindowMethods, defWindowProc) == 0xa0);
static_assert(offsetof(FrameworkWindowMethods, canActivate) == 0xac);

namespace {

extern const FrameworkWindowMethods window_methods_1006b868;
extern const FrameworkWindowMethods temp_window_methods_1006b964;
void* __cdecl create_temp_window_1005e409();
void* __cdecl create_window_1005e3d1();

const FrameworkMapRuntimeClass command_target_class_1006ba28{
    "CCmdTarget", 0x1c, 0xffff, nullptr, &objectClass_1006c2b0, nullptr
};
const FrameworkMapRuntimeClass window_class_1006b498{
    "CWnd", sizeof(FrameworkWindow), 0xffff, create_window_1005e3d1, &command_target_class_1006ba28, nullptr
};
const FrameworkMapRuntimeClass temp_window_class_1006b470{
    "CTempWnd", sizeof(FrameworkWindow), 0xffff, create_temp_window_1005e409, &window_class_1006b498, nullptr
};

const void* __fastcall window_runtime_class_1005e403(void*) { return &window_class_1006b498; }
const void* __fastcall temp_window_runtime_class_1005e46e(void*) { return &temp_window_class_1006b470; }

// 10058A14 and 10058A52 share the base initialization and the 0x20-byte window tail.
FrameworkWindow* __fastcall construct_window_10058a14(FrameworkWindow* window)
{
    construct_command_target_1005b5ce(window);
    window->methods = &window_methods_1006b868;
    std::memset(reinterpret_cast<std::byte*>(window) + 0x1c, 0, 0x20);
    return window;
}

FrameworkWindow* __fastcall construct_window_10058a52(FrameworkWindow* window, void*, HWND hwnd)
{
    construct_window_10058a14(window);
    window->hwnd = hwnd;
    return window;
}

void* __cdecl create_window_1005e3d1()
{
    auto* storage = framework_allocate_1005c1eb(sizeof(FrameworkWindow));
    return storage ? construct_window_10058a14(::new (storage) FrameworkWindow) : nullptr;
}

void* __cdecl create_temp_window_1005e409()
{
    auto* storage = window_handle_pool_10082b28.allocate_10048ec2();
    if (!storage) return nullptr;
    try {
        auto* const window = construct_window_10058a14(::new (storage) FrameworkWindow);
        window->methods = &temp_window_methods_1006b964;
        return window;
    } catch (...) {
        window_handle_pool_10082b28.release_10048f51(storage);
        throw;
    }
}

FrameworkHandleMap* module_thread_handle_map(BOOL create, std::size_t mapOffset,
    const FrameworkMapRuntimeClass& runtimeClass, std::size_t handleOffset, int handleCount)
{
    auto* const thread = framework_module_thread_1005f6e6();
    auto* map = load_framework_field<FrameworkHandleMap*>(thread, mapOffset);
    if (!map && create) {
        const auto previous = set_framework_allocation_handler_1005c1d9(shrink_framework_reserve_1005dd20);
        if (auto* storage = framework_allocate_1005c1eb(sizeof(FrameworkHandleMap))) {
            map = static_cast<FrameworkHandleMap*>(construct_framework_handle_map_1005cc10(
                storage, nullptr, &runtimeClass, handleOffset, handleCount));
        }
        store_framework_field(thread, mapOffset, map);
        // The native function restores the handler only on normal completion.
        set_framework_allocation_handler_1005c1d9(previous);
    }
    return map;
}

} // namespace

void* WINAPI window_handle_map_10058d40(BOOL create)
{
    return module_thread_handle_map(create, 0x14, temp_window_class_1006b470, offsetof(FrameworkWindow, hwnd), 1);
}

namespace {

DWORD pointer_map_bucket(const FrameworkPointerMap& map, void* key)
{
    return (reinterpret_cast<std::uintptr_t>(key) >> 4) % map.bucketCount;
}

FrameworkMapEntry** find_pointer_map_link(FrameworkMapEntry** link, void* key)
{
    for (; *link; link = &(*link)->next) {
        if ((*link)->key == key) return link;
    }
    return nullptr;
}

FrameworkMapEntry** find_pointer_map_link(FrameworkPointerMap& map, void* key)
{
    return map.buckets ? find_pointer_map_link(&map.buckets[pointer_map_bucket(map, key)], key) : nullptr;
}

// 10057D79 drops the previous table and optionally allocates zeroed buckets.
void initialize_pointer_map_buckets_10057d79(FrameworkPointerMap& map, DWORD bucketCount, BOOL allocate)
{
    if (map.buckets) {
        crt_free_1004be04(map.buckets);
        map.buckets = nullptr;
    }
    if (allocate) {
        const auto bytes = bucketCount * sizeof(*map.buckets);
        map.buckets = static_cast<FrameworkMapEntry**>(framework_allocate_1005c1eb(bytes));
        std::memset(map.buckets, 0, bytes);
    }
    map.bucketCount = bucketCount;
}

// 10057E12 adds a block only when the free list is empty.
FrameworkMapEntry* allocate_pointer_map_entry_10057e12(FrameworkPointerMap& map)
{
    if (!map.freeEntries) {
        auto* const block = allocate_framework_block_10057d00(map.blocks, map.entriesPerBlock, sizeof(FrameworkMapEntry));
        for (int i = map.entriesPerBlock; i > 0; --i) {
            auto* const entry = ::new (block + sizeof(void*) + (i - 1) * sizeof(FrameworkMapEntry)) FrameworkMapEntry;
            entry->next = map.freeEntries;
            map.freeEntries = entry;
        }
    }
    auto* const entry = map.freeEntries;
    auto* const next = entry->next;
    ++map.count;
    map.freeEntries = next;
    entry->key = nullptr;
    entry->value = nullptr;
    return entry;
}

// 10057EDD returns the existing or newly inserted value slot.
void*& pointer_map_slot_10057edd(FrameworkPointerMap& map, void* key)
{
    const auto bucket = pointer_map_bucket(map, key);
    if (map.buckets) {
        if (auto** link = find_pointer_map_link(&map.buckets[bucket], key)) return (*link)->value;
    } else {
        initialize_pointer_map_buckets_10057d79(map, map.bucketCount, TRUE);
    }

    auto* const entry = allocate_pointer_map_entry_10057e12(map);
    entry->key = key;
    entry->next = map.buckets[bucket];
    map.buckets[bucket] = entry;
    return entry->value;
}

// 10057EAA returns only the value, without allocating buckets.
void* __fastcall lookup_pointer_map_10057eaa(FrameworkPointerMap* map, void*, void* key)
{
    auto** link = find_pointer_map_link(*map, key);
    return link ? (*link)->value : nullptr;
}

// 10057F2D returns the entry to the free list, or clears the map when empty.
BOOL __fastcall remove_pointer_map_10057f2d(FrameworkPointerMap* map, void*, void* key)
{
    auto** link = find_pointer_map_link(*map, key);
    if (!link) return FALSE;
    auto* entry = *link;
    *link = entry->next;
    entry->next = map->freeEntries;
    map->freeEntries = entry;
    if (!--map->count) remove_all_framework_map_entries(*map);
    return TRUE;
}

// 1005CDCB uses the named class factory and handles only framework exceptions.
void* create_framework_runtime_object_1005cdcb(const FrameworkMapRuntimeClass& runtimeClass)
{
    if (!runtimeClass.create) return nullptr;
    try {
        return runtimeClass.create();
    } catch (CException* error) {
        if (error->autoDelete > 0) release_framework_object(error, 4);
        return nullptr;
    }
}

// 1005CC75 checks the permanent table before the temporary table.
void* object_from_handle_1005cc75(FrameworkHandleMap* map, void* handle)
{
    if (!handle) return nullptr;
    if (auto* const permanent = lookup_pointer_map_10057eaa(&map->permanent, nullptr, handle)) return permanent;

    auto* object = lookup_pointer_map_10057eaa(&map->temporary, nullptr, handle);
    if (!object) {
        const auto previous = set_framework_allocation_handler_1005c1d9(shrink_framework_reserve_1005dd20);
        try {
            object = create_framework_runtime_object_1005cdcb(
                *static_cast<const FrameworkMapRuntimeClass*>(map->runtimeClass));
            if (!object) throw_framework_memory_exception_10057a85();
            pointer_map_slot_10057edd(map->temporary, handle) = object;
        } catch (CException*) {
            set_framework_allocation_handler_1005c1d9(previous);
            throw;
        }
        set_framework_allocation_handler_1005c1d9(previous);
    }
    store_framework_field(object, map->handleOffset, handle);
    if (map->handleCount == 2) store_framework_field(object, map->handleOffset + sizeof(handle), handle);
    return object;
}

// 1005B572 binds through the permanent parent window's control container.
void bind_window_control_site_1005b572(FrameworkWindow* window, FrameworkHandleMap* map)
{
    if (!window || window->controlSite) return;
    const auto parentHandle = GetParent(window->hwnd);
    auto* const parent = static_cast<FrameworkWindow*>(
        lookup_pointer_map_10057eaa(&map->permanent, nullptr, parentHandle));
    if (parent && parent->controlContainer) {
        auto* const container = parent->controlContainer;
        using Attach = void (__thiscall*)(void*, FrameworkWindow*);
        framework_method<Attach>(container, 0x8c)(container, window);
    }
}

HWND __fastcall detach_window_10058e30(FrameworkWindow* window)
{
    const auto original = window->hwnd;
    if (original) {
        if (auto* map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(FALSE))) {
            remove_pointer_map_10057f2d(&map->permanent, nullptr, window->hwnd);
        }
        window->hwnd = nullptr;
    }
    window->controlSite = nullptr;
    return original;
}

BOOL __fastcall destroy_window_handle_100595e1(void* object)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (!window->hwnd) return FALSE;
    auto* const map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(FALSE));
    const auto permanent = lookup_pointer_map_10057eaa(&map->permanent, nullptr, window->hwnd);
    auto* const site = window->controlSite;
    using Destroy = BOOL (__thiscall*)(void*);
    const auto result = site ? framework_method<Destroy>(site, 0x50)(site) : DestroyWindow(window->hwnd);
    if (!permanent) detach_window_10058e30(window);
    return result;
}

void __fastcall destroy_window_10059424(FrameworkWindow* window)
{
    window->methods = &window_methods_1006b868;
    struct ReleaseBase {
        FrameworkWindow* window;
        ~ReleaseBase() noexcept(false) { destroy_command_target_1005b5e8(window); }
    } releaseBase{window};

    if (window->hwnd && window != &insert_after_top_10082c10 && window != &insert_after_bottom_10082bd0
        && window != &insert_after_topmost_10082b90 && window != &insert_after_notopmost_10082b50) {
        destroy_window_handle_100595e1(window);
    }
    if (auto* container = window->controlContainer) release_framework_object(container, 4);
    if (auto* site = window->controlSite; site && load_framework_field<FrameworkWindow*>(site, 0x24) == window) {
        store_framework_field(site, 0x24, static_cast<FrameworkWindow*>(nullptr));
    }
}

void* __fastcall delete_window_10058a36(void* object, void*, unsigned flags)
{
    destroy_window_10059424(static_cast<FrameworkWindow*>(object));
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

void* __fastcall delete_temp_window_1005e449(void* object, void*, unsigned flags)
{
    destroy_window_10059424(static_cast<FrameworkWindow*>(object));
    if (flags & 1) window_handle_pool_10082b28.release_10048f51(object);
    return object;
}

void __fastcall final_window_release_100595d0(void* object)
{
    if (static_cast<FrameworkWindow*>(object)->hwnd) {
        framework_method<BOOL (__thiscall*)(void*)>(object, 0x58)(object);
    } else {
        framework_method<void (__thiscall*)(void*)>(object, 0xa4)(object);
    }
}

// Native CCmdTarget/CWnd leaves and the default hooks.
BOOL __fastcall command_target_test_1005b829(void*, void*, void*) { return TRUE; }
BOOL __fastcall window_test_arg_1005b8b1(void*, void*, void*) { return FALSE; }
std::uintptr_t __fastcall window_zero_1005c5de(void*) { return 0; }
HRESULT __fastcall no_type_info_1005b82f(void*, void*, LCID, void**) { return TYPE_E_CANTLOADLIBRARY; }
BOOL __fastcall window_true_1005acad(void*) { return TRUE; }
void __fastcall window_hook_100586c0(void*) {}

// CCmdTarget's base COM maps, including their native terminating entries.
const DWORD dispatch_entries_1006ba88[]{0, DWORD(-1), 0, 0, 0, 0, DWORD(-1), 0};
const DWORD event_entries_1006bab8[]{0, DWORD(-1), 0, 0, 0, 0, DWORD(-1), DWORD(-1), DWORD(-1), DWORD(-1)};
const DWORD connection_entries_1006bb00[]{0, DWORD(-1)};
const DWORD ole_command_entries_1006bb10[]{0, 0, 0};
LONG dispatch_entry_count_1007e2e0 = -1;
DWORD dispatch_stock_mask_1007e2e4 = DWORD(-1);
LONG event_entry_count_1007e2e8 = -1;
const GUID dispatch_iid_1006d2a0{0x00020400, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
const struct { const GUID* iid; std::ptrdiff_t offset; } interface_entries_1006bae8[]{
    {&dispatch_iid_1006d2a0, 0x10}, {nullptr, -1}
};
const struct { const void* base; const DWORD* entries; LONG* count; DWORD* stockMask; }
    dispatch_map_1006ba78{nullptr, dispatch_entries_1006ba88, &dispatch_entry_count_1007e2e0, &dispatch_stock_mask_1007e2e4};
const struct { const void* base; const DWORD* entries; LONG* count; }
    event_map_1006baa8{nullptr, event_entries_1006bab8, &event_entry_count_1007e2e8};
const struct { const void* base; const void* entries; }
    interface_map_1006bae0{nullptr, interface_entries_1006bae8},
    connection_map_1006baf8{nullptr, connection_entries_1006bb00},
    ole_command_map_1006bb08{nullptr, ole_command_entries_1006bb10};

const void* __fastcall window_dispatch_map_1005b867(void*) { return &dispatch_map_1006ba78; }
const void* __fastcall window_event_map_1005b86d(void*) { return &event_map_1006baa8; }
const void* __fastcall window_interface_map_1005b873(void*) { return &interface_map_1006bae0; }
const void* __fastcall window_connection_map_1005b8ab(void*) { return &connection_map_1006baf8; }
const void* __fastcall window_ole_command_map_1005b8b6(void*) { return &ole_command_map_1006bb08; }

BOOL __fastcall create_child_window_100593d8(
    void* object, void*, LPCSTR className, LPCSTR name, DWORD style, const RECT* bounds,
    FrameworkWindow* parent, UINT id, void* parameter)
{
    const HWND owner = parent ? parent->hwnd : nullptr;
    const auto width = static_cast<LONG>(static_cast<DWORD>(bounds->right) - static_cast<DWORD>(bounds->left));
    const auto height = static_cast<LONG>(static_cast<DWORD>(bounds->bottom) - static_cast<DWORD>(bounds->top));
    return create_window_ex_100592f2(object, nullptr, 0, className, name, style | WS_CHILD,
        bounds->left, bounds->top, width, height, owner, reinterpret_cast<HMENU>(id), parameter);
}

BOOL __fastcall pre_create_window_100593b8(void*, void*, CREATESTRUCTA* create)
{
    if (!create->lpszClass) {
        register_framework_window_classes_1005b045(1);
        create->lpszClass = window_class_name_1006b774;
    }
    return TRUE;
}

void __fastcall calc_window_rect_1005a40c(void* object, void*, RECT* rect, UINT adjustment)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    using Style = DWORD (__thiscall*)(void*);
    auto* site = window->controlSite;
    auto extended = site ? framework_method<Style>(site, 0x74)(site) : GetWindowLongA(window->hwnd, GWL_EXSTYLE);
    if (!adjustment) extended &= ~WS_EX_CLIENTEDGE;
    site = window->controlSite;
    const auto style = site ? framework_method<Style>(site, 0x70)(site) : GetWindowLongA(window->hwnd, GWL_STYLE);
    AdjustWindowRectEx(rect, style, FALSE, extended);
}

HWND WINAPI child_window_from_point_1005dc04(HWND parent, POINT point)
{
    ClientToScreen(parent, &point);
    for (auto child = GetWindow(parent, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (LOWORD(GetDlgCtrlID(child)) == 0xffff || !(GetWindowLongA(child, GWL_STYLE) & WS_VISIBLE)) continue;
        RECT rect;
        GetWindowRect(child, &rect);
        if (PtInRect(&rect, point)) return child;
    }
    return nullptr;
}

INT_PTR __fastcall tool_hit_test_100596ef(void* object, void*, POINT point, TOOLINFOA* info)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const auto child = child_window_from_point_1005dc04(window->hwnd, point);
    if (!child) return -1;
    const auto id = LOWORD(GetDlgCtrlID(child));
    if (info && info->cbSize >= 0x28) {
        info->uFlags |= TTF_IDISHWND;
        info->hwnd = window->hwnd;
        info->uId = reinterpret_cast<UINT_PTR>(child);
        info->lpszText = LPSTR_TEXTCALLBACKA;
        if (!(SendMessageA(child, WM_GETDLGCODE, 0, 0) & DLGC_BUTTON)) info->uFlags |= 0x80000002;
    }
    return id;
}

BOOL __fastcall continue_modal_1005af62(void* object)
{
    return static_cast<FrameworkWindow*>(object)->flags & 0x10;
}

void __fastcall end_modal_1005af69(void* object, void*, int result)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    window->modalResult = result;
    if (window->flags & 0x10) {
        window->flags &= ~0x10u;
        PostMessageA(window->hwnd, WM_NULL, 0, 0);
    }
}

auto __fastcall super_window_proc_10059675(void* object) -> WNDPROC*
{
    return &static_cast<FrameworkWindow*>(object)->superProc;
}

BOOL __fastcall disable_window_10001380(void* object) { return EnableWindow(static_cast<FrameworkWindow*>(object)->hwnd, FALSE); }
BOOL __fastcall enable_window_10001390(void* object) { return EnableWindow(static_cast<FrameworkWindow*>(object)->hwnd, TRUE); }

BOOL __fastcall pre_translate_window_10059679(void* object, void*, MSG* message)
{
    using Filter = void (WINAPI*)(MSG*, void*);
    if (auto filter = load_framework_field<Filter>(framework_module_1005f6c0(), 0x1034)) filter(message, object);
    return FALSE;
}

std::uintptr_t __fastcall forward_to_container_1005b36d(
    void* object, void*, std::uintptr_t first, std::uintptr_t second, std::uintptr_t third)
{
    auto* const container = static_cast<FrameworkWindow*>(object)->controlContainer;
    using Method = std::uintptr_t (__thiscall*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return framework_method<Method>(container, 0x54)(container, first, second, third);
}

LRESULT __fastcall window_proc_10059b44(void* object, void*, UINT message, WPARAM wparam, LPARAM lparam)
{
    LRESULT result = 0;
    using Dispatch = BOOL (__thiscall*)(void*, UINT, WPARAM, LPARAM, LRESULT*);
    if (!framework_method<Dispatch>(object, 0x9c)(object, message, wparam, lparam, &result)) {
        using Default = LRESULT (__thiscall*)(void*, UINT, WPARAM, LPARAM);
        result = framework_method<Default>(object, 0xa0)(object, message, wparam, lparam);
    }
    return result;
}

LRESULT __fastcall default_window_proc_1005962e(void* object, void*, UINT message, WPARAM wparam, LPARAM lparam)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    auto proc = window->superProc;
    if (!proc) proc = *framework_method<WNDPROC* (__thiscall*)(void*)>(object, 0x80)(object);
    return proc ? CallWindowProcA(proc, window->hwnd, message, wparam, lparam)
                : DefWindowProcA(window->hwnd, message, wparam, lparam);
}

// SierraPt.dll 31989aa600153c3538394c6e7bd58a6071ff8a5c262c5351fcad5eee3ec2ceb0
// 1006B868..1006B920 SHA-256 1d88b6553d7168ad0ef4b6adbb7866f322c77282437a3a5a121b39f7ad86686f.
constexpr FrameworkWindowMethods window_methods_1006b868{
    window_runtime_class_1005e403, delete_window_10058a36, serialize_pointer_map_10001370, route_command_1005b71a,
    final_window_release_100595d0, command_target_test_1005b829, window_test_arg_1005b8b1, window_zero_1005c5de,
    window_zero_1005c5de, no_type_info_1005b82f, window_message_map_10059afe, window_ole_command_map_1005b8b6,
    window_dispatch_map_1005b867, window_connection_map_1005b8ab, window_interface_map_1005b873, window_event_map_1005b86d,
    window_true_1005acad, window_test_arg_1005b8b1, window_test_arg_1005b8b1, window_test_arg_1005b8b1,
    window_hook_100586c0, create_child_window_100593d8, destroy_window_handle_100595e1, pre_create_window_100593b8,
    calc_window_rect_1005a40c, tool_hit_test_100596ef, window_test_arg_1005b8b1, window_help_10059a1c,
    continue_modal_1005af62, end_modal_1005af69, window_command_1005a124, window_notify_1005a1b0,
    super_window_proc_10059675, serialize_pointer_map_10001370, disable_window_10001380, enable_window_10001390,
    pre_translate_window_10059679, forward_to_container_1005b36d, window_proc_10059b44, dispatch_window_message_10059b88,
    default_window_proc_1005962e, window_hook_100586c0, window_child_notify_1005a54a, window_true_1005acad,
    window_zero_1005c5de, window_test_arg_1005b8b1
};

// 1006B964 overrides only the class getter and the fixed-pool deleting destructor.
constexpr FrameworkWindowMethods temp_window_methods_1006b964 = [] {
    auto methods = window_methods_1006b868;
    methods.runtimeClass = temp_window_runtime_class_1005e46e;
    methods.destroy = delete_temp_window_1005e449;
    return methods;
}();

template<FrameworkWindow& Window, BYTE Bit>
void __cdecl finish_insert_after_window()
{
    const auto bits = insert_after_exit_bits_10082c0c;
    if (bits & Bit) return;
    insert_after_exit_bits_10082c0c = bits | Bit;
    destroy_window_10059424(&Window);
}

} // namespace

// 10058DB2 creates the thread's handle map even for a null handle.
FrameworkWindow* WINAPI window_from_handle_10058db2(HWND hwnd)
{
    auto* const map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(TRUE));
    auto* const window = static_cast<FrameworkWindow*>(object_from_handle_1005cc75(map, hwnd));
    bind_window_control_site_1005b572(window, map);
    return window;
}

// 10058DF7 stores the handle before publishing the permanent association.
BOOL __fastcall attach_window_10058df7(FrameworkWindow* window, void*, HWND hwnd)
{
    if (!hwnd) return FALSE;
    auto* const map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(TRUE));
    window->hwnd = hwnd;
    pointer_map_slot_10057edd(map->permanent, hwnd) = window;
    bind_window_control_site_1005b572(window, map);
    return TRUE;
}

namespace { struct FrameworkDeviceContextMethods; }

struct FrameworkDeviceContext {
    const FrameworkDeviceContextMethods* methods;
    HDC output, attributes;
    BOOL printing;
};
static_assert(sizeof(FrameworkDeviceContext) == 0x10);
static_assert(offsetof(FrameworkDeviceContext, output) == 4 && offsetof(FrameworkDeviceContext, attributes) == 8);

struct FrameworkMenuMethods;
struct FrameworkMenu {
    const FrameworkMenuMethods* methods;
    HMENU handle;
};
static_assert(sizeof(FrameworkMenu) == 8 && offsetof(FrameworkMenu, handle) == 4);

namespace {

void* __cdecl create_menu_1005e882();
void* __cdecl create_temp_menu_1005e8a2();
const FrameworkMapRuntimeClass menu_class_1006bf08{
    "CMenu", sizeof(FrameworkMenu), 0xffff, create_menu_1005e882, &objectClass_1006c2b0, nullptr
};
const FrameworkMapRuntimeClass temp_menu_class_1006bee0{
    "CTempMenu", sizeof(FrameworkMenu), 0xffff, create_temp_menu_1005e8a2, &menu_class_1006bf08, nullptr
};

const FrameworkMapRuntimeClass* __fastcall menu_runtime_class_1005e89c(void*) { return &menu_class_1006bf08; }
const FrameworkMapRuntimeClass* __fastcall temp_menu_runtime_class_1005e907(void*) { return &temp_menu_class_1006bee0; }
void* __fastcall delete_menu_10048d1a(void*, void*, unsigned);
void* __fastcall delete_temp_menu_1005e8be(void*, void*, unsigned);

// Both native owner-draw slots return without reading their argument.
void __fastcall menu_item_1005c304(void*, void*, const void*) {}

} // namespace

struct FrameworkMenuMethods {
    decltype(&menu_runtime_class_1005e89c) runtimeClass;
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
    decltype(&menu_item_1005c304) drawItem;
    decltype(&menu_item_1005c304) measureItem;
};
static_assert(sizeof(FrameworkMenuMethods) == 0x14);
static_assert(offsetof(FrameworkMenuMethods, drawItem) == 0x0c);
static_assert(offsetof(FrameworkMenuMethods, measureItem) == 0x10);

namespace {

constexpr FrameworkMenuMethods menu_methods_1006bf2c{
    menu_runtime_class_1005e89c, delete_menu_10048d1a, serialize_pointer_map_10001370,
    menu_item_1005c304, menu_item_1005c304
};
constexpr FrameworkMenuMethods temp_menu_methods_1006bf44{
    temp_menu_runtime_class_1005e907, delete_temp_menu_1005e8be, serialize_pointer_map_10001370,
    menu_item_1005c304, menu_item_1005c304
};

FrameworkHandleMap* WINAPI menu_handle_map_1005c21f(BOOL create)
{
    return module_thread_handle_map(create, 0x18, temp_menu_class_1006bee0, offsetof(FrameworkMenu, handle), 1);
}

void* __cdecl create_menu_1005e882()
{
    auto* const storage = framework_allocate_1005c1eb(sizeof(FrameworkMenu));
    return storage ? ::new (storage) FrameworkMenu{&menu_methods_1006bf2c, nullptr} : nullptr;
}

void* __cdecl create_temp_menu_1005e8a2()
{
    auto* const storage = framework_pool_10082ed8.allocate_10048ec2();
    return storage ? ::new (storage) FrameworkMenu{&temp_menu_methods_1006bf44, nullptr} : nullptr;
}

HMENU __fastcall detach_menu_1005c2c4(FrameworkMenu* menu)
{
    const auto handle = menu->handle;
    if (handle) {
        if (auto* const map = menu_handle_map_1005c21f(FALSE)) {
            remove_pointer_map_10057f2d(&map->permanent, nullptr, menu->handle);
        }
    }
    menu->handle = nullptr;
    return handle;
}

BOOL __fastcall destroy_menu_handle_1005c2ee(FrameworkMenu* menu)
{
    return menu->handle ? DestroyMenu(detach_menu_1005c2c4(menu)) : FALSE;
}

void* __fastcall delete_menu_10048d1a(void* object, void*, unsigned flags)
{
    auto* const menu = static_cast<FrameworkMenu*>(object);
    menu->methods = &menu_methods_1006bf2c;
    destroy_menu_handle_1005c2ee(menu);
    if (flags & 1) crt_free_1004be04(menu);
    return menu;
}

void* __fastcall delete_temp_menu_1005e8be(void* object, void*, unsigned flags)
{
    auto* const menu = static_cast<FrameworkMenu*>(object);
    menu->methods = &menu_methods_1006bf2c;
    destroy_menu_handle_1005c2ee(menu);
    if (flags & 1) framework_pool_10082ed8.release_10048f51(menu);
    return menu;
}

} // namespace

FrameworkMenu* WINAPI menu_from_handle_1005c291(HMENU handle)
{
    return static_cast<FrameworkMenu*>(object_from_handle_1005cc75(menu_handle_map_1005c21f(TRUE), handle));
}

FrameworkMenu* WINAPI permanent_menu_1005c2a6(HMENU handle)
{
    auto* const map = menu_handle_map_1005c21f(FALSE);
    return map ? static_cast<FrameworkMenu*>(lookup_pointer_map_10057eaa(&map->permanent, nullptr, handle)) : nullptr;
}

namespace {

struct FrameworkGdiObjectMethods {
    const FrameworkMapRuntimeClass* (__fastcall* runtimeClass)(void*);
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
};
struct FrameworkGdiObject {
    const FrameworkGdiObjectMethods* methods;
    HGDIOBJ handle;
};
static_assert(sizeof(FrameworkGdiObjectMethods) == 0x0c);
static_assert(sizeof(FrameworkGdiObject) == 8 && offsetof(FrameworkGdiObject, handle) == 4);

void* __cdecl create_gdi_object_1005e6d4();
void* __cdecl create_temp_gdi_object_1005e751();
const FrameworkMapRuntimeClass gdi_object_class_1006bc48{
    "CGdiObject", sizeof(FrameworkGdiObject), 0xffff, create_gdi_object_1005e6d4, &objectClass_1006c2b0, nullptr
};
const FrameworkMapRuntimeClass temp_gdi_object_class_1006bbc0{
    "CTempGdiObject", sizeof(FrameworkGdiObject), 0xffff, create_temp_gdi_object_1005e751, &gdi_object_class_1006bc48, nullptr
};
const FrameworkMapRuntimeClass pen_class_1006bc28{
    "CPen", sizeof(FrameworkGdiObject), 0xffff, nullptr, &gdi_object_class_1006bc48, nullptr
};

const FrameworkMapRuntimeClass* __fastcall gdi_runtime_class_1005e6ee(void*) { return &gdi_object_class_1006bc48; }
const FrameworkMapRuntimeClass* __fastcall temp_gdi_runtime_class_1005e7b6(void*) { return &temp_gdi_object_class_1006bbc0; }
const FrameworkMapRuntimeClass* __fastcall pen_runtime_class_1005e6f4(void*) { return &pen_class_1006bc28; }
void* __fastcall delete_gdi_object_10004d30(void*, void*, unsigned);
void* __fastcall delete_temp_gdi_object_1005e76d(void*, void*, unsigned);
void* __fastcall delete_pen_10004d90(void*, void*, unsigned);

constexpr FrameworkGdiObjectMethods gdi_object_methods_10068a7c{
    gdi_runtime_class_1005e6ee, delete_gdi_object_10004d30, serialize_pointer_map_10001370
};
constexpr FrameworkGdiObjectMethods temp_gdi_object_methods_1006be78{
    temp_gdi_runtime_class_1005e7b6, delete_temp_gdi_object_1005e76d, serialize_pointer_map_10001370
};
constexpr FrameworkGdiObjectMethods pen_methods_10068a8c{
    pen_runtime_class_1005e6f4, delete_pen_10004d90, serialize_pointer_map_10001370
};

struct FrameworkPen : FrameworkGdiObject {
    FrameworkPen() : FrameworkGdiObject{&pen_methods_10068a8c, nullptr} {}
    ~FrameworkPen() noexcept(false) { delete_gdi_object_10004d30(this, nullptr, 0); } // 10004DB0
};
static_assert(sizeof(FrameworkPen) == sizeof(FrameworkGdiObject));

void* __fastcall delete_pen_10004d90(void* object, void*, unsigned flags)
{
    static_cast<FrameworkPen*>(object)->~FrameworkPen();
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

void* __cdecl create_gdi_object_1005e6d4()
{
    auto* const storage = framework_allocate_1005c1eb(sizeof(FrameworkGdiObject));
    return storage ? ::new (storage) FrameworkGdiObject{&gdi_object_methods_10068a7c, nullptr} : nullptr;
}

void* __cdecl create_temp_gdi_object_1005e751()
{
    auto* const storage = framework_pool_10082e50.allocate_10048ec2();
    return storage ? ::new (storage) FrameworkGdiObject{&temp_gdi_object_methods_1006be78, nullptr} : nullptr;
}

FrameworkHandleMap* WINAPI gdi_object_handle_map_1005da6f(BOOL create)
{
    return module_thread_handle_map(create, 0x20, temp_gdi_object_class_1006bbc0,
        offsetof(FrameworkGdiObject, handle), 1);
}

FrameworkGdiObject* WINAPI gdi_object_from_handle_1005dae1(HGDIOBJ handle)
{
    return static_cast<FrameworkGdiObject*>(object_from_handle_1005cc75(gdi_object_handle_map_1005da6f(TRUE), handle));
}

BOOL __fastcall attach_gdi_object_1005daf6(FrameworkGdiObject* object, void*, HGDIOBJ handle)
{
    if (!handle) return FALSE;
    auto* const map = gdi_object_handle_map_1005da6f(TRUE);
    object->handle = handle;
    pointer_map_slot_10057edd(map->permanent, handle) = object;
    return TRUE;
}

HGDIOBJ __fastcall detach_gdi_object_1005db23(FrameworkGdiObject* object)
{
    const auto handle = object->handle;
    if (handle) {
        if (auto* const map = gdi_object_handle_map_1005da6f(FALSE)) {
            remove_pointer_map_10057f2d(&map->permanent, nullptr, object->handle);
        }
    }
    object->handle = nullptr;
    return handle;
}

BOOL __fastcall destroy_gdi_handle_1005db4d(FrameworkGdiObject* object)
{
    return object->handle ? DeleteObject(detach_gdi_object_1005db23(object)) : FALSE;
}

void* __fastcall delete_gdi_object_10004d30(void* object, void*, unsigned flags)
{
    auto* const gdi = static_cast<FrameworkGdiObject*>(object);
    gdi->methods = &gdi_object_methods_10068a7c;
    destroy_gdi_handle_1005db4d(gdi);
    if (flags & 1) crt_free_1004be04(gdi);
    return gdi;
}

void* __fastcall delete_temp_gdi_object_1005e76d(void* object, void*, unsigned flags)
{
    auto* const gdi = static_cast<FrameworkGdiObject*>(object);
    gdi->methods = &gdi_object_methods_10068a7c;
    destroy_gdi_handle_1005db4d(gdi);
    if (flags & 1) framework_pool_10082e50.release_10048f51(gdi);
    return gdi;
}

void* __cdecl create_dc_1005e6b1();
void* __cdecl create_temp_dc_1005e700();
const FrameworkMapRuntimeClass dc_class_1006bc98{
    "CDC", sizeof(FrameworkDeviceContext), 0xffff, create_dc_1005e6b1, &objectClass_1006c2b0, nullptr
};
const FrameworkMapRuntimeClass temp_dc_class_1006bbe8{
    "CTempDC", sizeof(FrameworkDeviceContext), 0xffff, create_temp_dc_1005e700, &dc_class_1006bc98, nullptr
};

const FrameworkMapRuntimeClass* __fastcall dc_runtime_class_1005e6c8(void*) { return &dc_class_1006bc98; }
const FrameworkMapRuntimeClass* __fastcall temp_dc_runtime_class_1005e74b(void*) { return &temp_dc_class_1006bbe8; }
void* __fastcall delete_dc_1005d3c3(void*, void*, unsigned);
void* __fastcall delete_temp_dc_1005e726(void*, void*, unsigned);

void __fastcall set_dc_attributes_1005d504(FrameworkDeviceContext* dc, void*, HDC handle) { dc->attributes = handle; }
void __fastcall set_dc_output_1005d50e(FrameworkDeviceContext* dc, void*, HDC handle) { dc->output = handle; }
void __fastcall release_dc_attributes_1005d518(FrameworkDeviceContext* dc, void*) { dc->attributes = nullptr; }
void __fastcall release_dc_output_1005d51d(FrameworkDeviceContext* dc, void*) { dc->output = nullptr; }

int __fastcall save_dc_1005d522(FrameworkDeviceContext* dc, void*)
{
    int result = dc->attributes ? SaveDC(dc->attributes) : 0;
    if (dc->output != dc->attributes && SaveDC(dc->output)) result = -1;
    return result;
}

BOOL __fastcall restore_dc_1005d553(FrameworkDeviceContext* dc, void*, int saved)
{
    const BOOL output = dc->output == dc->attributes ? TRUE : RestoreDC(dc->output, saved);
    return dc->attributes ? output && RestoreDC(dc->attributes, saved) : output;
}

FrameworkGdiObject* __fastcall select_stock_dc_object_1005d591(FrameworkDeviceContext* dc, void*, int stock)
{
    const auto handle = GetStockObject(stock);
    HGDIOBJ previous = nullptr;
    if (dc->output != dc->attributes) previous = SelectObject(dc->output, handle);
    if (dc->attributes) previous = SelectObject(dc->attributes, handle);
    return gdi_object_from_handle_1005dae1(previous);
}

FrameworkGdiObject* __fastcall select_dc_object_1005d5cd(FrameworkDeviceContext* dc, void*, const FrameworkGdiObject* object)
{
    HGDIOBJ previous = nullptr;
    if (dc->output != dc->attributes) previous = SelectObject(dc->output, object ? object->handle : nullptr);
    if (dc->attributes) previous = SelectObject(dc->attributes, object ? object->handle : nullptr);
    return gdi_object_from_handle_1005dae1(previous);
}

template<class Value, Value (WINAPI* Operation)(HDC, Value), Value Initial>
Value set_dc_value(FrameworkDeviceContext* dc, Value value)
{
    auto result = Initial;
    if (dc->output != dc->attributes) result = Operation(dc->output, value);
    if (dc->attributes) result = Operation(dc->attributes, value);
    return result;
}

COLORREF __fastcall set_dc_background_color_1005d613(FrameworkDeviceContext* dc, void*, COLORREF value)
{
    return set_dc_value<COLORREF, SetBkColor, CLR_INVALID>(dc, value);
}

COLORREF __fastcall set_dc_text_color_1005d670(FrameworkDeviceContext* dc, void*, COLORREF value)
{
    return set_dc_value<COLORREF, SetTextColor, CLR_INVALID>(dc, value);
}

int __fastcall set_dc_map_mode_1005d69f(FrameworkDeviceContext* dc, void*, int value)
{
    return set_dc_value<int, SetMapMode, 0>(dc, value);
}

// The x86 caller supplies a first stack argument for the returned point or size.
template<class Value, auto Operation, class... Args>
Value* __fastcall set_dc_pair(FrameworkDeviceContext* dc, void*, Value* result, Args... args)
{
    Value previous;
    if (dc->output != dc->attributes) Operation(dc->output, args..., &previous);
    if (dc->attributes) Operation(dc->attributes, args..., &previous);
    std::memcpy(result, &previous, sizeof previous);
    return result;
}

BOOL __fastcall dc_line_to_1005d909(FrameworkDeviceContext* dc, void*, int x, int y)
{
    if (dc->attributes && dc->attributes != dc->output) MoveToEx(dc->attributes, x, y, nullptr);
    return LineTo(dc->output, x, y);
}

template<auto Operation, class... Args>
auto __fastcall call_dc_output(FrameworkDeviceContext* dc, void*, Args... args)
{
    return Operation(dc->output, args...);
}

SIZE* __fastcall dc_tabbed_text_out_10048c7a(FrameworkDeviceContext* dc, void*, SIZE* result,
    int x, int y, LPCSTR text, int count, int tabCount, const int* tabs, int tabOrigin)
{
    const auto extent = TabbedTextOutA(dc->output, x, y, text, count, tabCount, tabs, tabOrigin);
    *result = {static_cast<SHORT>(LOWORD(extent)), static_cast<SHORT>(HIWORD(extent))};
    return result;
}

BOOL __fastcall dc_gray_string_10048cce(FrameworkDeviceContext* dc, void*, const FrameworkGdiObject* brush,
    GRAYSTRINGPROC callback, LPARAM data, int count, int x, int y, int width, int height)
{
    return GrayStringA(dc->output, brush ? reinterpret_cast<HBRUSH>(brush->handle) : nullptr,
        callback, data, count, x, y, width, height);
}

template<class Return, class... Args>
using DeviceContextMethod = Return (__fastcall*)(FrameworkDeviceContext*, void*, Args...);

struct FrameworkDeviceContextMethods {
    decltype(&dc_runtime_class_1005e6c8) runtimeClass;
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
    decltype(&set_dc_attributes_1005d504) setAttributes;
    decltype(&set_dc_output_1005d50e) setOutput;
    decltype(&release_dc_attributes_1005d518) releaseAttributes;
    decltype(&release_dc_output_1005d51d) releaseOutput;
    decltype(&save_dc_1005d522) save;
    decltype(&restore_dc_1005d553) restore;
    decltype(&select_stock_dc_object_1005d591) selectStockObject;
    decltype(&select_dc_object_1005d5cd) selectObject;
    DeviceContextMethod<COLORREF, COLORREF> setBkColor;
    DeviceContextMethod<COLORREF, COLORREF> setTextColor;
    DeviceContextMethod<int, int> setMapMode;
    DeviceContextMethod<POINT*, POINT*, int, int> setViewportOrg;
    DeviceContextMethod<POINT*, POINT*, int, int> offsetViewportOrg;
    DeviceContextMethod<SIZE*, SIZE*, int, int> setViewportExt;
    DeviceContextMethod<SIZE*, SIZE*, int, int, int, int> scaleViewportExt;
    DeviceContextMethod<SIZE*, SIZE*, int, int> setWindowExt;
    DeviceContextMethod<SIZE*, SIZE*, int, int, int, int> scaleWindowExt;
    DeviceContextMethod<int, LPRECT> getClipBox;
    DeviceContextMethod<BOOL, int, int> ptVisible;
    DeviceContextMethod<BOOL, const RECT*> rectVisible;
    DeviceContextMethod<BOOL, int, int, LPCSTR, int> textOut;
    DeviceContextMethod<BOOL, int, int, UINT, const RECT*, LPCSTR, UINT, const INT*> extTextOut;
    decltype(&dc_tabbed_text_out_10048c7a) tabbedTextOut;
    DeviceContextMethod<int, LPSTR, int, LPRECT, UINT> drawText;
    decltype(&dc_gray_string_10048cce) grayString;
    DeviceContextMethod<int, int, int, LPCSTR, LPVOID> escape;
};
static_assert(sizeof(FrameworkDeviceContextMethods) == 0x74);
static_assert(offsetof(FrameworkDeviceContextMethods, releaseAttributes) == 0x14);
static_assert(offsetof(FrameworkDeviceContextMethods, tabbedTextOut) == 0x64);

// The 29 slots at 1006BD10 and 1006BE00 differ only in the first two entries.
constexpr FrameworkDeviceContextMethods dc_methods_1006bd10{
    dc_runtime_class_1005e6c8, delete_dc_1005d3c3, serialize_pointer_map_10001370,
    set_dc_attributes_1005d504, set_dc_output_1005d50e, release_dc_attributes_1005d518, release_dc_output_1005d51d,
    save_dc_1005d522, restore_dc_1005d553, select_stock_dc_object_1005d591, select_dc_object_1005d5cd,
    set_dc_background_color_1005d613, set_dc_text_color_1005d670, set_dc_map_mode_1005d69f,
    set_dc_pair<POINT, SetViewportOrgEx, int, int>, set_dc_pair<POINT, OffsetViewportOrgEx, int, int>,
    set_dc_pair<SIZE, SetViewportExtEx, int, int>, set_dc_pair<SIZE, ScaleViewportExtEx, int, int, int, int>,
    set_dc_pair<SIZE, SetWindowExtEx, int, int>, set_dc_pair<SIZE, ScaleWindowExtEx, int, int, int, int>,
    call_dc_output<GetClipBox, LPRECT>, call_dc_output<PtVisible, int, int>, call_dc_output<RectVisible, const RECT*>,
    call_dc_output<TextOutA, int, int, LPCSTR, int>,
    call_dc_output<ExtTextOutA, int, int, UINT, const RECT*, LPCSTR, UINT, const INT*>,
    dc_tabbed_text_out_10048c7a, call_dc_output<DrawTextA, LPSTR, int, LPRECT, UINT>, dc_gray_string_10048cce,
    call_dc_output<Escape, int, int, LPCSTR, LPVOID>
};
constexpr FrameworkDeviceContextMethods temp_dc_methods_1006be00 = [] {
    auto methods = dc_methods_1006bd10;
    methods.runtimeClass = temp_dc_runtime_class_1005e74b;
    methods.destroy = delete_temp_dc_1005e726;
    return methods;
}();

FrameworkHandleMap* WINAPI dc_handle_map_1005d3df(BOOL create)
{
    return module_thread_handle_map(create, 0x1c, temp_dc_class_1006bbe8, offsetof(FrameworkDeviceContext, output), 2);
}

BOOL __fastcall attach_dc_1005d466(FrameworkDeviceContext* dc, void*, HDC handle)
{
    if (!handle) return FALSE;
    auto* const map = dc_handle_map_1005d3df(TRUE);
    dc->output = handle;
    pointer_map_slot_10057edd(map->permanent, handle) = dc;
    dc->methods->setAttributes(dc, nullptr, dc->output);
    return TRUE;
}

HDC __fastcall detach_dc_1005d49d(FrameworkDeviceContext* dc)
{
    const auto handle = dc->output;
    if (handle) {
        if (auto* const map = dc_handle_map_1005d3df(FALSE)) {
            remove_pointer_map_10057f2d(&map->permanent, nullptr, dc->output);
        }
    }
    dc->methods->releaseAttributes(dc, nullptr);
    dc->output = nullptr;
    return handle;
}

} // namespace

FrameworkDeviceContext* WINAPI dc_from_handle_1005d451(HDC handle)
{
    return static_cast<FrameworkDeviceContext*>(object_from_handle_1005cc75(dc_handle_map_1005d3df(TRUE), handle));
}

FrameworkDeviceContext* __fastcall construct_device_context_1005d3af(FrameworkDeviceContext* dc)
{
    *dc = {&dc_methods_1006bd10, nullptr, nullptr, FALSE};
    return dc;
}

void __fastcall destroy_device_context_1005d4ce(FrameworkDeviceContext* dc)
{
    dc->methods = &dc_methods_1006bd10;
    if (dc->output) DeleteDC(detach_dc_1005d49d(dc));
}

namespace {

void* __cdecl create_dc_1005e6b1()
{
    auto* const storage = framework_allocate_1005c1eb(sizeof(FrameworkDeviceContext));
    return storage ? construct_device_context_1005d3af(::new (storage) FrameworkDeviceContext) : nullptr;
}

void* __cdecl create_temp_dc_1005e700()
{
    auto* const storage = framework_pool_10082e78.allocate_10048ec2();
    if (!storage) return nullptr;
    auto* const dc = construct_device_context_1005d3af(::new (storage) FrameworkDeviceContext);
    dc->methods = &temp_dc_methods_1006be00;
    return dc;
}

void* __fastcall delete_dc_1005d3c3(void* object, void*, unsigned flags)
{
    destroy_device_context_1005d4ce(static_cast<FrameworkDeviceContext*>(object));
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

void* __fastcall delete_temp_dc_1005e726(void* object, void*, unsigned flags)
{
    destroy_device_context_1005d4ce(static_cast<FrameworkDeviceContext*>(object));
    if (flags & 1) framework_pool_10082e78.release_10048f51(object);
    return object;
}

struct ScopedDeviceContext {
    FrameworkDeviceContext dc;

    ScopedDeviceContext() { construct_device_context_1005d3af(&dc); }
    ~ScopedDeviceContext() noexcept(false) { destroy_device_context_1005d4ce(&dc); }
};

struct FrameworkPaintContext {
    ScopedDeviceContext base;
    HWND window;
    PAINTSTRUCT paint;

    explicit FrameworkPaintContext(const FrameworkWindow& owner);
    ~FrameworkPaintContext() noexcept(false);
};
static_assert(sizeof(FrameworkPaintContext) == 0x54 && offsetof(FrameworkPaintContext, base) == 0 &&
    offsetof(FrameworkPaintContext, window) == 0x10 && offsetof(FrameworkPaintContext, paint) == 0x14);

const FrameworkMapRuntimeClass paint_dc_class_1006bc70{
    "CPaintDC", sizeof(FrameworkPaintContext), 0xffff, nullptr, &dc_class_1006bc98, nullptr
};

const FrameworkMapRuntimeClass* __fastcall paint_dc_runtime_class_1005e6ce(void*) { return &paint_dc_class_1006bc70; }

void* __fastcall delete_paint_dc_1005da0c(void* object, void*, unsigned flags)
{
    static_cast<FrameworkPaintContext*>(object)->~FrameworkPaintContext();
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

constexpr FrameworkDeviceContextMethods paint_dc_methods_1006bd88 = [] {
    auto methods = dc_methods_1006bd10;
    methods.runtimeClass = paint_dc_runtime_class_1005e6ce;
    methods.destroy = delete_paint_dc_1005da0c;
    return methods;
}();

[[noreturn]] void __cdecl throw_framework_resource_exception_1005db63();

FrameworkPaintContext::FrameworkPaintContext(const FrameworkWindow& owner) // 1005D9B6
{
    base.dc.methods = &paint_dc_methods_1006bd88;
    window = owner.hwnd;
    if (!attach_dc_1005d466(&base.dc, nullptr, BeginPaint(window, &paint))) {
        throw_framework_resource_exception_1005db63();
    }
}

FrameworkPaintContext::~FrameworkPaintContext() noexcept(false) // 1005DA28
{
    base.dc.methods = &paint_dc_methods_1006bd88;
    EndPaint(window, &paint);
    detach_dc_1005d49d(&base.dc);
}

} // namespace

namespace {

FrameworkWindow* WINAPI permanent_window_10058dd9(HWND hwnd)
{
    auto* const map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(FALSE));
    return map ? static_cast<FrameworkWindow*>(lookup_pointer_map_10057eaa(&map->permanent, nullptr, hwnd)) : nullptr;
}

DWORD window_style_1005b43e(const FrameworkWindow&);

FrameworkWindow* top_level_owner_1005a2ad(FrameworkWindow* window)
{
    if (!window || !window->hwnd) return nullptr;
    auto hwnd = window->hwnd;
    for (;;) {
        HWND owner;
        if (const auto* permanent = permanent_window_10058dd9(hwnd)) {
            const auto* wrapper = window_from_handle_10058db2(
                permanent->owner ? permanent->owner : GetParent(permanent->hwnd));
            owner = wrapper ? wrapper->hwnd : nullptr;
        } else {
            owner = GetWindowLongA(hwnd, GWL_STYLE) & WS_CHILD ? GetParent(hwnd) : GetWindow(hwnd, GW_OWNER);
        }
        if (!owner) return window_from_handle_10058db2(hwnd);
        hwnd = owner;
    }
}

constexpr UINT activateTopLevelMessage = 0x36e;

void WINAPI forward_activation_10058b1a(FrameworkWindow* window, WPARAM wparam, FrameworkWindow* other)
{
    if (window_style_1005b43e(*window) & WS_CHILD) return;
    const auto* const owner = top_level_owner_1005a2ad(window);
    if (owner == top_level_owner_1005a2ad(other)) return;
    const HWND windows[]{window->hwnd, other ? other->hwnd : nullptr};
    SendMessageA(owner->hwnd, activateTopLevelMessage, wparam, reinterpret_cast<LPARAM>(windows));
}

BOOL WINAPI activate_on_cursor_error_10058b7b(FrameworkWindow* window, int hit, UINT mouseMessage)
{
    if (hit != HTERROR || (mouseMessage != WM_LBUTTONDOWN && mouseMessage != WM_MBUTTONDOWN
                          && mouseMessage != WM_RBUTTONDOWN)) return FALSE;
    const auto* const owner = top_level_owner_1005a2ad(window);
    if (!owner) return FALSE;
    auto* const popup = window_from_handle_10058db2(GetLastActivePopup(owner->hwnd));
    if (!popup || popup == window_from_handle_10058db2(GetForegroundWindow())) return FALSE;
    auto* const site = popup->controlSite;
    const auto enabled = site ? framework_method<BOOL (__thiscall*)(void*)>(site, 0xa4)(site)
                              : IsWindowEnabled(popup->hwnd);
    if (!enabled) return FALSE;
    SetForegroundWindow(popup->hwnd);
    return TRUE;
}

struct BorrowedColorWindow {
    FrameworkWindow window;

    BorrowedColorWindow() { construct_window_10058a14(&window); }
    ~BorrowedColorWindow() noexcept(false) { destroy_window_10059424(&window); }
};

struct ControlColorMessage {
    HWND child;
    HDC dc;
    UINT kind;
};

struct WindowMessageCall {
    const void* entry;
    FrameworkWindow* window;

    template<class Result = void, class... Args>
    Result operator()(Args... args) const
    {
        using Handler = Result (__fastcall*)(void*, void*, Args...);
        return load_framework_field<Handler>(entry, frameworkMessageEntrySize - sizeof(Handler))(
            window, nullptr, args...);
    }
};

} // namespace

// 10059B88. A matched entry is handled even if its message result is zero.
BOOL __fastcall dispatch_window_message_10059b88(
    void* object, void*, UINT message, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    LRESULT value = 0;
    if (message == WM_COMMAND) {
        if (!window->methods->onCommand(window, nullptr, wparam, lparam)) return FALSE;
        value = TRUE;
    } else if (message == WM_NOTIFY) {
        if (!reinterpret_cast<const NMHDR*>(lparam)->hwndFrom
            || !window->methods->onNotify(window, nullptr, wparam, lparam, &value)) return FALSE;
    } else if (message == WM_SETCURSOR && activate_on_cursor_error_10058b7b(
                   window, static_cast<short>(LOWORD(lparam)), HIWORD(lparam))) {
        value = TRUE;
    } else {
        if (message == WM_ACTIVATE) {
            forward_activation_10058b1a(window, wparam, window_from_handle_10058db2(reinterpret_cast<HWND>(lparam)));
        }
        const auto* const entry = lookup_window_message_entry_10059c23(window, message);
        if (!entry) return FALSE;

        const WindowMessageCall call{entry, window};
        if (message >= 0xc000) {
            value = call.operator()<LRESULT>(wparam, lparam);
        } else {
            const UINT lowWord = LOWORD(wparam), highWord = HIWORD(wparam);
            const UINT lowLong = LOWORD(lparam), highLong = HIWORD(lparam);
            const int x = static_cast<short>(lowLong), y = static_cast<short>(highLong);
            auto signature = load_framework_field<std::uintptr_t>(entry, offsetof(FrameworkMessageEntryFields, signature));
            if (load_framework_field<UINT>(entry, offsetof(FrameworkMessageEntryFields, first)) == WM_SETTINGCHANGE) {
                signature = LOBYTE(GetVersion()) < 4 ? 0x1f : 0x2f;
            }
            switch (signature) {
            case 0x01: value = call.operator()<BOOL>(dc_from_handle_1005d451(reinterpret_cast<HDC>(wparam))); break;
            case 0x02: value = call.operator()<BOOL>(static_cast<BOOL>(wparam)); break;
            case 0x03:
            case 0x08:
                value = call.operator()<int>(window_from_handle_10058db2(reinterpret_cast<HWND>(wparam)), x, highLong);
                break;
            case 0x04: {
                const auto& color = *reinterpret_cast<const ControlColorMessage*>(lparam);
                ScopedDeviceContext dc;
                dc.dc.output = color.dc;
                BorrowedColorWindow child;
                const auto hwnd = color.child;
                child.window.hwnd = hwnd;
                const auto kind = color.kind;
                auto* wrapped = permanent_window_10058dd9(hwnd);
                if (!wrapped) {
                    if (window->controlContainer) {
                        child.window.controlSite = lookup_pointer_map_10057eaa(
                            reinterpret_cast<FrameworkPointerMap*>(
                                static_cast<std::byte*>(window->controlContainer) + 0x20), nullptr, hwnd);
                    }
                    wrapped = &child.window;
                }
                value = reinterpret_cast<LRESULT>(call.operator()<HBRUSH>(static_cast<void*>(&dc.dc), wrapped, kind));
                dc.dc.output = nullptr;
                child.window.hwnd = nullptr;
                break;
            }
            case 0x05: {
                const auto& color = *reinterpret_cast<const ControlColorMessage*>(lparam);
                ScopedDeviceContext dc;
                dc.dc.output = color.dc;
                value = reinterpret_cast<LRESULT>(call.operator()<HBRUSH>(&dc.dc, color.kind));
                dc.dc.output = nullptr;
                break;
            }
            case 0x06:
                value = call.operator()<int>(lowWord, window_from_handle_10058db2(reinterpret_cast<HWND>(lparam)), highWord);
                break;
            case 0x07: value = call.operator()<int>(lowWord, highWord); break;
            case 0x09: value = call.operator()<int>(reinterpret_cast<void*>(lparam)); break;
            case 0x0a:
            case 0x21: value = call.operator()<LRESULT>(wparam, lparam); break;
            case 0x0b:
                value = call.operator()<LRESULT>(lowWord, highWord, menu_from_handle_1005c291(reinterpret_cast<HMENU>(lparam)));
                break;
            case 0x0c: call(); break;
            case 0x0d: call(static_cast<UINT>(wparam)); break;
            case 0x0e:
            case 0x12: call(static_cast<UINT>(wparam), lparam); break;
            case 0x0f: call(x, y); break;
            case 0x10: call(static_cast<UINT>(wparam), lowLong, highLong); break;
            case 0x11: call(static_cast<UINT>(wparam), static_cast<int>(lowLong), static_cast<int>(highLong)); break;
            case 0x13: {
                auto* const activated = window_from_handle_10058db2(reinterpret_cast<HWND>(wparam));
                auto* const deactivated = window_from_handle_10058db2(reinterpret_cast<HWND>(lparam));
                call(static_cast<BOOL>(window->hwnd == reinterpret_cast<HWND>(lparam)), deactivated, activated);
                break;
            }
            case 0x14: call(dc_from_handle_1005d451(reinterpret_cast<HDC>(wparam))); break;
            case 0x15: call(menu_from_handle_1005c291(reinterpret_cast<HMENU>(wparam))); break;
            case 0x16:
                call(menu_from_handle_1005c291(reinterpret_cast<HMENU>(wparam)), lowLong, static_cast<BOOL>(highLong));
                break;
            case 0x17: call(window_from_handle_10058db2(reinterpret_cast<HWND>(wparam))); break;
            case 0x18: call(window_from_handle_10058db2(reinterpret_cast<HWND>(wparam)), lowLong, highLong); break;
            case 0x19: call(window_from_handle_10058db2(reinterpret_cast<HWND>(wparam)), POINT{x, y}); break;
            case 0x1a: call(window_from_handle_10058db2(reinterpret_cast<HWND>(wparam)), reinterpret_cast<HANDLE>(lparam)); break;
            case 0x1b: call(static_cast<UINT>(wparam), window_from_handle_10058db2(reinterpret_cast<HWND>(lparam))); break;
            case 0x1c:
                call(lowWord, window_from_handle_10058db2(reinterpret_cast<HWND>(lparam)), static_cast<BOOL>(highWord));
                break;
            case 0x1d:
                call(static_cast<UINT>(static_cast<short>(lowWord)), static_cast<UINT>(static_cast<short>(highWord)),
                     window_from_handle_10058db2(reinterpret_cast<HWND>(lparam)));
                break;
            case 0x1e: call(static_cast<UINT>(static_cast<short>(lowWord)), static_cast<UINT>(static_cast<short>(highWord))); break;
            case 0x1f: call(reinterpret_cast<char*>(lparam)); break;
            case 0x20:
                call(static_cast<int>(wparam), reinterpret_cast<void*>(lparam));
                value = TRUE;
                break;
            case 0x22: value = call.operator()<UINT>(POINT{x, y}); break;
            case 0x23: value = call.operator()<UINT>(); break;
            case 0x24: call(reinterpret_cast<WINDOWPOS*>(lparam)); break;
            case 0x25: call(static_cast<BOOL>(wparam), reinterpret_cast<NCCALCSIZE_PARAMS*>(lparam)); break;
            case 0x2a: value = call.operator()<BOOL>(reinterpret_cast<HELPINFO*>(lparam)); break;
            case 0x2b:
                call(static_cast<UINT>(wparam), reinterpret_cast<RECT*>(lparam));
                value = TRUE;
                break;
            case 0x2c: call(window_from_handle_10058db2(reinterpret_cast<HWND>(lparam))); break;
            case 0x2d:
                value = call.operator()<BOOL>(
                    window_from_handle_10058db2(reinterpret_cast<HWND>(wparam)), reinterpret_cast<COPYDATASTRUCT*>(lparam));
                break;
            case 0x2e:
                // This stock wheel case passes the full LPARAM in the point's second slot.
                value = call.operator()<BOOL>(
                    lowWord, static_cast<short>(highWord), POINT{static_cast<LONG>(lowLong), static_cast<LONG>(lparam)});
                if (!value) return FALSE;
                break;
            case 0x2f: call(static_cast<UINT>(wparam), reinterpret_cast<const char*>(lparam)); break;
            case 0x30: call(lowWord, highWord, reinterpret_cast<HMENU>(lparam)); break;
            case 0x31: call(static_cast<UINT>(wparam), POINT{x, y}); break;
            default: break; // The stock switch treats unused tags as handled with a zero result.
            }
        }
    }
    if (result) *result = value;
    return TRUE;
}

void __cdecl initialize_insert_after_top_1005891c()
{
    construct_window_10058a52(&insert_after_top_10082c10, nullptr, HWND_TOP);
    crt_atexit_10049414(finish_insert_after_window<insert_after_top_10082c10, 0x01>); // 1005893F
}

void __cdecl initialize_insert_after_bottom_1005895a()
{
    construct_window_10058a52(&insert_after_bottom_10082bd0, nullptr, HWND_BOTTOM);
    crt_atexit_10049414(finish_insert_after_window<insert_after_bottom_10082bd0, 0x02>); // 1005897D
}

void __cdecl initialize_insert_after_topmost_10058998()
{
    construct_window_10058a52(&insert_after_topmost_10082b90, nullptr, HWND_TOPMOST);
    crt_atexit_10049414(finish_insert_after_window<insert_after_topmost_10082b90, 0x04>); // 100589BB
}

void __cdecl initialize_insert_after_notopmost_100589d6()
{
    construct_window_10058a52(&insert_after_notopmost_10082b50, nullptr, HWND_NOTOPMOST);
    crt_atexit_10049414(finish_insert_after_window<insert_after_notopmost_10082b50, 0x08>); // 100589F9
}

// 0x1005CB0D nests the temporary map lock for the current module and thread.
void __cdecl retain_framework_locks_1005cb0d()
{
    auto* const thread = framework_module_thread_1005f6e6();
    store_framework_field(thread, 0x10, load_framework_field<DWORD>(thread, 0x10) + 1);
}

// 0x1005CB16. Only the release of the outer lock clears temporary maps.
BOOL WINAPI release_framework_locks_1005cb16(int kind)
{
    auto* const moduleThread = framework_module_thread_1005f6e6();
    const auto depth = load_framework_field<DWORD>(moduleThread, 0x10);
    if (!depth) return FALSE;
    store_framework_field(moduleThread, 0x10, depth - 1);
    if (depth != 1) return TRUE;

    if (kind) {
        if (kind != -1) {
            auto* app = load_framework_field<FrameworkApp*>(framework_module_thread_1005f6e6(), 4);
            if (!app) app = framework_module_1005f6c0()->app;
            if (app) {
                using Callback = void (WINAPI*)(BOOL, BOOL);
                if (const auto callback = load_framework_field<Callback>(app, 0x54)) callback(FALSE, FALSE);
            }
        }
        constexpr std::size_t offsets[]{0x20, 0x1c, 0x18, 0x14, 0x24};
        for (auto offset : offsets) {
            clear_framework_temporary_map_1005cd34(load_framework_field<void*>(moduleThread, offset));
        }
    }

    auto* const app = framework_module_1005f6c0()->app;
    auto* const thread = framework_thread_1005f489();
    if (app) {
        auto* const buffer = load_framework_field<void*>(thread, 0x0c);
        bool needsReserve = !buffer;
        if (buffer) {
            const auto size = crt_heap_size_1004c7d4(buffer);
            needsReserve = size < load_framework_field<DWORD>(app, 0xb8);
        }
        if (needsReserve && load_framework_field<DWORD>(app, 0xb8)) {
            std::uint32_t previousSize = 0;
            if (auto* const previous = load_framework_field<void*>(thread, 0x0c)) {
                previousSize = crt_heap_size_1004c7d4(previous);
                crt_free_1004be04(load_framework_field<void*>(thread, 0x0c));
            }
            auto* const reserve = crt_allocate_1004bd78(load_framework_field<DWORD>(app, 0xb8));
            store_framework_field(thread, 0x0c, reserve);
            if (!reserve && previousSize) {
                store_framework_field(thread, 0x0c, crt_allocate_1004bd78(previousSize));
            }
        }
    }
    return load_framework_field<DWORD>(moduleThread, 0x10) != 0;
}

void WINAPI register_framework_module_1005f384(HINSTANCE instance)
{
    if (tlsManager_10082f10) tlsManager_10082f10->assign_owner_1005f10f(instance);
}

void WINAPI unregister_framework_module_1005f39a(HINSTANCE instance, BOOL allThreads)
{
    if (tlsManager_10082f10) tlsManager_10082f10->delete_thread_values_1005f1e9(instance, allThreads);
}

void WINAPI detach_framework_thread_1005c568(HINSTANCE instance)
{
    retain_framework_locks_1005cb0d();
    release_framework_locks_1005cb16(-1);
    if (!instance) {
        if (auto* thread = existing_tls_value(threadStateSlot_10082f4c)) {
            if (release_thread_state_object(thread)) {
                store_framework_field(thread, 0xcc, static_cast<void*>(nullptr));
            }
        }
    }
    unregister_framework_module_1005f39a(instance, FALSE);
}

struct FrameworkWindowState {
    FrameworkDelete const* methods;
    HBRUSH dialogBrush;
    COLORREF dialogText;
    DWORD reserved;
};
static_assert(sizeof(FrameworkWindowState) == 0x10 && offsetof(FrameworkWindowState, dialogBrush) == 4);

namespace {
std::atomic<FrameworkWindowState*> windowState_10082f00{};
void* __fastcall delete_framework_window_state_1005e95c(void*, void*, unsigned);
FrameworkDelete const windowStateMethods_1006c118[]{delete_framework_window_state_1005e95c};

void clear_framework_brush_1005dcd1(HBRUSH& brush) {
    if (brush) {
        DeleteObject(brush);
        brush = nullptr;
    }
}

void* __fastcall delete_framework_window_state_1005e95c(void* storage, void*, unsigned flags) {
    auto& state = *static_cast<FrameworkWindowState*>(storage);
    state.methods = windowStateMethods_1006c118;
    clear_framework_brush_1005dcd1(state.dialogBrush);
    if (flags & 1) LocalFree(storage);
    return storage;
}

FrameworkWindowState* __cdecl create_framework_window_state_1005e4e8() {
    auto* const state = allocate_framework_record<FrameworkWindowState>();
    state->methods = windowStateMethods_1006c118;
    return state;
}

void __cdecl destroy_framework_window_state_1005ec7a() {
    if (auto* state = windowState_10082f00.load(std::memory_order_relaxed)) delete_framework_record(state);
}

bool is_framework_combo_box_1005db8f(HWND control, int style) {
    if (!control || (GetWindowLongA(control, GWL_STYLE) & 0xf) != style) return false;
    char name[12];
    GetClassNameA(control, name, 10);
    return lstrcmpiA(name, "combobox") == 0;
}
}

FrameworkWindowState* __cdecl framework_window_state() {
    return get_process_cell_1005f304(windowState_10082f00, create_framework_window_state_1005e4e8);
}

BOOL WINAPI apply_framework_dialog_brush_1005a9c3(HDC dc, HWND control, UINT type, HBRUSH brush, COLORREF text) {
    if (!dc || !brush || type == CTLCOLOR_MSGBOX || type == CTLCOLOR_EDIT || type == CTLCOLOR_SCROLLBAR)
        return FALSE;
    if (type == CTLCOLOR_LISTBOX && !is_framework_combo_box_1005db8f(control, CTLCOLOR_LISTBOX)) return FALSE;
    LOGBRUSH info;
    GetObjectA(brush, sizeof(info), &info);
    SetBkColor(dc, info.lbColor);
    SetTextColor(dc, text == CLR_INVALID ? GetSysColor(COLOR_WINDOWTEXT) : text);
    return TRUE;
}

struct FrameworkAuxData {
    int scrollWidth, scrollHeight;
    int iconWidth, iconHeight;
    int borderWidth, borderHeight;
    int dpiX, dpiY;
    HBRUSH frameBrush, buttonBrush;
    COLORREF face, shadow, highlight, text, frame;
    HCURSOR waitCursor, arrowCursor;
    DWORD reserved44, reserved48, reserved4c;
    HBRUSH patternBrush;
    DWORD version, nonNt, version4, preVersion4, version4Copy, adjustedScroll;
};
static_assert(sizeof(FrameworkAuxData) == 0x6c && offsetof(FrameworkAuxData, patternBrush) == 0x50);
FrameworkAuxData framework_aux_data_10083288;

namespace {
void refresh_framework_colors_1005d268(FrameworkAuxData& aux) {
    aux.face = GetSysColor(COLOR_BTNFACE);
    aux.shadow = GetSysColor(COLOR_BTNSHADOW);
    aux.highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
    aux.text = GetSysColor(COLOR_BTNTEXT);
    aux.frame = GetSysColor(COLOR_WINDOWFRAME);
    aux.buttonBrush = GetSysColorBrush(COLOR_BTNFACE);
    aux.frameBrush = GetSysColorBrush(COLOR_WINDOWFRAME);
}

void refresh_framework_metrics_1005d2ac(FrameworkAuxData& aux) {
    aux.iconWidth = GetSystemMetrics(SM_CXICON);
    aux.iconHeight = GetSystemMetrics(SM_CYICON);
    if (!aux.adjustedScroll) {
        aux.scrollWidth = GetSystemMetrics(SM_CXVSCROLL);
        aux.scrollHeight = GetSystemMetrics(SM_CYHSCROLL);
        aux.adjustedScroll = 0;
    } else if (aux.version4) {
        aux.scrollWidth = GetSystemMetrics(SM_CXVSCROLL) + 1;
        aux.scrollHeight = GetSystemMetrics(SM_CYHSCROLL) + 1;
        aux.adjustedScroll = 1;
    }
    const auto dc = GetDC(nullptr);
    aux.dpiX = GetDeviceCaps(dc, LOGPIXELSX);
    aux.dpiY = GetDeviceCaps(dc, LOGPIXELSY);
    ReleaseDC(nullptr, dc);
}

void __cdecl destroy_framework_aux_data_1005ff1b() {
    clear_framework_brush_1005dcd1(framework_aux_data_10083288.patternBrush);
}
}

// 1005FBA3 initializes the system cache, then registers its owned brush.
void __cdecl initialize_framework_aux_data_1005fba3() {
    auto& aux = framework_aux_data_10083288;
    const DWORD version = GetVersion();
    aux.version = ((version & 0xffu) << 8) | ((version >> 8) & 0xffu);
    aux.nonNt = version >> 31;
    aux.version4 = (version & 0xffu) >= 4;
    aux.preVersion4 = !aux.version4;
    aux.version4Copy = aux.version4;
    aux.adjustedScroll = aux.version4 && GetProcessVersion(0) >= 0x40000;
    refresh_framework_metrics_1005d2ac(aux);
    aux.buttonBrush = nullptr;
    refresh_framework_colors_1005d268(aux);
    aux.waitCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(0x7f02));
    aux.arrowCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(0x7f00));
    aux.patternBrush = nullptr;
    aux.reserved44 = 0;
    aux.borderWidth = aux.borderHeight = 1 + (aux.version4 != 0);
    crt_atexit_10049414(destroy_framework_aux_data_1005ff1b);
}

struct Ctl3dState {
    FrameworkDelete const* methods;
    std::uint32_t reserved_04;
    HMODULE library;
    std::uint32_t reserved_0c;
    BOOL (WINAPI* unregister_module)(HINSTANCE);
    BOOL (WINAPI* register_module)(HINSTANCE);
    void (WINAPI* exit_thread)();
    std::byte window_callbacks[0x14];
};
static_assert(sizeof(Ctl3dState) == 0x30 && offsetof(Ctl3dState, exit_thread) == 0x18);

std::atomic<Ctl3dState*> ctl3d_state_10083284{};
FrameworkTlsSlot ctl3d_thread_slot_10083280;

namespace {
void* __fastcall delete_ctl3d_state_1005e52e(void*, void*, unsigned);
void* __fastcall delete_ctl3d_thread_1005ed5b(void*, void*, unsigned);
FrameworkDelete const ctl3d_methods_1006ba20[]{delete_ctl3d_state_1005e52e};
FrameworkDelete const ctl3d_thread_methods_1006c268[]{delete_ctl3d_thread_1005ed5b};

void* __fastcall delete_ctl3d_state_1005e52e(void* object, void*, unsigned flags) {
    auto* state = static_cast<Ctl3dState*>(object);
    state->methods = ctl3d_methods_1006ba20;
    if (state->unregister_module) state->unregister_module(nullptr);
    if (state->library) FreeLibrary(state->library);
    if (flags & 1) LocalFree(object);
    return object;
}

void* __fastcall delete_ctl3d_thread_1005ed5b(void* object, void*, unsigned flags) {
    store_framework_field(object, 0, ctl3d_thread_methods_1006c268 + 0);
    if (auto* state = ctl3d_state_10083284.load(std::memory_order_relaxed)) {
        if (const auto exit = state->exit_thread) exit();
    }
    if (flags & 1) LocalFree(object);
    return object;
}

Ctl3dState* __cdecl create_ctl3d_state_1005e519() {
    auto* const state = allocate_framework_record<Ctl3dState>();
    state->methods = ctl3d_methods_1006ba20;
    return state;
}

void* __cdecl create_ctl3d_thread_1005ed46() {
    auto* const table = allocate_framework_record<FrameworkDelete const*>();
    *table = ctl3d_thread_methods_1006c268;
    return table;
}

LRESULT CALLBACK filter_framework_message_1005c8c5(int code, WPARAM word, LPARAM value) {
    if (!load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14) && (code >= 0 || code == 0x8001)) {
        auto* app = load_framework_field<FrameworkApp*>(framework_module_thread_1005f6e6(), 4);
        if (!app) app = framework_module_1005f6c0()->app;
        if (app) {
            using Filter = LRESULT (__thiscall*)(FrameworkApp*, int, LPARAM);
            return framework_method<Filter>(app, 0x70)(app, code, value);
        }
    }
    const auto hook = load_framework_field<HHOOK>(framework_thread_1005f489(), 0x30);
    return CallNextHookEx(hook, code, word, value);
}

void install_framework_hooks_1005c509() {
    if (load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) return;
    auto* const thread = framework_thread_1005f489();
    const auto hook = SetWindowsHookExA(WH_MSGFILTER, filter_framework_message_1005c8c5, nullptr, GetCurrentThreadId());
    store_framework_field(thread, 0x30, hook);
    auto* const state = get_process_cell_1005f304(ctl3d_state_10083284, create_ctl3d_state_1005e519);
    if (const auto bind = state->register_module) bind(load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 8));
    ctl3d_thread_slot_10083280.get_1005f242(create_ctl3d_thread_1005ed46);
}

bool framework_lead_byte(BYTE byte) {
    return (static_cast<volatile BYTE&>(crt_multibyte_type_10083940[byte + 1]) & 4) != 0;
}

// 1004C355 and 1004C598. A lead and trail byte form one character.
template<bool First>
char* find_framework_path_byte(char* path, unsigned target) {
    if (!crt_multibyte_enabled_1008383c) {
        if constexpr (First) return std::strchr(path, target);
        else return std::strrchr(path, target);
    }
    char* found = nullptr;
    crt_lock_1004cefe(0x19);
    for (;;) {
        const auto lead = static_cast<BYTE>(*path);
        unsigned character = lead;
        unsigned width = 1;
        if (framework_lead_byte(lead)) {
            const auto trail = static_cast<BYTE>(path[1]);
            if (!trail) break;
            character = static_cast<unsigned>(lead) << 8 | trail;
            width = 2;
        }
        if (character == target) {
            found = path;
            if constexpr (First) break;
        }
        if (!lead) break;
        path += width;
    }
    crt_unlock_1004cf5f(0x19);
    return found;
}

const char* next_framework_path_byte(const char* path) {
    return path + 1 + static_cast<unsigned>(framework_lead_byte(static_cast<BYTE>(*path)));
}

void copy_framework_base_name_1005f8fa(const char* path, char* base) {
    auto* last = path;
    for (; *path; path = next_framework_path_byte(path)) {
        if (*path == '\\' || *path == '/' || *path == ':') last = next_framework_path_byte(path);
    }
    lstrcpynA(base, last, MAX_PATH);
}
}

// 1004C522. Search is case-sensitive and starts only at character boundaries.
const char* find_framework_substring_1004c522(const char* text, const char* token)
{
    if (!crt_multibyte_enabled_1008383c) return std::strstr(text, token);
    const auto length = std::strlen(text);
    const auto width = std::strlen(token);
    if (width > length) return nullptr;
    const auto* last = text + (length - width);
    while (text <= last && *text) {
        if (std::memcmp(text, token, width) == 0) return text;
        if (text == last) break;
        text = next_framework_path_byte(text);
    }
    return nullptr;
}

const char* find_framework_colon_1004c355(const char* text)
{
    return find_framework_path_byte<true>(const_cast<char*>(text), ':');
}

int WINAPI load_framework_string_1005d388(UINT id, char* buffer, int capacity) {
    const auto resource = load_framework_field<HMODULE>(framework_module_1005f6c0(), 0xc);
    const auto length = LoadStringA(resource, id, buffer, capacity);
    if (!length) *buffer = '\0';
    return length;
}

CResourceException resource_exception_10082db8;
CUserException user_exception_10082d20;
CMemoryException memory_exception_100831e8;
CNotSupportedException not_supported_exception_10083150;

namespace {
const FrameworkMapRuntimeClass exception_class_1006c340{
    "CException", sizeof(CException), 0xffff, nullptr, &objectClass_1006c2b0, nullptr
};

struct SimpleExceptionMethods {
    const FrameworkMapRuntimeClass* (__fastcall* runtimeClass)(void*);
    FrameworkDelete destroy;
    decltype(&serialize_pointer_map_10001370) serialize;
    BOOL (__fastcall* getErrorMessage)(CSimpleException*, void*, char*, UINT, UINT*);
    int (__fastcall* reportError)(CSimpleException*, void*, UINT, UINT);
};

BOOL __fastcall get_error_message_10057a42(CSimpleException* error, void*, char* output, UINT capacity, UINT* help) {
    if (help) *help = 0;
    if (!error->loaded) {
        error->loaded = TRUE;
        error->available = load_framework_string_1005d388(error->resource, error->message, sizeof error->message) != 0;
    }
    if (error->available) lstrcpynA(output, error->message, capacity);
    else *output = '\0';
    return error->available;
}

void* current_framework_win_thread_1005c4f4() {
    auto* const thread = load_framework_field<void*>(framework_module_thread_1005f6e6(), 4);
    return thread ? thread : framework_module_1005f6c0()->app;
}

void* __cdecl active_framework_window_10048907() {
    auto* const thread = current_framework_win_thread_1005c4f4();
    using GetWindow = void* (__thiscall*)(void*);
    return thread ? framework_method<GetWindow>(thread, 0x74)(thread) : nullptr;
}

void enable_framework_modal_1005def6(BOOL enable) {
    auto* window = active_framework_window_10048907();
    using IsFrame = BOOL (__thiscall*)(void*);
    if (!window || !framework_method<IsFrame>(window, 0xb0)(window)) return;
    auto* owner = load_framework_field<void*>(window, 0x68);
    using Enable = void (__thiscall*)(void*, BOOL);
    if (owner) framework_method<Enable>(owner, 0x64)(owner, enable);
}

HWND framework_safe_owner_1005e09c(HWND requested, HWND& disabled) {
    auto owner = requested;
    if (!owner) {
        auto* window = load_framework_field<FrameworkWindow*>(framework_thread_1005f489(), 0xc4);
        if (!window) window = static_cast<FrameworkWindow*>(active_framework_window_10048907());
        if (window) owner = window->hwnd;
    }
    while (owner && (GetWindowLongA(owner, GWL_STYLE) & WS_CHILD)) owner = GetParent(owner);
    auto top = owner;
    while (top) {
        const auto parent = GetParent(top);
        if (!parent) break;
        top = parent;
    }
    if (!requested && owner) owner = GetLastActivePopup(owner);
    if (top && IsWindowEnabled(top) && top != owner) {
        disabled = top;
        EnableWindow(top, FALSE);
    } else {
        disabled = nullptr;
    }
    return owner;
}

static int __fastcall app_message_box_1005df24(FrameworkApp* app, void*, const char* text, UINT flags, UINT help) {
    enable_framework_modal_1005def6(FALSE);
    HWND disabled;
    const auto owner = framework_safe_owner_1005e09c(nullptr, disabled);
    auto* context = owner ? reinterpret_cast<DWORD*>(SendMessageA(disabled, 0x376, 0, 0)) : nullptr;
    if (!context && app) {
        context = reinterpret_cast<DWORD*>(reinterpret_cast<std::byte*>(app) + 0x9c);
    }
    const auto priorHelp = context ? *context : 0u;
    if (context && help) *context = help + 0x30000;
    if (!(flags & MB_ICONMASK)) {
        switch (flags & MB_TYPEMASK) {
        case MB_OK: case MB_OKCANCEL: case MB_YESNOCANCEL: case MB_YESNO:
            flags |= MB_ICONEXCLAMATION;
        }
    }
    char title[MAX_PATH];
    const char* caption;
    if (app) {
        caption = load_framework_field<const char*>(app, 0x78);
    } else {
        GetModuleFileNameA(nullptr, title, MAX_PATH);
        caption = title;
    }
    const int result = MessageBoxA(owner, text, caption, flags);
    if (context) *context = priorHelp;
    if (disabled) EnableWindow(disabled, TRUE);
    enable_framework_modal_1005def6(TRUE);
    return result;
}

int WINAPI show_framework_message_1005e00b(const char* text, UINT flags, UINT help) {
    if (auto* const app = framework_module_1005f6c0()->app) {
        using MessageBox = int (__thiscall*)(FrameworkApp*, const char*, UINT, UINT);
        return framework_method<MessageBox>(app, 0x8c)(app, text, flags, help);
    }
    return app_message_box_1005df24(nullptr, nullptr, text, flags, help);
}

int WINAPI report_resource_message_1005e043(UINT id, UINT flags, UINT help) {
    struct Text {
        char* data = empty_cstring_chars_1007e2ec;
        ~Text() { destroy_framework_string_1005bd0c(data); }
    } text;
    char buffer[0x100];
    int capacity = sizeof buffer;
    if (capacity - load_framework_string_1005d388(id, buffer, capacity) > 2) {
        construct_framework_literal(text.data, buffer);
    } else {
        do {
            capacity *= 2;
            auto* old = text.data;
            allocate_cstring_1005bb79(text.data, capacity - 1);
            destroy_framework_string_1005bd0c(old);
        } while (capacity - load_framework_string_1005d388(id, text.data, capacity) <= 2);
        reinterpret_cast<CStringData*>(text.data)[-1].length = lstrlenA(text.data);
    }
    return show_framework_message_1005e00b(text.data, flags, help == UINT_MAX ? id : help);
}

int __fastcall report_error_1005ce48(CSimpleException* error, void*, UINT flags, UINT fallback) {
    char message[0x200];
    UINT help;
    const auto* methods = static_cast<const SimpleExceptionMethods*>(error->methods);
    if (methods->getErrorMessage(error, nullptr, message, sizeof message, &help)) {
        return show_framework_message_1005e00b(message, flags, help);
    }
    return report_resource_message_1005e043(fallback ? fallback : 0xf020, flags, help);
}

template<auto& Owner>
struct ExceptionRegistration {
    using Exception = std::remove_reference_t<decltype(Owner)>;
    template<const FrameworkMapRuntimeClass& Class>
    static const FrameworkMapRuntimeClass* __fastcall runtime_class(void*) { return &Class; }

    template<const FrameworkMapRuntimeClass& Class>
    static void* __fastcall destroy(void* object, void*, unsigned flags) {
        static_cast<Exception*>(object)->methods = &methods<Class>;
        if (flags & 1) crt_free_1004be04(object);
        return object;
    }

    template<const FrameworkMapRuntimeClass& Class>
    static constexpr SimpleExceptionMethods methods{
        runtime_class<Class>, destroy<Class>, serialize_pointer_map_10001370,
        get_error_message_10057a42, report_error_1005ce48
    };

    template<const FrameworkMapRuntimeClass& Class, UINT Resource>
    static void initialize() {
        Owner.autoDelete = 0;
        Owner.loaded = Owner.available = FALSE;
        Owner.resource = Resource;
        Owner.methods = &methods<Class>;
        crt_atexit_10049414([] { destroy<Class>(&Owner, nullptr, 0); });
    }
};

const FrameworkMapRuntimeClass resource_class_1006bce0{
    "CResourceException", 0x98, 0xffff, nullptr, &exception_class_1006c340, nullptr
};
const FrameworkMapRuntimeClass user_class_1006bcb8{
    "CUserException", 0x98, 0xffff, nullptr, &exception_class_1006c340, nullptr
};
const FrameworkMapRuntimeClass memory_class_1006c310{
    "CMemoryException", 0x98, 0xffff, nullptr, &exception_class_1006c340, nullptr
};
const FrameworkMapRuntimeClass not_supported_class_1006c2e0{
    "CNotSupportedException", 0x98, 0xffff, nullptr, &exception_class_1006c340, nullptr
};

[[noreturn]] void __cdecl throw_framework_resource_exception_1005db63()
{
    throw &resource_exception_10082db8;
}
}

void __cdecl initialize_resource_exception_1005e647() {
    ExceptionRegistration<resource_exception_10082db8>::initialize<resource_class_1006bce0, 0xf022>();
}
void __cdecl initialize_user_exception_1005e67f() {
    ExceptionRegistration<user_exception_10082d20>::initialize<user_class_1006bcb8, 0xf024>();
}
void __cdecl initialize_memory_exception_1005fa7a() {
    ExceptionRegistration<memory_exception_100831e8>::initialize<memory_class_1006c310, 0xf023>();
}
void __cdecl initialize_not_supported_exception_1005fab2() {
    ExceptionRegistration<not_supported_exception_10083150>::initialize<not_supported_class_1006c2e0, 0xf021>();
}

[[noreturn]] void __cdecl throw_framework_memory_exception_10057a85() {
    throw &memory_exception_100831e8;
}

[[noreturn]] void __cdecl throw_framework_not_supported_10057a9e() {
    throw &not_supported_exception_10083150;
}

namespace {
void initialize_framework_app_names_1005f7dd(FrameworkApp* app) {
    auto* const module = framework_module_1005f6c0();
    store_framework_field(module, 8, load_framework_field<HINSTANCE>(app, 0x68));
    store_framework_field(module, 0xc, load_framework_field<HINSTANCE>(app, 0x68));
    char path[MAX_PATH], base[MAX_PATH], title[256];
    GetModuleFileNameA(load_framework_field<HINSTANCE>(app, 0x68), path, MAX_PATH);
    auto* const extension = find_framework_path_byte<false>(path, '.');
    *extension = '\0';
    copy_framework_base_name_1005f8fa(path, base);
    if (!load_framework_field<char*>(app, 0x88)) store_framework_field(app, 0x88, duplicate_app_name(base));
    if (!load_framework_field<char*>(app, 0x78)) {
        const auto* name = load_framework_string_1005d388(0xe000, title, sizeof title) ?
            title : load_framework_field<char*>(app, 0x88);
        store_framework_field(app, 0x78, duplicate_app_name(name));
    }
    store_framework_field(module, 0x10, load_framework_field<char*>(app, 0x78));
    if (!load_framework_field<char*>(app, 0x8c)) {
        lstrcpyA(extension, ".HLP");
        store_framework_field(app, 0x8c, duplicate_app_name(path));
        *extension = '\0';
    }
    if (!load_framework_field<char*>(app, 0x90)) {
        lstrcatA(base, ".INI");
        store_framework_field(app, 0x90, duplicate_app_name(base));
    }
}
}

// SierraPt 1005F77A publishes the module before setting up its app.
BOOL WINAPI initialize_framework_1005f77a(HINSTANCE instance, HINSTANCE previous, const char* commandLine, int show) {
    SetErrorMode(SetErrorMode(0) | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
    auto* const module = framework_module_1005f6c0();
    store_framework_field(module, 8, instance);
    store_framework_field(module, 0xc, instance);
    if (auto* app = framework_module_1005f6c0()->app) {
        store_framework_field(app, 0x68, instance);
        store_framework_field(app, 0x6c, previous);
        store_framework_field(app, 0x70, commandLine);
        store_framework_field(app, 0x74, show);
        initialize_framework_app_names_1005f7dd(app);
    }
    if (!load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) install_framework_hooks_1005c509();
    return TRUE;
}

// 1005EC63 registers cleanup without creating the window state.
void __cdecl register_framework_window_state_1005ec63() {
    crt_atexit_10049414(destroy_framework_window_state_1005ec7a);
}

void __cdecl register_ctl3d_thread_cleanup_1005fb61() {
    crt_atexit_10049414([] { destroy_tls_slot(ctl3d_thread_slot_10083280); });
}

void __cdecl register_ctl3d_process_cleanup_1005fb82() {
    crt_atexit_10049414([] {
        if (auto* state = ctl3d_state_10083284.load(std::memory_order_relaxed)) delete_framework_record(state);
    });
}

// SierraPt 1005FE66 unregisters classes before calling app and thread cleanup.
void __cdecl terminate_framework_1005fe66() {
    auto* const classes = reinterpret_cast<char*>(framework_module_1005f6c0()) + 0x34;
    enter_framework_lock_1005f9e3(1);
    for (auto* name = classes; *name;) {
        auto* const end = std::strchr(name, '\n');
        *end = '\0';
        const auto instance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 8);
        UnregisterClassA(name, instance);
        name = end + 1;
    }
    *classes = '\0';
    leave_framework_lock_1005fa53(1);

    if (auto* app = framework_module_1005f6c0()->app) {
        using Cleanup = void (WINAPI*)(BOOL, BOOL);
        if (const auto cleanup = load_framework_field<Cleanup>(app, 0x54)) cleanup(TRUE, FALSE);
    }
    auto* const thread = framework_thread_1005f489();
    if (auto* object = load_framework_field<void*>(thread, 0xcc)) {
        using Stop = BOOL (__thiscall*)(void*);
        if (framework_method<Stop>(object, 0xb8)(object)) {
            store_framework_field(thread, 0xcc, static_cast<void*>(nullptr));
        }
    }
    if (load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14) == 0) {
        for (auto offset : {0x30u, 0x2cu}) {
            if (const auto handle = load_framework_field<HHOOK>(thread, offset)) {
                UnhookWindowsHookEx(handle);
                store_framework_field(thread, offset, static_cast<HHOOK>(nullptr));
            }
        }
    }
}

void __cdecl initialize_framework_thread_slot_1005f499()
{
    crt_atexit_10049414([] { destroy_tls_slot(threadStateSlot_10082f4c); });
}

void __cdecl initialize_framework_module_cell_1005f69a()
{
    crt_atexit_10049414([] {
        if (auto* module = defaultModule_10082f48.load(std::memory_order_relaxed)) {
            delete_framework_record(module);
        }
    });
}

// 0x100488EC registers 0x100488D9 after the two slot cleanup callbacks.
void __cdecl initialize_framework_tls_100488ec()
{
    ++tlsReferences_10082f0c;
    tlsExitStatus_10081318 = static_cast<BYTE>(crt_atexit_10049414([] {
        unregister_framework_module_1005f39a(nullptr, TRUE);
        destroy_module_locks_1005f995();
        if ((!tlsReferences_10082f0c || !--tlsReferences_10082f0c) && tlsManager_10082f10) {
            tlsManager_10082f10->destroy_1005ee43();
            tlsManager_10082f10 = nullptr;
        }
    }));
}

// 0x1005E977 publishes the app to the thread before the module.
FrameworkApp* __thiscall FrameworkApp::construct_1005e977(const char* name)
{
    construct_win_thread(*this);
    methods = framework_app_vtable_1006c120;
    try {
        store_framework_field(this, 0x78, duplicate_app_name(name));
        auto* const module = framework_module_1005f6c0();
        store_framework_field(module_thread(module), 4, this);
        store_framework_field(this, 0x28, GetCurrentThread());
        store_framework_field(this, 0x2c, GetCurrentThreadId());
        store_framework_field(module, 4, this);

        store_framework_field(this, 0x68, DWORD{0});
        store_framework_field(this, 0x8c, DWORD{0});
        store_framework_field(this, 0x90, DWORD{0});
        store_framework_field(this, 0x7c, DWORD{0});
        store_framework_field(this, 0x88, DWORD{0});
        store_framework_field(this, 0xa8, DWORD{0});
        store_framework_field(this, 0x80, DWORD{0});
        store_framework_field(this, 0xb2, WORD{0});
        store_framework_field(this, 0xb0, WORD{0});
        store_framework_field(this, 0x70, DWORD{0});
        store_framework_field(this, 0xac, DWORD{0});
        store_framework_field(this, 0xa0, DWORD{0});
        store_framework_field(this, 0xa4, DWORD{0});
        store_framework_field(this, 0x94, DWORD{0});
        store_framework_field(this, 0x98, DWORD{0});
        store_framework_field(this, 0xb4, DWORD{0});
        store_framework_field(this, 0xbc, DWORD{0});
        store_framework_field(this, 0x84, DWORD{0});
        store_framework_field(this, 0xb8, DWORD{0x200});
    } catch (...) {
        destroy_win_thread(this);
        throw;
    }
    return this;
}

// 0x1005EAC1 releases app members before clearing the Win32 pseudo-handle.
void __thiscall FrameworkApp::destroy_1005eac1()
{
    methods = framework_app_vtable_1006c120;
    try {
        if (auto* object = load_framework_field<void*>(this, 0x80)) {
            release_framework_object(object, 4);
        }
        if (auto* object = load_framework_field<void*>(this, 0xa8)) {
            release_framework_object(object, 0x14);
        }
        if (load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14) == 0) {
            if (auto* object = framework_shared_object_10082f08) {
                release_framework_object(object, 4);
                framework_shared_object_10082f08 = nullptr;
            }
            if (auto* object = framework_shared_object_10082f04) {
                release_framework_object(object, 4);
                framework_shared_object_10082f04 = nullptr;
            }
        }
        if (const auto memory = load_framework_field<HGLOBAL>(this, 0x94)) {
            release_global_memory(memory);
        }
        if (const auto memory = load_framework_field<HGLOBAL>(this, 0x98)) {
            release_global_memory(memory);
        }
        if (const auto atom = load_framework_field<ATOM>(this, 0xb0)) GlobalDeleteAtom(atom);
        if (const auto atom = load_framework_field<ATOM>(this, 0xb2)) GlobalDeleteAtom(atom);
        if (auto* object = load_framework_field<void*>(this, 0xac)) {
            release_framework_object(object, 4);
        }

        auto* const module = framework_module_1005f6c0();
        const auto name = load_framework_field<char*>(this, 0x78);
        if (load_framework_field<char*>(module, 0x10) == name) {
            store_framework_field(module, 0x10, static_cast<char*>(nullptr));
        }
        if (load_framework_field<FrameworkApp*>(module, 4) == this) {
            store_framework_field(module, 4, static_cast<FrameworkApp*>(nullptr));
        }
        crt_free_1004be04(name);
        crt_free_1004be04(load_framework_field<char*>(this, 0x7c));
        crt_free_1004be04(load_framework_field<char*>(this, 0x88));
        crt_free_1004be04(load_framework_field<char*>(this, 0x8c));
        crt_free_1004be04(load_framework_field<char*>(this, 0x90));
        store_framework_field(this, 0x28, DWORD{0});
    } catch (...) {
        destroy_win_thread(this);
        throw;
    }
    destroy_win_thread(this);
}

namespace {

static_assert(sizeof(void*) == 4, "SierraPt exposes a Win32 x86 ABI.");

HMODULE builtinResourceModule() noexcept
{
    // 0x1005F77A sets the app and CString resource handles to the DLL image.
    return reinterpret_cast<HMODULE>(&__ImageBase);
}
} // namespace

void assignConfigString(std::string& destination, const char* value)
{
    // CString(const char*), 0x1005BD36: null is empty, low pointers are IDs.
    if (!value) {
        destination.clear();
    } else if (IS_INTRESOURCE(value)) {
        const auto id = static_cast<UINT>(reinterpret_cast<ULONG_PTR>(value));
        char buffer[256];
        int length = LoadStringA(builtinResourceModule(), id, buffer, sizeof(buffer));
        if (length == 0) {
            destination.clear();
        } else if (length < static_cast<int>(sizeof(buffer)) - 2) {
            destination.assign(buffer);
        } else {
            // 0x1005D304 retries resource text within two bytes of the limit.
            int capacity = sizeof(buffer);
            do {
                capacity *= 2;
                destination.resize(static_cast<std::size_t>(capacity));
                length = LoadStringA(builtinResourceModule(), id, destination.data(), capacity);
            } while (length >= capacity - 2);
            destination.resize(length == 0 ? 0 : std::strlen(destination.c_str()));
        }
    } else {
        destination.assign(value);
    }
}

namespace {

BOOL replaceResourceModule(HMODULE& module, const char* name)
{
    std::string path;
    assignConfigString(path, name);
    if (module) {
        FreeLibrary(module);
    }
    module = LoadLibraryA(path.c_str());
    return module != nullptr;
}

// Only the native callbacks begin and end these objects' lifetimes.
template<class T>
struct CrtStorage {
    alignas(T) std::byte bytes[sizeof(T)];

    T& get() noexcept { return *std::launder(reinterpret_cast<T*>(bytes)); }
    void destroy() noexcept { get().~T(); }
};

CrtStorage<std::string> patchDescriptionDefault;
CrtStorage<std::string> proxyAddressView;

struct SierraPtApp {
    FrameworkApp framework;
    UpdaterState state{patchDescriptionDefault.get()};

    SierraPtApp() { framework.methods = framework_updater_vtable_10069b6c; }
};
static_assert(alignof(UpdaterState) <= alignof(FrameworkApp));
CrtStorage<SierraPtApp> app;

SierraCountedString proxy_address_10080c80;
SierraCountedString proxy_filename_10080ca0;
BYTE proxy_read_attempted_10080cb3;

volatile std::uint8_t proxyLifetimeFlags;
CRITICAL_SECTION proxyLock;

// 0x10029FA0 initializes the lock on first use, after the strings.
void initializeProxyLock() {
    const auto flags = proxyLifetimeFlags;
    if (flags & 2) return;
    proxyLifetimeFlags = flags | 2;
    InitializeCriticalSection(&proxyLock);
    crt_atexit_10049414([] { DeleteCriticalSection(&proxyLock); });
}

struct ProxyFileLock {
    ProxyFileLock() {
        initializeProxyLock();
        EnterCriticalSection(&proxyLock);
    }
    ~ProxyFileLock() { LeaveCriticalSection(&proxyLock); }
    ProxyFileLock(const ProxyFileLock&) = delete;
    ProxyFileLock& operator=(const ProxyFileLock&) = delete;
};

} // namespace

struct CrtStream;
CrtStream* __cdecl crt_open_stream_10049769(const char*, const char*);
int __cdecl crt_print_stream_100496fc(CrtStream*, const char*, ...);
int __cdecl crt_close_stream_1004967f(CrtStream*);
char* __cdecl crt_get_stream_line_1004b42c(char*, int, CrtStream*);
int __cdecl crt_unlink_1004b5d6(const char*);
void assign_transport_text(SierraCountedString&, const char*, std::uint32_t);
void prefix_http_proxy_filename_1002ef50(SierraCountedString&);

void __cdecl initialize_patch_description_default_10001b30() {
    ::new (patchDescriptionDefault.bytes) std::string("notepad.exe");
    crt_atexit_10049414([] { patchDescriptionDefault.destroy(); });
}

void __cdecl initialize_updater_app_100174a0() {
    ::new (app.bytes) SierraPtApp;
    crt_atexit_10049414([] { app.destroy(); });
}

void __cdecl initialize_proxy_address_10029c00() {
    proxy_address_10080c80 = {
        static_cast<BYTE>((reinterpret_cast<std::uintptr_t>(&__ImageBase) + 0x27b50) >> 24), nullptr, 0, 0};
    ::new (proxyAddressView.bytes) std::string;
    crt_atexit_10049414([] {
        const auto flags = proxyLifetimeFlags;
        if (!(flags & 1)) {
            proxyLifetimeFlags = flags | 1;
            reset_counted_string_10017be0(proxy_address_10080c80);
            proxyAddressView.destroy();
        }
    });
}

void __cdecl initialize_proxy_filename_10029ca0() {
    proxy_filename_10080ca0 = {
        static_cast<BYTE>((reinterpret_cast<std::uintptr_t>(&__ImageBase) + 0x29c40) >> 24), nullptr, 0, 0};
    constexpr char name[] = "_wonwebproxy.txt";
    assign_transport_text(proxy_filename_10080ca0, name, sizeof(name) - 1);
    crt_atexit_10049414([] { reset_counted_string_10017be0(proxy_filename_10080ca0); });
}

using FrameworkNewHandler = int (__cdecl*)(std::size_t);
FrameworkNewHandler volatile framework_new_handler_1007e304 = module_thread_memory_handler_1005c1d1;

void* allocate_framework_cpp_1005c1eb(std::uint32_t bytes) {
    for (;;) {
        if (auto* allocation = crt_allocate_1004bd78(bytes)) return allocation;
        const auto handler = framework_new_handler_1007e304;
        if (!handler || !handler(bytes)) return nullptr;
    }
}

struct CountedStartupText : SierraCountedString {};
static_assert(sizeof(CountedStartupText) == 0x10 && offsetof(CountedStartupText, bytes) == 4);
CountedStartupText message_host_10080c70, message_path_10080c90;
volatile BYTE message_text_guard_10080cb1;

namespace {
template<CountedStartupText& Text, BYTE Mask>
void __cdecl release_message_text() {
    const BYTE flags = message_text_guard_10080cb1;
    if (flags & Mask) return;
    message_text_guard_10080cb1 = flags | Mask;
    if (Text.bytes) {
        auto* refs = reinterpret_cast<BYTE*>(Text.bytes) - 1;
        if (*refs) --*refs;
        else crt_free_1004be04(refs);
    }
    Text.bytes = nullptr;
    Text.length = Text.capacity = 0;
}

template<CountedStartupText& Text, BYTE Mask, std::uint32_t PreviousCleanup, std::size_t Size>
void initialize_message_text(const char (&literal)[Size]) {
    // The native CRT leaves the preceding cleanup address in ECX.
    Text.allocator = static_cast<BYTE>((reinterpret_cast<std::uintptr_t>(&__ImageBase) + PreviousCleanup) >> 24);
    Text.bytes = nullptr;
    Text.length = Text.capacity = 0;
    constexpr std::uint32_t length = Size - 1;
    std::uint32_t capacity = length | 0x1f;
    char* allocation;
    try {
        allocation = static_cast<char*>(allocate_framework_cpp_1005c1eb(capacity + 2));
    } catch (...) {
        capacity = length;
        allocation = static_cast<char*>(allocate_framework_cpp_1005c1eb(capacity + 2));
    }
    Text.bytes = allocation + 1;
    allocation[0] = 0;
    Text.capacity = capacity;
    Text.length = length;
    std::memcpy(Text.bytes, literal, Size);
    crt_atexit_10049414(release_message_text<Text, Mask>);
}
}

void __cdecl initialize_message_host_100278f0() {
    initialize_message_text<message_host_10080c70, 1, 0x4d10>("www.sierra.com");
}

void __cdecl initialize_message_path_10027a50() {
    initialize_message_text<message_path_10080c90, 2, 0x279f0>("/motd/");
}

void DirectoryServerContext::clear()
{
    // 0x10019680 clears the working set and resets its shuffle state under lock.
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    endpoints.clear();
    shuffleEnabled = true;
    shuffled = false;
}

// 10001BD6..10001BF2: allocate the updater's circular list sentinel.
ValidationPatchBank::ValidationPatchBank()
    : head_(::new (framework_allocate_1005c1eb(sizeof(Node))) Node)
{
    head_->next = head_->previous = head_;
}

ValidationPatchBank::~ValidationPatchBank()
{
    clear();
    crt_free_1004be04(head_);
}

// 10002250 / 100022B0: destroy the nine CString fields, the record, then its node.
void ValidationPatchBank::clear()
{
    while (head_->next != head_) {
        auto* const node = head_->next;
        if (auto* const patch = node->patch) {
            destroy_framework_string_1005bd0c(patch->field20);
            destroy_framework_string_1005bd0c(patch->sourceVersion);
            destroy_framework_string_1005bd0c(patch->targetVersion);
            destroy_framework_string_1005bd0c(patch->downloadPath);
            destroy_framework_string_1005bd0c(patch->field10);
            destroy_framework_string_1005bd0c(patch->hostText);
            destroy_framework_string_1005bd0c(patch->field08);
            destroy_framework_string_1005bd0c(patch->hostName);
            destroy_framework_string_1005bd0c(patch->patchName);
            crt_free_1004be04(patch);
        }
        node->previous->next = node->next;
        node->next->previous = node->previous;
        crt_free_1004be04(node);
        --count_;
    }
}

// 100126E8..10012725: a successful insertion takes ownership of the record.
void ValidationPatchBank::append(ValidationPatch* patch)
{
    auto* const node = ::new (framework_allocate_1005c1eb(sizeof(Node)))
        Node{head_, head_->previous, patch};
    head_->previous = node;
    node->previous->next = node;
    ++count_;
}

UpdaterState::UpdaterState(const std::string& defaultDescriptionExe)
    : directoryContext(std::make_shared<DirectoryServerContext>()),
      patchDescriptionExe(defaultDescriptionExe)
{
}

UpdaterState::~UpdaterState()
{
    validationPatches.clear(); // 10001DC9
    // 0x10001DA0 releases the custom module before the language module.
    if (customResourceDll_) {
        FreeLibrary(customResourceDll_);
    }
    if (languageDll_) {
        FreeLibrary(languageDll_);
    }
}

void UpdaterState::setPatchFolder(const char* folder)
{
    assignConfigString(patchFolder_, folder);
    if (!patchFolder_.empty()) {
        // 0x10002360 tests the last multibyte backslash, not a trailing '/'.
        const auto* bytes = reinterpret_cast<const unsigned char*>(patchFolder_.c_str());
        if (_mbsrchr(bytes, '\\') != bytes + patchFolder_.size() - 1) {
            patchFolder_.push_back('\\');
        }
    }
}

const std::string& UpdaterState::patchFolder()
{
    // 0x100023B0 gets the temp path only when the stored folder is empty.
    if (patchFolder_.empty()) {
        char path[MAX_PATH];
        const DWORD length = GetTempPathA(MAX_PATH, path);
        if (length != 0 && length < MAX_PATH) {
            setPatchFolder(path);
        }
    }
    return patchFolder_;
}

// 10001F80 reads the stored folder without asking 100023B0 for a temp path.
void UpdaterState::readDefaultDownloadHost(char (&host)[MAX_PATH]) const
{
    auto path = patchFolder_;
    path += "PatchSettings.cfg";
    GetPrivateProfileStringA("PatchList", "DefaultHost", "", host, MAX_PATH, path.c_str());
}

BOOL UpdaterState::setCustomResourceDll(const char* name)
{
    return replaceResourceModule(customResourceDll_, name);
}

BOOL UpdaterState::setLanguageDll(const char* name)
{
    return replaceResourceModule(languageDll_, name);
}

std::array<HMODULE, 3> UpdaterState::resourceModules() const noexcept
{
    // 0x10002570 / 0x10002790: the two override slots do not own the DLL image.
    return {customResourceDll_, languageDll_, builtinResourceModule()};
}

UpdaterState& updaterState() noexcept
{
    return app.get().state;
}

namespace {
void read_proxy_file_10029df0(bool reload) {
    const ProxyFileLock lock;
    if (proxy_read_attempted_10080cb3 && !reload) return;
    proxy_read_attempted_10080cb3 = 1;
    const auto* path = proxy_filename_10080ca0.bytes;
    if (auto* stream = crt_open_stream_10049769(path ? path : "", "r")) {
        char line[512];
        line[0] = '\0';
        crt_get_stream_line_1004b42c(line, 500, stream);
        crt_close_stream_1004967f(stream);
        if (auto* newline = std::strchr(line, '\n')) *newline = '\0';
        assign_transport_text(proxy_address_10080c80, line, static_cast<std::uint32_t>(std::strlen(line)));
    }
}
} // namespace

void initialize_http_proxy_10029df0() {
    // Both constructors update the same filename before the one-time read.
    prefix_http_proxy_filename_1002ef50(proxy_filename_10080ca0);
    read_proxy_file_10029df0(false);
}

const SierraCountedString& http_proxy_address_10080c80() {
    return proxy_address_10080c80;
}

const std::string& readProxyAddress(bool reload) {
    read_proxy_file_10029df0(reload);
    const ProxyFileLock lock;
    auto& view = proxyAddressView.get();
    const auto* bytes = proxy_address_10080c80.bytes;
    view.assign(bytes ? bytes : "", proxy_address_10080c80.length);
    return view;
}

// 0x10029FF0. Change the cache before writing or removing the file.
bool writeProxyAddress(const std::string& address) {
    const ProxyFileLock lock;
    assign_transport_text(proxy_address_10080c80, address.data(), static_cast<std::uint32_t>(address.size()));
    const auto* const path = proxy_filename_10080ca0.bytes ? proxy_filename_10080ca0.bytes : "";
    if (address.empty()) return crt_unlink_1004b5d6(path) == 0;
    auto* stream = crt_open_stream_10049769(path, "w");
    if (!stream) return false;
    crt_print_stream_100496fc(stream, "%s\n", address.c_str());
    crt_close_stream_1004967f(stream);
    return true;
}

// Native proxy dialog providers. They must bind before the export is usable.
struct FrameworkDataExchange {
    BOOL saveAndValidate;
    FrameworkWindow* dialog;
    HWND lastControl;
    BOOL lastIsEdit;
};
static_assert(sizeof(FrameworkDataExchange) == 16);
void WINAPI exchange_control_1005dda1(FrameworkDataExchange*, int, FrameworkWindow*);
// SierraPt 10059760..100597A8.
void __fastcall get_control_text_10059760(FrameworkWindow* window, void*, char** text)
{
    if (auto* const site = window->controlSite) {
        using Read = void (__thiscall*)(void*, char**);
        framework_method<Read>(site, 0x88)(site, text);
        return;
    }
    const auto length = GetWindowTextLengthA(window->hwnd);
    auto* const buffer = prepare_cstring_buffer(*text, length);
    GetWindowTextA(window->hwnd, buffer, length + 1);
    finish_cstring_buffer(*text);
}

// SierraPt 10058D19..10058D40. Read the original message from this thread.
LRESULT __fastcall default_window_message_10058d19(FrameworkWindow* window)
{
    const auto* const thread = framework_thread_1005f489();
    const auto lparam = load_framework_field<LPARAM>(thread, 0x40);
    using Default = LRESULT (__thiscall*)(void*, UINT, WPARAM, LPARAM);
    const auto method = framework_method<Default>(window, 0xa0);
    const auto wparam = load_framework_field<WPARAM>(thread, 0x3c);
    const auto message = load_framework_field<UINT>(thread, 0x38);
    return method(window, message, wparam, lparam);
}
// 1005AA40 saves the active data-exchange window in this thread.
BOOL __fastcall update_dialog_data_1005aa40(void* object, void*, BOOL save)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    FrameworkDataExchange exchange;
    exchange.saveAndValidate = save;
    exchange.dialog = window;
    exchange.lastControl = nullptr;
    auto* const thread = framework_thread_1005f489();
    const auto previous = load_framework_field<HWND>(thread, 0xb8);
    store_framework_field(thread, 0xb8, window->hwnd);
    BOOL success = FALSE;
    try {
        window->methods->doDataExchange(window, nullptr, &exchange);
        success = TRUE;
    } catch (CUserException*) {
    } catch (CException* error) {
        using Report = int (__thiscall*)(CException*, UINT, UINT);
        framework_method<Report>(error, 0x10)(error, MB_ICONEXCLAMATION, 0xf108);
        if (error->autoDelete > 0) release_framework_object(error, 4);
    }
    store_framework_field(thread, 0xb8, previous);
    return success;
}
BOOL __fastcall initialize_dialog_1005879f(void*);
INT_PTR __fastcall do_dialog_modal_10058519(void*);

// 100580BA routes framework commands to the dialog, then its parent and thread.
BOOL __fastcall dialog_command_100580ba(void* object, void*, UINT id, int code, void* extra, void* info)
{
    if (route_command_1005b71a(object, nullptr, id, code, extra, info)) return TRUE;
    if ((code != 0 && code != -1) || !(id & 0x8000u) || id >= 0xf000u) return FALSE;

    const auto* dialog = static_cast<const FrameworkWindow*>(object);
    if (auto* const parent = window_from_handle_10058db2(GetParent(dialog->hwnd))) {
        if (parent->methods->onCmdMsg(parent, nullptr, id, code, extra, info)) return TRUE;
    }
    if (auto* const thread = current_framework_win_thread_1005c4f4()) {
        using Command = BOOL (__thiscall*)(void*, UINT, int, void*, void*);
        return framework_method<Command>(thread, 0xc)(thread, id, code, extra, info) != FALSE;
    }
    return FALSE;
}

namespace {
FrameworkWindow* parent_frame_1005a22a(FrameworkWindow* window)
{
    if (!window || !window->hwnd) return nullptr;
    auto parent = GetParent(window->hwnd);
    while (auto* const frame = window_from_handle_10058db2(parent)) {
        if (frame->methods->helpMode(frame)) return frame;
        parent = GetParent(frame->hwnd);
    }
    return nullptr;
}

FrameworkWindow* top_frame_1005a2d5(FrameworkWindow* window)
{
    if (!window->hwnd) return nullptr;
    if (!window->methods->helpMode(window)) window = parent_frame_1005a22a(window);
    while (auto* parent = parent_frame_1005a22a(window)) window = parent;
    return window;
}
} // namespace

// 10058021 handles Cancel in multiline edits before dialog input routing.
BOOL __fastcall dialog_pre_translate_10058021(void* object, void*, MSG* message)
{
    if (pre_translate_window_10059679(object, nullptr, message)) return TRUE;
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (auto* const frame = top_frame_1005a2d5(window);
        frame && load_framework_field<BOOL>(frame, 0x50)) return FALSE;

    if (message->message == WM_KEYDOWN && (message->wParam == VK_ESCAPE || message->wParam == VK_CANCEL) &&
        (GetWindowLongA(message->hwnd, GWL_STYLE) & ES_MULTILINE)) {
        char className[32];
        GetClassNameA(message->hwnd, className, sizeof className);
        if (lstrcmpiA(className, "Edit") == 0) {
            const auto cancel = GetDlgItem(window->hwnd, IDCANCEL);
            if (!cancel || IsWindowEnabled(cancel)) {
                SendMessageA(window->hwnd, WM_COMMAND, IDCANCEL, 0);
                return TRUE;
            }
        }
    }
    if (!((message->message >= 0x100 && message->message <= 0x108) ||
          (message->message >= 0x200 && message->message <= 0x209))) return FALSE;
    if (!(window->flags & 0x100)) return IsDialogMessageA(window->hwnd, message);
    auto* const manager = load_framework_field<void*>(framework_module_1005f6c0(), 0x1038);
    using Filter = BOOL (__thiscall*)(void*, FrameworkWindow*, MSG*);
    return framework_method<Filter>(manager, 0x24)(manager, window, message);
}
// SierraPt 1005E22C..1005E25A.
BOOL __fastcall button_child_notify_1005e22c(void* button, void*, UINT message, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    if (message != WM_DRAWITEM) return window_child_notify_1005a54a(button, nullptr, message, wparam, lparam, result);
    using Draw = void (__thiscall*)(void*, const DRAWITEMSTRUCT*);
    framework_method<Draw>(button, 0xb8)(button, reinterpret_cast<const DRAWITEMSTRUCT*>(lparam));
    return TRUE;
}
const void* __fastcall themed_button_message_map_1000c170(void*);
extern const FrameworkMessageMap dialog_message_map_1006b288;
void __fastcall proxy_system_command_100156b0(void*, void*, UINT, LPARAM);
HBRUSH __fastcall proxy_control_color_10015900(void*, void*, void*, FrameworkWindow*, UINT);

// About dialog providers. Keep these calls linked to their full implementations.
void __fastcall load_proxy_theme_10007cb0(ProxyTheme*, void*, UINT, UINT);
char** __fastcall load_updater_string_10002790(UpdaterState*, void*, char**, UINT);
char** __cdecl construct_executable_version_string_10017de0(char**);
extern char* default_version_100807e0;

// MFC creation needs the original dialog-template/OLE path and a CWnd owner.
BOOL __fastcall create_dialog_indirect_1005821b(void*, void*, LPCDLGTEMPLATE, FrameworkWindow*, HINSTANCE);
LRESULT CALLBACK framework_window_cbt_hook_1005906e(int, WPARAM, LPARAM);

void WINAPI hook_window_create_10059264(FrameworkWindow* window)
{
    auto* const thread = framework_thread_1005f489();
    if (load_framework_field<FrameworkWindow*>(thread, 0x14) == window) return;
    if (!load_framework_field<HHOOK>(thread, 0x2c)) {
        const HHOOK hook = SetWindowsHookExA(WH_CBT, framework_window_cbt_hook_1005906e, nullptr,
                                            GetCurrentThreadId());
        store_framework_field(thread, 0x2c, hook);
        if (!hook) throw_framework_memory_exception_10057a85();
    }
    store_framework_field(thread, 0x14, window);
}

BOOL __cdecl unhook_window_create_100592b0()
{
    auto* const thread = framework_thread_1005f489();
    if (load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) {
        if (const auto hook = load_framework_field<HHOOK>(thread, 0x2c)) {
            UnhookWindowsHookEx(hook);
            store_framework_field(thread, 0x2c, static_cast<HHOOK>(nullptr));
        }
    }
    if (!load_framework_field<FrameworkWindow*>(thread, 0x14)) return TRUE;
    store_framework_field(thread, 0x14, static_cast<FrameworkWindow*>(nullptr));
    return FALSE;
}

// 100592F2 lets PreCreateWindow change every field before the native call.
BOOL __fastcall create_window_ex_100592f2(void* object, void*, DWORD extended, LPCSTR className, LPCSTR name,
                                          DWORD style, int x, int y, int width, int height,
                                          HWND parent, HMENU menu, void* parameter)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const auto instance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 8);
    CREATESTRUCTA create{parameter, instance, menu, parent, height, width, y, x,
                         static_cast<LONG>(style), name, className, extended};
    if (!window->methods->preCreate(window, nullptr, &create)) {
        window->methods->postNcDestroy(window);
        return FALSE;
    }
    hook_window_create_10059264(window);
    const auto hwnd = CreateWindowExA(create.dwExStyle, create.lpszClass, create.lpszName, create.style,
        create.x, create.y, create.cx, create.cy, create.hwndParent, create.hMenu, create.hInstance, create.lpCreateParams);
    if (!unhook_window_create_100592b0()) window->methods->postNcDestroy(window);
    return hwnd != nullptr;
}

namespace {
// 10059935 tracks only classes newly registered by this library.
BOOL register_framework_class_10059935(const WNDCLASSA& entry)
{
    WNDCLASSA existing;
    if (GetClassInfoA(entry.hInstance, entry.lpszClassName, &existing)) return TRUE;
    if (!RegisterClassA(&entry)) return FALSE;
    if (load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) {
        struct ClassLock {
            ClassLock() { enter_framework_lock_1005f9e3(1); }
            ~ClassLock() { leave_framework_lock_1005fa53(1); }
        } lock;
        auto* const names = reinterpret_cast<char*>(framework_module_1005f6c0()) + 0x34;
        lstrcatA(names, entry.lpszClassName);
        lstrcatA(names, "\n");
    }
    return TRUE;
}

BOOL register_frame_class_1005af8d(WNDCLASSA& entry, LPCSTR name, WORD iconId)
{
    entry.lpszClassName = name;
    const auto resources = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0xc);
    entry.hIcon = LoadIconA(resources, MAKEINTRESOURCEA(iconId));
    if (!entry.hIcon) entry.hIcon = LoadIconA(nullptr, MAKEINTRESOURCEA(0x7f00));
    return register_framework_class_10059935(entry);
}

constexpr DWORD legacyCommonControlMask = 0x3fc0;
constexpr char commonControlsLibrary[] = "COMCTL32.DLL";

// 1005AFCE uses the ordinal-17 initializer for the legacy class set.
DWORD register_common_controls_1005afce(DWORD flags, DWORD classes)
{
    const auto previous = GetModuleHandleA(commonControlsLibrary);
    const auto library = LoadLibraryA(commonControlsLibrary);
    if (!library) return 0;

    DWORD registered = 0;
    using Initialize = BOOL (WINAPI*)(const INITCOMMONCONTROLSEX*);
    const auto initialize = reinterpret_cast<Initialize>(GetProcAddress(library, "InitCommonControlsEx"));
    if (initialize) {
        const INITCOMMONCONTROLSEX args{sizeof args, classes};
        if (initialize(&args)) {
            registered = flags;
            if (!previous) {
                InitCommonControls();
                registered |= legacyCommonControlMask;
            }
        }
    } else if (!(flags & ~legacyCommonControlMask)) {
        InitCommonControls();
        registered = legacyCommonControlMask;
    }
    FreeLibrary(library);
    return registered;
}
} // namespace

// 1005B045 registers only the classes not yet available in this module.
BOOL WINAPI register_framework_window_classes_1005b045(DWORD requested)
{
    auto* const module = framework_module_1005f6c0();
    auto pending = requested & ~load_framework_field<DWORD>(module, 0x18);
    if (!pending) return TRUE;

    WNDCLASSA entry{};
    entry.lpfnWndProc = DefWindowProcA;
    entry.hInstance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 8);
    DWORD registered = 0;
    constexpr UINT frameStyle = CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS;
    if (pending & 1) {
        entry.style = frameStyle;
        entry.lpszClassName = window_class_name_1006b774;
        if (register_framework_class_10059935(entry)) registered |= 1;
    }
    if (pending & 0x20) {
        entry.style |= frameStyle | CS_PARENTDC;
        entry.lpszClassName = "AfxOleControl42s";
        if (register_framework_class_10059935(entry)) registered |= 0x20;
    }
    if (pending & 2) {
        entry.style = 0;
        entry.lpszClassName = "AfxControlBar42s";
        entry.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        if (register_framework_class_10059935(entry)) registered |= 2;
    }
    if (pending & 4) {
        entry.style = CS_DBLCLKS;
        entry.hbrBackground = nullptr;
        if (register_frame_class_1005af8d(entry, "AfxMDIFrame42s", 0x7a01)) registered |= 4;
    }
    if (pending & 8) {
        entry.style = frameStyle;
        entry.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
        if (register_frame_class_1005af8d(entry, "AfxFrameOrView42s", 0x7a02)) registered |= 8;
    }
    if (pending & 0x10) {
        registered |= register_common_controls_1005afce(legacyCommonControlMask, ICC_WIN95_CLASSES);
        pending &= ~legacyCommonControlMask;
    }
    constexpr struct { DWORD flag, classes; } commonControls[]{
        {0x40, ICC_UPDOWN_CLASS}, {0x80, ICC_TREEVIEW_CLASSES}, {0x100, ICC_PROGRESS_CLASS},
        {0x200, ICC_HOTKEY_CLASS}, {0x400, ICC_LISTVIEW_CLASSES}, {0x800, ICC_ANIMATE_CLASS},
        {0x1000, ICC_BAR_CLASSES}, {0x2000, ICC_TAB_CLASSES}, {0x4000, 0},
        {0x8000, ICC_INTERNET_CLASSES}, {0x10000, ICC_USEREX_CLASSES}, {0x20000, ICC_DATE_CLASSES},
    };
    for (const auto& group : commonControls) {
        if (pending & group.flag) registered |= register_common_controls_1005afce(group.flag, group.classes);
    }
    DWORD available = load_framework_field<DWORD>(module, 0x18) | registered;
    if ((available & legacyCommonControlMask) == legacyCommonControlMask) {
        available |= 0x10;
        registered |= 0x10;
    }
    store_framework_field(module, 0x18, available);
    return (registered & pending) == pending;
}

namespace {

FrameworkWindow* select_updater_parent_10002050(const UpdaterState& state)
{
    static FrameworkWindow* cached;
    const HWND configured = state.parentWindow;
    if (cached) {
        if (cached->hwnd == configured && configured) return cached;
        detach_window_10058e30(cached);
        if (!configured) {
            release_framework_object(cached, 4);
            cached = nullptr;
            return nullptr;
        }
    } else {
        if (!configured) return nullptr;
        auto* const storage = framework_allocate_1005c1eb(sizeof(FrameworkWindow));
        if (storage) {
            try {
                cached = construct_window_10058a14(::new (storage) FrameworkWindow);
            } catch (...) {
                crt_free_1004be04(storage);
                throw;
            }
        }
    }
    attach_window_10058df7(cached, nullptr, configured);
    return cached;
}

HGLOBAL load_updater_dialog_10002570(const UpdaterState& state, WORD id)
{
    const auto modules = state.resourceModules();
    for (std::size_t i = 0; i != modules.size(); ++i) {
        if (!modules[i] && i != modules.size() - 1) continue;
        if (const HRSRC resource = FindResourceA(modules[i], MAKEINTRESOURCEA(id), MAKEINTRESOURCEA(5))) {
            if (const HGLOBAL loaded = LoadResource(modules[i], resource)) return loaded;
        }
    }
    return nullptr;
}

struct FrameworkDialogMethods {
    FrameworkWindowMethods window;
    INT_PTR (__fastcall* doModal)(void*);
    FrameworkWindowMethods::Test onInit;
    void (__fastcall* setFont)(void*, void*, void*);
    FrameworkWindowMethods::Hook onOK;
    FrameworkWindowMethods::Hook onCancel;
    FrameworkWindowMethods::Hook reserved;
};
static_assert(offsetof(FrameworkDialogMethods, doModal) == 0xb8);
static_assert(sizeof(FrameworkDialogMethods) == 0xd0);

struct FrameworkDialog {
    FrameworkDialog();
    explicit FrameworkDialog(UINT resourceId);
    ~FrameworkDialog() noexcept(false);

    FrameworkWindow window;
    DWORD helpId;
    LPCSTR templateName;
    HGLOBAL templateResource;
    LPCDLGTEMPLATE templateData;
    HGLOBAL dialogInit;
    FrameworkWindow* parent;
    HWND topOwner;
    void* field58;
};
static_assert(sizeof(FrameworkDialog) == 0x5c);
static_assert(offsetof(FrameworkDialog, templateResource) == 0x44);
static_assert(offsetof(FrameworkDialog, parent) == 0x50);
static_assert(offsetof(FrameworkDialog, templateName) == 0x40);
static_assert(offsetof(FrameworkDialog, templateData) == 0x48);
static_assert(offsetof(FrameworkDialog, topOwner) == 0x54);

// SierraPt 10058825..100588A1. Read either format without changing the template.
BOOL __fastcall dialog_can_activate_10058825(void* object)
{
    const auto& dialog = *static_cast<const FrameworkDialog*>(object);
    const void* data = dialog.templateData;
    auto resource = dialog.templateResource;
    if (const auto name = dialog.templateName) {
        const auto instance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0x0c);
        resource = LoadResource(instance, FindResourceA(instance, name, MAKEINTRESOURCEA(5)));
    }
    if (resource) data = LockResource(resource);
    if (!data) return TRUE;

    const bool extended = load_framework_field<WORD>(data, 2) == 0xffff;
    const auto style = load_framework_field<WORD>(data, extended ? 0x0c : 0);
    const auto x = load_framework_field<WORD>(data, extended ? 0x12 : 0x0a);
    const auto y = load_framework_field<WORD>(data, extended ? 0x14 : 0x0c);
    return !(style & 0x1801) && !x && !y;
}

constexpr DWORD continueModalFlag = 0x10;
constexpr DWORD modalLoopFlags = 0x18;
constexpr DWORD modalNoEnterIdle = 0x1;
constexpr DWORD modalNoKickIdle = 0x2;
constexpr DWORD modalShowOnIdle = 0x4;
constexpr UINT systemTimerMessage = 0x118;
constexpr UINT kickIdleMessage = 0x36a;

DWORD window_style_1005b43e(const FrameworkWindow& window)
{
    if (auto* const site = window.controlSite) {
        using GetStyle = DWORD (__thiscall*)(void*);
        return framework_method<GetStyle>(site, 0x70)(site);
    }
    return GetWindowLongA(window.hwnd, GWL_STYLE);
}

void show_modal_window(FrameworkWindow& window)
{
    if (auto* const site = window.controlSite) {
        using Show = BOOL (__thiscall*)(void*, int);
        framework_method<Show>(site, 0xa0)(site, SW_SHOWNORMAL);
    } else {
        ShowWindow(window.hwnd, SW_SHOWNORMAL);
    }
    UpdateWindow(window.hwnd);
}

void post_framework_quit_1005fdf4(int code)
{
    if (auto* const thread = current_framework_win_thread_1005c4f4()) {
        using BeforeQuit = void (WINAPI*)(BOOL, BOOL);
        if (const auto notify = load_framework_field<BeforeQuit>(thread, 0x54)) notify(TRUE, TRUE);
    }
    PostQuitMessage(code);
}

// CWnd::RunModalLoop pumps through the CWinThread table, including pretranslation.
INT_PTR run_window_modal_loop_1005ae03(FrameworkWindow& window, DWORD flags)
{
    bool show = (flags & modalShowOnIdle) && !(window_style_1005b43e(window) & WS_VISIBLE);
    const HWND parent = GetParent(window.hwnd);
    window.flags |= modalLoopFlags;
    auto* const message = reinterpret_cast<MSG*>(
        static_cast<std::byte*>(current_framework_win_thread_1005c4f4()) + 0x30);
    bool idle = true;
    DWORD idleCount = 0;

    using Pump = BOOL (__thiscall*)(void*);
    using IsIdle = BOOL (__thiscall*)(void*, MSG*);
    for (;;) {
        while (idle && !PeekMessageA(message, nullptr, 0, 0, PM_NOREMOVE)) {
            if (show) {
                show_modal_window(window);
                show = false;
            }
            if (!(flags & modalNoEnterIdle) && parent && idleCount == 0) {
                SendMessageA(parent, WM_ENTERIDLE, MSGF_DIALOGBOX, reinterpret_cast<LPARAM>(window.hwnd));
            }
            if ((flags & modalNoKickIdle)
                || !SendMessageA(window.hwnd, kickIdleMessage, MSGF_DIALOGBOX, static_cast<LPARAM>(idleCount++))) {
                idle = false;
            }
        }
        do {
            auto* thread = current_framework_win_thread_1005c4f4();
            if (!framework_method<Pump>(thread, 0x5c)(thread)) {
                post_framework_quit_1005fdf4(0);
                return -1;
            }
            if (show && (message->message == systemTimerMessage || message->message == WM_SYSKEYDOWN)) {
                show_modal_window(window);
                show = false;
            }
            if (!window.methods->continueModal(&window)) {
                window.flags &= ~modalLoopFlags;
                return window.modalResult;
            }
            thread = current_framework_win_thread_1005c4f4();
            if (framework_method<IsIdle>(thread, 0x64)(thread, message)) {
                idle = true;
                idleCount = 0;
            }
        } while (PeekMessageA(message, nullptr, 0, 0, PM_NOREMOVE));
    }
}

BOOL set_window_position_1005b499(FrameworkWindow& window, const FrameworkWindow* after,
                                int x, int y, int width, int height, UINT flags)
{
    if (auto* const site = window.controlSite) {
        using SetPosition = BOOL (__thiscall*)(void*, const FrameworkWindow*, int, int, int, int, UINT);
        return framework_method<SetPosition>(site, 0x9c)(site, after, x, y, width, height, flags);
    }
    return SetWindowPos(window.hwnd, after ? after->hwnd : nullptr, x, y, width, height, flags);
}

void hide_modal_window(FrameworkWindow& window)
{
    constexpr UINT flags = SWP_HIDEWINDOW | SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE;
    set_window_position_1005b499(window, nullptr, 0, 0, 0, 0, flags);
}

HWND pre_dialog_modal_1005849d(FrameworkDialog& dialog)
{
    if (framework_module_1005f6c0()->app) enable_framework_modal_1005def6(FALSE);
    const HWND parent = framework_safe_owner_1005e09c(dialog.parent ? dialog.parent->hwnd : nullptr, dialog.topOwner);
    hook_window_create_10059264(&dialog.window);
    return parent;
}

void post_dialog_modal_100584d7(FrameworkDialog& dialog)
{
    unhook_window_create_100592b0();
    detach_window_10058e30(&dialog.window);
    if (IsWindow(dialog.topOwner)) EnableWindow(dialog.topOwner, TRUE);
    dialog.topOwner = nullptr;
    if (framework_module_1005f6c0()->app) enable_framework_modal_1005def6(TRUE);
}

template<const FrameworkMapRuntimeClass& Class>
const void* __fastcall proxy_runtime_class(void*) { return &Class; }

const FrameworkMapRuntimeClass dialog_class_1006b268{
    "CDialog", sizeof(FrameworkDialog), 0xffff, nullptr, &window_class_1006b498, nullptr
};
const FrameworkMapRuntimeClass static_class_1006bb98{
    "CStatic", sizeof(FrameworkWindow), 0xffff, nullptr, &window_class_1006b498, nullptr
};
const FrameworkMapRuntimeClass button_class_1006bb78{
    "CButton", sizeof(FrameworkWindow), 0xffff, nullptr, &window_class_1006b498, nullptr
};
const FrameworkMapRuntimeClass edit_class_1006bb30{
    "CEdit", sizeof(FrameworkWindow), 0xffff, nullptr, &window_class_1006b498, nullptr
};

// The derived destructor uses its own table until CWnd takes over.
void destroy_proxy_window_layer(FrameworkWindow& window, const FrameworkWindowMethods& methods)
{
    window.methods = &methods;
    struct ReleaseBase {
        FrameworkWindow& window;
        ~ReleaseBase() noexcept(false) { destroy_window_10059424(&window); }
    } release{window};
    destroy_window_handle_100595e1(&window);
}

template<class Object>
void* __fastcall delete_proxy_object(void* object, void*, unsigned flags)
{
    static_cast<Object*>(object)->~Object();
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

const void* __fastcall get_dialog_message_map_1005801b(void*) { return &dialog_message_map_1006b288; }

BOOL __fastcall set_dialog_automation_1005843d(void* object, void*, void* automation)
{
    static_cast<FrameworkDialog*>(object)->field58 = automation;
    return TRUE;
}

// 10058679 and the two CDialog result handlers.
void end_dialog_10058679(FrameworkWindow& window, int result)
{
    if (window.flags & 0x18) window.methods->endModal(&window, nullptr, result);
    EndDialog(window.hwnd, result);
}

void __fastcall accept_dialog_10058804(void* object)
{
    if (update_dialog_data_1005aa40(object, nullptr, TRUE)) {
        end_dialog_10058679(static_cast<FrameworkDialog*>(object)->window, IDOK);
    }
}

void __fastcall cancel_dialog_1005881d(void* object)
{
    end_dialog_10058679(static_cast<FrameworkDialog*>(object)->window, IDCANCEL);
}

void __fastcall ignore_dialog_font_1005c304(void*, void*, void*) {}

constexpr FrameworkDialogMethods dialog_methods_1006b374 = [] {
    auto methods = window_methods_1006b868;
    methods.runtimeClass = proxy_runtime_class<dialog_class_1006b268>;
    methods.destroy = delete_proxy_object<FrameworkDialog>;
    methods.onCmdMsg = dialog_command_100580ba;
    methods.messageMap = get_dialog_message_map_1005801b;
    methods.preTranslate = dialog_pre_translate_10058021;
    methods.canActivate = dialog_can_activate_10058825;
    methods.windowDefault = set_dialog_automation_1005843d;
    return FrameworkDialogMethods{methods, do_dialog_modal_10058519, initialize_dialog_1005879f,
        ignore_dialog_font_1005c304, accept_dialog_10058804, cancel_dialog_1005881d, window_hook_100586c0};
}();

FrameworkDialog::FrameworkDialog() // 1005813F
{
    construct_window_10058a14(&window);
    window.methods = &dialog_methods_1006b374.window;
    std::memset(reinterpret_cast<std::byte*>(this) + 0x3c, 0, 0x20);
}

FrameworkDialog::FrameworkDialog(UINT resourceId) : FrameworkDialog() // 1005844A
{
    helpId = resourceId;
    templateName = MAKEINTRESOURCEA(resourceId);
}

FrameworkDialog::~FrameworkDialog() noexcept(false) // 1005817D
{
    destroy_proxy_window_layer(window, dialog_methods_1006b374.window);
}

template<const FrameworkMapRuntimeClass& Class>
struct ProxyControl {
    ProxyControl();
    ~ProxyControl() noexcept(false) { destroy_proxy_window_layer(window, methods); }

    FrameworkWindow window;
    static const FrameworkWindowMethods methods;
};

template<const FrameworkMapRuntimeClass& Class>
constexpr FrameworkWindowMethods proxy_control_methods()
{
    auto methods = window_methods_1006b868;
    methods.runtimeClass = proxy_runtime_class<Class>;
    methods.destroy = delete_proxy_object<ProxyControl<Class>>;
    if constexpr (&Class == &button_class_1006bb78) methods.onChildNotify = button_child_notify_1005e22c;
    return methods;
}

template<const FrameworkMapRuntimeClass& Class>
const FrameworkWindowMethods ProxyControl<Class>::methods = proxy_control_methods<Class>();

template<const FrameworkMapRuntimeClass& Class>
ProxyControl<Class>::ProxyControl()
{
    construct_window_10058a14(&window);
    window.methods = &methods;
}

using ProxyStatic = ProxyControl<static_class_1006bb98>; // 10068620 / 1005E1B9
using ProxyButton = ProxyControl<button_class_1006bb78>; // 100697B4 / 1005E1F1
using ProxyEdit = ProxyControl<edit_class_1006bb30>;     // 100696F8 / 1005E359

void __fastcall draw_themed_button_1000d140(void*, void*, const DRAWITEMSTRUCT*);

struct ThemedButtonMethods {
    FrameworkWindowMethods window;
    decltype(&draw_themed_button_1000d140) drawItem;
};
static_assert(offsetof(ThemedButtonMethods, drawItem) == 0xb8);
static_assert(sizeof(ThemedButtonMethods) == 0xbc);

struct ThemedProxyButton {
    ThemedProxyButton();
    ~ThemedProxyButton() noexcept(false)
    {
        window.methods = &methods.window;
        destroy_proxy_window_layer(window, ProxyButton::methods);
    }

    FrameworkWindow window;
    ProxyTheme* theme;

    static const ThemedButtonMethods methods;
};
const ThemedButtonMethods ThemedProxyButton::methods = [] {
    auto methods = proxy_control_methods<button_class_1006bb78>();
    methods.destroy = delete_proxy_object<ThemedProxyButton>;
    methods.messageMap = themed_button_message_map_1000c170;
    return ThemedButtonMethods{methods, draw_themed_button_1000d140};
}();
ThemedProxyButton::ThemedProxyButton() // 1000C0E0
{
    construct_window_10058a14(&window);
    theme = nullptr;
    window.methods = &methods.window;
}

} // namespace

static_assert(sizeof(ProxyTheme) == 0x144);
static_assert(offsetof(ProxyTheme, dialogBrush) == 0x08 && offsetof(ProxyTheme, controlBrush) == 0x14);
static_assert(offsetof(ProxyTheme, palette) == 0x18 && offsetof(ProxyTheme, inverseSelection) == 0x13c);
static_assert(offsetof(ProxyTheme, customColors) == 0x140);

namespace {

constexpr int proxy_system_colors[]{
    COLOR_BTNSHADOW, COLOR_3DHIGHLIGHT, COLOR_BTNSHADOW, COLOR_BTNSHADOW,
    COLOR_3DHIGHLIGHT, COLOR_3DHIGHLIGHT, COLOR_HIGHLIGHT, COLOR_WINDOW,
    COLOR_3DLIGHT, COLOR_3DHIGHLIGHT, COLOR_3DLIGHT, COLOR_3DHIGHLIGHT,
    COLOR_3DDKSHADOW, COLOR_BTNSHADOW, COLOR_3DDKSHADOW, COLOR_BTNSHADOW,
    COLOR_BTNFACE, COLOR_BTNTEXT, COLOR_BTNSHADOW, COLOR_BTNFACE,
    COLOR_BTNSHADOW, COLOR_BTNFACE, COLOR_BTNSHADOW, COLOR_BTNFACE,
    COLOR_BTNSHADOW, COLOR_BTNFACE, COLOR_BTNFACE, COLOR_BTNTEXT,
    COLOR_SCROLLBAR, COLOR_SCROLLBAR, COLOR_SCROLLBAR,
    // Normal, focused, and pressed button colors.
    COLOR_3DHIGHLIGHT, COLOR_BTNFACE, COLOR_3DHIGHLIGHT, COLOR_BTNFACE,
    COLOR_3DDKSHADOW, COLOR_BTNSHADOW, COLOR_3DDKSHADOW, COLOR_BTNSHADOW,
    COLOR_BTNFACE, COLOR_BTNTEXT,
    COLOR_BTNTEXT, COLOR_3DHIGHLIGHT, COLOR_BTNTEXT, COLOR_3DHIGHLIGHT,
    COLOR_BTNTEXT, COLOR_3DDKSHADOW, COLOR_BTNTEXT, COLOR_3DDKSHADOW,
    COLOR_BTNFACE, COLOR_BTNTEXT,
    COLOR_BTNTEXT, COLOR_BTNSHADOW, COLOR_BTNTEXT, COLOR_BTNSHADOW,
    COLOR_BTNTEXT, COLOR_BTNSHADOW, COLOR_BTNTEXT, COLOR_BTNSHADOW,
    COLOR_BTNFACE, COLOR_BTNTEXT,
    // List frame and selection.
    COLOR_BTNSHADOW, COLOR_3DDKSHADOW, COLOR_BTNSHADOW, COLOR_3DDKSHADOW,
    COLOR_3DHIGHLIGHT, COLOR_3DLIGHT, COLOR_3DHIGHLIGHT, COLOR_3DLIGHT,
    COLOR_WINDOW, COLOR_WINDOWTEXT, COLOR_HIGHLIGHT, COLOR_HIGHLIGHTTEXT,
};
static_assert(std::size(proxy_system_colors) == std::extent_v<decltype(ProxyTheme::palette)>);

} // namespace

// SierraPt 10007680..10007974. Brush ownership and color writes use the native offsets.
void __fastcall reset_proxy_theme_10007680(ProxyTheme* theme)
{
    if (theme->dialogBrush) {
        DeleteObject(theme->dialogBrush);
        theme->dialogBrush = nullptr;
    }
    if (theme->controlBrush) {
        DeleteObject(theme->controlBrush);
        theme->controlBrush = nullptr;
    }
    theme->dialogText = GetSysColor(COLOR_BTNTEXT);
    theme->dialogBackground = GetSysColor(COLOR_BTNFACE);
    theme->controlText = GetSysColor(COLOR_WINDOWTEXT);
    theme->controlBackground = GetSysColor(COLOR_WINDOW);
    for (std::size_t i = 0; i < std::size(proxy_system_colors); ++i) {
        theme->palette[i] = GetSysColor(proxy_system_colors[i]);
    }

    const auto inverseSelection = ~GetSysColor(COLOR_HIGHLIGHT) & 0x00ffffffu;
    theme->customColors = 0;
    theme->inverseSelection = inverseSelection;
}

// 10007660
ProxyTheme::~ProxyTheme() { reset_proxy_theme_10007680(this); }

namespace {

bool palette_differs(const ProxyTheme& theme, unsigned first, unsigned end)
{
    for (auto i = first; i != end; ++i) {
        if (theme.palette[i] != GetSysColor(proxy_system_colors[i])) return true;
    }
    return false;
}

// 10008C60 checks all three digit runs before 10008D10 converts any of them.
COLORREF theme_color(const UpdaterState& state, UINT id, COLORREF fallback)
{
    const auto text = message_dialog::loadUpdaterText(state, id);
    const auto digit = [](char c) { return c >= '0' && c <= '9'; };
    struct Digits { const char* first; const char* end; };
    Digits channels[3];
    auto* cursor = text.c_str();
    for (auto& channel : channels) {
        while (*cursor && !digit(*cursor)) ++cursor;
        if (!*cursor) return fallback;
        channel.first = cursor;
        do { ++cursor; } while (digit(*cursor));
        channel.end = cursor;
    }
    const auto channel_byte = [](Digits channel) {
        unsigned value = 0;
        for (auto p = channel.first; p != channel.end; ++p) {
            const auto number = static_cast<unsigned>(*p - '0');
            if (value > (0x7fffffffU - number) / 10) {
                *crt_errno_1004ccf7() = ERANGE;
                return static_cast<BYTE>(0xff);
            }
            value = value * 10 + number;
        }
        return static_cast<BYTE>(value);
    };
    const auto red = channel_byte(channels[0]);
    const auto green = channel_byte(channels[1]);
    const auto blue = channel_byte(channels[2]);
    return RGB(red, green, blue);
}

void apply_theme_colors(ProxyTheme& theme, const UpdaterState& state, UINT id)
{
    const auto apply = [&](COLORREF& color) { color = theme_color(state, id++, color); };
    apply(theme.dialogText);
    apply(theme.dialogBackground);
    apply(theme.controlText);
    apply(theme.controlBackground);
    for (unsigned i = 0; i != std::size(theme.palette); ++i) {
        // Both groups load +0x34 before +0x30.
        apply(theme.palette[i == 6 ? 7 : i == 7 ? 6 : i]);
    }
    apply(theme.inverseSelection);
}

// 10002670. Custom, language, then built-in resources.
HBITMAP load_theme_bitmap(const UpdaterState& state, UINT id)
{
    const auto name = MAKEINTRESOURCEA(id);
    const auto [custom, language, builtin] = state.resourceModules();
    if (custom) {
        if (const auto bitmap = LoadBitmapA(custom, name)) return bitmap;
    }
    if (language) {
        if (const auto bitmap = LoadBitmapA(language, name)) return bitmap;
    }
    return LoadBitmapA(builtin, name);
}

bool has_custom_theme_colors(const ProxyTheme& theme, const UpdaterState& state)
{
    // 10008939 repeats the control colors and compares palette[3] to highlight.
    return theme.dialogBrush || theme.controlBrush ||
           theme.dialogText != GetSysColor(COLOR_BTNTEXT) ||
           theme.dialogBackground != GetSysColor(COLOR_BTNFACE) ||
           theme.controlText != GetSysColor(COLOR_WINDOWTEXT) ||
           theme.controlBackground != GetSysColor(COLOR_WINDOW) ||
           theme.controlText != GetSysColor(COLOR_BTNSHADOW) ||
           theme.controlBackground != GetSysColor(COLOR_3DHIGHLIGHT) ||
           theme.palette[2] != GetSysColor(COLOR_BTNSHADOW) ||
           theme.palette[3] != GetSysColor(COLOR_3DHIGHLIGHT) ||
           theme.palette[4] != GetSysColor(COLOR_3DHIGHLIGHT) ||
           theme.palette[5] != GetSysColor(COLOR_3DHIGHLIGHT) ||
           palette_differs(theme, 6, 31) || message_dialog::loadUpdaterText(state, 0x455).empty() ||
           palette_differs(theme, 61, 73) ||
           theme.inverseSelection != (~GetSysColor(COLOR_HIGHLIGHT) & 0x00ffffffu) ||
           uses_owner_draw_10007a10(theme);
}

} // namespace

bool uses_owner_draw_10007a10(const ProxyTheme& theme)
{
    return palette_differs(theme, 31, 61);
}

void load_proxy_theme(ProxyTheme& theme, const UpdaterState& state, UINT bitmapId, UINT colorStringId)
{
    reset_proxy_theme_10007680(&theme);
    const auto try_pattern = [&](UINT id) {
        if (const auto bitmap = load_theme_bitmap(state, id)) {
            theme.dialogBrush = CreatePatternBrush(bitmap);
            DeleteObject(bitmap);
        }
    };

    // 10007490: Windows 95 skips the two alternate bitmaps.
    OSVERSIONINFOA version{};
    version.dwOSVersionInfoSize = sizeof(version);
#pragma warning(suppress : 4996)
    GetVersionExA(&version);
    if (version.dwPlatformId != VER_PLATFORM_WIN32_WINDOWS || version.dwMinorVersion != 0) {
        try_pattern(bitmapId + 1);
        if (!theme.dialogBrush) try_pattern(0x515);
    }
    if (!theme.dialogBrush) try_pattern(bitmapId);
    if (!theme.dialogBrush) try_pattern(0x514);

    apply_theme_colors(theme, state, 0x4b0);
    apply_theme_colors(theme, state, colorStringId);
    theme.customColors = has_custom_theme_colors(theme, state);
    if (theme.customColors) {
        if (!theme.dialogBrush) theme.dialogBrush = CreateSolidBrush(theme.dialogBackground);
        if (!theme.controlBrush) theme.controlBrush = CreateSolidBrush(theme.controlBackground);
    }
}

// 10007CB0
void __fastcall load_proxy_theme_10007cb0(ProxyTheme* theme, void*, UINT bitmapId, UINT colorStringId)
{
    load_proxy_theme(*theme, updaterState(), bitmapId, colorStringId);
}

// 10002790 constructs a new CString in the caller's result slot.
char** __fastcall load_updater_string_10002790(UpdaterState* state, void*, char** result, UINT id)
{
    const auto text = message_dialog::loadUpdaterText(*state, id);
    construct_framework_literal(*result, text.c_str());
    return result;
}

// 10002D00 calls 10002C40 six times in resource order.
char** __fastcall format_active_validation_patch_10002d00(
    UpdaterState* state, void*, char** result, UINT firstId)
{
    std::string joined;
    for (unsigned i = 0; i != 6; ++i) {
        const auto fragment = message_dialog::loadUpdaterText(*state, firstId + i);
        if (fragment.empty() || fragment == " ") continue;
        if (!joined.empty()) joined += "\n\n";
        joined += fragment;
    }
    construct_framework_literal(*result, joined.c_str());
    return result;
}

namespace {

struct ProxyBackground {
    using Delete = void* (__fastcall*)(void*, void*, unsigned);
    static constexpr Delete methods[]{delete_proxy_object<ProxyBackground>};
    const Delete* vtable = methods; // 10068C30
    ProxyTheme* theme = nullptr;
    HWND window = nullptr;
    void paint_10006f40(FrameworkDeviceContext* dc) const;
    ~ProxyBackground() { vtable = methods; } // 10006F30
};

// 10006F40: draw the eight strokes around the child rectangle in parent coordinates.
void ProxyBackground::paint_10006f40(FrameworkDeviceContext* dc) const
{
    if (!theme) return;
    const auto firstColor = theme->palette[0], secondColor = theme->palette[1];
    const auto parent = GetParent(window);
    RECT bounds;
    GetWindowRect(window, &bounds);
    POINT topLeft{bounds.left, bounds.top}, bottomRight{bounds.right, bounds.bottom};
    ScreenToClient(parent, &topLeft);
    ScreenToClient(parent, &bottomRight);
    const auto& [left, top] = topLeft;
    const auto& [right, bottom] = bottomRight;

    FrameworkPen first, second;
    attach_gdi_object_1005daf6(&first, nullptr, CreatePen(PS_SOLID, 0, firstColor));
    attach_gdi_object_1005daf6(&second, nullptr, CreatePen(PS_SOLID, 0, secondColor));
    const auto stroke = [dc](const FrameworkPen& pen, int x, int y, int endX, int endY) {
        auto* const previous = select_dc_object_1005d5cd(dc, nullptr, &pen);
        POINT unused;
        set_dc_pair<POINT, MoveToEx, int, int>(dc, nullptr, &unused, x, y); // 1005D8BD
        dc_line_to_1005d909(dc, nullptr, endX, endY);
        return previous;
    };
    const auto* const previous = stroke(second, left, bottom - 1, right, bottom - 1);
    stroke(first, left, bottom - 2, right, bottom - 2);
    stroke(second, right - 1, top, right - 1, bottom - 1);
    stroke(first, right - 2, top, right - 2, bottom - 1);
    stroke(second, left + 1, top, left + 1, bottom - 2);
    stroke(first, left, top, left, bottom - 2);
    stroke(second, left + 2, top + 1, right - 2, top + 1);
    stroke(first, left + 1, top, right - 2, top);
    select_dc_object_1005d5cd(dc, nullptr, previous);
}

extern const FrameworkDialogMethods proxy_dialog_methods_10069624;

struct ProxyDialog {
    explicit ProxyDialog(UpdaterState& updater) : state(&updater)
    {
        dialog.window.methods = &proxy_dialog_methods_10069624.window;
    } // 10014D60

    FrameworkDialog dialog;
    UpdaterState* state;
    HBITMAP image = nullptr;
    ProxyTheme theme;
    ProxyBackground background;
    ProxyButton useProxy;
    ThemedProxyButton help, ok, cancel;
    ProxyStatic portLabel;
    ProxyEdit port;
    ProxyStatic imageControl, description;
    ProxyEdit host;
    ProxyStatic hostLabel;
};
static_assert(sizeof(ProxyDialog) == 0x418);
static_assert(offsetof(ProxyDialog, state) == 0x5c);
static_assert(offsetof(ProxyDialog, theme) == 0x64);
static_assert(offsetof(ProxyDialog, background) == 0x1a8);
static_assert(offsetof(ProxyDialog, useProxy) == 0x1b4);
static_assert(offsetof(ProxyDialog, help) == 0x1f0 && offsetof(ProxyDialog, cancel) == 0x270);
static_assert(offsetof(ProxyDialog, port) == 0x2ec && offsetof(ProxyDialog, host) == 0x3a0);
static_assert(offsetof(ProxyDialog, hostLabel) == 0x3dc);
static_assert(offsetof(ProxyDialog, image) == 0x60 && offsetof(ProxyDialog, ok) == 0x230);
static_assert(offsetof(ProxyDialog, portLabel) == 0x2b0 && offsetof(ProxyDialog, imageControl) == 0x328);
static_assert(offsetof(ProxyDialog, description) == 0x364);

// 10014FC0 calls 10058483 with a borrowed resource, even when loading fails.
void setup_proxy_dialog_10014fc0(ProxyDialog& object, FrameworkWindow* parent)
{
    const auto resource = load_updater_dialog_10002570(*object.state, 0x27dc);
    if (!object.dialog.parent) object.dialog.parent = parent;
    object.dialog.templateResource = resource;
}

void __fastcall proxy_exchange_10015140(void* object, void*, void* exchange)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, 0x2849, &dlg.useProxy.window);
    exchange_control_1005dda1(data, 0x2848, &dlg.help.window);
    exchange_control_1005dda1(data, IDOK, &dlg.ok.window);
    exchange_control_1005dda1(data, IDCANCEL, &dlg.cancel.window);
    exchange_control_1005dda1(data, 0x284d, &dlg.portLabel.window);
    exchange_control_1005dda1(data, 0x284b, &dlg.port.window);
    exchange_control_1005dda1(data, 0x283e, &dlg.imageControl.window);
    exchange_control_1005dda1(data, 0x283f, &dlg.description.window);
    exchange_control_1005dda1(data, 0x284a, &dlg.host.window);
    exchange_control_1005dda1(data, 0x284c, &dlg.hostLabel.window);
}

void enable_proxy_control_1005b52a(FrameworkWindow& control, BOOL enabled)
{
    if (auto* const site = control.controlSite) {
        framework_method<BOOL (__thiscall*)(void*, BOOL)>(site, 0xa8)(site, enabled);
    } else {
        EnableWindow(control.hwnd, enabled);
    }
}

void __fastcall proxy_toggle_10015780(void* object)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    const auto checked = static_cast<BOOL>(SendMessageA(dlg.useProxy.window.hwnd, BM_GETCHECK, 0, 0));
    enable_proxy_control_1005b52a(dlg.hostLabel.window, checked);
    enable_proxy_control_1005b52a(dlg.host.window, checked);
    enable_proxy_control_1005b52a(dlg.portLabel.window, checked);
    enable_proxy_control_1005b52a(dlg.port.window, checked);
}

struct ProxyControlText {
    char* text = empty_cstring_chars_1007e2ec;
    ~ProxyControlText() { destroy_framework_string_1005bd0c(text); }
};

// 1005BA81. Copy an unlocked string by retaining its data.
void copy_version_text(char*& output, char* source)
{
    auto& header = cstring_header(source);
    if (header.references < 0) {
        construct_framework_literal(output, source);
    } else {
        output = source;
        InterlockedIncrement(&header.references);
    }
}

// 10017CB0 reads the fixed file version and keeps the default on failure.
char** __cdecl read_file_version_10017cb0(char** output, char* const* path)
{
    ProxyControlText version;
    copy_version_text(version.text, default_version_100807e0);
    DWORD ignored;
    const auto bytes = GetFileVersionInfoSizeA(*path, &ignored);
    void* data = nullptr;
    if (bytes) {
        data = framework_allocate_1005c1eb(bytes);
        void* value;
        UINT size;
        if (GetFileVersionInfoA(*path, ignored, bytes, data) && VerQueryValueA(data, "\\", &value, &size)) {
            const auto& fixed = *static_cast<const VS_FIXEDFILEINFO*>(value);
            char formatted[64];
            const int length = wsprintfA(formatted, "%d.%d.%d.%d", HIWORD(fixed.dwFileVersionMS),
                                         LOWORD(fixed.dwFileVersionMS), HIWORD(fixed.dwFileVersionLS),
                                         LOWORD(fixed.dwFileVersionLS));
            const auto& header = cstring_header(version.text);
            if (header.references > 1 || length > header.capacity) {
                destroy_framework_string_1005bd0c(version.text);
                version.text = empty_cstring_chars_1007e2ec;
                allocate_cstring_1005bb79(version.text, length);
            }
            std::memcpy(version.text, formatted, length);
            cstring_header(version.text).length = length;
            version.text[length] = '\0';
        }
    }
    crt_free_1004be04(data);
    copy_version_text(*output, version.text);
    return output;
}

const FrameworkMapRuntimeClass brush_class_1006bc08{
    "CBrush", sizeof(FrameworkGdiObject), 0xffff, nullptr, &gdi_object_class_1006bc48, nullptr
};
const FrameworkMapRuntimeClass* __fastcall brush_runtime_class_1005e6fa(void*) { return &brush_class_1006bc08; }
void* __fastcall delete_brush_10004df0(void*, void*, unsigned);
constexpr FrameworkGdiObjectMethods brush_methods_10068a9c{
    brush_runtime_class_1005e6fa, delete_brush_10004df0, serialize_pointer_map_10001370
};

struct FrameworkBrush : FrameworkGdiObject {
    FrameworkBrush() : FrameworkGdiObject{&brush_methods_10068a9c, nullptr} {}
    ~FrameworkBrush() noexcept(false) { delete_gdi_object_10004d30(this, nullptr, 0); } // 10004E10
};
static_assert(sizeof(FrameworkBrush) == sizeof(FrameworkGdiObject));

void* __fastcall delete_brush_10004df0(void* object, void*, unsigned flags)
{
    static_cast<FrameworkBrush*>(object)->~FrameworkBrush();
    if (flags & 1) crt_free_1004be04(object);
    return object;
}

// 1000C2AA..1000C6A1: All three frame routines use this same GDI sequence.
void draw_button_frame(HDC dc, const RECT& bounds, const COLORREF* palette)
{
    COLORREF colors[9];
    std::memcpy(colors, palette, sizeof colors);
    FrameworkPen pens[9];
    for (std::size_t i = 0; i < std::size(pens); ++i) {
        attach_gdi_object_1005daf6(&pens[i], nullptr, CreatePen(PS_SOLID, 0, colors[i]));
    }
    FrameworkBrush brush;
    attach_gdi_object_1005daf6(&brush, nullptr, CreateSolidBrush(colors[8]));

    const auto oldPen = SelectObject(dc, pens[8].handle);
    const auto oldBrush = SelectObject(dc, brush.handle);
    const auto& [left, top, right, bottom] = bounds;
    Rectangle(dc, left + 2, top + 2, right - 2, bottom - 2);

    // Keep GDI's endpoint rules, including for empty or narrow rectangles.
    const auto stroke = [&](std::size_t pen, LONG x, LONG y, LONG endX, LONG endY) {
        SelectObject(dc, pens[pen].handle);
        MoveToEx(dc, x, y, nullptr);
        LineTo(dc, endX, endY);
    };
    stroke(4, left,      bottom - 1, right,     bottom - 1);
    stroke(5, left + 1,  bottom - 2, right - 1, bottom - 2);
    stroke(6, right - 1, top,        right - 1, bottom - 1);
    stroke(7, right - 2, top + 1,    right - 2, bottom - 2);
    stroke(2, left,      top,        left,      bottom - 1);
    stroke(3, left + 1,  top + 1,    left + 1,  bottom - 2);
    stroke(0, left + 1,  top,        right - 1, top);
    stroke(1, left + 2,  top + 1,    right - 2, top + 1);

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
}

static_assert(offsetof(ThemedProxyButton, theme) == 0x3c);

// ECX holds the button. EDX is unused. The callee pops HDC and RECT (0x14 bytes).
void __fastcall draw_normal_button_frame_1000c180(const ThemedProxyButton* button, void*, HDC dc, RECT bounds)
{
    draw_button_frame(dc, bounds, button->theme->palette + 31); // +0x94
}

void __fastcall draw_focused_button_frame_1000c6c0(const ThemedProxyButton* button, void*, HDC dc, RECT bounds)
{
    draw_button_frame(dc, bounds, button->theme->palette + 41); // +0xBC
}

void __fastcall draw_pressed_button_frame_1000cc00(const ThemedProxyButton* button, void*, HDC dc, RECT bounds)
{
    draw_button_frame(dc, bounds, button->theme->palette + 51); // +0xE4
}

// 1000D140 draws the frame first, then the button text in its client rectangle.
void __fastcall draw_themed_button_1000d140(void* object, void*, const DRAWITEMSTRUCT* item)
{
    auto& button = *static_cast<ThemedProxyButton*>(object);
    RECT bounds;
    GetClientRect(button.window.hwnd, &bounds);
    ProxyControlText caption;
    get_control_text_10059760(&button.window, nullptr, &caption.text);
    const auto dc = item->hDC;
    SetBkMode(dc, TRANSPARENT);
    COLORREF color;
    if (item->itemState & ODS_SELECTED) {
        draw_pressed_button_frame_1000cc00(&button, nullptr, dc, bounds);
        bounds.left += 2;
        bounds.top += 2;
        color = button.theme->palette[60];
    } else if (item->itemState & ODS_FOCUS) {
        draw_focused_button_frame_1000c6c0(&button, nullptr, dc, bounds);
        color = button.theme->palette[50];
    } else {
        draw_normal_button_frame_1000c180(&button, nullptr, dc, bounds);
        color = button.theme->palette[40];
    }
    const auto oldColor = SetTextColor(dc, color);
    DrawTextA(dc, caption.text, cstring_header(caption.text).length, &bounds,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(dc, oldColor);
}

extern const FrameworkDialogMethods about_dialog_methods_10068714;

struct AboutDialog {
    AboutDialog() { dialog.window.methods = &about_dialog_methods_10068714.window; } // 100013F0

    FrameworkDialog dialog;
    ProxyTheme theme;
    ProxyStatic icon;
    ThemedProxyButton ok;
};
static_assert(sizeof(AboutDialog) == 0x21c);
static_assert(offsetof(AboutDialog, theme) == 0x5c);
static_assert(offsetof(AboutDialog, icon) == 0x1a0);
static_assert(offsetof(AboutDialog, ok) == 0x1dc);

// 10001500 loads the global updater's template and borrows the proxy as owner.
void setup_about_dialog_10001500(AboutDialog& about, FrameworkWindow* parent)
{
    const auto resource = load_updater_dialog_10002570(updaterState(), 0x27e0);
    if (!about.dialog.parent) about.dialog.parent = parent;
    about.dialog.templateResource = resource;
}

void __fastcall about_exchange_10001530(void* object, void*, void* exchange)
{
    auto& about = *static_cast<AboutDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, IDOK, &about.ok.window);
    exchange_control_1005dda1(data, 0x2851, &about.icon.window);
}

HICON load_updater_icon_10002730(const UpdaterState& state, WORD id)
{
    const auto modules = state.resourceModules();
    for (std::size_t i = 0; i != modules.size() - 1; ++i) {
        if (modules[i]) {
            if (const auto icon = LoadIconA(modules[i], MAKEINTRESOURCEA(id))) return icon;
        }
    }
    return LoadIconA(modules.back(), MAKEINTRESOURCEA(id));
}

// 1000C130 attaches the theme even when the button keeps its original style.
void set_button_theme_1000c130(ThemedProxyButton& button, ProxyTheme* theme)
{
    button.theme = theme;
    if (!theme || !uses_owner_draw_10007a10(*theme)) return;
    const auto style = GetWindowLongA(button.window.hwnd, GWL_STYLE);
    SetWindowLongA(button.window.hwnd, GWL_STYLE, style | BS_OWNERDRAW);
}

void set_window_text_1005b472(FrameworkWindow& window, const char* text)
{
    if (auto* const site = window.controlSite) {
        framework_method<void (__thiscall*)(void*, const char*)>(site, 0x80)(site, text);
    } else {
        SetWindowTextA(window.hwnd, text);
    }
}

void set_dialog_item_text_1005b3dc(FrameworkWindow& window, int id, const char* text)
{
    if (auto* const container = window.controlContainer) {
        framework_method<void (__thiscall*)(void*, int, const char*)>(container, 0x84)(container, id, text);
    } else {
        SetDlgItemTextA(window.hwnd, id, text);
    }
}

// 1005C09F appends the counted version string, including any embedded NUL bytes.
void append_about_version(ProxyControlText& caption, const ProxyControlText& version)
{
    const auto length = cstring_header(version.text).length;
    if (!length) return;
    const auto oldLength = cstring_header(caption.text).length;
    auto* const buffer = prepare_cstring_buffer(caption.text, oldLength + length);
    std::memcpy(buffer + oldLength, version.text, length);
}

BOOL __fastcall initialize_about_dialog_10001570(void* object)
{
    auto& about = *static_cast<AboutDialog*>(object);
    initialize_dialog_1005879f(&about.dialog);
    load_proxy_theme_10007cb0(&about.theme, nullptr, 0xe74, 0xe10);
    set_button_theme_1000c130(about.ok, &about.theme);

    auto& state = updaterState();
    if (const auto icon = load_updater_icon_10002730(state, 0x2710)) {
        SendMessageA(about.icon.window.hwnd, STM_SETICON, reinterpret_cast<WPARAM>(icon), 0);
    } else {
        set_window_text_1005b472(about.icon.window, "");
    }

    ProxyControlText version, caption;
    construct_executable_version_string_10017de0(&version.text);
    load_updater_string_10002790(&state, nullptr, &caption.text, 0xdac);
    append_about_version(caption, version);
    set_dialog_item_text_1005b3dc(about.dialog.window, 0x2854, caption.text);
    {
        ProxyControlText title;
        load_updater_string_10002790(&state, nullptr, &title.text, 0xdae);
        set_window_text_1005b472(about.dialog.window, title.text);
    }
    const auto setLabel = [&](UINT resource, int control) {
        ProxyControlText label;
        load_updater_string_10002790(&state, nullptr, &label.text, resource);
        set_dialog_item_text_1005b3dc(about.dialog.window, control, label.text);
    };
    setLabel(0xdad, 0x2855);
    setLabel(0x44e, IDOK);
    return TRUE;
}

HBRUSH __fastcall about_control_color_10001710(void*, void*, void*, FrameworkWindow*, UINT);

struct AboutColorEntry {
    FrameworkMessageEntryFields fields;
    decltype(&about_control_color_10001710) handler;
};
static_assert(sizeof(AboutColorEntry) == frameworkMessageEntrySize);
constexpr AboutColorEntry about_color_entries_100686e0[]{
    {{0x0019, 0, 0, 0, 4}, about_control_color_10001710},
    {}
};
const FrameworkMessageMap about_message_map_100686d8{&dialog_message_map_1006b288, about_color_entries_100686e0};

const void* __fastcall about_message_map_10001560(void*) { return &about_message_map_100686d8; }

constexpr FrameworkDialogMethods about_dialog_methods_10068714 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<AboutDialog>;
    methods.window.messageMap = about_message_map_10001560;
    methods.window.doDataExchange = about_exchange_10001530;
    methods.onInit = initialize_about_dialog_10001570;
    return methods;
}();

HBITMAP load_download_source_bitmap_10002600(const UpdaterState&, WORD, WORD);
void map_motd_rect(const FrameworkWindow&, RECT&, decltype(&ScreenToClient));
void assign_framework_text(char*&, const char*);
int erase_framework_text(char*&, int, int);

// 10015010..100150E5 replaces the bitmap and centers its existing control.
void set_proxy_bitmap_10015010(ProxyDialog& dlg, HBITMAP bitmap)
{
    if (dlg.image) DeleteObject(dlg.image);
    dlg.image = bitmap;
    auto& control = dlg.imageControl.window;
    if (bitmap) SendMessageA(control.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(bitmap));

    auto& window = dlg.dialog.window;
    RECT description, frame, image, bounds;
    GetWindowRect(dlg.description.window.hwnd, &description);
    GetWindowRect(GetDlgItem(window.hwnd, 0x283d), &frame);
    GetWindowRect(control.hwnd, &image);
    GetWindowRect(window.hwnd, &bounds);
    map_motd_rect(window, description, ScreenToClient);
    map_motd_rect(window, frame, ScreenToClient);
    const auto width = image.right - image.left, height = image.bottom - image.top;
    set_window_position_1005b499(control, nullptr, (description.left - width) / 2,
                                 (frame.top - height) / 2, width, height, SWP_NOZORDER);
}

// 10015210..100156A6. The base result does not change the final TRUE.
BOOL __fastcall initialize_proxy_dialog_10015210(void* object)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    auto& window = dlg.dialog.window;
    initialize_dialog_1005879f(&dlg.dialog);

    auto& globals = updaterState();
    if (const auto* menu = menu_from_handle_1005c291(GetSystemMenu(window.hwnd, FALSE))) {
        ProxyControlText about;
        load_updater_string_10002790(&globals, nullptr, &about.text, 0x233f);
        if (cstring_header(about.text).length) {
            AppendMenuA(menu->handle, MF_SEPARATOR, 0, nullptr);
            AppendMenuA(menu->handle, MF_STRING, 0x10, about.text);
        }
    }
    if (const auto icon = load_updater_icon_10002730(globals, 0x2710)) {
        SendMessageA(window.hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageA(window.hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    }

    set_proxy_bitmap_10015010(dlg, load_download_source_bitmap_10002600(*dlg.state, 0x76e, 0x516));
    {
        ProxyControlText description;
        format_active_validation_patch_10002d00(dlg.state, nullptr, &description.text, 0x6a5);
        set_window_text_1005b472(dlg.description.window, description.text); // 10014FF0
    }
    const auto label = [&](FrameworkWindow& control, UINT resource) {
        ProxyControlText text;
        load_updater_string_10002790(dlg.state, nullptr, &text.text, resource);
        set_window_text_1005b472(control, text.text);
    };
    label(window, 0x6a4);
    label(dlg.useProxy.window, 0x6ab);
    label(dlg.hostLabel.window, 0x6ac);
    label(dlg.portLabel.window, 0x6ad);
    // The native code loads and sets the Help caption three times.
    for (int i = 0; i != 3; ++i) label(dlg.help.window, 0x6ae);

    const auto itemLabel = [&](int control, UINT resource) {
        ProxyControlText text;
        load_updater_string_10002790(dlg.state, nullptr, &text.text, resource);
        set_dialog_item_text_1005b3dc(window, control, text.text);
    };
    itemLabel(IDOK, 0x44e);
    itemLabel(IDCANCEL, 0x44f);

    readProxyAddress(true); // 10029DF0(1)
    ProxyControlText address;
    construct_framework_literal(address.text, readProxyAddress(false).c_str()); // 1002A110 / 10014640
    if (!*address.text) {
        SendMessageA(dlg.useProxy.window.hwnd, BM_SETCHECK, BST_UNCHECKED, 0);
        set_window_text_1005b472(dlg.host.window, "");
        set_window_text_1005b472(dlg.port.window, "");
    } else {
        ProxyControlText host, port;
        copy_version_text(host.text, address.text); // 1005BA81
        copy_version_text(port.text, address.text);
        const auto* const colon = find_framework_path_byte<false>(port.text, ':');
        // The caller tests and sign-extends only AL from CString::ReverseFind.
        const auto split = static_cast<signed char>(colon ? colon - port.text : -1);
        if (split == -1) {
            assign_framework_text(port.text, "80");
        } else {
            erase_framework_text(host.text, split, cstring_header(host.text).length - split);
            erase_framework_text(port.text, 0, split + 1);
        }
        SendMessageA(dlg.useProxy.window.hwnd, BM_SETCHECK, BST_CHECKED, 0);
        set_window_text_1005b472(dlg.host.window, host.text);
        set_window_text_1005b472(dlg.port.window, port.text);
    }

    load_proxy_theme_10007cb0(&dlg.theme, nullptr, 0x76c, 0x708);
    const auto frame = GetDlgItem(window.hwnd, 0x283d);
    dlg.background.theme = &dlg.theme; // 10004FB0
    dlg.background.window = frame;
    ShowWindow(frame, SW_HIDE);
    set_button_theme_1000c130(dlg.help, &dlg.theme);
    set_button_theme_1000c130(dlg.ok, &dlg.theme);
    set_button_theme_1000c130(dlg.cancel, &dlg.theme);
    proxy_toggle_10015780(&dlg); // 100150F0 is the same control update.
    if (dlg.state->proxyHelp) {
        auto& help = dlg.help.window;
        if (auto* const site = help.controlSite) {
            framework_method<BOOL (__thiscall*)(void*, int)>(site, 0xa0)(site, SW_SHOW);
        } else {
            ShowWindow(help.hwnd, SW_SHOW);
        }
    }
    return TRUE;
}

void __fastcall proxy_accept_10015790(void* object)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    ProxyControlText host, port;
    if (SendMessageA(dlg.useProxy.window.hwnd, BM_GETCHECK, 0, 0)) {
        get_control_text_10059760(&dlg.host.window, nullptr, &host.text);
        get_control_text_10059760(&dlg.port.window, nullptr, &port.text);
    }

    // The file changes before the base OK handler. Cancel does not take this path.
    {
        std::string address(host.text);
        if (*port.text != '\0') address.append(":").append(port.text);
        writeProxyAddress(address);
    }
    accept_dialog_10058804(&dlg.dialog);
}

void __fastcall proxy_paint_10015930(void* object)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    FrameworkPaintContext paint(dlg.dialog.window);
    dlg.background.paint_10006f40(&paint.base.dc);
}

void __fastcall proxy_help_100158f0(void* object)
{
    if (const auto help = static_cast<ProxyDialog*>(object)->state->proxyHelp) help();
}

void __fastcall proxy_size_10015990(void* object, void*, UINT type, int, int)
{
    auto& dlg = *static_cast<ProxyDialog*>(object);
    default_window_message_10058d19(&dlg.dialog.window);
    if (type != SIZE_MINIMIZED) return;
    if (auto* const parent = select_updater_parent_10002050(*dlg.state)) {
        PostMessageA(parent->hwnd, WM_USER + 0x14, reinterpret_cast<WPARAM>(dlg.dialog.window.hwnd), 0);
    }
}

// 10069570: MFC signature tags select the corresponding native call shape.
struct ProxyMessageEntry {
    FrameworkMessageEntryFields fields;
    union Handler {
        constexpr Handler() : command(nullptr) {}
        constexpr Handler(FrameworkWindowMethods::Hook value) : command(value) {}
        constexpr Handler(decltype(&proxy_system_command_100156b0) value) : systemCommand(value) {}
        constexpr Handler(decltype(&proxy_control_color_10015900) value) : controlColor(value) {}
        constexpr Handler(decltype(&proxy_size_10015990) value) : resize(value) {}

        FrameworkWindowMethods::Hook command;
        decltype(&proxy_system_command_100156b0) systemCommand;
        decltype(&proxy_control_color_10015900) controlColor;
        decltype(&proxy_size_10015990) resize;
    } handler;
};
static_assert(offsetof(ProxyMessageEntry, handler) == 0x14);
static_assert(sizeof(ProxyMessageEntry) == frameworkMessageEntrySize);
constexpr ProxyMessageEntry proxy_message_entries_10069578[]{
    {{WM_SYSCOMMAND, 0, 0, 0, 0x12}, proxy_system_command_100156b0},
    {{WM_COMMAND, BN_CLICKED, 0x2849, 0x2849, 0xc}, proxy_toggle_10015780},
    {{WM_COMMAND, BN_CLICKED, 0x2848, 0x2848, 0xc}, proxy_help_100158f0},
    {{0x0019, 0, 0, 0, 4}, proxy_control_color_10015900},
    {{WM_PAINT, 0, 0, 0, 0xc}, proxy_paint_10015930},
    {{WM_SIZE, 0, 0, 0, 0x11}, proxy_size_10015990},
    {}
};
const FrameworkMessageMap proxy_message_map_10069570{&dialog_message_map_1006b288, proxy_message_entries_10069578};

const void* __fastcall proxy_message_map_10015200(void*) { return &proxy_message_map_10069570; }

constexpr FrameworkDialogMethods proxy_dialog_methods_10069624 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<ProxyDialog>;
    methods.window.messageMap = proxy_message_map_10015200;
    methods.window.doDataExchange = proxy_exchange_10015140;
    methods.onInit = initialize_proxy_dialog_10015210;
    methods.onOK = proxy_accept_10015790;
    return methods;
}();

} // namespace

// 10017DE0 looks up the main executable, not this DLL.
char** __cdecl construct_executable_version_string_10017de0(char** output)
{
    char path[MAX_PATH];
    path[0] = '\0';
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    ProxyControlText executable;
    construct_framework_literal(executable.text, path);
    return read_file_version_10017cb0(output, &executable.text);
}

// 100156B0 reserves system command 0x10 for the modal About dialog.
void __fastcall proxy_system_command_100156b0(void* object, void*, UINT command, LPARAM)
{
    auto& proxy = *static_cast<ProxyDialog*>(object);
    if ((command & 0xfff0u) != 0x10u) {
        default_window_message_10058d19(&proxy.dialog.window);
        return;
    }

    AboutDialog about;
    setup_about_dialog_10001500(about, &proxy.dialog.window);
    do_dialog_modal_10058519(&about.dialog);
}

extern UINT drag_list_message_10082c4c;

namespace {

struct MonitorMethods {
    decltype(&MonitorFromWindow) fromWindow;
    decltype(&MonitorFromRect) fromRect;
    decltype(&GetMonitorInfoA) getInfo;
    bool queried;
};
MonitorMethods monitorMethods;
constexpr std::uintptr_t primaryMonitorMarker = 0x12340042;

// 1004892B requires all six USER32 entries before selecting the monitor API.
bool resolve_monitor_methods_1004892b()
{
    if (!monitorMethods.queried) {
        const auto user = GetModuleHandleA("USER32");
        if (user && GetProcAddress(user, "GetSystemMetrics") &&
            (monitorMethods.fromWindow = reinterpret_cast<decltype(monitorMethods.fromWindow)>(GetProcAddress(user, "MonitorFromWindow"))) &&
            (monitorMethods.fromRect = reinterpret_cast<decltype(monitorMethods.fromRect)>(GetProcAddress(user, "MonitorFromRect"))) &&
            GetProcAddress(user, "MonitorFromPoint") && GetProcAddress(user, "EnumDisplayMonitors")) {
            monitorMethods.getInfo = reinterpret_cast<decltype(monitorMethods.getInfo)>(GetProcAddress(user, "GetMonitorInfoA"));
        }
        if (!monitorMethods.getInfo) {
            monitorMethods.fromWindow = nullptr;
            monitorMethods.fromRect = nullptr;
        }
        monitorMethods.queried = true;
    }
    return monitorMethods.getInfo != nullptr;
}

HMONITOR monitor_from_rect_10048a03(const RECT& rect, DWORD flags)
{
    if (resolve_monitor_methods_1004892b()) return monitorMethods.fromRect(&rect, flags);
    if ((flags & 3u) ||
        (rect.right > 0 && rect.bottom > 0 &&
         rect.left < GetSystemMetrics(SM_CXSCREEN) && rect.top < GetSystemMetrics(SM_CYSCREEN))) {
        return reinterpret_cast<HMONITOR>(primaryMonitorMarker);
    }
    return nullptr;
}

HMONITOR monitor_from_window_10048a59(HWND window, DWORD flags)
{
    if (resolve_monitor_methods_1004892b()) return monitorMethods.fromWindow(window, flags);
    if (flags & 3u) return reinterpret_cast<HMONITOR>(primaryMonitorMarker);

    RECT rect;
    if (IsIconic(window)) {
        WINDOWPLACEMENT placement;
        if (!GetWindowPlacement(window, &placement)) return nullptr;
        rect = placement.rcNormalPosition;
    } else if (!GetWindowRect(window, &rect)) {
        return nullptr;
    }
    return monitor_from_rect_10048a03(rect, flags);
}

BOOL read_monitor_info_10048ac4(HMONITOR monitor, MONITORINFO* info)
{
    if (resolve_monitor_methods_1004892b()) return monitorMethods.getInfo(monitor, info);
    if (reinterpret_cast<std::uintptr_t>(monitor) != primaryMonitorMarker || !info ||
        info->cbSize < sizeof(MONITORINFO)) return FALSE;
    RECT work;
    if (!SystemParametersInfoA(SPI_GETWORKAREA, 0, &work, 0)) return FALSE;
    info->rcMonitor = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    info->rcWork = work;
    info->dwFlags = MONITORINFOF_PRIMARY;
    if (info->cbSize >= sizeof(MONITORINFOEXA)) {
        lstrcpyA(reinterpret_cast<MONITORINFOEXA*>(info)->szDevice, "DISPLAY");
    }
    return TRUE;
}

LONG centered_coordinate(LONG begin, LONG end, LONG extent, LONG low, LONG high)
{
    const auto sum = static_cast<LONG>(static_cast<DWORD>(begin) + static_cast<DWORD>(end));
    const auto position = sum / 2 - extent / 2;
    if (position < low) return low;
    const auto edge = static_cast<LONG>(static_cast<DWORD>(position) + static_cast<DWORD>(extent));
    return edge > high ? static_cast<LONG>(static_cast<DWORD>(high) - static_cast<DWORD>(extent)) : position;
}

} // namespace

// 1005AAF8 centers child dialogs in their parent and top-level dialogs on a monitor.
void __fastcall center_window_1005aaf8(FrameworkWindow* window, void*, FrameworkWindow* alternateOwner)
{
    const bool child = (window_style_1005b43e(*window) & WS_CHILD) != 0;
    HWND owner;
    if (alternateOwner) {
        owner = alternateOwner->hwnd;
    } else {
        owner = child ? GetParent(window->hwnd) : GetWindow(window->hwnd, GW_OWNER);
        if (owner) {
            if (auto overrideOwner = SendMessageA(owner, 0x36b, 0, 0)) owner = reinterpret_cast<HWND>(overrideOwner);
        }
    }

    RECT frame, area, bounds;
    GetWindowRect(window->hwnd, &frame);
    if (child) {
        const auto parent = GetParent(window->hwnd);
        GetClientRect(parent, &bounds);
        GetClientRect(owner, &area);
        MapWindowPoints(owner, parent, reinterpret_cast<POINT*>(&area), 2);
    } else {
        if (owner) {
            const auto style = GetWindowLongA(owner, GWL_STYLE);
            if (!(style & WS_VISIBLE) || (style & WS_MINIMIZE)) owner = nullptr;
        }
        MONITORINFO info;
        info.cbSize = sizeof(info);
        if (owner) {
            GetWindowRect(owner, &area);
            read_monitor_info_10048ac4(monitor_from_window_10048a59(owner, MONITOR_DEFAULTTONEAREST), &info);
        } else {
            const auto* main = static_cast<const FrameworkWindow*>(active_framework_window_10048907());
            read_monitor_info_10048ac4(monitor_from_window_10048a59(main ? main->hwnd : nullptr, MONITOR_DEFAULTTOPRIMARY), &info);
            CopyRect(&area, &info.rcWork);
        }
        CopyRect(&bounds, &info.rcWork);
    }
    const auto width = static_cast<LONG>(static_cast<DWORD>(frame.right) - static_cast<DWORD>(frame.left));
    const auto height = static_cast<LONG>(static_cast<DWORD>(frame.bottom) - static_cast<DWORD>(frame.top));
    const auto x = centered_coordinate(area.left, area.right, width, bounds.left, bounds.right);
    const auto y = centered_coordinate(area.top, area.bottom, height, bounds.top, bounds.bottom);
    set_window_position_1005b499(*window, nullptr, x, y, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

namespace {

// SierraPt 1005B50F..1005B52A. A hosted control can supply its own enabled state.
BOOL __fastcall is_window_enabled_1005b50f(FrameworkWindow* window)
{
    if (auto* const site = window->controlSite) {
        using IsEnabled = BOOL (__thiscall*)(void*);
        constexpr std::size_t isEnabledSlot = 0xa4;
        return framework_method<IsEnabled>(site, isEnabledSlot)(site);
    }
    return IsWindowEnabled(window->hwnd);
}

} // namespace

// SierraPt 10058A7E..10058AA1.
void WINAPI begin_init_dialog_10058a7e(FrameworkWindow* window, RECT* rect, DWORD* style)
{
    GetWindowRect(window->hwnd, rect);
    *style = window_style_1005b43e(*window);
}

// SierraPt 10058AA1..10058B1A. A hidden top-level dialog can opt in to centering
// only if initialization did not move it and its owner is absent or disabled.
void WINAPI end_init_dialog_10058aa1(FrameworkWindow* window, const RECT* original, DWORD originalStyle)
{
    if (originalStyle & WS_VISIBLE) return;
    if (window_style_1005b43e(*window) & (WS_CHILD | WS_VISIBLE)) return;

    RECT current;
    GetWindowRect(window->hwnd, &current);
    if (current.left != original->left || current.top != original->top) return;

    auto* const owner = window_from_handle_10058db2(GetWindow(window->hwnd, GW_OWNER));
    if (owner && is_window_enabled_1005b50f(owner)) return;
    if (window->methods->canActivate(window)) center_window_1005aaf8(window, nullptr, nullptr);
}

// SierraPt 10058BF1..10058CE4. The C++ catch at 10058C9B is described by
// 10066C60 / 10076FF0; neither of its unwind entries restores the prior MSG.
LRESULT WINAPI call_framework_window_proc_10058bf1(
    FrameworkWindow* window, HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    auto& current = reinterpret_cast<FrameworkThreadStorage*>(framework_thread_1005f489())->lastSentMessage;
    const MSG saved = current;
    current.hwnd = hwnd;
    current.wParam = wparam;
    current.message = message;
    current.lParam = lparam;

    LRESULT result;
    try {
        if (message == WM_DESTROY) {
            if (auto* const container = window->controlContainer) {
                using OnUIActivate = void (__thiscall*)(void*, void*);
                constexpr std::size_t onUIActivateSlot = 0x5c;
                framework_method<OnUIActivate>(container, onUIActivateSlot)(container, nullptr);
            }
        }

        RECT initialRect;
        DWORD initialStyle;
        if (message == WM_INITDIALOG) begin_init_dialog_10058a7e(window, &initialRect, &initialStyle);
        result = window->methods->windowProc(window, nullptr, message, wparam, lparam);
        if (message == WM_INITDIALOG) end_init_dialog_10058aa1(window, &initialRect, initialStyle);
    } catch (CException* error) {
        auto* const thread = current_framework_win_thread_1005c4f4();
        using ProcessWndProcException = LRESULT (__thiscall*)(void*, CException*, const MSG*);
        constexpr std::size_t processWndProcExceptionSlot = 0x6c;
        result = framework_method<ProcessWndProcException>(thread, processWndProcExceptionSlot)(thread, error, &current);
        if (error->autoDelete > 0) release_framework_object(error, 4); // 1005CE36
    }
    current = saved;
    return result;
}

namespace {
// 10058E5E handles the framework's query before looking up the permanent window.
LRESULT CALLBACK framework_window_proc_10058e5e(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (message == 0x360) return TRUE;
    return call_framework_window_proc_10058bf1(permanent_window_10058dd9(hwnd), hwnd, message, wparam, lparam);
}

constexpr char oldWindowProcProperty[] = "AfxOldWndProc423";
BOOL disable_ctl3d_subclass_100832e4;

// 10058E93 forwards a window the framework did not create.
LRESULT CALLBACK legacy_window_proc_10058e93(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    const auto previous = reinterpret_cast<WNDPROC>(GetPropA(hwnd, oldWindowProcProperty));
    try {
        switch (message) {
        case WM_INITDIALOG: {
            auto* const window = window_from_handle_10058db2(hwnd);
            RECT initialRect;
            DWORD initialStyle;
            begin_init_dialog_10058a7e(window, &initialRect, &initialStyle);
            const auto result = CallWindowProcA(previous, hwnd, message, wparam, lparam);
            end_init_dialog_10058aa1(window, &initialRect, initialStyle);
            return result;
        }
        case WM_NCDESTROY:
            SetWindowLongA(hwnd, GWL_WNDPROC, reinterpret_cast<LONG>(previous));
            RemovePropA(hwnd, oldWindowProcProperty);
            GlobalDeleteAtom(GlobalFindAtomA(oldWindowProcProperty));
            break;
        case WM_SETCURSOR:
            if (activate_on_cursor_error_10058b7b(window_from_handle_10058db2(hwnd),
                    static_cast<short>(LOWORD(lparam)), HIWORD(lparam))) return 0;
            break;
        case WM_ACTIVATE: {
            auto* const other = window_from_handle_10058db2(reinterpret_cast<HWND>(lparam));
            forward_activation_10058b1a(window_from_handle_10058db2(hwnd), wparam, other);
            break;
        }
        }
        return CallWindowProcA(previous, hwnd, message, wparam, lparam);
    } catch (CException* error) {
        MSG call;
        call.hwnd = hwnd;
        call.message = message;
        call.wParam = wparam;
        call.lParam = lparam;
        auto* const thread = current_framework_win_thread_1005c4f4();
        using OnError = LRESULT (__thiscall*)(void*, CException*, const MSG*);
        const auto result = framework_method<OnError>(thread, 0x6c)(thread, error, &call);
        if (error->autoDelete > 0) release_framework_object(error, 4);
        return result;
    }
}

// 10058FF2 supplies the framework brush before calling the old procedure.
LRESULT CALLBACK color_legacy_window_proc_10058ff2(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    const auto* const state = framework_window_state();
    if (state->dialogBrush && message >= WM_CTLCOLORLISTBOX && message <= WM_CTLCOLORSTATIC &&
        apply_framework_dialog_brush_1005a9c3(reinterpret_cast<HDC>(wparam), reinterpret_cast<HWND>(lparam),
            message - WM_CTLCOLORMSGBOX, state->dialogBrush, state->dialogText)) {
        return reinterpret_cast<LRESULT>(state->dialogBrush);
    }
    return legacy_window_proc_10058e93(hwnd, message, wparam, lparam);
}

bool can_hook_created_window(HWND hwnd, LPCSTR className)
{
    if (GetClassLongA(hwnd, GCL_STYLE) & CS_IME) return false;
    char name[5];
    if (IS_INTRESOURCE(className)) {
        name[0] = '\0';
        GlobalGetAtomNameA(static_cast<ATOM>(reinterpret_cast<UINT_PTR>(className)), name, sizeof name);
        className = name;
    }
    return lstrcmpiA(className, "ime") != 0;
}

void subclass_created_window(FrameworkWindow* window, HWND hwnd, BOOL library)
{
    attach_window_10058df7(window, nullptr, hwnd);
    window->methods->preSubclass(window);
    auto* const super = window->methods->super(window);
    const auto replacement = reinterpret_cast<LONG>(&framework_window_proc_10058e5e);
    if (!disable_ctl3d_subclass_100832e4 && !library) {
        if (const auto* state = ctl3d_state_10083284.load(std::memory_order_relaxed)) {
            using Subclass = void (WINAPI*)(HWND, LRESULT);
            if (const auto subclass = load_framework_field<Subclass>(state, 0x20)) {
                if (const auto id = call_framework_window_proc_10058bf1(window, hwnd, 0x36f, 0, 0)) {
                    const auto before = GetWindowLongA(hwnd, GWL_WNDPROC);
                    subclass(hwnd, id);
                    if (before != replacement)
                        *super = reinterpret_cast<WNDPROC>(SetWindowLongA(hwnd, GWL_WNDPROC, replacement));
                    return;
                }
            }
        }
    }
    const auto previous = SetWindowLongA(hwnd, GWL_WNDPROC, replacement);
    if (previous != replacement) *super = reinterpret_cast<WNDPROC>(previous);
}

void subclass_unmanaged_window(FrameworkThread* thread, HWND hwnd)
{
    const auto previous = reinterpret_cast<HANDLE>(GetWindowLongA(hwnd, GWL_WNDPROC));
    if (!previous || GetPropA(hwnd, oldWindowProcProperty)) return;
    SetPropA(hwnd, oldWindowProcProperty, previous);
    if (GetPropA(hwnd, oldWindowProcProperty) != previous) return;
    GlobalAddAtomA(oldWindowProcProperty);
    const auto replacement = load_framework_field<DWORD>(thread, 0x28)
        ? &color_legacy_window_proc_10058ff2 : &legacy_window_proc_10058e93;
    SetWindowLongA(hwnd, GWL_WNDPROC, reinterpret_cast<LONG>(replacement));
}

// 1005B31B saves the old procedure only if the class has not saved it.
BOOL subclass_window_1005b31b(FrameworkWindow* window, HWND hwnd)
{
    if (!attach_window_10058df7(window, nullptr, hwnd)) return FALSE;
    window->methods->preSubclass(window);
    auto* const super = window->methods->super(window);
    const auto previous = SetWindowLongA(hwnd, GWL_WNDPROC, reinterpret_cast<LONG>(&framework_window_proc_10058e5e));
    if (!*super) *super = reinterpret_cast<WNDPROC>(previous);
    return TRUE;
}

// 1005DD72 records the last control only after finding its handle.
HWND prepare_exchange_control_1005dd72(FrameworkDataExchange& exchange, int id)
{
    const auto* const dialog = exchange.dialog;
    HWND control;
    if (auto* const container = dialog->controlContainer) {
        using GetItem = void (__thiscall*)(void*, int, HWND*);
        framework_method<GetItem>(container, 0x6c)(container, id, &control);
    } else {
        control = GetDlgItem(dialog->hwnd, id);
    }
    if (!control) throw_framework_not_supported_10057a9e();
    exchange.lastIsEdit = FALSE;
    return exchange.lastControl = control;
}
} // namespace

extern std::uint32_t oem_multibyte_enabled_100832f4;

// 1005906E consumes the pending CWnd only when the create hook attaches it.
LRESULT CALLBACK framework_window_cbt_hook_1005906e(int code, WPARAM word, LPARAM value)
{
    auto* const thread = framework_thread_1005f489();
    if (code != HCBT_CREATEWND) return CallNextHookEx(load_framework_field<HHOOK>(thread, 0x2c), code, word, value);

    auto* const pending = load_framework_field<FrameworkWindow*>(thread, 0x14);
    const auto* const create = reinterpret_cast<const CBT_CREATEWNDA*>(value)->lpcs;
    const BOOL library = load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14);
    const auto hwnd = reinterpret_cast<HWND>(word);
    if ((pending || (!(create->style & WS_CHILD) && !library)) &&
        (!oem_multibyte_enabled_100832f4 || can_hook_created_window(hwnd, create->lpszClass))) {
        if (pending) {
            subclass_created_window(pending, hwnd, library);
            store_framework_field(thread, 0x14, static_cast<FrameworkWindow*>(nullptr));
        } else {
            subclass_unmanaged_window(thread, hwnd);
        }
    }
    const auto result = CallNextHookEx(load_framework_field<HHOOK>(thread, 0x2c), code, word, value);
    if (library) {
        UnhookWindowsHookEx(load_framework_field<HHOOK>(thread, 0x2c));
        store_framework_field(thread, 0x2c, static_cast<HHOOK>(nullptr));
    }
    return result;
}

// 1005DDA1..1005DDED. Keep an already attached control unchanged.
void WINAPI exchange_control_1005dda1(FrameworkDataExchange* exchange, int id, FrameworkWindow* window)
{
    if (window->hwnd) return;
    const auto hwnd = prepare_exchange_control_1005dd72(*exchange, id);
    if (!subclass_window_1005b31b(window, hwnd)) throw_framework_not_supported_10057a9e();

    const auto* const dialog = exchange->dialog;
    if (dialog->hwnd != GetParent(window->hwnd) && !window->controlSite) {
        if (auto* const container = dialog->controlContainer) {
            using Bind = void (__thiscall*)(void*, FrameworkWindow*);
            framework_method<Bind>(container, 0x8c)(container, window); // 1005B5AF
        }
    }
}

// 1005C447 keeps the name block locked until app cleanup.
void __fastcall update_printer_device_1005c447(FrameworkApp* app, void*, char* device)
{
    const auto names_handle = load_framework_field<HGLOBAL>(app, 0x98);
    if (!names_handle) return;

    const auto* names = static_cast<const DEVNAMES*>(GlobalLock(names_handle));
    if (lstrcmpA(reinterpret_cast<const char*>(names) + names->wDeviceOffset, device) != 0) return;

    HANDLE printer;
    if (!OpenPrinterA(device, &printer, nullptr)) return;

    if (const auto prior = load_framework_field<HGLOBAL>(app, 0x94)) {
        release_global_memory(prior);
    }
    const LONG size = DocumentPropertiesA(nullptr, printer, device, nullptr, nullptr, 0);
    const auto mode_handle = GlobalAlloc(GHND, static_cast<SIZE_T>(size));
    store_framework_field(app, 0x94, mode_handle);
    auto* mode = static_cast<DEVMODEA*>(GlobalLock(mode_handle));
    if (DocumentPropertiesA(nullptr, printer, device, mode, nullptr, DM_OUT_BUFFER) != IDOK) {
        if (const auto failed = load_framework_field<HGLOBAL>(app, 0x94)) {
            release_global_memory(failed);
        }
        store_framework_field(app, 0x94, static_cast<HGLOBAL>(nullptr));
    }
    ClosePrinter(printer);
}

namespace {

BOOL __fastcall reflect_current_message_1005a479(FrameworkWindow* child, void*, LRESULT* result)
{
    const auto* const thread = framework_thread_1005f489();
    return child->methods->onChildNotify(child, nullptr, load_framework_field<UINT>(thread, 0x38),
        load_framework_field<WPARAM>(thread, 0x3c), load_framework_field<LPARAM>(thread, 0x40), result);
}

BOOL WINAPI reflect_child_message_1005a4a6(HWND child, LRESULT* result)
{
    auto* const map = static_cast<FrameworkHandleMap*>(window_handle_map_10058d40(FALSE));
    if (!map) return FALSE;
    if (auto* const window = static_cast<FrameworkWindow*>(lookup_pointer_map_10057eaa(&map->permanent, nullptr, child))) {
        return reflect_current_message_1005a479(window, nullptr, result);
    }
    const auto* const parent = static_cast<FrameworkWindow*>(
        lookup_pointer_map_10057eaa(&map->permanent, nullptr, GetParent(child)));
    if (!parent || !parent->controlContainer) return FALSE;
    auto* const site = lookup_pointer_map_10057eaa(
        reinterpret_cast<FrameworkPointerMap*>(static_cast<std::byte*>(parent->controlContainer) + 0x20),
        nullptr, child);
    if (!site) return FALSE;

    BorrowedColorWindow temporary;
    temporary.window.hwnd = child;
    temporary.window.controlSite = site;
    const auto handled = reflect_current_message_1005a479(&temporary.window, nullptr, result);
    temporary.window.hwnd = nullptr;
    return handled;
}

struct CommandProbe;
void __fastcall enable_command_probe_1005a113(CommandProbe*, void*, BOOL);
void __fastcall ignore_command_probe_flag_1005c304(CommandProbe*, void*, int) {} // Native ret 4.
void __fastcall ignore_command_probe_text_1005c304(CommandProbe*, void*, LPCSTR) {} // Same native target.

struct CommandProbeMethods {
    decltype(&enable_command_probe_1005a113) enable;
    decltype(&ignore_command_probe_flag_1005c304) check, radio;
    decltype(&ignore_command_probe_text_1005c304) text;
};

constexpr CommandProbeMethods command_probe_methods_1006b928{
    enable_command_probe_1005a113, ignore_command_probe_flag_1005c304,
    ignore_command_probe_flag_1005c304, ignore_command_probe_text_1005c304,
};

struct CommandProbe {
    decltype(&command_probe_methods_1006b928) methods = &command_probe_methods_1006b928;
    UINT id;
    DWORD state[4]{};
    BOOL enableChanged{};
    DWORD reserved[3]{};
    BOOL enabled = TRUE;
};
static_assert(sizeof(CommandProbe) == 0x2c && offsetof(CommandProbe, enabled) == 0x28);

void __fastcall enable_command_probe_1005a113(CommandProbe* probe, void*, BOOL enable)
{
    probe->enableChanged = TRUE;
    probe->enabled = enable;
}

struct WindowNotify {
    LRESULT* result;
    NMHDR* header;
};

} // namespace

BOOL __fastcall window_command_1005a124(void* object, void*, WPARAM wparam, LPARAM lparam)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const UINT id = LOWORD(wparam);
    int code = HIWORD(wparam);
    if (!lparam) {
        if (!id) return FALSE;
        CommandProbe probe{&command_probe_methods_1006b928, id};
        window->methods->onCmdMsg(window, nullptr, id, -1, &probe, nullptr);
        if (!probe.enabled) return TRUE;
        code = 0;
    } else {
        if (load_framework_field<HWND>(framework_thread_1005f489(), 0xb8) == window->hwnd
            || reflect_child_message_1005a4a6(reinterpret_cast<HWND>(lparam), nullptr)) return TRUE;
        if (!id) return FALSE;
    }
    return window->methods->onCmdMsg(window, nullptr, id, code, nullptr, nullptr);
}

BOOL __fastcall window_notify_1005a1b0(void* object, void*, WPARAM, LPARAM lparam, LRESULT* result)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    auto* const header = reinterpret_cast<NMHDR*>(lparam);
    const auto child = header->hwndFrom;
    const UINT id = LOWORD(GetDlgCtrlID(child));
    const int code = static_cast<int>(WM_NOTIFY << 16 | LOWORD(header->code));
    if (load_framework_field<HWND>(framework_thread_1005f489(), 0xb8) == window->hwnd
        || reflect_child_message_1005a4a6(child, result)) return TRUE;
    WindowNotify notify{result, header};
    return window->methods->onCmdMsg(window, nullptr, id, code, &notify, nullptr);
}

namespace {

LRESULT __fastcall window_control_color_message_100599d6(void* object, void*, WPARAM wparam, LPARAM lparam)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    ControlColorMessage color{reinterpret_cast<HWND>(lparam), reinterpret_cast<HDC>(wparam),
        load_framework_field<UINT>(framework_thread_1005f489(), 0x38) - WM_CTLCOLORMSGBOX};
    return window->methods->windowProc(window, nullptr, 0x19, 0, reinterpret_cast<LPARAM>(&color));
}

HBRUSH __fastcall window_control_color_1005a939(void* object, void*, void*, FrameworkWindow* child, UINT)
{
    LRESULT result = reinterpret_cast<LRESULT>(child);
    if (reflect_current_message_1005a479(child, nullptr, &result)) return reinterpret_cast<HBRUSH>(result);
    return reinterpret_cast<HBRUSH>(default_window_message_10058d19(static_cast<FrameworkWindow*>(object)));
}

void __fastcall window_draw_item_100597a8(void* object, void*, int, void* data)
{
    const auto* const item = static_cast<const DRAWITEMSTRUCT*>(data);
    if (item->CtlType == ODT_MENU) {
        if (auto* const menu = permanent_menu_1005c2a6(reinterpret_cast<HMENU>(item->hwndItem))) {
            framework_method<void (__thiscall*)(FrameworkMenu*, const DRAWITEMSTRUCT*)>(menu, 0x0c)(menu, item);
            return;
        }
    } else if (reflect_child_message_1005a4a6(item->hwndItem, nullptr)) {
        return;
    }
    default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
}

FrameworkMenu* find_menu_item_owner_1005985a(FrameworkMenu* menu, UINT id)
{
    const auto handle = load_framework_field<HMENU>(menu, 4);
    const int count = GetMenuItemCount(handle);
    for (int i = 0; i < count; ++i) {
        if (auto* const submenu = menu_from_handle_1005c291(GetSubMenu(handle, i))) {
            if (auto* const owner = find_menu_item_owner_1005985a(submenu, id)) return owner;
        } else if (GetMenuItemID(handle, i) == id) {
            return permanent_menu_1005c2a6(handle);
        }
    }
    return nullptr;
}

FrameworkWindow* WINAPI descendant_by_id_1005a316(HWND parent, int id, BOOL permanentOnly)
{
    if (const auto child = GetDlgItem(parent, id)) {
        if (GetTopWindow(child)) {
            if (auto* const nested = descendant_by_id_1005a316(child, id, permanentOnly)) return nested;
        }
        if (!permanentOnly) return window_from_handle_10058db2(child);
        if (auto* const window = permanent_window_10058dd9(child)) return window;
    }
    for (auto child = GetTopWindow(parent); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (auto* const window = descendant_by_id_1005a316(child, id, permanentOnly)) return window;
    }
    return nullptr;
}

void __fastcall window_measure_item_100598bd(void* object, void*, int, void* data)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    auto* const item = static_cast<MEASUREITEMSTRUCT*>(data);
    if (item->CtlType == ODT_MENU) {
        const auto* const thread = framework_thread_1005f489();
        const auto menu = window->hwnd == load_framework_field<HWND>(thread, 0x50)
            ? load_framework_field<HMENU>(thread, 0x54) : GetMenu(window->hwnd);
        if (auto* const owner = find_menu_item_owner_1005985a(menu_from_handle_1005c291(menu), item->itemID)) {
            framework_method<void (__thiscall*)(FrameworkMenu*, MEASUREITEMSTRUCT*)>(owner, 0x10)(owner, item);
            return;
        }
    } else if (auto* const child = descendant_by_id_1005a316(window->hwnd, item->CtlID, TRUE)) {
        if (reflect_current_message_1005a479(child, nullptr, nullptr)) return;
    }
    default_window_message_10058d19(window);
}

void __fastcall window_delete_item_1005980f(void* object, void*, int, void* data)
{
    if (!reflect_child_message_1005a4a6(static_cast<const DELETEITEMSTRUCT*>(data)->hwndItem, nullptr)) {
        default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
    }
}

LRESULT __fastcall window_compare_item_100597e5(void* object, void*, WPARAM, LPARAM lparam)
{
    LRESULT result = lparam;
    const auto child = reinterpret_cast<const COMPAREITEMSTRUCT*>(lparam)->hwndItem;
    return reflect_child_message_1005a4a6(child, &result) ? result
        : default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
}

LRESULT __fastcall window_drag_list_1005a8a4(void* object, void*, WPARAM, LPARAM lparam)
{
    LRESULT result = lparam;
    const auto child = reinterpret_cast<const DRAGLISTINFO*>(lparam)->hWnd;
    return reflect_child_message_1005a4a6(child, &result) ? result
        : default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
}

int __fastcall window_listbox_key_1005982f(void* object, void*, UINT, FrameworkWindow* child, UINT)
{
    LRESULT result = reinterpret_cast<LRESULT>(child);
    return child && reflect_current_message_1005a479(child, nullptr, &result) ? static_cast<int>(result)
        : static_cast<int>(default_window_message_10058d19(static_cast<FrameworkWindow*>(object)));
}

void __fastcall window_scroll_1005a8ce(void* object, void*, UINT, UINT, FrameworkWindow* child)
{
    if (!child || !reflect_current_message_1005a479(child, nullptr, nullptr)) {
        default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
    }
}

void __fastcall window_enter_idle_1005a8ef(void* object, void*, UINT, FrameworkWindow*)
{
    MSG message;
    while (PeekMessageA(&message, nullptr, WM_ENTERIDLE, WM_ENTERIDLE, PM_REMOVE)) DispatchMessageA(&message);
    default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
}

void __fastcall window_parent_notify_1005a68d(void* object, void*, UINT packed, LPARAM lparam)
{
    const auto event = LOWORD(packed);
    if ((event == WM_CREATE || event == WM_DESTROY) &&
        reflect_child_message_1005a4a6(reinterpret_cast<HWND>(lparam), nullptr)) return;
    default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
}

void __fastcall window_destroy_message_100594a0(void* object)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (window->controlContainer) release_framework_object(window->controlContainer, 4);
    window->controlContainer = nullptr;
    default_window_message_10058d19(window);
}

void __fastcall window_nc_destroy_100594be(void* object)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (auto* const thread = current_framework_win_thread_1005c4f4()) {
        if (load_framework_field<FrameworkWindow*>(thread, 0x1c) == window) {
            if (!load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)
                && (thread != framework_module_1005f6c0()->app
                    || load_framework_field<DWORD>(framework_module_1005f6c0(), 0x2c))) {
                post_framework_quit_1005fdf4(0);
            }
            store_framework_field(thread, 0x1c, static_cast<FrameworkWindow*>(nullptr));
        }
        if (load_framework_field<FrameworkWindow*>(thread, 0x20) == window) {
            store_framework_field(thread, 0x20, static_cast<FrameworkWindow*>(nullptr));
        }
    }
    if (auto* const owned = reinterpret_cast<void*>(window->field30)) {
        framework_method<void (__thiscall*)(void*)>(owned, 0x50)(owned);
        window->field30 = 0;
    }
    if (window->controlContainer) release_framework_object(window->controlContainer, 4);
    window->controlContainer = nullptr;
    if (window->flags & 1) {
        const auto* const tooltip = load_framework_field<FrameworkWindow*>(framework_thread_1005f489(), 0xcc);
        if (tooltip && tooltip->hwnd) {
            TOOLINFOA tool{};
            tool.cbSize = 0x28;
            tool.hwnd = window->hwnd;
            tool.uId = reinterpret_cast<UINT_PTR>(window->hwnd);
            SendMessageA(tooltip->hwnd, TTM_DELTOOLA, 0, reinterpret_cast<LPARAM>(&tool));
        }
    }
    const auto proc = GetWindowLongA(window->hwnd, GWL_WNDPROC);
    default_window_message_10058d19(window);
    if (GetWindowLongA(window->hwnd, GWL_WNDPROC) == proc) {
        if (const auto super = *window->methods->super(window)) {
            SetWindowLongA(window->hwnd, GWL_WNDPROC, reinterpret_cast<LONG>(super));
        }
    }
    detach_window_10058e30(window);
    window->methods->postNcDestroy(window);
}

void WINAPI forward_system_change_1005a38f(
    HWND parent, UINT message, WPARAM wparam, LPARAM lparam, BOOL deep, BOOL permanentOnly)
{
    for (auto child = GetTopWindow(parent); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (!permanentOnly) {
            SendMessageA(child, message, wparam, lparam);
        } else if (auto* const window = permanent_window_10058dd9(child)) {
            call_framework_window_proc_10058bf1(window, window->hwnd, message, wparam, lparam);
        }
        if (deep && GetTopWindow(child)) {
            forward_system_change_1005a38f(child, message, wparam, lparam, deep, permanentOnly);
        }
    }
}

const void* current_window_message_10058ce4()
{
    auto* const thread = framework_thread_1005f489();
    store_framework_field(thread, 0x44, GetMessageTime());
    const auto position = GetMessagePos();
    store_framework_field<int>(thread, 0x48, static_cast<short>(LOWORD(position)));
    store_framework_field<int>(thread, 0x4c, static_cast<short>(HIWORD(position)));
    return reinterpret_cast<const std::byte*>(thread) + 0x34;
}

void forward_current_system_change(FrameworkWindow* window)
{
    const auto* const current = current_window_message_10058ce4();
    forward_system_change_1005a38f(window->hwnd, load_framework_field<UINT>(current, 4),
        load_framework_field<WPARAM>(current, 8), load_framework_field<LPARAM>(current, 0xc), TRUE, TRUE);
}

void __fastcall window_system_colors_1005a6dc(void* object)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const auto* const app = framework_module_1005f6c0()->app;
    if (app && load_framework_field<FrameworkWindow*>(app, 0x1c) == window) {
        refresh_framework_colors_1005d268(framework_aux_data_10083288);
    }
    if (!load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14) && current_framework_win_thread_1005c4f4()
        && load_framework_field<FrameworkWindow*>(current_framework_win_thread_1005c4f4(), 0x1c) == window) {
        const auto* const ctl = get_process_cell_1005f304(ctl3d_state_10083284, create_ctl3d_state_1005e519);
        if (const auto change = load_framework_field<void (WINAPI*)()>(ctl, 0x1c)) change();
    }
    if (!(window_style_1005b43e(*window) & WS_CHILD)) {
        forward_system_change_1005a38f(window->hwnd, WM_SYSCOLORCHANGE, 0, 0, TRUE, TRUE);
    }
    default_window_message_10058d19(window);
}

void __fastcall window_device_mode_1005a7ac(void* object, void*, char* device)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    auto* const app = framework_module_1005f6c0()->app;
    if (app && load_framework_field<FrameworkWindow*>(app, 0x1c) == window) {
        update_printer_device_1005c447(app, nullptr, device);
    }
    if (!(window_style_1005b43e(*window) & WS_CHILD)) forward_current_system_change(window);
}

LRESULT __fastcall window_display_change_1005a85b(void* object, void*, WPARAM, LPARAM)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (active_framework_window_10048907() == window) refresh_framework_metrics_1005d2ac(framework_aux_data_10083288);
    if (!(window_style_1005b43e(*window) & WS_CHILD)) forward_current_system_change(window);
    return default_window_message_10058d19(window);
}

DWORD window_settings_state_10081324;

void __fastcall window_setting_change_1005a759(void* object, void*, UINT, const char*)
{
    if (!load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) {
        const auto* const ctl = get_process_cell_1005f304(ctl3d_state_10083284, create_ctl3d_state_1005e519);
        if (current_framework_win_thread_1005c4f4()
            && load_framework_field<void*>(current_framework_win_thread_1005c4f4(), 0x1c) == object) {
            if (const auto change = load_framework_field<void (WINAPI*)()>(ctl, 0x24)) change();
        }
    }
    window_settings_state_10081324 = 0;
    window_display_change_1005a85b(object, nullptr, 0, 0);
}

BOOL __fastcall window_help_info_1005a7f7(void* object, void*, HELPINFO*)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (!(window_style_1005b43e(*window) & WS_CHILD)) {
        if (const auto* main = static_cast<FrameworkWindow*>(active_framework_window_10048907());
            main && GetKeyState(VK_SHIFT) >= 0 && GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_MENU) >= 0) {
            SendMessageA(main->hwnd, WM_COMMAND, 0xe146, 0);
            return TRUE;
        }
    }
    return static_cast<BOOL>(default_window_message_10058d19(window));
}

LRESULT __fastcall window_activate_top_level_1005a6ba(void*, void*, WPARAM wparam, LPARAM)
{
    if (!LOWORD(wparam)) {
        const auto* const thread = framework_thread_1005f489();
        if (!(load_framework_field<BYTE>(thread, 0xdf) & 0x40)) {
            if (const auto* tooltip = load_framework_field<FrameworkWindow*>(thread, 0xcc); tooltip && tooltip->hwnd) {
                SendMessageA(tooltip->hwnd, TTM_ACTIVATE, FALSE, 0);
            }
            if (auto* const last = load_framework_field<void*>(thread, 0x108); last && GetKeyState(VK_LBUTTON) >= 0) {
                framework_method<void (__thiscall*)(void*, int)>(last, 0xdc)(last, -1);
            }
        }
    }
    return 0;
}

struct WindowMessageMapEntry {
    UINT message, code, first, last;
    union Type {
        constexpr Type() : signature(0) {}
        constexpr Type(std::uintptr_t value) : signature(value) {}
        constexpr Type(const UINT* value) : registeredId(value) {}

        std::uintptr_t signature;
        const UINT* registeredId;
    } type;
    union Handler {
        constexpr Handler() : raw(nullptr) {}
        constexpr Handler(decltype(&window_control_color_message_100599d6) value) : raw(value) {}
        constexpr Handler(decltype(&window_draw_item_100597a8) value) : item(value) {}
        constexpr Handler(decltype(&window_control_color_1005a939) value) : color(value) {}
        constexpr Handler(decltype(&window_enter_idle_1005a8ef) value) : idle(value) {}
        constexpr Handler(decltype(&window_scroll_1005a8ce) value) : scroll(value) {}
        constexpr Handler(decltype(&window_listbox_key_1005982f) value) : listbox(value) {}
        constexpr Handler(decltype(&window_destroy_message_100594a0) value) : noArgs(value) {}
        constexpr Handler(decltype(&window_parent_notify_1005a68d) value) : parent(value) {}
        constexpr Handler(decltype(&window_device_mode_1005a7ac) value) : device(value) {}
        constexpr Handler(decltype(&window_help_info_1005a7f7) value) : help(value) {}
        constexpr Handler(decltype(&window_setting_change_1005a759) value) : setting(value) {}

        decltype(&window_control_color_message_100599d6) raw;
        decltype(&window_draw_item_100597a8) item;
        decltype(&window_control_color_1005a939) color;
        decltype(&window_enter_idle_1005a8ef) idle;
        decltype(&window_scroll_1005a8ce) scroll;
        decltype(&window_listbox_key_1005982f) listbox;
        decltype(&window_destroy_message_100594a0) noArgs;
        decltype(&window_parent_notify_1005a68d) parent;
        decltype(&window_device_mode_1005a7ac) device;
        decltype(&window_help_info_1005a7f7) help;
        decltype(&window_setting_change_1005a759) setting;
    } handler;
};
static_assert(offsetof(WindowMessageMapEntry, type) == 0x10 && offsetof(WindowMessageMapEntry, handler) == 0x14);
static_assert(sizeof(WindowMessageMapEntry) == frameworkMessageEntrySize);

constexpr WindowMessageMapEntry command_target_entries_1006ba60[]{ {} };
constexpr FrameworkMessageMap command_target_message_map_1006ba58{nullptr, command_target_entries_1006ba60};
constexpr WindowMessageMapEntry window_message_entries_1006b4c0[]{
    {WM_CTLCOLORSTATIC, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLOREDIT, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLORBTN, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLORLISTBOX, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLORDLG, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLORMSGBOX, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_CTLCOLORSCROLLBAR, 0, 0, 0, 0xa, window_control_color_message_100599d6},
    {WM_DRAWITEM, 0, 0, 0, 0x20, window_draw_item_100597a8},
    {WM_MEASUREITEM, 0, 0, 0, 0x20, window_measure_item_100598bd},
    {0x19, 0, 0, 0, 4, window_control_color_1005a939},
    {WM_COMPAREITEM, 0, 0, 0, 0x21, window_compare_item_100597e5},
    {WM_ENTERIDLE, 0, 0, 0, 0x1b, window_enter_idle_1005a8ef},
    {WM_HSCROLL, 0, 0, 0, 0x1d, window_scroll_1005a8ce},
    {WM_VSCROLL, 0, 0, 0, 0x1d, window_scroll_1005a8ce},
    {WM_DELETEITEM, 0, 0, 0, 0x20, window_delete_item_1005980f},
    {WM_CHARTOITEM, 0, 0, 0, 6, window_listbox_key_1005982f},
    {WM_VKEYTOITEM, 0, 0, 0, 6, window_listbox_key_1005982f},
    {WM_NCDESTROY, 0, 0, 0, 0xc, window_nc_destroy_100594be},
    {WM_PARENTNOTIFY, 0, 0, 0, 0x12, window_parent_notify_1005a68d},
    {WM_SYSCOLORCHANGE, 0, 0, 0, 0xc, window_system_colors_1005a6dc},
    {WM_DEVMODECHANGE, 0, 0, 0, 0x1f, window_device_mode_1005a7ac},
    {WM_HELP, 0, 0, 0, 0x2a, window_help_info_1005a7f7},
    {WM_SETTINGCHANGE, 0, 0, 0, 0x2f, window_setting_change_1005a759},
    {WM_DESTROY, 0, 0, 0, 0xc, window_destroy_message_100594a0},
    {activateTopLevelMessage, 0, 0, 0, 0xa, window_activate_top_level_1005a6ba},
    {WM_DISPLAYCHANGE, 0, 0, 0, 0xa, window_display_change_1005a85b},
    {0xc000, 0, 0, 0, &drag_list_message_10082c4c, window_drag_list_1005a8a4},
    {},
};
constexpr FrameworkMessageMap window_map_1006b4b8{&command_target_message_map_1006ba58, window_message_entries_1006b4c0};

constexpr WindowMessageMapEntry themed_button_entries_10068f60[]{ {} };
constexpr FrameworkMessageMap themed_button_map_10068f58{&window_map_1006b4b8, themed_button_entries_10068f60};

constexpr UINT helpCommand = 0xe146;

HBRUSH __fastcall dialog_control_color_100588a1(void* object, void*, void* dc,
                                               FrameworkWindow* child, UINT kind)
{
    LRESULT result = reinterpret_cast<LRESULT>(child);
    if (reflect_current_message_1005a479(child, nullptr, &result)) return reinterpret_cast<HBRUSH>(result);
    const auto* state = framework_window_state();
    if (apply_framework_dialog_brush_1005a9c3(load_framework_field<HDC>(dc, 4),
            child ? child->hwnd : nullptr, kind, state->dialogBrush, state->dialogText)) {
        return state->dialogBrush;
    }
    return reinterpret_cast<HBRUSH>(default_window_message_10058d19(static_cast<FrameworkWindow*>(object)));
}

void __fastcall dialog_accept_1004891b(void* object)
{
    const auto* methods = reinterpret_cast<const FrameworkDialogMethods*>(static_cast<FrameworkWindow*>(object)->methods);
    methods->onOK(object);
}

void __fastcall dialog_cancel_10048923(void* object)
{
    const auto* methods = reinterpret_cast<const FrameworkDialogMethods*>(static_cast<FrameworkWindow*>(object)->methods);
    methods->onCancel(object);
}

LRESULT __fastcall dialog_query_help_100588f3(void* object, void*, WPARAM, LPARAM)
{
    const auto id = static_cast<const FrameworkDialog*>(object)->helpId;
    return id ? id + 0x20000u : 0;
}

LRESULT __fastcall dialog_help_100588b5(void* object, void*, WPARAM, LPARAM requested)
{
    const auto context = requested ? requested : dialog_query_help_100588f3(object, nullptr, 0, 0);
    if (!context) return FALSE;
    if (auto* const app = framework_module_1005f6c0()->app) {
        using Help = void (__thiscall*)(FrameworkApp*, DWORD, UINT);
        framework_method<Help>(app, 0x98)(app, static_cast<DWORD>(context), HELP_CONTEXT);
    }
    return TRUE;
}

LRESULT __fastcall dialog_set_font_1005869c(void* object, void*, WPARAM font, LPARAM)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const auto* methods = reinterpret_cast<const FrameworkDialogMethods*>(window->methods);
    auto* const wrapper = gdi_object_from_handle_1005dae1(reinterpret_cast<HFONT>(font));
    methods->setFont(window, nullptr, wrapper);
    return default_window_message_10058d19(window);
}

LRESULT __fastcall dialog_init_message_100586c1(void* object, void*, WPARAM, LPARAM)
{
    auto& dialog = *static_cast<FrameworkDialog*>(object);
    auto& window = dialog.window;
    reinterpret_cast<const FrameworkDialogMethods*>(window.methods)->reserved(object);
    if (auto* const manager = load_framework_field<void*>(framework_module_1005f6c0(), 0x1038);
        manager && dialog.field58) {
        using CreateControls = BOOL (__thiscall*)(void*, FrameworkDialog*, const void*, void*);
        const BOOL created = dialog.dialogInit
            ? framework_method<CreateControls>(manager, 0x1c)(manager, &dialog, dialog.dialogInit, dialog.field58)
            : framework_method<CreateControls>(manager, 0x20)(manager, &dialog, dialog.templateName, dialog.field58);
        if (!created) {
            end_dialog_10058679(window, -1);
            return FALSE;
        }
    }

    const auto result = default_window_message_10058d19(&window);
    if (result && (window.flags & 0x100)) {
        if (auto* const first = window_from_handle_10058db2(GetNextDlgTabItem(window.hwnd, nullptr, FALSE))) {
            if (auto* const site = first->controlSite) {
                using Focus = void (__thiscall*)(void*);
                framework_method<Focus>(site, 0xac)(site);
            } else {
                window_from_handle_10058db2(SetFocus(first->hwnd));
            }
            return FALSE;
        }
    }
    return result;
}

LRESULT __fastcall dialog_child_id_1005aa38(void*, void*, WPARAM, LPARAM) { return 0xffff; }

struct DialogMessageEntry {
    FrameworkMessageEntryFields fields;
    union Handler {
        constexpr Handler() : direct(nullptr) {}
        constexpr Handler(decltype(&dialog_control_color_100588a1) fn) : color(fn) {}
        constexpr Handler(decltype(&dialog_accept_1004891b) fn) : command(fn) {}
        constexpr Handler(decltype(&dialog_help_100588b5) fn) : direct(fn) {}

        decltype(&dialog_control_color_100588a1) color;
        decltype(&dialog_accept_1004891b) command;
        decltype(&dialog_help_100588b5) direct;
    } handler;
};
static_assert(sizeof(DialogMessageEntry) == frameworkMessageEntrySize);
constexpr DialogMessageEntry dialog_message_entries_1006b290[]{
    {{0x19, 0, 0, 0, 4}, dialog_control_color_100588a1},
    {{WM_COMMAND, 0, IDOK, IDOK, 0xc}, dialog_accept_1004891b},
    {{WM_COMMAND, 0, IDCANCEL, IDCANCEL, 0xc}, dialog_cancel_10048923},
    {{0x365, 0, 0, 0, 0xa}, dialog_help_100588b5},
    {{0x366, 0, 0, 0, 0xa}, dialog_query_help_100588f3},
    {{WM_INITDIALOG, 0, 0, 0, 0xa}, dialog_init_message_100586c1},
    {{WM_SETFONT, 0, 0, 0, 0xa}, dialog_set_font_1005869c},
    {{0x36f, 0, 0, 0, 0xa}, dialog_child_id_1005aa38},
    {},
};

bool execute_dialog_init_1005ad01(FrameworkWindow& window, const void* data)
{
    auto* row = static_cast<const std::byte*>(data);
    while (row) {
        const auto control = load_framework_field<WORD>(row, 0);
        if (!control) break;
        auto message = load_framework_field<WORD>(row, 2);
        const auto size = load_framework_field<DWORD>(row, 4);
        row += 8;

        LRESULT result = 0;
        if (message == 0x1234) {
            struct ControlInit { DWORD version; LONG index; const std::byte* data; };
            ControlInit init{1, -1, row};
            result = SendDlgItemMessageA(window.hwnd, control, WM_USER + 1, 0, reinterpret_cast<LPARAM>(&init));
        } else {
            if (message == 0x401) message = LB_ADDSTRING;
            if (message == 0x403) message = CB_ADDSTRING;
            if (message == LB_ADDSTRING || message == CB_ADDSTRING) {
                result = SendDlgItemMessageA(window.hwnd, control, message, 0, reinterpret_cast<LPARAM>(row));
            }
        }
        if (result == -1) return false;
        row += size;
    }
    forward_system_change_1005a38f(window.hwnd, 0x364, 0, 0, FALSE, FALSE);
    return true;
}

bool execute_named_dialog_init_1005acb1(FrameworkDialog& dialog)
{
    const void* init = nullptr;
    if (dialog.templateName) {
        const auto module = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0xc);
        if (const auto resource = FindResourceA(module, dialog.templateName, MAKEINTRESOURCEA(0xf0))) {
            const auto loaded = LoadResource(module, resource);
            if (!loaded) return false;
            init = LockResource(loaded);
        }
    }
    return execute_dialog_init_1005ad01(dialog.window, init);
}

BOOL has_dialog_help_10058749()
{
    if (!framework_module_1005f6c0()->app) return FALSE;
    using Command = BOOL (__thiscall*)(void*, UINT, int, void*, void*);
    void* info[2];
    if (auto* const main = static_cast<FrameworkWindow*>(active_framework_window_10048907())) {
        if (main->methods->onCmdMsg(main, nullptr, helpCommand, 0, nullptr, info)) return TRUE;
    }
    auto* const app = framework_module_1005f6c0()->app;
    return framework_method<Command>(app, 0xc)(app, helpCommand, 0, nullptr, info);
}

FrameworkWindow* dialog_item_1005b384(FrameworkWindow& window, int id)
{
    if (auto* const container = window.controlContainer) {
        using GetItem = FrameworkWindow* (__thiscall*)(void*, int);
        return framework_method<GetItem>(container, 0x70)(container, id);
    }
    return window_from_handle_10058db2(GetDlgItem(window.hwnd, id));
}

void show_dialog_item(FrameworkWindow* window, int show)
{
    if (auto* const site = window->controlSite) {
        using Show = BOOL (__thiscall*)(void*, int);
        framework_method<Show>(site, 0xa0)(site, show);
    } else {
        ShowWindow(window->hwnd, show);
    }
}

const FrameworkMapRuntimeClass win_thread_class_1006c1c0{
    "CWinThread", 0x68, 0xffff, nullptr, &command_target_class_1006ba28, nullptr
};

const FrameworkMapRuntimeClass* __fastcall win_thread_runtime_class_1005ed40(void*)
{
    return &win_thread_class_1006c1c0;
}

void* __fastcall delete_win_thread_1005ecb5(void* object, void*, unsigned flags)
{
    destroy_win_thread(object);
    if (flags & 1) crt_free_1004be04(object); // via 1005C214
    return object;
}

const FrameworkMessageMap* __fastcall command_target_message_map_get_1005b861(void*)
{
    return &command_target_message_map_1006ba58;
}

// 1005F6FD releases both COM references when the last cache lock drops.
void unlock_type_library_cache_1005f6fd(void* cache)
{
    auto* const count = reinterpret_cast<volatile LONG*>(static_cast<std::byte*>(cache) + 0x20);
    if (InterlockedDecrement(count) != 0) return;
    const auto release = [cache](std::size_t offset) {
        if (auto* const object = load_framework_field<void*>(cache, offset)) {
            using Release = ULONG (WINAPI*)(void*);
            framework_method<Release>(object, 0x08)(object);
            store_framework_field(cache, offset, static_cast<void*>(nullptr));
        }
    };
    release(0x1c);
    release(0x08);
}

void __fastcall final_command_target_release_1005b879(void* object)
{
    constexpr int typeLibraryLock = 0xd;
    enter_framework_lock_1005f9e3(typeLibraryLock);
    using GetCache = void* (__thiscall*)(void*);
    if (auto* const cache = framework_method<GetCache>(object, 0x20)(object)) {
        unlock_type_library_cache_1005f6fd(cache);
    }
    leave_framework_lock_1005fa53(typeLibraryLock);
    release_framework_object(object, 0x04);
}

MSG* win_thread_message(void* object)
{
    return reinterpret_cast<MSG*>(static_cast<std::byte*>(object) + 0x30);
}

void __fastcall delete_win_thread_if_owned_1005c5cc(void* object)
{
    if (load_framework_field<BOOL>(object, 0x24)) release_framework_object(object, 0x04);
}

int __fastcall run_win_thread_1005c5e1(void* object)
{
    auto* const message = win_thread_message(object);
    bool idle = true;
    DWORD idleCount = 0;
    using OnIdle = BOOL (__thiscall*)(void*, LONG);
    using PumpMessage = BOOL (__thiscall*)(void*);
    using IsIdleMessage = BOOL (__thiscall*)(void*, MSG*);
    using ExitInstance = int (__thiscall*)(void*);
    for (;;) {
        while (idle && !PeekMessageA(message, nullptr, 0, 0, PM_NOREMOVE)) {
            idle = framework_method<OnIdle>(object, 0x60)(object, static_cast<LONG>(idleCount++)) != FALSE;
        }
        do {
            if (!framework_method<PumpMessage>(object, 0x5c)(object)) {
                return framework_method<ExitInstance>(object, 0x68)(object);
            }
            if (framework_method<IsIdleMessage>(object, 0x64)(object, message)) {
                idle = true;
                idleCount = 0;
            }
        } while (PeekMessageA(message, nullptr, 0, 0, PM_NOREMOVE));
    }
}

BOOL __fastcall is_win_thread_idle_message_1005c660(void* object, void*, MSG* message)
{
    const auto id = message->message;
    if (id != WM_MOUSEMOVE && id != WM_NCMOUSEMOVE) {
        return id != WM_PAINT && id != systemTimerMessage;
    }
    const auto point = load_framework_field<POINT>(object, 0x5c);
    if (message->pt.x == point.x && message->pt.y == point.y
        && id == load_framework_field<UINT>(object, 0x64)) return FALSE;
    store_framework_field(object, 0x5c, message->pt);
    store_framework_field(object, 0x64, id);
    return TRUE;
}

int __fastcall exit_win_thread_1005c6b9(void* object)
{
    return load_framework_field<int>(object, 0x38);
}

void update_idle_window_commands(FrameworkWindow* window)
{
    constexpr UINT idleUpdateCommandUi = 0x363;
    call_framework_window_proc_10058bf1(window, window->hwnd, idleUpdateCommandUi, TRUE, 0);
    forward_system_change_1005a38f(window->hwnd, idleUpdateCommandUi, TRUE, 0, TRUE, TRUE);
}

BOOL __fastcall win_thread_on_idle_1005c6bd(void* object, void*, LONG count)
{
    if (count <= 0) {
        auto* const main = load_framework_field<FrameworkWindow*>(object, 0x1c);
        if (main && main->hwnd && IsWindowVisible(main->hwnd)) update_idle_window_commands(main);

        auto* const moduleThread = framework_module_thread_1005f6e6();
        for (auto* frame = load_framework_field<FrameworkWindow*>(moduleThread, 0x08); frame;
             frame = load_framework_field<FrameworkWindow*>(frame, 0x54)) {
            if (!frame->hwnd || frame == main) continue;
            constexpr std::size_t pendingShow = 0x88;
            if (load_framework_field<int>(frame, pendingShow) == SW_HIDE) show_dialog_item(frame, SW_HIDE);
            if (IsWindowVisible(frame->hwnd) || load_framework_field<int>(frame, pendingShow) >= 0) {
                update_idle_window_commands(frame);
            }
            if (const auto show = load_framework_field<int>(frame, pendingShow); show > 0) {
                show_dialog_item(frame, show);
            }
            store_framework_field(frame, pendingShow, -1);
        }
    } else if (load_framework_field<DWORD>(framework_module_thread_1005f6e6(), 0x10) == 0) {
        retain_framework_locks_1005cb0d();
        release_framework_locks_1005cb16(1);
    }
    return count < 0;
}

BOOL dispatch_win_thread_message_1005c7c8(void* object, const MSG& message)
{
    using GetMap = const FrameworkMessageMap* (__thiscall*)(void*);
    using Handler = void (__thiscall*)(void*, WPARAM, LPARAM);
    for (auto* map = framework_method<GetMap>(object, 0x28)(object); map;
         map = static_cast<const FrameworkMessageMap*>(map->base)) {
        constexpr UINT firstRegisteredMessage = 0xc000;
        const void* entry;
        if (message.message < firstRegisteredMessage) {
            entry = find_message_entry_10059b04(map->entries, message.message, 0, 0);
        } else {
            entry = find_message_entry_10059b04(map->entries, firstRegisteredMessage, 0, 0);
            while (entry && *load_framework_field<const UINT*>(entry, 0x10) != message.message) {
                entry = find_message_entry_10059b04(
                    static_cast<const std::byte*>(entry) + frameworkMessageEntrySize, firstRegisteredMessage, 0, 0);
            }
        }
        if (entry) {
            load_framework_field<Handler>(entry, 0x14)(object, message.wParam, message.lParam);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL translate_permanent_window_chain_1005a437(HWND stop, MSG* message)
{
    for (auto hwnd = message->hwnd; hwnd; hwnd = GetParent(hwnd)) {
        if (auto* const window = permanent_window_10058dd9(hwnd)) {
            if (window->methods->preTranslate(window, nullptr, message)) return TRUE;
        }
        if (hwnd == stop) break;
    }
    return FALSE;
}

BOOL __fastcall pre_translate_win_thread_message_1005c843(void* object, void*, MSG* message)
{
    if (!message->hwnd && dispatch_win_thread_message_1005c7c8(object, *message)) return TRUE;

    auto* const main = static_cast<FrameworkWindow*>(active_framework_window_10048907());
    if (translate_permanent_window_chain_1005a437(main ? main->hwnd : nullptr, message)) return TRUE;
    if (main && top_level_owner_1005a2ad(window_from_handle_10058db2(message->hwnd)) != main) {
        return main->methods->preTranslate(main, nullptr, message);
    }
    return FALSE;
}

LRESULT __fastcall process_win_thread_window_exception_1005c8a0(void*, void*, CException*, const MSG* message)
{
    if (message->message == WM_CREATE) return -1;
    if (message->message == WM_PAINT) ValidateRect(message->hwnd, nullptr);
    return 0;
}

bool is_legacy_f1_help_message_1005c91d(const MSG& message)
{
    return message.message == WM_KEYDOWN && message.wParam == VK_F1
        && !(message.lParam & (LPARAM{1} << 30)) && GetKeyState(VK_SHIFT) >= 0
        && GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_MENU) >= 0;
}

BOOL __fastcall filter_win_thread_message_1005c968(void* object, void*, int code, const MSG* message)
{
    if (!message || (code != MSGF_DIALOGBOX && code != MSGF_MENU)) return FALSE;
    if (code == MSGF_MENU) {
        auto* const window = window_from_handle_10058db2(message->hwnd);
        if (auto* const frame = window ? top_frame_1005a2d5(window) : nullptr) {
            const auto helpId = load_framework_field<UINT>(frame, 0x90); // 1005B2FC
            if (helpId && helpId != 0xe002 && helpId != 0xe001 && load_framework_field<BOOL>(frame, 0x50)) {
                auto* const main = static_cast<FrameworkWindow*>(active_framework_window_10048907());
                if (load_framework_field<FrameworkWindow*>(object, 0x1c)
                    && ((message->message == WM_KEYDOWN && message->wParam == VK_RETURN)
                        || message->message == WM_LBUTTONUP)) {
                    SendMessageA(main->hwnd, WM_COMMAND, helpCommand, 0);
                    return TRUE;
                }
            }
        }
    }

    static_assert(offsetof(FrameworkAuxData, version) == 0x54); // 100832DC
    auto* const main = static_cast<FrameworkWindow*>(active_framework_window_10048907());
    if (framework_aux_data_10083288.version < 0x333 && main && is_legacy_f1_help_message_1005c91d(*message)) {
        SendMessageA(main->hwnd, WM_COMMAND, helpCommand, 0);
        return TRUE;
    }

    constexpr UINT lastLegacyKeyMessage = 0x108;
    if (code != MSGF_DIALOGBOX || !load_framework_field<FrameworkWindow*>(object, 0x20)
        || message->message < WM_KEYFIRST || message->message > lastLegacyKeyMessage) return FALSE;

    auto* const threadState = framework_thread_1005f489();
    constexpr std::size_t filterInProgress = 0xbc;
    if (load_framework_field<BOOL>(threadState, filterInProgress)) return FALSE;
    store_framework_field(threadState, filterInProgress, TRUE);
    MSG copy = *message;
    using PreTranslate = BOOL (__thiscall*)(void*, MSG*);
    const BOOL handled = is_window_enabled_1005b50f(load_framework_field<FrameworkWindow*>(object, 0x20))
        && framework_method<PreTranslate>(object, 0x58)(object, &copy);
    store_framework_field(threadState, filterInProgress, FALSE);
    return handled;
}

FrameworkWindow* __fastcall get_win_thread_main_window_1005cab2(void* object)
{
    if (auto* const active = load_framework_field<FrameworkWindow*>(object, 0x20)) return active;
    if (auto* const main = load_framework_field<FrameworkWindow*>(object, 0x1c)) return main;
    return window_from_handle_10058db2(GetActiveWindow());
}

BOOL __fastcall pump_win_thread_message_1005cacd(void* object)
{
    auto* const message = win_thread_message(object);
    if (!GetMessageA(message, nullptr, 0, 0)) return FALSE;
    using PreTranslate = BOOL (__thiscall*)(void*, MSG*);
    if (message->message != kickIdleMessage
        && !framework_method<PreTranslate>(object, 0x58)(object, message)) {
        TranslateMessage(message);
        DispatchMessageA(message);
    }
    return TRUE;
}

const FrameworkMapRuntimeClass app_class_1006c070{
    "CWinApp", 0xc0, 0xffff, nullptr, &win_thread_class_1006c1c0, nullptr
};

const FrameworkMapRuntimeClass* __fastcall app_runtime_class_1005ec5d(void*)
{
    return &app_class_1006c070;
}

void* __fastcall delete_app_1005ea61(FrameworkApp* app, void*, unsigned flags)
{
    app->destroy_1005eac1();
    if (flags & 1) crt_free_1004be04(app); // via 1005C214
    return app;
}

// 100174E0 destroys the state at +C0, then calls the CWinApp destructor.
void* __fastcall delete_updater_app_10017590(SierraPtApp* app, void*, unsigned flags)
{
    app->~SierraPtApp();
    if (flags & 1) crt_free_1004be04(app); // via 1005C214
    return app;
}

using OpenDocument = void* (__thiscall*)(void*, const char*);

void* __fastcall app_open_document_1005de75(FrameworkApp* app, void*, const char* path)
{
    auto* const documents = load_framework_field<void*>(app, 0x80);
    return framework_method<OpenDocument>(documents, 0x1c)(documents, path);
}

void __fastcall app_update_recent_file_menu_1005de87(FrameworkApp* app, void*, void* command)
{
    using Update = void (__thiscall*)(void*, void*);
    using Enable = void (__thiscall*)(void*, BOOL);
    if (auto* const recentFiles = load_framework_field<void*>(app, 0xa8)) {
        framework_method<Update>(recentFiles, 0x08)(recentFiles, command);
    } else {
        framework_method<Enable>(command, 0)(command, FALSE);
    }
}

BOOL __fastcall app_open_recent_file_1005dec3(FrameworkApp* app, void*, UINT command)
{
    const UINT index = command - 0xe110;
    const auto* paths = load_framework_field<const std::byte*>(
        load_framework_field<void*>(app, 0xa8), 0x08);
    const auto* path = load_framework_field<const char*>(paths, index * sizeof(const char*));
    if (!framework_method<OpenDocument>(app, 0x7c)(app, path)) {
        using Remove = void (__thiscall*)(void*, UINT);
        auto* const recentFiles = load_framework_field<void*>(app, 0xa8);
        framework_method<Remove>(recentFiles, 0)(recentFiles, index);
    }
    return TRUE;
}

void __fastcall app_close_main_window_1005db7c(FrameworkApp* app)
{
    auto* const window = load_framework_field<FrameworkWindow*>(app, 0x1c);
    SendMessageA(window->hwnd, WM_CLOSE, 0, 0);
}

struct AppMessageEntry {
    FrameworkMessageEntryFields fields;
    union Handler {
        constexpr Handler() : close(nullptr) {}
        constexpr Handler(decltype(&app_close_main_window_1005db7c) value) : close(value) {}
        constexpr Handler(decltype(&app_update_recent_file_menu_1005de87) value) : update(value) {}
        constexpr Handler(decltype(&app_open_recent_file_1005dec3) value) : open(value) {}

        decltype(&app_close_main_window_1005db7c) close;
        decltype(&app_update_recent_file_menu_1005de87) update;
        decltype(&app_open_recent_file_1005dec3) open;
    } handler;
};
static_assert(offsetof(AppMessageEntry, handler) == 0x14);
static_assert(sizeof(AppMessageEntry) == frameworkMessageEntrySize);

constexpr AppMessageEntry app_message_entries_1006c098[]{
    {{WM_COMMAND, 0, 0xe141, 0xe141, 0x0c}, app_close_main_window_1005db7c},
    {{WM_COMMAND, UINT(-1), 0xe110, 0xe110, 0x2c}, app_update_recent_file_menu_1005de87},
    {{WM_COMMAND, 0, 0xe110, 0xe11f, 0x02}, app_open_recent_file_1005dec3},
    {},
};
constexpr FrameworkMessageMap app_message_map_1006c090{
    &command_target_message_map_1006ba58, app_message_entries_1006c098
};

const FrameworkMessageMap* __fastcall app_message_map_get_1005c307(void*)
{
    return &app_message_map_1006c090;
}

constexpr AppMessageEntry updater_app_message_entries_10069b50[]{{}};
constexpr FrameworkMessageMap updater_app_message_map_10069b48{
    &app_message_map_1006c090, updater_app_message_entries_10069b50
};

const FrameworkMessageMap* __fastcall updater_app_message_map_get_10017530(void*)
{
    return &updater_app_message_map_10069b48;
}

BOOL __fastcall updater_app_init_instance_100175b0(FrameworkApp*)
{
    return TRUE;
}

int __fastcall app_run_1005c30d(FrameworkApp* app)
{
    // 1005E3A1 reads the module flag at +30.
    if (!load_framework_field<FrameworkWindow*>(app, 0x1c)
        && load_framework_field<BOOL>(framework_module_1005f6c0(), 0x30)) {
        post_framework_quit_1005fdf4(0);
    }
    return run_win_thread_1005c5e1(app);
}

BOOL __fastcall app_on_idle_1005c3dd(FrameworkApp* app, void*, LONG count)
{
    if (count <= 0) {
        win_thread_on_idle_1005c6bd(app, nullptr, count);
        if (auto* const documents = load_framework_field<void*>(app, 0x80)) {
            using Start = void* (__thiscall*)(void*);
            using Next = void* (__thiscall*)(void*, void**);
            using Idle = void (__thiscall*)(void*);
            auto* position = framework_method<Start>(documents, 0x10)(documents);
            while (position) {
                auto* const manager = load_framework_field<void*>(app, 0x80);
                auto* const entry = framework_method<Next>(manager, 0x14)(manager, &position);
                framework_method<Idle>(entry, 0x88)(entry);
            }
        }
    } else if (count == 1) {
        win_thread_on_idle_1005c6bd(app, nullptr, count);
    }
    return count < 1;
}

// 1005CD99 gets the object's class. 1005CE11 walks its base classes.
bool exception_has_class_1005cd99(CException* exception, const FrameworkMapRuntimeClass& expected)
{
    using GetClass = const FrameworkMapRuntimeClass* (__thiscall*)(CException*);
    for (auto* type = framework_method<GetClass>(exception, 0)(exception); type; type = type->base) {
        if (type == &expected) return true;
    }
    return false;
}

LRESULT __fastcall app_process_window_exception_1005c366(
    FrameworkApp* app, void*, CException* exception, const MSG* message)
{
    if (message->message == WM_CREATE || message->message == WM_PAINT) {
        return process_win_thread_window_exception_1005c8a0(app, nullptr, exception, message);
    }
    const bool command = message->message == WM_COMMAND;
    const UINT fallback = command && !message->lParam ? 0xf109 : 0xf108;
    using Report = int (__thiscall*)(CException*, UINT, UINT);
    if (exception_has_class_1005cd99(exception, memory_class_1006c310)) {
        framework_method<Report>(exception, 0x10)(exception, MB_ICONEXCLAMATION | MB_SYSTEMMODAL, fallback);
    } else if (!exception_has_class_1005cd99(exception, user_class_1006bcb8)) {
        framework_method<Report>(exception, 0x10)(exception, MB_ICONHAND, fallback);
    }
    return command;
}

HKEY app_registry_key_1005fced(FrameworkApp* app)
{
    HKEY software = nullptr, vendor = nullptr, profile = nullptr;
    DWORD disposition;
    constexpr REGSAM access = 0x2001f;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "software", 0, access, &software) == ERROR_SUCCESS
        && RegCreateKeyExA(software, load_framework_field<const char*>(app, 0x7c),
            0, nullptr, 0, access, nullptr, &vendor, &disposition) == ERROR_SUCCESS) {
        RegCreateKeyExA(vendor, load_framework_field<const char*>(app, 0x90),
            0, nullptr, 0, access, nullptr, &profile, &disposition);
    }
    if (software) RegCloseKey(software);
    if (vendor) RegCloseKey(vendor);
    return profile;
}

HKEY app_profile_section_1005fd81(FrameworkApp* app, const char* section)
{
    const auto profile = app_registry_key_1005fced(app);
    if (!profile) return nullptr;
    HKEY key = nullptr;
    DWORD disposition;
    RegCreateKeyExA(profile, section, 0, nullptr, 0, 0x2001f, nullptr, &key, &disposition);
    RegCloseKey(profile);
    return key;
}

BOOL app_write_profile_int_1005e144(FrameworkApp* app, const char* section, const char* entry, int value)
{
    if (load_framework_field<const char*>(app, 0x7c)) {
        const auto key = app_profile_section_1005fd81(app, section);
        if (!key) return FALSE;
        const auto status = RegSetValueExA(key, entry, 0, REG_DWORD,
            reinterpret_cast<const BYTE*>(&value), sizeof value);
        RegCloseKey(key);
        return status == ERROR_SUCCESS;
    }
    char text[16];
    wsprintfA(text, "%d", value);
    return WritePrivateProfileStringA(section, entry, text, load_framework_field<const char*>(app, 0x90));
}

void app_save_profile_1005ebf7(FrameworkApp* app)
{
    if (auto* const recentFiles = load_framework_field<void*>(app, 0xa8)) {
        using Save = void (__thiscall*)(void*);
        framework_method<Save>(recentFiles, 0x10)(recentFiles);
    }
    if (const auto pages = load_framework_field<int>(app, 0xb4)) {
        app_write_profile_int_1005e144(app, "Settings", "PreviewPages", pages);
    }
}

int __fastcall app_exit_1005ec27(FrameworkApp* app)
{
    const auto* const command = load_framework_field<const void*>(app, 0xac);
    if ((!command || load_framework_field<int>(command, 0x10) != 5)
        && !load_framework_field<BYTE>(framework_module_1005f6c0(), 0x14)) {
        app_save_profile_1005ebf7(app);
    }
    using Cleanup = void (__cdecl*)();
    if (const auto cleanup = load_framework_field<Cleanup>(app, 0xbc)) cleanup();
    return exit_win_thread_1005c6b9(app);
}

void __fastcall app_add_recent_file_1005de5f(FrameworkApp* app, void*, const char* path)
{
    if (auto* const recentFiles = load_framework_field<void*>(app, 0xa8)) {
        using Add = void (__thiscall*)(void*, const char*);
        framework_method<Add>(recentFiles, 0x04)(recentFiles, path);
    }
}

DWORD framework_document_flag_1007e4d4 = 1;

BOOL __fastcall app_initialize_documents_1005ea7d(FrameworkApp* app)
{
    if (framework_shared_object_10082f04) {
        if (!load_framework_field<void*>(app, 0x80)) {
            store_framework_field(app, 0x80, framework_shared_object_10082f04);
        }
        framework_shared_object_10082f04 = nullptr;
    }
    if (auto* const documents = load_framework_field<void*>(app, 0x80)) {
        using Initialize = void (__thiscall*)(void*, BOOL);
        framework_method<Initialize>(documents, 0x0c)(documents, FALSE);
    } else {
        framework_document_flag_1007e4d4 = 0;
    }
    return TRUE;
}

BOOL __fastcall app_save_all_documents_1005de4c(FrameworkApp* app)
{
    using Save = BOOL (__thiscall*)(void*);
    auto* const documents = load_framework_field<void*>(app, 0x80);
    return documents ? framework_method<Save>(documents, 0x20)(documents) : TRUE;
}

void __fastcall app_wait_cursor_1005dded(FrameworkApp* app, void*, int change)
{
    static_assert(offsetof(FrameworkAuxData, waitCursor) == 0x3c);
    enter_framework_lock_1005f9e3(2);
    const auto depth = load_framework_field<DWORD>(app, 0xa0) + static_cast<DWORD>(change);
    store_framework_field(app, 0xa0, depth);
    if (static_cast<LONG>(depth) > 0) {
        const auto previous = SetCursor(framework_aux_data_10083288.waitCursor);
        if (change > 0 && depth == 1) store_framework_field(app, 0xa4, previous);
    } else {
        const auto previous = load_framework_field<HCURSOR>(app, 0xa4);
        store_framework_field(app, 0xa0, DWORD{0});
        SetCursor(previous);
    }
    leave_framework_lock_1005fa53(2);
}

BOOL __fastcall app_dde_command_1005dea9(FrameworkApp* app, void*, const char* command)
{
    using Execute = BOOL (__thiscall*)(void*, const char*);
    auto* const documents = load_framework_field<void*>(app, 0x80);
    return documents ? framework_method<Execute>(documents, 0x30)(documents, command) : FALSE;
}

LRESULT __fastcall app_forward_window_exception_1005c32f(
    FrameworkApp* app, void*, CException* exception, const MSG* message)
{
    auto* const window = static_cast<FrameworkWindow*>(active_framework_window_10048907());
    store_framework_field(app, 0x84, DWORD{0});
    PostMessageA(window->hwnd, kickIdleMessage, 0, 0);
    using Process = LRESULT (__thiscall*)(FrameworkWindow*, CException*, const MSG*);
    return framework_method<Process>(window, 0x6c)(window, exception, message);
}

} // namespace

// 1006C1E8..1006C264. These slots use ECX for this and pop their own stack arguments.
void* const framework_win_thread_vtable_1006c1e8[31]{
    reinterpret_cast<void*>(&win_thread_runtime_class_1005ed40),            // +00
    reinterpret_cast<void*>(&delete_win_thread_1005ecb5),                   // +04
    reinterpret_cast<void*>(&serialize_pointer_map_10001370),               // +08
    reinterpret_cast<void*>(&route_command_1005b71a),                      // +0C
    reinterpret_cast<void*>(&final_command_target_release_1005b879),        // +10
    reinterpret_cast<void*>(&command_target_test_1005b829),                 // +14
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +18
    reinterpret_cast<void*>(&window_zero_1005c5de),                         // +1C
    reinterpret_cast<void*>(&window_zero_1005c5de),                         // +20
    reinterpret_cast<void*>(&no_type_info_1005b82f),                        // +24
    reinterpret_cast<void*>(&command_target_message_map_get_1005b861),      // +28
    reinterpret_cast<void*>(&window_ole_command_map_1005b8b6),              // +2C
    reinterpret_cast<void*>(&window_dispatch_map_1005b867),                 // +30
    reinterpret_cast<void*>(&window_connection_map_1005b8ab),               // +34
    reinterpret_cast<void*>(&window_interface_map_1005b873),                // +38
    reinterpret_cast<void*>(&window_event_map_1005b86d),                    // +3C
    reinterpret_cast<void*>(&window_true_1005acad),                         // +40
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +44
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +48
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +4C
    reinterpret_cast<void*>(&window_zero_1005c5de),                         // +50
    reinterpret_cast<void*>(&run_win_thread_1005c5e1),                      // +54
    reinterpret_cast<void*>(&pre_translate_win_thread_message_1005c843),     // +58
    reinterpret_cast<void*>(&pump_win_thread_message_1005cacd),              // +5C
    reinterpret_cast<void*>(&win_thread_on_idle_1005c6bd),                  // +60
    reinterpret_cast<void*>(&is_win_thread_idle_message_1005c660),           // +64
    reinterpret_cast<void*>(&exit_win_thread_1005c6b9),                     // +68
    reinterpret_cast<void*>(&process_win_thread_window_exception_1005c8a0),   // +6C
    reinterpret_cast<void*>(&filter_win_thread_message_1005c968),            // +70
    reinterpret_cast<void*>(&get_win_thread_main_window_1005cab2),           // +74
    reinterpret_cast<void*>(&delete_win_thread_if_owned_1005c5cc),           // +78
};

// 1006C120..1006C1BC. Shared slots point to the same bodies as CWinThread.
void* const framework_app_vtable_1006c120[39]{
    reinterpret_cast<void*>(&app_runtime_class_1005ec5d),                  // +00
    reinterpret_cast<void*>(&delete_app_1005ea61),                         // +04
    reinterpret_cast<void*>(&serialize_pointer_map_10001370),              // +08
    reinterpret_cast<void*>(&route_command_1005b71a),                       // +0C
    reinterpret_cast<void*>(&final_command_target_release_1005b879),        // +10
    reinterpret_cast<void*>(&command_target_test_1005b829),                // +14
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +18
    reinterpret_cast<void*>(&window_zero_1005c5de),                        // +1C
    reinterpret_cast<void*>(&window_zero_1005c5de),                        // +20
    reinterpret_cast<void*>(&no_type_info_1005b82f),                       // +24
    reinterpret_cast<void*>(&app_message_map_get_1005c307),                // +28
    reinterpret_cast<void*>(&window_ole_command_map_1005b8b6),             // +2C
    reinterpret_cast<void*>(&window_dispatch_map_1005b867),                // +30
    reinterpret_cast<void*>(&window_connection_map_1005b8ab),              // +34
    reinterpret_cast<void*>(&window_interface_map_1005b873),                // +38
    reinterpret_cast<void*>(&window_event_map_1005b86d),                   // +3C
    reinterpret_cast<void*>(&window_true_1005acad),                        // +40
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +44
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +48
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                     // +4C
    reinterpret_cast<void*>(&window_true_1005acad),                        // +50 (1005EABD)
    reinterpret_cast<void*>(&app_run_1005c30d),                            // +54
    reinterpret_cast<void*>(&pre_translate_win_thread_message_1005c843),   // +58
    reinterpret_cast<void*>(&pump_win_thread_message_1005cacd),            // +5C
    reinterpret_cast<void*>(&app_on_idle_1005c3dd),                        // +60
    reinterpret_cast<void*>(&is_win_thread_idle_message_1005c660),         // +64
    reinterpret_cast<void*>(&app_exit_1005ec27),                           // +68
    reinterpret_cast<void*>(&app_process_window_exception_1005c366),       // +6C
    reinterpret_cast<void*>(&filter_win_thread_message_1005c968),          // +70
    reinterpret_cast<void*>(&get_win_thread_main_window_1005cab2),         // +74
    reinterpret_cast<void*>(&delete_win_thread_if_owned_1005c5cc),         // +78
    reinterpret_cast<void*>(&app_open_document_1005de75),                  // +7C
    reinterpret_cast<void*>(&app_add_recent_file_1005de5f),                 // +80
    reinterpret_cast<void*>(&app_initialize_documents_1005ea7d),           // +84
    reinterpret_cast<void*>(&app_save_all_documents_1005de4c),             // +88
    reinterpret_cast<void*>(&app_message_box_1005df24),                    // +8C
    reinterpret_cast<void*>(&app_wait_cursor_1005dded),                    // +90
    reinterpret_cast<void*>(&app_dde_command_1005dea9),                    // +94
    reinterpret_cast<void*>(&app_forward_window_exception_1005c32f),       // +98
};

// 10069B6C..10069C08. Only +04, +28, and +50 override CWinApp.
void* const framework_updater_vtable_10069b6c[39]{
    reinterpret_cast<void*>(&app_runtime_class_1005ec5d),                  // +00
    reinterpret_cast<void*>(&delete_updater_app_10017590),                 // +04
    reinterpret_cast<void*>(&serialize_pointer_map_10001370),              // +08
    reinterpret_cast<void*>(&route_command_1005b71a),                       // +0C
    reinterpret_cast<void*>(&final_command_target_release_1005b879),        // +10
    reinterpret_cast<void*>(&command_target_test_1005b829),                // +14
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                    // +18
    reinterpret_cast<void*>(&window_zero_1005c5de),                        // +1C
    reinterpret_cast<void*>(&window_zero_1005c5de),                        // +20
    reinterpret_cast<void*>(&no_type_info_1005b82f),                       // +24
    reinterpret_cast<void*>(&updater_app_message_map_get_10017530),        // +28
    reinterpret_cast<void*>(&window_ole_command_map_1005b8b6),             // +2C
    reinterpret_cast<void*>(&window_dispatch_map_1005b867),                // +30
    reinterpret_cast<void*>(&window_connection_map_1005b8ab),              // +34
    reinterpret_cast<void*>(&window_interface_map_1005b873),               // +38
    reinterpret_cast<void*>(&window_event_map_1005b86d),                   // +3C
    reinterpret_cast<void*>(&window_true_1005acad),                        // +40
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                    // +44
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                    // +48
    reinterpret_cast<void*>(&window_test_arg_1005b8b1),                    // +4C
    reinterpret_cast<void*>(&updater_app_init_instance_100175b0),           // +50
    reinterpret_cast<void*>(&app_run_1005c30d),                            // +54
    reinterpret_cast<void*>(&pre_translate_win_thread_message_1005c843),   // +58
    reinterpret_cast<void*>(&pump_win_thread_message_1005cacd),            // +5C
    reinterpret_cast<void*>(&app_on_idle_1005c3dd),                        // +60
    reinterpret_cast<void*>(&is_win_thread_idle_message_1005c660),         // +64
    reinterpret_cast<void*>(&app_exit_1005ec27),                           // +68
    reinterpret_cast<void*>(&app_process_window_exception_1005c366),       // +6C
    reinterpret_cast<void*>(&filter_win_thread_message_1005c968),          // +70
    reinterpret_cast<void*>(&get_win_thread_main_window_1005cab2),         // +74
    reinterpret_cast<void*>(&delete_win_thread_if_owned_1005c5cc),         // +78
    reinterpret_cast<void*>(&app_open_document_1005de75),                  // +7C
    reinterpret_cast<void*>(&app_add_recent_file_1005de5f),                 // +80
    reinterpret_cast<void*>(&app_initialize_documents_1005ea7d),           // +84
    reinterpret_cast<void*>(&app_save_all_documents_1005de4c),             // +88
    reinterpret_cast<void*>(&app_message_box_1005df24),                    // +8C
    reinterpret_cast<void*>(&app_wait_cursor_1005dded),                    // +90
    reinterpret_cast<void*>(&app_dde_command_1005dea9),                    // +94
    reinterpret_cast<void*>(&app_forward_window_exception_1005c32f),        // +98
};

// 10059A1C uses the app's wait cursor and cancels active input before WinHelp.
void __fastcall window_help_10059a1c(void* object, void*, DWORD data, UINT operation)
{
    const auto* const app = framework_module_1005f6c0()->app;
    struct WaitCursor {
        static void change(int count) {
            auto* const current = framework_module_1005f6c0()->app;
            using Method = void (__thiscall*)(FrameworkApp*, int);
            framework_method<Method>(current, 0x90)(current, count);
        }
        WaitCursor() { change(1); }
        ~WaitCursor() noexcept(false) { change(-1); }
    } wait;

    auto* window = static_cast<FrameworkWindow*>(object);
    if (window->methods->helpMode(window)) {
        using LeaveHelpMode = void (__thiscall*)(FrameworkWindow*);
        framework_method<LeaveHelpMode>(window, 0xf0)(window);
    }
    const auto cancel = [](HWND hwnd) {
        SendMessageA(hwnd, WM_CANCELMODE, 0, 0);
        forward_system_change_1005a38f(hwnd, WM_CANCELMODE, 0, 0, TRUE, TRUE);
    };
    cancel(window->hwnd);
    window = top_level_owner_1005a2ad(window);
    cancel(window->hwnd);
    if (const auto capture = GetCapture()) SendMessageA(capture, WM_CANCELMODE, 0, 0);
    if (!WinHelpA(window->hwnd, load_framework_field<const char*>(app, 0x8c), operation, data)) {
        report_resource_message_1005e043(0xf107, 0, UINT(-1));
    }
}

namespace {

HBRUSH themed_control_color_10008b60(const ProxyTheme& theme, void* dcObject, UINT kind, HBRUSH baseBrush)
{
    if (!theme.customColors) return baseBrush;

    auto* const dc = static_cast<FrameworkDeviceContext*>(dcObject);
    const auto* const methods = dc->methods;
    if (kind == CTLCOLOR_STATIC || kind == CTLCOLOR_DLG) {
        methods->setTextColor(dc, nullptr, theme.dialogText);
        if (dc->output != dc->attributes) SetBkMode(dc->output, TRANSPARENT);
        if (dc->attributes) SetBkMode(dc->attributes, TRANSPARENT);
        methods->setBkColor(dc, nullptr, theme.dialogBackground);
        return theme.dialogBrush;
    }
    methods->setTextColor(dc, nullptr, theme.controlText);
    methods->setBkColor(dc, nullptr, theme.controlBackground);
    return theme.controlBrush;
}

HBRUSH __fastcall about_control_color_10001710(void* object, void*, void* dcObject,
                                              FrameworkWindow* child, UINT kind)
{
    const auto baseBrush = dialog_control_color_100588a1(object, nullptr, dcObject, child, kind);
    return themed_control_color_10008b60(static_cast<const AboutDialog*>(object)->theme, dcObject, kind, baseBrush);
}

} // namespace

// 10015900 calls the base dialog even when the theme supplies its own brush.
HBRUSH __fastcall proxy_control_color_10015900(void* object, void*, void* dcObject,
                                             FrameworkWindow* child, UINT kind)
{
    const auto baseBrush = dialog_control_color_100588a1(object, nullptr, dcObject, child, kind);
    return themed_control_color_10008b60(static_cast<const ProxyDialog*>(object)->theme, dcObject, kind, baseBrush);
}

const FrameworkMessageMap dialog_message_map_1006b288{&window_map_1006b4b8, dialog_message_entries_1006b290};
const void* __fastcall themed_button_message_map_1000c170(void*) { return &themed_button_map_10068f58; }

// 1005879F initializes controls before the first data exchange.
BOOL __fastcall initialize_dialog_1005879f(void* object)
{
    auto& dialog = *static_cast<FrameworkDialog*>(object);
    const bool initialized = dialog.dialogInit
        ? execute_dialog_init_1005ad01(dialog.window, dialog.dialogInit)
        : execute_named_dialog_init_1005acb1(dialog);
    if (!initialized || !update_dialog_data_1005aa40(object, nullptr, FALSE)) {
        end_dialog_10058679(dialog.window, -1);
        return FALSE;
    }
    if (auto* const help = dialog_item_1005b384(dialog.window, helpCommand)) {
        show_dialog_item(help, has_dialog_help_10058749() ? SW_SHOW : SW_HIDE);
    }
    return TRUE;
}

namespace {
template<class Byte>
Byte* align_dialog_item(Byte* item)
{
    return reinterpret_cast<Byte*>((reinterpret_cast<std::uintptr_t>(item) + 3) & ~std::uintptr_t{3});
}

const std::byte* skip_dialog_string(const std::byte* field)
{
    while (load_framework_field<WORD>(field, 0)) field += 2;
    return field + 2;
}

const std::byte* skip_dialog_string_or_id(const std::byte* field)
{
    return load_framework_field<WORD>(field, 0) == 0xffff ? field + 4 : skip_dialog_string(field);
}

// 1005CF40 and 1005CF96 read both native dialog template formats.
struct DialogTemplateFields {
    const std::byte* data;
    bool extended = load_framework_field<WORD>(data, 2) == 0xffff;
    std::size_t styleOffset = extended ? 0xcu : 0u;
    DWORD style = load_framework_field<DWORD>(data, styleOffset);
    WORD count = load_framework_field<WORD>(data, extended ? 0x10 : 8);
    std::size_t fontPrefix = extended ? 6u : 2u;
    const std::byte* font = skip_dialog_string(
        skip_dialog_string_or_id(skip_dialog_string_or_id(data + (extended ? 0x1a : 0x12))));

    const std::byte* controls() const {
        return style & DS_SETFONT ? skip_dialog_string(font + fontPrefix) : font;
    }
    std::size_t size() const {
        auto* item = controls();
        for (WORD i = 0; i < count; ++i) {
            item = align_dialog_item(item) + (extended ? 0x18 : 0x12);
            item = skip_dialog_string_or_id(skip_dialog_string_or_id(item));
            item += 2 + load_framework_field<WORD>(item, 0);
        }
        return item - data;
    }
};

// 1005D1D7 replaces the face with the stock font and keeps explicit point sizes.
void set_system_dialog_font_1005d1d7(HGLOBAL memory, std::size_t size, WORD points)
{
    LOGFONTA logFont;
    auto font = GetStockObject(DEFAULT_GUI_FONT);
    if (!font) font = GetStockObject(SYSTEM_FONT);
    const char* face = "System";
    int defaultPoints = 10;
    if (font && GetObjectA(font, sizeof logFont, &logFont)) {
        face = logFont.lfFaceName;
        const auto dc = GetDC(nullptr);
        const auto height = logFont.lfHeight < 0 ? -logFont.lfHeight : logFont.lfHeight;
        defaultPoints = MulDiv(height, 72, GetDeviceCaps(dc, LOGPIXELSY));
        ReleaseDC(nullptr, dc);
    }

    auto* const data = static_cast<std::byte*>(GlobalLock(memory));
    const DialogTemplateFields fields{data};
    store_framework_field(data, fields.styleOffset, fields.style | DS_SETFONT);
    wchar_t wideFace[LF_FACESIZE];
    const auto faceBytes = MultiByteToWideChar(CP_ACP, 0, face, -1, wideFace, LF_FACESIZE) * sizeof(wchar_t);
    const auto oldFontSize = static_cast<std::size_t>(fields.controls() - fields.font);
    const auto newFontSize = fields.fontPrefix + faceBytes;
    auto* const fontData = data + (fields.font - data);
    if (newFontSize != oldFontSize && fields.count) {
        auto* const previous = align_dialog_item(fontData + oldFontSize);
        auto* const next = align_dialog_item(fontData + newFontSize);
        std::memmove(next, previous, size - (previous - data));
    }
    store_framework_field(fontData, 0, points ? points : static_cast<WORD>(defaultPoints));
    std::memcpy(fontData + fields.fontPrefix, wideFace, faceBytes);
    GlobalUnlock(memory);
}

// 10057FE1 calls OnInitDialog only for CDialog objects.
INT_PTR CALLBACK framework_dialog_proc_10057fe1(HWND hwnd, UINT message, WPARAM, LPARAM)
{
    if (message != WM_INITDIALOG) return FALSE;
    if (auto* const window = permanent_window_10058dd9(hwnd)) {
        auto* type = static_cast<const FrameworkMapRuntimeClass*>(window->methods->runtimeClass(window));
        for (; type; type = type->base) {
            if (type == &dialog_class_1006b268) {
                const auto* methods = reinterpret_cast<const FrameworkDialogMethods*>(window->methods);
                return methods->onInit(window);
            }
        }
    }
    return TRUE;
}
} // namespace

// 1005821B creates from the original template or an adjusted local copy.
BOOL __fastcall create_dialog_indirect_1005821b(void* object, void*, LPCDLGTEMPLATE data,
                                                FrameworkWindow* parent, HINSTANCE instance)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    if (!instance) instance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 8);
    auto* const manager = load_framework_field<void*>(framework_module_1005f6c0(), 0x1038);

    void* controlInfo[3];
    HGLOBAL adjusted = nullptr;
    HWND hwnd = nullptr;
    try {
        register_framework_window_classes_1005b045(0x10);
        register_framework_window_classes_1005b045(0x3c000);
        if (manager) {
            if (!window->methods->windowDefault(window, nullptr, controlInfo)) return FALSE;
            using Prepare = LPCDLGTEMPLATE (__thiscall*)(void*, void*, LPCDLGTEMPLATE);
            data = framework_method<Prepare>(manager, 0x10)(manager, controlInfo, data);
        }
        if (!data) return FALSE;

        struct FontFace {
            char* text = empty_cstring_chars_1007e2ec;
            ~FontFace() { destroy_framework_string_1005bd0c(text); }
        } face;
        const DialogTemplateFields fields{reinterpret_cast<const std::byte*>(data)};
        WORD points = 0;
        bool replaceFont = !(fields.style & DS_SETFONT);
        if (!replaceFont) {
            points = load_framework_field<WORD>(fields.font, 0);
            const auto* name = reinterpret_cast<const wchar_t*>(fields.font + fields.fontPrefix);
            WideCharToMultiByte(CP_ACP, 0, name, -1, prepare_cstring_buffer(face.text, 32), 32, nullptr, nullptr);
            finish_cstring_buffer(face.text);
            if (GetSystemMetrics(SM_DBCSENABLED)) {
                replaceFont = std::strcmp(face.text, "MS Shell Dlg") == 0 ||
                    std::strcmp(face.text, "MS Sans Serif") == 0 || std::strcmp(face.text, "Helv") == 0;
                if (replaceFont && points == 8) points = 0;
            }
        }
        if (replaceFont) {
            const auto size = fields.size();
            const auto memory = GlobalAlloc(GMEM_ZEROINIT, size + 0x40);
            if (memory) {
                std::memcpy(GlobalLock(memory), data, size);
                GlobalUnlock(memory);
            }
            set_system_dialog_font_1005d1d7(memory, size, points);
            adjusted = memory;
            if (adjusted) data = static_cast<LPCDLGTEMPLATE>(GlobalLock(adjusted));
        }
        window->modalResult = -1;
        window->flags |= continueModalFlag;
        hook_window_create_10059264(window);
        hwnd = CreateDialogIndirectParamA(instance, data, parent ? parent->hwnd : nullptr,
                                          framework_dialog_proc_10057fe1, 0);
    } catch (CException* error) {
        if (error->autoDelete > 0) release_framework_object(error, 4);
        window->modalResult = -1;
    }

    if (manager) {
        using Complete = void (__thiscall*)(void*, void*);
        framework_method<Complete>(manager, 0x14)(manager, controlInfo);
        if (hwnd) window->methods->windowDefault(window, nullptr, nullptr);
    }
    if (!unhook_window_create_100592b0()) window->methods->postNcDestroy(window);
    if (hwnd && !(window->flags & continueModalFlag)) {
        DestroyWindow(hwnd);
        hwnd = nullptr;
    }
    if (adjusted) {
        GlobalUnlock(adjusted);
        GlobalFree(adjusted);
    }
    return hwnd != nullptr;
}

const void* __fastcall window_message_map_10059afe(void*) { return &window_map_1006b4b8; }

INT_PTR __fastcall do_dialog_modal_10058519(void* object)
{
    auto& dialog = *static_cast<FrameworkDialog*>(object);
    auto& window = dialog.window;
    auto* data = dialog.templateData;
    HGLOBAL resource = dialog.templateResource;
    auto module = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0xc);
    if (dialog.templateName) {
        module = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0xc);
        resource = LoadResource(module, FindResourceA(module, dialog.templateName, MAKEINTRESOURCEA(5)));
    }
    if (resource) data = static_cast<LPCDLGTEMPLATE>(LockResource(resource));
    if (!data) return -1;

    const HWND parent = pre_dialog_modal_1005849d(dialog);
    unhook_window_create_100592b0();
    const bool restoreParent = parent && IsWindowEnabled(parent);
    if (restoreParent) EnableWindow(parent, FALSE);

    try {
        hook_window_create_10059264(&window);
        auto* const owner = window_from_handle_10058db2(parent);
        if (create_dialog_indirect_1005821b(&dialog, nullptr, data, owner, module)) {
            if (window.flags & continueModalFlag) {
                DWORD flags = modalShowOnIdle;
                if (window_style_1005b43e(window) & DS_NOIDLEMSG) flags |= modalNoEnterIdle;
                run_window_modal_loop_1005ae03(window, flags);
            }
            if (window.hwnd) hide_modal_window(window);
        }
    } catch (CException* error) {
        if (error->autoDelete > 0) release_framework_object(error, 4);
        window.modalResult = -1;
    }

    if (restoreParent) EnableWindow(parent, TRUE);
    if (parent && GetActiveWindow() == window.hwnd) SetActiveWindow(parent);
    window.methods->destroyWindow(&window);
    post_dialog_modal_100584d7(dialog);
    return window.modalResult;
}

bool configure_proxy_1000d8b0(UpdaterState& state)
{
    ProxyDialog dialog(state);
    setup_proxy_dialog_10014fc0(dialog, select_updater_parent_10002050(state));
    // 10014EC0 also supplies the reverse member cleanup for the deleting destructor.
    return do_dialog_modal_10058519(&dialog.dialog) == IDOK;
}

namespace {

extern const FrameworkMessageMap patch_list_map_10068808;
extern const FrameworkMessageMap patch_scroll_map_10068ad8;

const FrameworkMapRuntimeClass list_box_class_1006bb50{
    "CListBox", sizeof(FrameworkWindow), 0xffff, nullptr, &window_class_1006b498, nullptr
};

struct PatchListBox {
    PatchListBox() // 10058A14 followed by the CListBox table store
    {
        construct_window_10058a14(&window);
        window.methods = &methods.window;
    }
    ~PatchListBox() noexcept(false) // 1005E27B
    {
        destroy_proxy_window_layer(window, methods.window);
    }

    FrameworkWindow window;
    struct Methods {
        using Item = void (__fastcall*)(FrameworkWindow*, void*, LPARAM);
        using Compare = LRESULT (__fastcall*)(FrameworkWindow*, void*, LPARAM);
        using Input = LRESULT (__fastcall*)(FrameworkWindow*, void*, UINT, UINT);
        FrameworkWindowMethods window;
        Item draw, measure;
        Compare compare;
        Item remove;
        Input key, character;
    };
    static const Methods methods; // 100689A8
};
static_assert(offsetof(PatchListBox::Methods, draw) == 0xb8 &&
              offsetof(PatchListBox::Methods, character) == 0xcc &&
              sizeof(PatchListBox::Methods) == 0xd0);

void __fastcall list_item_noop_1005e229(FrameworkWindow*, void*, LPARAM) {}
LRESULT __fastcall list_compare_1005e2b3(FrameworkWindow*, void*, LPARAM) { return 0; }
LRESULT __fastcall list_input_1005e2b8(FrameworkWindow* window, void*, UINT, UINT)
{
    return default_window_message_10058d19(window);
}

BOOL __fastcall list_child_notify_1005e2c0(
    void* object, void*, UINT message, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    auto* const window = static_cast<FrameworkWindow*>(object);
    const auto& methods = *reinterpret_cast<const PatchListBox::Methods*>(window->methods);
    switch (message) {
    case WM_DRAWITEM: methods.draw(window, nullptr, lparam); break;
    case WM_MEASUREITEM: methods.measure(window, nullptr, lparam); break;
    case WM_COMPAREITEM: *result = methods.compare(window, nullptr, lparam); break;
    case WM_DELETEITEM: methods.remove(window, nullptr, lparam); break;
    case WM_VKEYTOITEM: *result = methods.key(window, nullptr, LOWORD(wparam), HIWORD(wparam)); break;
    case WM_CHARTOITEM: *result = methods.character(window, nullptr, LOWORD(wparam), HIWORD(wparam)); break;
    default: return window_child_notify_1005a54a(object, nullptr, message, wparam, lparam, result);
    }
    return TRUE;
}

const PatchListBox::Methods PatchListBox::methods = [] {
    auto window = proxy_control_methods<list_box_class_1006bb50>();
    window.onChildNotify = list_child_notify_1005e2c0;
    return Methods{window, list_item_noop_1005e229, list_item_noop_1005e229, list_compare_1005e2b3,
        list_item_noop_1005e229, list_input_1005e2b8, list_input_1005e2b8};
}();

// A CWnd subobject in each custom control. The derived destructors reach
// 10059424 directly, unlike the CListBox, CStatic, and CButton layers.
struct PatchWindowBase {
    PatchWindowBase() { construct_window_10058a14(&window); }
    ~PatchWindowBase() noexcept(false) { destroy_window_10059424(&window); }
    FrameworkWindow window;
};

struct PatchScrollControl {
    PatchScrollControl() { base.window.methods = &methods; } // 100054B0
    ~PatchScrollControl() noexcept(false) { base.window.methods = &methods; } // 10005510

    PatchWindowBase base;
    ProxyTheme* field3c = nullptr;
    DWORD field40;
    DWORD fields44[3]{};
    BYTE flags50[6]{};
    DWORD fields58[2]{};
    // The constructor writes the prefix. 100057D0 and 10005850 set the geometry.
    RECT client{}, top{}, thumb{}, bottom{};
    static const FrameworkWindowMethods methods;
};

void position_patch_scroll_10005850(PatchScrollControl& scroll, unsigned position);
void range_patch_scroll_100057d0(PatchScrollControl& scroll, unsigned maximum);

const void* __fastcall patch_scroll_message_map_10005550(void*) { return &patch_scroll_map_10068ad8; }
const FrameworkWindowMethods PatchScrollControl::methods = [] {
    auto methods = window_methods_1006b868; // 10068B74
    methods.destroy = delete_proxy_object<PatchScrollControl>; // 100054F0
    methods.messageMap = patch_scroll_message_map_10005550;
    return methods;
}();

struct PatchListControl {
    PatchListControl() { base.window.methods = &methods; } // 10003A60
    ~PatchListControl() noexcept(false) // 10003B10
    {
        base.window.methods = &methods;
        theme = nullptr;
    }

    PatchWindowBase base;
    PatchListBox list;
    UINT placeholderId = 0;
    int lineHeight = 0;
    ProxyTheme* theme = nullptr;
    PatchScrollControl scroll;
    BYTE layoutReady = 0;
    int visibleRows = 0;
    int lastTopRow = 0;
    int topRow = 0;
    int labelWidth = 0;
    static const FrameworkWindowMethods methods;
};

const void* __fastcall patch_list_message_map_10003fe0(void*) { return &patch_list_map_10068808; }
const FrameworkWindowMethods PatchListControl::methods = [] {
    auto methods = window_methods_1006b868; // 100688EC
    methods.destroy = delete_proxy_object<PatchListControl>; // 10003AF0
    methods.messageMap = patch_list_message_map_10003fe0;
    return methods;
}();
static_assert(sizeof(PatchScrollControl) == 0xa0 && offsetof(PatchScrollControl, flags50) == 0x50 &&
              offsetof(PatchScrollControl, fields44) == 0x44 &&
              offsetof(PatchScrollControl, fields58) == 0x58 && offsetof(PatchScrollControl, client) == 0x60 &&
              offsetof(PatchScrollControl, top) == 0x70 && offsetof(PatchScrollControl, thumb) == 0x80 &&
              offsetof(PatchScrollControl, bottom) == 0x90);
static_assert(sizeof(PatchListControl) == 0x138 && offsetof(PatchListControl, list) == 0x3c &&
              offsetof(PatchListControl, placeholderId) == 0x78 &&
              offsetof(PatchListControl, lineHeight) == 0x7c && offsetof(PatchListControl, theme) == 0x80 &&
              offsetof(PatchListControl, scroll) == 0x84 &&
              offsetof(PatchListControl, layoutReady) == 0x124 &&
              offsetof(PatchListControl, visibleRows) == 0x128 &&
              offsetof(PatchListControl, lastTopRow) == 0x12c &&
              offsetof(PatchListControl, topRow) == 0x130 && offsetof(PatchListControl, labelWidth) == 0x134);

extern const FrameworkDialogMethods optional_patch_methods_10069494;

} // namespace

struct OptionalPatchDialog;
OptionalPatchDialog* active_optional_patch_dialog_1008069c;

struct OptionalPatchDialog {
    explicit OptionalPatchDialog(UpdaterState* updater) : state(updater) // 100102A0
    {
        dialog.window.methods = &optional_patch_methods_10069494.window;
        active_optional_patch_dialog_1008069c = this;
    }
    ~OptionalPatchDialog() noexcept(false) // 100103E0
    {
        dialog.window.methods = &optional_patch_methods_10069494.window;
        if (image) DeleteObject(image);
        active_optional_patch_dialog_1008069c = nullptr;
    }

    // EH maps 10071438 and 100714A8 destroy completed members in reverse order.
    FrameworkDialog dialog;
    UpdaterState* state;
    HBITMAP image = nullptr;
    ProxyTheme theme;
    ProxyBackground background;
    PatchListControl patchList;
    volatile BYTE descriptionPending = 0;
    volatile BYTE descriptionDownloaded, descriptionFailed;
    ProxyStatic imageControl, description;
    PatchListBox choices;
    ThemedProxyButton details, help, cancel, next;
};
static_assert(sizeof(OptionalPatchDialog) == 0x4a4 && offsetof(OptionalPatchDialog, dialog) == 0 &&
              offsetof(OptionalPatchDialog, state) == 0x5c && offsetof(OptionalPatchDialog, image) == 0x60 &&
              offsetof(OptionalPatchDialog, theme) == 0x64 && offsetof(OptionalPatchDialog, background) == 0x1a8 &&
              offsetof(OptionalPatchDialog, patchList) == 0x1b4 &&
              offsetof(OptionalPatchDialog, descriptionPending) == 0x2ec &&
              offsetof(OptionalPatchDialog, descriptionDownloaded) == 0x2ed &&
              offsetof(OptionalPatchDialog, descriptionFailed) == 0x2ee &&
              offsetof(OptionalPatchDialog, imageControl) == 0x2f0 && offsetof(OptionalPatchDialog, description) == 0x32c &&
              offsetof(OptionalPatchDialog, choices) == 0x368 && offsetof(OptionalPatchDialog, details) == 0x3a4 &&
              offsetof(OptionalPatchDialog, help) == 0x3e4 && offsetof(OptionalPatchDialog, cancel) == 0x424 &&
              offsetof(OptionalPatchDialog, next) == 0x464);

OptionalPatchDialog* __fastcall construct_optional_patch_dialog_100102a0(
    OptionalPatchDialog* object, void*, UpdaterState* updater)
{
    return ::new (object) OptionalPatchDialog(updater);
}

void __fastcall destroy_optional_patch_dialog_100103e0(OptionalPatchDialog* object)
{
    object->~OptionalPatchDialog();
}

void __fastcall set_optional_patch_description_10010590(OptionalPatchDialog* object, void*, char* const* text)
{
    ProxyControlText description;
    copy_version_text(description.text, *text);
    if (object->state->mixedPatchSiteTypes) {
        ProxyControlText suffix;
        load_updater_string_10002790(object->state, nullptr, &suffix.text, 0x585);
        append_about_version(description, suffix);
    }
    set_window_text_1005b472(object->description.window, description.text);
}

void __fastcall show_optional_patch_details_10010c60(void*);

namespace {

void __fastcall exchange_optional_patch_100107f0(void* object, void*, void* exchange)
{
    auto& dialog = *static_cast<OptionalPatchDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, 0x283f, &dialog.description.window);
    exchange_control_1005dda1(data, 0x283e, &dialog.imageControl.window);
    exchange_control_1005dda1(data, 0x285b, &dialog.choices.window);
    exchange_control_1005dda1(data, 0x285a, &dialog.details.window);
    exchange_control_1005dda1(data, 0x2848, &dialog.help.window);
    exchange_control_1005dda1(data, IDCANCEL, &dialog.cancel.window);
    exchange_control_1005dda1(data, IDOK, &dialog.next.window);
}

void create_download_source_list_10003ee0(PatchListControl&, ProxyTheme&, FrameworkWindow&, UINT);
void redraw_download_source_list_10003dd0(PatchListControl&);
void select_download_source_row_10003cf0(PatchListControl&, int);
HBITMAP load_download_source_bitmap_10002600(const UpdaterState&, WORD, WORD);
void map_motd_rect(const FrameworkWindow&, RECT&, decltype(&ScreenToClient));
void __fastcall resize_patch_dialog_100187b0(void*, void*, UINT, int, int);

// Both callers of 100494EB here only distinguish equal and unequal strings.
bool equal_optional_patch_text_100494eb(const char* left, const char* right)
{
    if (!crt_multibyte_enabled_1008383c) return std::strcmp(left, right) == 0;
    const auto next = [](const char*& text) -> unsigned {
        const auto first = static_cast<BYTE>(*text++);
        if (!(crt_multibyte_type_10083940[first + 1] & 4)) return first;
        if (!*text) return 0;
        return (first << 8) | static_cast<BYTE>(*text++);
    };
    crt_lock_1004cefe(25);
    unsigned a, b;
    do {
        a = next(left);
        b = next(right);
    } while (a && a == b);
    crt_unlock_1004cf5f(25);
    return a == b;
}

void populate_optional_patch_list_10002de0(const UpdaterState& state, PatchListControl& list)
{
    const auto hwnd = list.list.window.hwnd;
    SendMessageA(hwnd, LB_RESETCONTENT, 0, 0);
    list.layoutReady = 0;
    redraw_download_source_list_10003dd0(list);
    const auto* const head = state.validationPatches.head();
    for (auto* node = head->next; node != head; node = node->next) {
        const auto* const patch = node->patch;
        if (!patch) continue;
        ProxyControlText target, source;
        copy_version_text(target.text, patch->targetVersion);
        copy_version_text(source.text, patch->sourceVersion);
        if (!equal_optional_patch_text_100494eb(target.text, state.currentVersion.c_str()) &&
            !equal_optional_patch_text_100494eb(source.text, "")) continue;
        const auto label = reinterpret_cast<LPARAM>(target.text);
        if (SendMessageA(hwnd, LB_FINDSTRINGEXACT, 0, label) != LB_ERR) continue;
        list.layoutReady = 0;
        redraw_download_source_list_10003dd0(list);
        const auto index = SendMessageA(hwnd, LB_ADDSTRING, 0, label);
        SendMessageA(hwnd, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(patch));
    }
}

void __fastcall optional_patch_selection_changed_10010c50(void* object)
{
    auto& dialog = *static_cast<OptionalPatchDialog*>(object);
    const auto hwnd = dialog.patchList.list.window.hwnd;
    auto selection = SendMessageA(hwnd, LB_GETCURSEL, 0, 0);
    const int count = SendMessageA(hwnd, LB_GETCOUNT, 0, 0);
    if (selection == LB_ERR && count != 0) {
        select_download_source_row_10003cf0(dialog.patchList, count - 1);
        selection = SendMessageA(hwnd, LB_GETCURSEL, 0, 0);
    }
    enable_proxy_control_1005b52a(dialog.next.window, selection != LB_ERR);
    if (selection != LB_ERR) {
        const auto* const patch = reinterpret_cast<const ValidationPatch*>(
            SendMessageA(hwnd, LB_GETITEMDATA, selection, 0));
        if (patch) {
            assignConfigString(dialog.state->patchVersion, patch->targetVersion);
            show_dialog_item(&dialog.details.window,
                equal_optional_patch_text_100494eb(patch->field20, "") ? SW_HIDE : SW_SHOWNORMAL);
            return;
        }
    }
    show_dialog_item(&dialog.details.window, SW_HIDE);
}

void set_optional_patch_bitmap_10010630(OptionalPatchDialog& dialog, HBITMAP bitmap)
{
    if (dialog.image) DeleteObject(dialog.image);
    dialog.image = bitmap;
    auto& control = dialog.imageControl.window;
    if (bitmap) SendMessageA(control.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(bitmap));
    auto& window = dialog.dialog.window;
    RECT description, frame, image, bounds;
    GetWindowRect(dialog.description.window.hwnd, &description);
    GetWindowRect(GetDlgItem(window.hwnd, 0x283d), &frame);
    GetWindowRect(control.hwnd, &image);
    GetWindowRect(window.hwnd, &bounds);
    map_motd_rect(window, description, ScreenToClient);
    map_motd_rect(window, frame, ScreenToClient);
    const auto width = image.right - image.left, height = image.bottom - image.top;
    set_window_position_1005b499(control, nullptr, (description.left - width) / 2,
                                 (frame.top - height) / 2, width, height, SWP_NOZORDER);
}

BOOL __fastcall initialize_optional_patch_10010890(void* object)
{
    auto& dialog = *static_cast<OptionalPatchDialog*>(object);
    auto& window = dialog.dialog.window;
    initialize_dialog_1005879f(object);
    auto& globals = updaterState();
    if (const auto* menu = menu_from_handle_1005c291(GetSystemMenu(window.hwnd, FALSE))) {
        ProxyControlText about;
        load_updater_string_10002790(&globals, nullptr, &about.text, 0x233f);
        if (cstring_header(about.text).length) {
            AppendMenuA(menu->handle, MF_SEPARATOR, 0, nullptr);
            AppendMenuA(menu->handle, MF_STRING, 0x10, about.text);
        }
    }
    if (const auto icon = load_updater_icon_10002730(globals, 0x2710)) {
        SendMessageA(window.hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageA(window.hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    }
    const auto label = [&](FrameworkWindow& control, UINT id) {
        ProxyControlText text;
        load_updater_string_10002790(dialog.state, nullptr, &text.text, id);
        set_window_text_1005b472(control, text.text);
    };
    label(window, 0x1130);
    label(dialog.details.window, 0x1137);
    label(dialog.help.window, 0x1138);
    label(dialog.next.window, 0x1139);
    {
        ProxyControlText cancel;
        load_updater_string_10002790(dialog.state, nullptr, &cancel.text, 0x44f);
        set_dialog_item_text_1005b3dc(window, IDCANCEL, cancel.text);
    }
    load_proxy_theme_10007cb0(&dialog.theme, nullptr, 0x11f8, 0x1194);
    create_download_source_list_10003ee0(dialog.patchList, dialog.theme, window, 0x285b);
    dialog.background.theme = &dialog.theme;
    dialog.background.window = GetDlgItem(window.hwnd, 0x283d);
    ShowWindow(dialog.background.window, SW_HIDE);
    set_button_theme_1000c130(dialog.help, &dialog.theme);
    set_button_theme_1000c130(dialog.cancel, &dialog.theme);
    set_button_theme_1000c130(dialog.next, &dialog.theme);
    set_button_theme_1000c130(dialog.details, &dialog.theme);
    populate_optional_patch_list_10002de0(*dialog.state, dialog.patchList);
    const auto selection = SendMessageA(dialog.patchList.list.window.hwnd, LB_GETCURSEL, 0, 0);
    enable_proxy_control_1005b52a(dialog.next.window, selection > LB_ERR);
    optional_patch_selection_changed_10010c50(object);
    set_optional_patch_bitmap_10010630(dialog, load_download_source_bitmap_10002600(*dialog.state, 0x11fa, 0x516));
    {
        ProxyControlText text;
        set_optional_patch_description_10010590(&dialog, nullptr,
            format_active_validation_patch_10002d00(dialog.state, nullptr, &text.text, 0x1131));
    }
    if (dialog.state->optionalPatchHelp) show_dialog_item(&dialog.help.window, SW_SHOW);
    return TRUE;
}

void __fastcall optional_patch_system_command_10010b80(void* object, void*, UINT command, LPARAM)
{
    auto& window = static_cast<OptionalPatchDialog*>(object)->dialog.window;
    if ((command & 0xfff0u) != 0x10u) {
        default_window_message_10058d19(&window);
        return;
    }
    AboutDialog about;
    setup_about_dialog_10001500(about, &window);
    do_dialog_modal_10058519(&about.dialog);
}

void __fastcall optional_patch_help_10011580(void* object)
{
    if (const auto help = static_cast<OptionalPatchDialog*>(object)->state->optionalPatchHelp) help();
}

HBRUSH __fastcall optional_patch_control_color_10015900(void* object, void*, void* dc,
                                                       FrameworkWindow* child, UINT kind)
{
    const auto brush = dialog_control_color_100588a1(object, nullptr, dc, child, kind);
    return themed_control_color_10008b60(static_cast<OptionalPatchDialog*>(object)->theme, dc, kind, brush);
}

void __fastcall paint_optional_patch_10011590(void* object)
{
    auto& dialog = *static_cast<OptionalPatchDialog*>(object);
    FrameworkPaintContext paint(dialog.dialog.window);
    dialog.background.paint_10006f40(&paint.base.dc);
}

constexpr ProxyMessageEntry optional_patch_entries_100693d0[]{
    {{WM_SYSCOMMAND, 0, 0, 0, 0x12}, optional_patch_system_command_10010b80},
    {{WM_COMMAND, LBN_SELCHANGE, 0x285b, 0x285b, 0xc}, optional_patch_selection_changed_10010c50},
    {{WM_COMMAND, BN_CLICKED, 0x285a, 0x285a, 0xc}, show_optional_patch_details_10010c60},
    {{WM_COMMAND, BN_CLICKED, 0x2848, 0x2848, 0xc}, optional_patch_help_10011580},
    {{0x19, 0, 0, 0, 4}, optional_patch_control_color_10015900},
    {{WM_PAINT, 0, 0, 0, 0xc}, paint_optional_patch_10011590},
    {{WM_SIZE, 0, 0, 0, 0x11}, resize_patch_dialog_100187b0},
    {}
};
const FrameworkMessageMap optional_patch_map_100693c8{&dialog_message_map_1006b288, optional_patch_entries_100693d0};

const void* __fastcall optional_patch_message_map_10010880(void*) { return &optional_patch_map_100693c8; }
void __fastcall optional_patch_accept_1000f4f0(void* object) { accept_dialog_10058804(object); }
void __fastcall optional_patch_cancel_1000f520(void* object) { cancel_dialog_1005881d(object); }

const FrameworkDialogMethods optional_patch_methods_10069494 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<OptionalPatchDialog>; // 100103C0
    methods.window.messageMap = optional_patch_message_map_10010880;
    methods.window.doDataExchange = exchange_optional_patch_100107f0;
    methods.onInit = initialize_optional_patch_10010890;
    methods.onOK = optional_patch_accept_1000f4f0;
    methods.onCancel = optional_patch_cancel_1000f520;
    return methods;
}();

BOOL setup_optional_patch_dialog_100104e0(
    FrameworkDialog& dialog, const UpdaterState& state, FrameworkWindow* parent)
{
    const auto resource = load_updater_dialog_10002570(state, 0x27e3);
    if (!dialog.parent) dialog.parent = parent;
    dialog.templateResource = resource;
    return TRUE;
}

bool select_optional_patch_1000e180(UpdaterState& state)
{
    alignas(OptionalPatchDialog) std::byte storage[sizeof(OptionalPatchDialog)];
    auto* const object = construct_optional_patch_dialog_100102a0(
        reinterpret_cast<OptionalPatchDialog*>(storage), nullptr, &state);
    auto* const parent = select_updater_parent_10002050(state);
    setup_optional_patch_dialog_100104e0(object->dialog, state, parent);
    const auto result = do_dialog_modal_10058519(&object->dialog);
    destroy_optional_patch_dialog_100103e0(object);
    return result == IDOK;
}

} // namespace

struct MotdObject {
    void* const* methods;
    volatile LONG references;
};
static_assert(offsetof(MotdObject, references) == 4);
struct MotdOperation {
    alignas(void*) std::byte asyncOperation[0x44];
    alignas(void*) std::byte trackedOwner[0x44];
    CountedStartupText product, extra;
    BYTE display[2], plainPath[2];
    DWORD transferStatus[2], httpStatus[2];
    CountedStartupText paths[2];
};
static_assert(sizeof(MotdOperation) == 0xdc && offsetof(MotdOperation, trackedOwner) == 0x44 &&
              offsetof(MotdOperation, product) == 0x88 && offsetof(MotdOperation, extra) == 0x98 &&
              offsetof(MotdOperation, display) == 0xa8 && offsetof(MotdOperation, plainPath) == 0xaa &&
              offsetof(MotdOperation, transferStatus) == 0xac && offsetof(MotdOperation, httpStatus) == 0xb4 &&
              offsetof(MotdOperation, paths) == 0xbc);
struct TransportOperation;
struct TransportCompletion;

// ECX is the receiver. EDX is unused; the remaining arguments are on the stack.
MotdOperation* __fastcall construct_motd_operation_10027e30(MotdOperation*, void*, const CountedStartupText*);
DWORD __fastcall start_transport_op_1002fd90(TransportOperation*, void*, DWORD mode, DWORD timeout);
void __fastcall kill_transport_op_1002faa0(TransportOperation*, void*, BYTE);
MotdObject** __fastcall read_motd_payload_10028700(MotdOperation*, void*, MotdObject**, int);
TransportOperation* __fastcall construct_async_transport_op_1002f860(TransportOperation*);
void __fastcall destroy_async_transport_op_1002f8d0(TransportOperation*);
void* __fastcall construct_tracked_transport_owner_10024be0(void*);
void __fastcall destroy_tracked_transport_op_10018dd0(TransportOperation*);
void __fastcall clear_tracked_transport_op_10030a20(TransportOperation*);
void __fastcall install_tracked_transport_methods_1006a028(TransportOperation*);
void __fastcall track_transport_child_10030890(TransportOperation*, void*, TransportOperation*, DWORD);
void __fastcall finish_transport_operation_1002fae0(TransportOperation*, void*, DWORD);
const SierraCountedString& __cdecl transport_version_path_10033870();
extern void* (__fastcall* const transport_reference_methods_100687f0[])(TransportOperation*, void*, unsigned);

// Get operations use protocol-specific constructors and progress slots.
TransportOperation* __fastcall construct_ftp_get_10026070(void*, void*, const CountedStartupText*, BYTE);
TransportOperation* __fastcall construct_http_get_1002a4b0(void*, void*, const CountedStartupText*);
void __fastcall set_ftp_get_progress_10026780(TransportOperation*, void*, TransportCompletion*, DWORD);
void __fastcall set_http_get_progress_1002a8f0(TransportOperation*, void*, TransportCompletion*, DWORD);
TransportOperation* __fastcall construct_http_get_1002a120(
    void*, void*, const CountedStartupText* host, const CountedStartupText* path);

int __cdecl crt_get_stream_char_1004b48e(CrtStream*);
unsigned __cdecl crt_read_stream_1004b4bf(void*, unsigned, unsigned, CrtStream*);
int __cdecl crt_lowercase_1004bade(int);
int __cdecl crt_uppercase_1004aa30(int);

extern const FrameworkMessageMap scroll_text_map_10069880;

namespace {

struct MotdRef {
    MotdObject* object = nullptr;

    explicit MotdRef(MotdObject* acquired = nullptr) : object(acquired) {}
    ~MotdRef() { assign(nullptr); }
    MotdRef(const MotdRef&) = delete;
    MotdRef& operator=(const MotdRef&) = delete;

    void assign(MotdObject* next) { assign(object, next); }

    static void assign(MotdObject*& object, MotdObject* next) {
        if (object == next) return;
        if (object && InterlockedDecrement(&object->references) <= 0) {
            release_framework_object(object, 0);
        }
        if (next) InterlockedIncrement(&next->references);
        object = next;
    }
};
static_assert(sizeof(MotdRef) == 4);

struct MotdOwnedCountedText {
    CountedStartupText text;
    explicit MotdOwnedCountedText(BYTE marker) : text{} { text.allocator = marker; }
    ~MotdOwnedCountedText() { reset_counted_string_10017be0(text); }
    MotdOwnedCountedText(const MotdOwnedCountedText&) = delete;
    MotdOwnedCountedText& operator=(const MotdOwnedCountedText&) = delete;
};

const char* motd_counted_chars(const SierraCountedString& text) {
    return text.bytes ? text.bytes : "";
}

// 1000BB50 takes the same copy path as raw assignment for distinct full strings.
// It zero-extends the reference byte before a signed compare to -1.
void assign_motd_counted(SierraCountedString& text, const SierraCountedString& source) {
    assign_transport_text(text, source.bytes, source.length);
}

void append_motd_counted(SierraCountedString& text, const char* bytes, std::uint32_t length) {
    if (!length) return;
    if (length > 0xfffffffd - text.length) throw_transport_string_length_10056720();
    const auto total = text.length + length;
    if (text.capacity < total || (text.bytes && static_cast<BYTE>(text.bytes[-1])))
        grow_counted_string_10017af0(text, total);
    std::memcpy(text.bytes + text.length, bytes, length);
    text.length = total;
    text.bytes[total] = '\0';
}

template<std::size_t Size>
void append_motd_counted(SierraCountedString& text, const char (&literal)[Size]) {
    append_motd_counted(text, literal, Size - 1);
}

void lower_motd_counted_10031bc0(SierraCountedString& result, const SierraCountedString& source) {
    if (!source.length) return;
    grow_counted_string_10017af0(result, source.length);
    for (std::uint32_t i = 0; i < source.length; ++i) {
        const int byte = source.bytes ? static_cast<signed char>(source.bytes[i]) : 0;
        result.bytes[i] = static_cast<char>(crt_lowercase_1004bade(byte));
    }
    result.length = source.length;
    result.bytes[result.length] = '\0';
}

CRITICAL_SECTION motd_path_lock_10080c58;
BYTE motd_paths_read_10080cb2;

void __cdecl destroy_motd_path_lock_10027e20() {
    DeleteCriticalSection(&motd_path_lock_10080c58);
}

void load_motd_paths_10027bb0() {
    const BYTE flags = message_text_guard_10080cb1;
    if (!(flags & 4)) {
        message_text_guard_10080cb1 = flags | 4;
        InitializeCriticalSection(&motd_path_lock_10080c58);
        crt_atexit_10049414(destroy_motd_path_lock_10027e20);
    }
    EnterCriticalSection(&motd_path_lock_10080c58);
    struct PathUnlock {
        ~PathUnlock() { LeaveCriticalSection(&motd_path_lock_10080c58); }
    } unlock;
    if (motd_paths_read_10080cb2) return;
    motd_paths_read_10080cb2 = 1;

    CrtStream* stream;
    {
        const auto& prefix = transport_version_path_10033870();
        MotdOwnedCountedText path(prefix.allocator);
        assign_motd_counted(path.text, prefix);
        append_motd_counted(path.text, "_wonmotdpath.txt");
        stream = crt_open_stream_10049769(motd_counted_chars(path.text), "r");
    }
    if (!stream) return;
    char line[500];
    for (auto* destination : {&message_host_10080c70, &message_path_10080c90}) {
        if (!crt_get_stream_line_1004b42c(line, sizeof line, stream)) continue;
        if (auto* newline = std::strchr(line, '\n')) *newline = '\0';
        if (*line) assign_transport_text(*destination, line, static_cast<std::uint32_t>(std::strlen(line)));
    }
    crt_close_stream_1004967f(stream);
}

TransportOperation* as_transport_operation(MotdOperation* operation) {
    return reinterpret_cast<TransportOperation*>(operation->asyncOperation);
}

MotdOperation& as_motd_operation(TransportOperation* operation) {
    return *reinterpret_cast<MotdOperation*>(operation);
}

struct MotdTransportMethods {
    void* (__fastcall* destroy)(TransportOperation*, void*, unsigned);
    void (__fastcall* start)(TransportOperation*);
    void (__fastcall* complete)(TransportOperation*);
    BYTE (__fastcall* childCompleted)(TransportOperation*, void*, TransportOperation*, DWORD);
};
static_assert(offsetof(MotdTransportMethods, childCompleted) == 0xc);

void* __fastcall delete_motd_operation_10028010(TransportOperation*, void*, unsigned);
void __fastcall start_motd_operation_100286a0(TransportOperation*);
BYTE __fastcall complete_motd_child_100282d0(TransportOperation*, void*, TransportOperation*, DWORD);

const MotdTransportMethods motd_transport_methods_1006a050{
    delete_motd_operation_10028010, start_motd_operation_100286a0,
    clear_tracked_transport_op_10030a20, complete_motd_child_100282d0};

void reset_motd_members(MotdOperation& operation) {
    reset_counted_string_10017be0(operation.paths[1]);
    reset_counted_string_10017be0(operation.paths[0]);
    reset_counted_string_10017be0(operation.extra);
    reset_counted_string_10017be0(operation.product);
}

void* __fastcall delete_motd_operation_10028010(TransportOperation* base, void*, unsigned flags) {
    reset_motd_members(as_motd_operation(base));
    destroy_tracked_transport_op_10018dd0(base);
    if (flags & 1) crt_free_1004be04(base);
    return base;
}

void finish_motd_100281a0(TransportOperation* base) {
    const auto& operation = as_motd_operation(base);
    finish_transport_operation_1002fae0(base, nullptr,
        operation.transferStatus[0] ? 0x186ff : operation.transferStatus[1] ? 0x18700 : 0);
}

void request_motd_child_10028300(TransportOperation*, DWORD, BYTE);

void record_motd_child_100281e0(TransportOperation* base, TransportOperation* child, DWORD index) {
    auto& operation = as_motd_operation(base);
    const DWORD httpStatus = load_framework_field<DWORD>(child, 0x114);
    if (httpStatus == 0x194 && !operation.plainPath[index]) {
        request_motd_child_10028300(base, index, 1);
        return;
    }
    const DWORD result = load_framework_field<DWORD>(child, 0x34);
    operation.transferStatus[index] = result;
    operation.httpStatus[index] = httpStatus;
    if (!result) {
        auto& display = operation.display[index];
        display = load_framework_field<BYTE>(child, 0x118);
        if (auto* stream = crt_open_stream_10049769(motd_counted_chars(operation.paths[index]), "r")) {
            const int first = crt_get_stream_char_1004b48e(stream);
            if (first == -1) display = 0;
            else if (crt_uppercase_1004aa30(first & 0xff) != '1') display = 1;
            crt_close_stream_1004967f(stream);
        }
    }
}

void request_motd_child_10028300(TransportOperation* base, DWORD index, BYTE forcePlain) {
    auto& operation = as_motd_operation(base);
    MotdOwnedCountedText fileName(forcePlain);
    if (!operation.extra.length || forcePlain) {
        operation.plainPath[index] = 1;
        append_motd_counted(fileName.text, "motd.txt");
    } else {
        MotdOwnedCountedText lower(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&operation.extra)));
        lower_motd_counted_10031bc0(lower.text, operation.extra);
        append_motd_counted(fileName.text, "motd_");
        append_motd_counted(fileName.text, lower.text.bytes, lower.text.length);
        append_motd_counted(fileName.text, ".txt");
    }

    MotdOwnedCountedText remotePath(forcePlain);
    assign_motd_counted(remotePath.text, message_path_10080c90);
    if (!index) {
        append_motd_counted(remotePath.text, "sys/");
    } else {
        MotdOwnedCountedText lower(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&operation.product)));
        lower_motd_counted_10031bc0(lower.text, operation.product);
        append_motd_counted(remotePath.text, lower.text.bytes, lower.text.length);
        append_motd_counted(remotePath.text, "/");
    }

    auto* const storage = framework_allocate_1005c1eb(0x128);
    TransportOperation* child = nullptr;
    if (storage) {
        try {
            MotdOwnedCountedText request(remotePath.text.allocator);
            assign_motd_counted(request.text, remotePath.text);
            append_motd_counted(request.text, fileName.text.bytes, fileName.text.length);
            child = construct_http_get_1002a120(storage, nullptr, &message_host_10080c70, &request.text);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    MotdRef retained;
    retained.assign(reinterpret_cast<MotdObject*>(child));

    auto& output = *reinterpret_cast<CountedStartupText*>(reinterpret_cast<std::byte*>(child) + 0xac);
    assign_motd_counted(output, operation.paths[index]);
    if (load_framework_field<DWORD>(base, 0x30) == 1) {
        track_transport_child_10030890(base, nullptr, child, index);
        start_transport_op_1002fd90(child, nullptr, 1, INFINITE); // 1002FE90
    } else {
        const DWORD elapsed = GetTickCount() - load_framework_field<DWORD>(base, 0x28);
        const DWORD timeout = load_framework_field<DWORD>(base, 0x2c);
        start_transport_op_1002fd90(child, nullptr, 2, timeout <= elapsed ? 0 : timeout - elapsed);
        record_motd_child_100281e0(base, child, index);
    }
}

BYTE __fastcall complete_motd_child_100282d0(
    TransportOperation* base, void*, TransportOperation* child, DWORD index) {
    record_motd_child_100281e0(base, child, index);
    if (!load_framework_field<DWORD>(base, 0x6c)) finish_motd_100281a0(base);
    return 1;
}

void __fastcall start_motd_operation_100286a0(TransportOperation* base) {
    auto& operation = as_motd_operation(base);
    for (DWORD index = 0; index < 2; ++index) {
        operation.display[index] = operation.plainPath[index] = 0;
        operation.transferStatus[index] = 0x186a4;
        operation.httpStatus[index] = 0;
    }
    for (DWORD index = 0; index < 2; ++index) request_motd_child_10028300(base, index, 0);
    if (load_framework_field<DWORD>(base, 0x30) != 1) finish_motd_100281a0(base);
}

struct MotdByteBuffer {
    MotdObject ref;
    char* bytes;
    std::uint32_t length;
};
static_assert(sizeof(MotdByteBuffer) == 0x10 && offsetof(MotdByteBuffer, bytes) == 8);

void* __fastcall delete_motd_byte_buffer_10031150(MotdObject* ref, void*, unsigned flags) {
    auto* const buffer = reinterpret_cast<MotdByteBuffer*>(ref);
    crt_free_1004be04(buffer->bytes);
    ref->methods = reinterpret_cast<void* const*>(transport_reference_methods_100687f0);
    if (flags & 1) crt_free_1004be04(buffer);
    return ref;
}

const decltype(&delete_motd_byte_buffer_10031150) motd_byte_buffer_methods_1006a0d4[]{
    delete_motd_byte_buffer_10031150};

// The 10031E50 writer has no length prefix for this caller. 10032160 takes its storage.
struct MotdPayloadWriter {
    char* bytes = nullptr;
    std::uint32_t length = 0;
    std::uint32_t capacity = 0;

    ~MotdPayloadWriter() { crt_free_1004be04(bytes); }

    void append(const char* source, std::uint32_t size) {
        const auto total = length + size;
        if (capacity < total) {
            auto next = (std::max)(capacity, 0x20u);
            while (static_cast<std::int32_t>(next) < static_cast<std::int32_t>(total)) next *= 2;
            if (capacity < next) {
                auto* const storage = static_cast<char*>(framework_allocate_1005c1eb(next));
                if (length) std::memcpy(storage, bytes, length);
                crt_free_1004be04(bytes);
                bytes = storage;
                capacity = next;
            }
        }
        std::memcpy(bytes + length, source, size);
        length = total;
    }
};

} // namespace

MotdOperation* __fastcall construct_motd_operation_10027e30(
    MotdOperation* storage, void*, const CountedStartupText* product) {
    auto* const operation = ::new (storage) MotdOperation;
    auto* const base = construct_async_transport_op_1002f860(as_transport_operation(operation));
    try {
        construct_tracked_transport_owner_10024be0(operation->trackedOwner);
    } catch (...) {
        destroy_async_transport_op_1002f8d0(base);
        throw;
    }
    install_tracked_transport_methods_1006a028(base);
    const auto productMarker = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(product));
    operation->product = operation->extra = {};
    operation->product.allocator = operation->extra.allocator = productMarker;
    for (auto& path : operation->paths) {
        path = {};
        path.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&path) >> 24);
    }
    store_framework_field(base, 0, &motd_transport_methods_1006a050);
    try {
        load_motd_paths_10027bb0();
        assign_motd_counted(operation->product, *product);
        const auto& prefix = transport_version_path_10033870();
        {
            MotdOwnedCountedText path(prefix.allocator);
            assign_motd_counted(path.text, prefix);
            append_motd_counted(path.text, "_wonsysmotd.txt");
            assign_motd_counted(operation->paths[0], path.text);
        }
        MotdOwnedCountedText path(prefix.allocator);
        assign_motd_counted(path.text, prefix);
        append_motd_counted(path.text, "_won");
        append_motd_counted(path.text, product->bytes, product->length);
        append_motd_counted(path.text, "motd.txt");
        assign_motd_counted(operation->paths[1], path.text);
    } catch (...) {
        reset_motd_members(*operation);
        destroy_tracked_transport_op_10018dd0(base);
        throw;
    }
    return operation;
}

MotdObject** __fastcall read_motd_payload_10028700(
    MotdOperation* operation, void*, MotdObject** result, int index) {
    auto* const stream = crt_open_stream_10049769(motd_counted_chars(operation->paths[index]), "r");
    if (!stream) {
        *result = nullptr;
        return result;
    }
    MotdPayloadWriter payload;
    crt_get_stream_char_1004b48e(stream); // The first byte is the display marker, not part of the payload.
    char buffer[0x400];
    while (!(load_framework_field<BYTE>(stream, 0xc) & 0x10)) {
        const auto size = crt_read_stream_1004b4bf(buffer, 1, sizeof buffer, stream);
        if (size) payload.append(buffer, size);
    }
    payload.append("", 1);
    crt_close_stream_1004967f(stream);

    auto* const bytes = std::exchange(payload.bytes, nullptr);
    auto* const storage = framework_allocate_1005c1eb(sizeof(MotdByteBuffer));
    if (storage) {
        auto* const object = ::new (storage) MotdByteBuffer{
            {reinterpret_cast<void* const*>(motd_byte_buffer_methods_1006a0d4), 0}, bytes, payload.length};
        InterlockedIncrement(&object->ref.references);
        *result = &object->ref;
    } else {
        *result = nullptr;
    }
    return result;
}

namespace {

// 1005BE01 shares unlocked data; locked strings are copied by their stored length.
void assign_motd_cstring_1005be01(char*& destination, char* source)
{
    if (destination == source) return;
    const auto& current = cstring_header(destination);
    auto& incoming = cstring_header(source);
    if ((current.references < 0 && &current != empty_cstring_data_1007e2f0) || incoming.references < 0) {
        const int length = incoming.length;
        if (current.references > 1 || length > current.capacity) {
            destroy_framework_string_1005bd0c(destination);
            destination = empty_cstring_chars_1007e2ec;
            allocate_cstring_1005bb79(destination, length);
        }
        std::memmove(destination, source, length);
        cstring_header(destination).length = length;
        destination[length] = '\0';
        return;
    }
    destroy_framework_string_1005bd0c(destination);
    destination = source;
    InterlockedIncrement(&incoming.references);
}

void construct_motd_cstring_1005bd36(char*& destination, const char* source)
{
    if (!source) return;
    if (!IS_INTRESOURCE(source)) {
        construct_framework_literal(destination, source);
        return;
    }
    const auto id = static_cast<UINT>(reinterpret_cast<ULONG_PTR>(source));
    char buffer[0x100];
    int capacity = sizeof buffer;
    if (capacity - load_framework_string_1005d388(id, buffer, capacity) > 2) {
        construct_framework_literal(destination, buffer);
    } else {
        do {
            capacity *= 2;
            const auto data = prepare_cstring_buffer(destination, capacity - 1);
            if (capacity - load_framework_string_1005d388(id, data, capacity) > 2) break;
        } while (true);
        finish_cstring_buffer(destination);
    }
}

struct MotdScrollTextLine {
    MotdScrollTextLine* next;
    MotdScrollTextLine* previous;
    char* text;
};
static_assert(sizeof(MotdScrollTextLine) == 0xc);

struct MotdScrollTextLines {
    MotdScrollTextLines()
        : head(::new (framework_allocate_1005c1eb(sizeof(MotdScrollTextLine))) MotdScrollTextLine)
    {
        head->next = head->previous = head;
    }

    void append(const char* bytes, int length) // 10016570 / 100165A0
    {
        ProxyControlText value;
        if (length) {
            allocate_cstring_1005bb79(value.text, length);
            std::memcpy(value.text, bytes, length);
        }
        auto* const line = ::new (framework_allocate_1005c1eb(sizeof(MotdScrollTextLine)))
            MotdScrollTextLine{head, head->previous, value.text};
        value.text = empty_cstring_chars_1007e2ec;
        head->previous->next = line;
        head->previous = line;
        ++count;
    }

    void clear()
    {
        while (head->next != head) {
            auto* const line = head->next;
            line->previous->next = line->next;
            line->next->previous = line->previous;
            destroy_framework_string_1005bd0c(line->text);
            crt_free_1004be04(line);
            --count;
        }
    }

    ~MotdScrollTextLines() noexcept(false)
    {
        clear();
        crt_free_1004be04(head);
        head = nullptr;
        count = 0;
    }

    BYTE allocator;
    MotdScrollTextLine* head;
    unsigned count = 0;
};
static_assert(sizeof(MotdScrollTextLines) == 0xc && offsetof(MotdScrollTextLines, head) == 4 &&
              offsetof(MotdScrollTextLines, count) == 8);

// 1005D93E / 1005D97A convert both corners and swap x on mirrored windows.
void map_motd_rect(const FrameworkWindow& window, RECT& bounds, decltype(&ScreenToClient) convert)
{
    POINT topLeft{bounds.left, bounds.top}, bottomRight{bounds.right, bounds.bottom};
    convert(window.hwnd, &topLeft);
    convert(window.hwnd, &bottomRight);
    const auto style = window.controlSite
        ? framework_method<DWORD (__thiscall*)(void*)>(window.controlSite, 0x74)(window.controlSite)
        : static_cast<DWORD>(GetWindowLongA(window.hwnd, GWL_EXSTYLE));
    if (style & WS_EX_LAYOUTRTL) std::swap(topLeft.x, bottomRight.x);
    bounds = {topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
}

struct MotdScrollText {
    // EH 10071E30 and 10071E68 unwind the list, CString, scrollbar and CWnd.
    MotdScrollText() { base.window.methods = &methods; } // 10015A40
    ~MotdScrollText() noexcept(false) // 10015B30
    {
        base.window.methods = &methods;
        lines.clear();
    }

    void setText(char* const* source) // 10015C60
    {
        lines.clear();
        assign_motd_cstring_1005be01(text.text, *source);
        layoutReady = 0;
        invalidateText();
    }

    void scrollTo(int first) // 10015CD0
    {
        if (first < 0) first = 0;
        else if (first > lastLine) first = lastLine;
        if (first == firstVisibleLine) return;
        firstVisibleLine = first;
        position_patch_scroll_10005850(scroll, first);
        invalidateText();
    }

    void invalidateText() const // 10015D10
    {
        if (IsWindow(base.window.hwnd)) {
            RECT update = textBounds;
            map_motd_rect(base.window, update, ClientToScreen);
            auto* const parent = window_from_handle_10058db2(GetParent(base.window.hwnd));
            map_motd_rect(*parent, update, ScreenToClient);
            InvalidateRect(parent->hwnd, &update, TRUE);
            InvalidateRect(base.window.hwnd, &textBounds, TRUE);
        }
    }

    BOOL create(ProxyTheme& colors, FrameworkWindow& parent, int placeholderId, DWORD mode) // 10015DB0
    {
        theme = &colors;
        const auto placeholder = dialog_item_1005b384(parent, placeholderId)->hwnd;
        drawMode = mode;
        RECT bounds;
        GetWindowRect(placeholder, &bounds);
        map_motd_rect(parent, bounds, ScreenToClient);
        const auto created = create_child_window_100593d8(&base.window, nullptr, nullptr, "ScrollText",
            WS_CHILD | WS_VISIBLE, &bounds, &parent, 0, nullptr);
        if (created) {
            const auto width = bounds.right - bounds.left;
            const RECT barBounds{width - GetSystemMetrics(SM_CXVSCROLL) + 2, 0,
                                 width, bounds.bottom - bounds.top};
            scroll.field40 = 0;
            scroll.field3c = theme;
            create_child_window_100593d8(&scroll.base.window, nullptr, nullptr, "ColorScrollBar",
                WS_CHILD | WS_VISIBLE, &barBounds, &base.window, 0, nullptr); // 10005520
            show_dialog_item(&scroll.base.window, SW_SHOW);
        }
        if (IsWindow(placeholder)) ShowWindow(placeholder, SW_HIDE);
        return created;
    }

    bool preTranslate(const MSG& message) const // 10015EA0
    {
        if (message.message != WM_KEYDOWN) return false;
        WPARAM command;
        switch (message.wParam) {
        case VK_DOWN: command = SB_LINEDOWN; break;
        case VK_UP: command = SB_LINEUP; break;
        case VK_NEXT: command = SB_PAGEDOWN; break;
        case VK_PRIOR: command = SB_PAGEUP; break;
        case VK_END: command = SB_BOTTOM; break;
        case VK_HOME: command = SB_TOP; break;
        default: return false;
        }
        PostMessageA(base.window.hwnd, WM_VSCROLL, command, 0);
        return true;
    }

    void layout(HDC dc);
    void paintText(HDC dc);

    PatchWindowBase base;
    ProxyTheme* theme = nullptr;
    PatchScrollControl scroll;
    ProxyControlText text;
    BYTE layoutReady = 0;
    RECT textBounds{};
    int lastLine = 0;
    int firstVisibleLine = 0;
    int visibleLines = 0;
    MotdScrollTextLines lines;
    DWORD drawMode = 0;
    static const FrameworkWindowMethods methods;
};
static_assert(sizeof(MotdScrollText) == 0x114 && offsetof(MotdScrollText, theme) == 0x3c &&
              offsetof(MotdScrollText, scroll) == 0x40 && offsetof(MotdScrollText, text) == 0xe0 &&
              offsetof(MotdScrollText, layoutReady) == 0xe4 && offsetof(MotdScrollText, textBounds) == 0xe8 &&
              offsetof(MotdScrollText, lastLine) == 0xf8 && offsetof(MotdScrollText, firstVisibleLine) == 0xfc &&
              offsetof(MotdScrollText, visibleLines) == 0x100 &&
              offsetof(MotdScrollText, lines) == 0x104 && offsetof(MotdScrollText, drawMode) == 0x110);

void MotdScrollText::layout(HDC dc)
{
    GetClientRect(base.window.hwnd, &textBounds);
    RECT measured = textBounds;
    const UINT format = drawMode | DT_WORDBREAK | DT_CALCRECT;
    DrawTextA(dc, text.text, -1, &measured, format);
    if (measured.left == textBounds.left && measured.top == textBounds.top &&
        measured.right <= textBounds.right && measured.bottom <= textBounds.bottom) {
        show_dialog_item(&scroll.base.window, SW_HIDE);
    } else {
        textBounds.right -= GetSystemMetrics(SM_CXVSCROLL) + 3;
        TEXTMETRICA metrics{};
        GetTextMetricsA(dc, &metrics);
        const LONG width = textBounds.right - textBounds.left;
        const LONG height = metrics.tmHeight;
        auto* remaining = text.text;
        int length = cstring_header(remaining).length;
        do {
            int split = 2;
            for (; split < length; ++split) {
                RECT line{0, 0, width, height};
                DrawTextA(dc, remaining, split, &line, format);
                if (line.right - line.left > width || line.bottom - line.top > height) {
                    --split;
                    break;
                }
            }
            // The two-byte probe can outlive a one-byte remainder.
            split = (std::min)(split, length);
            int boundary = split;
            while (boundary > 0 && boundary < length) {
                const char byte = remaining[boundary];
                if (byte == ' ' || byte == '\t' || byte == '\r' || byte == '\n') break;
                --boundary;
            }
            if (boundary) split = boundary;
            if (split < length) {
                const char byte = remaining[split];
                // The native skip compares literal 'r', not carriage return.
                if (byte == ' ' || byte == '\t' || byte == '\n' || byte == 'r') ++split;
            }
            lines.append(remaining, split);
            remaining += split;
            length -= split;
        } while (*remaining);

        visibleLines = (textBounds.bottom - textBounds.top) / height;
        lastLine = (std::max)(0, static_cast<int>(lines.count) - visibleLines);
        range_patch_scroll_100057d0(scroll, lastLine);
        show_dialog_item(&scroll.base.window, SW_SHOW);
    }
    layoutReady = 1;
}

void MotdScrollText::paintText(HDC dc)
{
    const UINT format = drawMode | DT_WORDBREAK;
    if (!IsWindowVisible(scroll.base.window.hwnd)) {
        DrawTextA(dc, text.text, -1, &textBounds, format);
        return;
    }

    const auto needsBreak = [](const MotdScrollTextLine& line) {
        return line.text[0] != '\n' || line.text[1] != '\0';
    };
    auto* first = lines.head->next;
    for (int i = 0; i < firstVisibleLine && first != lines.head; ++i) first = first->next;
    auto* end = first;
    int length = 0;
    for (int i = 0; i < visibleLines && end != lines.head; ++i, end = end->next)
        length += cstring_header(end->text).length + needsBreak(*end);

    ProxyControlText display;
    if (length) {
        allocate_cstring_1005bb79(display.text, length);
        auto* output = display.text;
        for (auto* line = first; line != end; line = line->next) {
            const int count = cstring_header(line->text).length;
            std::memcpy(output, line->text, count);
            output += count;
            if (needsBreak(*line)) *output++ = '\n';
        }
    }
    DrawTextA(dc, display.text, -1, &textBounds, format);
}

void __fastcall paint_scroll_text_10015f90(void* object)
{
    auto& control = *static_cast<MotdScrollText*>(object);
    if (!control.theme) return;
    auto& window = control.base.window;
    FrameworkPaintContext paint(window);
    auto& dc = paint.base.dc;
    const auto parent = window_from_handle_10058db2(GetParent(window.hwnd))->hwnd;
    const auto font = reinterpret_cast<HFONT>(SendMessageA(parent, WM_GETFONT, 0, 0));
    auto* const previous = select_dc_object_1005d5cd(&dc, nullptr, gdi_object_from_handle_1005dae1(font));
    set_dc_text_color_1005d670(&dc, nullptr, control.theme->dialogText);
    set_dc_background_color_1005d613(&dc, nullptr, control.theme->dialogBackground);
    set_dc_value<int, SetBkMode, 0>(&dc, TRANSPARENT);
    if (!control.layoutReady) control.layout(dc.output);
    control.paintText(dc.output);
    select_dc_object_1005d5cd(&dc, nullptr, previous);
}

void __fastcall scroll_text_scroll_10016470(void* object, void*, UINT code, UINT position, FrameworkWindow*)
{
    auto& control = *static_cast<MotdScrollText*>(object);
    const int current = control.scroll.fields44[2];
    int next;
    switch (code) {
    case SB_LINEUP: next = current - 1; break;
    case SB_LINEDOWN: next = current + 1; break;
    case SB_PAGEUP: next = current - control.visibleLines + 1; break;
    case SB_PAGEDOWN: next = current + control.visibleLines - 1; break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK: next = static_cast<int>(position); break;
    case SB_TOP: next = 0; break;
    case SB_BOTTOM: next = control.scroll.fields44[1]; break;
    default: return;
    }
    control.scrollTo(next);
}

constexpr WindowMessageMapEntry scroll_text_entries_10069888[]{
    {WM_PAINT, 0, 0, 0, 0xc, paint_scroll_text_10015f90},
    {WM_VSCROLL, 0, 0, 0, 0x1d, scroll_text_scroll_10016470},
    {}
};

const void* __fastcall scroll_text_message_map_10015f80(void*) { return &scroll_text_map_10069880; }
const FrameworkWindowMethods MotdScrollText::methods = [] {
    auto methods = window_methods_1006b868; // 100698D4 inherits CWnd runtime class.
    methods.destroy = delete_proxy_object<MotdScrollText>;
    methods.messageMap = scroll_text_message_map_10015f80;
    return methods;
}();

extern const FrameworkDialogMethods motd_progress_methods_1006854c;
extern const FrameworkDialogMethods motd_timeout_methods_100691b4;
extern const FrameworkDialogMethods motd_body_methods_100692f4;

void log_motd_100073f0(const UpdaterState& state, const char* format, ...);

} // namespace

const FrameworkMessageMap scroll_text_map_10069880{&window_map_1006b4b8, scroll_text_entries_10069888};

// Member order follows the constructor/destructor unwind maps (1006FA80/1006FAC8,
// 10071118/100710C0, 10071310/10071368). Only CMotdDlg resets its derived table.
struct MotdProgressDialog {
    MotdProgressDialog() { dialog.window.methods = &motd_progress_methods_1006854c.window; }

    FrameworkDialog dialog;
    volatile BYTE* abort = nullptr;
    volatile BYTE* skip = nullptr;
    ProxyControlText title;
    ProxyTheme theme;
    ThemedProxyButton cancel, continueWithoutMotd;
    ProxyStatic status;
};
static_assert(sizeof(MotdProgressDialog) == 0x268 && offsetof(MotdProgressDialog, dialog) == 0 &&
              offsetof(MotdProgressDialog, abort) == 0x5c &&
              offsetof(MotdProgressDialog, skip) == 0x60 && offsetof(MotdProgressDialog, title) == 0x64 &&
              offsetof(MotdProgressDialog, theme) == 0x68 && offsetof(MotdProgressDialog, cancel) == 0x1ac &&
              offsetof(MotdProgressDialog, continueWithoutMotd) == 0x1ec && offsetof(MotdProgressDialog, status) == 0x22c);

struct MotdTimeoutDialog {
    MotdTimeoutDialog(char* const* text, char* const* caption, unsigned type)
    {
        dialog.window.methods = &motd_timeout_methods_100691b4.window;
        assign_motd_cstring_1005be01(title.text, *caption);
        mode = type;
        message.setText(text);
    }

    FrameworkDialog dialog;
    ProxyControlText title;
    unsigned mode;
    ProxyTheme theme;
    MotdScrollText message;
    ThemedProxyButton yes, ok, no, cancel;
};
static_assert(sizeof(MotdTimeoutDialog) == 0x3bc && offsetof(MotdTimeoutDialog, dialog) == 0 &&
              offsetof(MotdTimeoutDialog, title) == 0x5c &&
              offsetof(MotdTimeoutDialog, mode) == 0x60 && offsetof(MotdTimeoutDialog, theme) == 0x64 &&
              offsetof(MotdTimeoutDialog, message) == 0x1a8 && offsetof(MotdTimeoutDialog, yes) == 0x2bc &&
              offsetof(MotdTimeoutDialog, ok) == 0x2fc && offsetof(MotdTimeoutDialog, no) == 0x33c &&
              offsetof(MotdTimeoutDialog, cancel) == 0x37c);

struct MotdBodyDialog {
    MotdBodyDialog(void* context, const char* text)
    {
        dialog.window.methods = &motd_body_methods_100692f4.window;
        titleContext = context;
        ProxyControlText value;
        construct_motd_cstring_1005bd36(value.text, text);
        message.setText(&value.text);
    }
    ~MotdBodyDialog() noexcept(false) { dialog.window.methods = &motd_body_methods_100692f4.window; }

    FrameworkDialog dialog;
    void* titleContext;
    ProxyTheme theme;
    ProxyBackground background;
    MotdScrollText message;
    ThemedProxyButton ok, cancel;
};
static_assert(sizeof(MotdBodyDialog) == 0x344 && offsetof(MotdBodyDialog, dialog) == 0 &&
              offsetof(MotdBodyDialog, titleContext) == 0x5c &&
              offsetof(MotdBodyDialog, theme) == 0x60 && offsetof(MotdBodyDialog, background) == 0x1a4 &&
              offsetof(MotdBodyDialog, message) == 0x1b0 && offsetof(MotdBodyDialog, ok) == 0x2c4 &&
              offsetof(MotdBodyDialog, cancel) == 0x304);

MotdProgressDialog* __fastcall construct_motd_progress_10001000(MotdProgressDialog* object)
{
    return ::new (object) MotdProgressDialog;
}

void __fastcall destroy_motd_progress_100010c0(MotdProgressDialog* object)
{
    object->~MotdProgressDialog();
}

MotdTimeoutDialog* __fastcall construct_motd_timeout_1000eff0(
    MotdTimeoutDialog* object, void*, char* const* text, char* const* title, unsigned mode)
{
    return ::new (object) MotdTimeoutDialog(text, title, mode);
}

void __fastcall destroy_motd_timeout_1000ef20(MotdTimeoutDialog* object)
{
    object->~MotdTimeoutDialog();
}

MotdBodyDialog* __fastcall construct_motd_body_1000fe70(
    MotdBodyDialog* object, void*, void* context, const char* body)
{
    return ::new (object) MotdBodyDialog(context, body);
}

void __fastcall destroy_motd_body_1000ff60(MotdBodyDialog* object)
{
    object->~MotdBodyDialog();
}

namespace {

template<class Dialog>
HBRUSH __fastcall motd_control_color(void* object, void*, void* dc, FrameworkWindow* child, UINT kind)
{
    const auto brush = dialog_control_color_100588a1(object, nullptr, dc, child, kind);
    return themed_control_color_10008b60(static_cast<Dialog*>(object)->theme, dc, kind, brush);
}

template<class Dialog>
BOOL __fastcall motd_pre_translate(void* object, void*, MSG* message)
{
    auto& dialog = *static_cast<Dialog*>(object);
    if (dialog.message.preTranslate(*message)) return TRUE;
    return dialog_pre_translate_10058021(object, nullptr, message);
}

void __fastcall exchange_motd_progress_100011e0(void* object, void*, void* exchange)
{
    auto& dialog = *static_cast<MotdProgressDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, IDCANCEL, &dialog.cancel.window);
    exchange_control_1005dda1(data, IDOK, &dialog.continueWithoutMotd.window);
    exchange_control_1005dda1(data, 0x283f, &dialog.status.window);
}

BOOL __fastcall initialize_motd_progress_10001230(void* object)
{
    auto& dialog = *static_cast<MotdProgressDialog*>(object);
    initialize_dialog_1005879f(object);
    set_window_text_1005b472(dialog.dialog.window, dialog.title.text);
    {
        ProxyControlText caption;
        load_updater_string_10002790(&updaterState(), nullptr, &caption.text, 0xb54);
        set_dialog_item_text_1005b3dc(dialog.dialog.window, IDCANCEL, caption.text);
    }
    load_proxy_theme_10007cb0(&dialog.theme, nullptr, 0xc1c, 0xbb8);
    set_button_theme_1000c130(dialog.cancel, &dialog.theme);
    set_button_theme_1000c130(dialog.continueWithoutMotd, &dialog.theme);
    return TRUE;
}

// 100012E0 (Cancel) and 10001310 (OK) signal the polling loop; neither ends the dialog.
template<volatile BYTE* MotdProgressDialog::*Flag>
void __fastcall signal_motd_progress(void* object)
{
    auto& dialog = *static_cast<MotdProgressDialog*>(object);
    if (auto* const flag = dialog.*Flag) *flag = 1;
    enable_proxy_control_1005b52a(dialog.cancel.window, FALSE);
    enable_proxy_control_1005b52a(dialog.continueWithoutMotd.window, FALSE);
}

constexpr WindowMessageMapEntry motd_progress_entries_10068518[]{
    {0x19, 0, 0, 0, 4, motd_control_color<MotdProgressDialog>}, // 10001340
    {}
};
const FrameworkMessageMap motd_progress_map_10068510{&dialog_message_map_1006b288, motd_progress_entries_10068518};
const void* __fastcall motd_progress_message_map_10001220(void*) { return &motd_progress_map_10068510; }

void __fastcall exchange_motd_timeout_1000f100(void* object, void*, void* exchange)
{
    auto& dialog = *static_cast<MotdTimeoutDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, IDYES, &dialog.yes.window);
    exchange_control_1005dda1(data, IDOK, &dialog.ok.window);
    exchange_control_1005dda1(data, IDNO, &dialog.no.window);
    exchange_control_1005dda1(data, IDCANCEL, &dialog.cancel.window);
}

void center_motd_button_pair(MotdTimeoutDialog& dialog, FrameworkWindow& first, FrameworkWindow& second)
{
    RECT yes, no;
    GetWindowRect(dialog.yes.window.hwnd, &yes);
    GetWindowRect(dialog.no.window.hwnd, &no);
    const int offset = (no.left - yes.left) / 2;
    map_motd_rect(dialog.dialog.window, yes, ScreenToClient);
    map_motd_rect(dialog.dialog.window, no, ScreenToClient);
    constexpr auto flags = SWP_NOSIZE | SWP_NOZORDER;
    set_window_position_1005b499(first, nullptr, yes.left + offset, yes.top, 0, 0, flags);
    set_window_position_1005b499(second, nullptr, no.left + offset, no.top, 0, 0, flags);
}

BOOL __fastcall initialize_motd_timeout_1000f160(void* object)
{
    auto& dialog = *static_cast<MotdTimeoutDialog*>(object);
    initialize_dialog_1005879f(object);
    set_window_text_1005b472(dialog.dialog.window, dialog.title.text);
    auto& state = updaterState();
    const auto setCaption = [&](FrameworkWindow& window, UINT id) {
        ProxyControlText caption;
        load_updater_string_10002790(&state, nullptr, &caption.text, id);
        set_window_text_1005b472(window, caption.text);
    };
    setCaption(dialog.yes.window, 0x44c);
    setCaption(dialog.no.window, 0x44d);
    setCaption(dialog.ok.window, 0x44e);
    setCaption(dialog.cancel.window, 0x44f);
    load_proxy_theme_10007cb0(&dialog.theme, nullptr, 0xaf0, 0xa8c);
    dialog.message.create(dialog.theme, dialog.dialog.window, 0x2853, 1);
    set_button_theme_1000c130(dialog.cancel, &dialog.theme);
    set_button_theme_1000c130(dialog.ok, &dialog.theme);
    set_button_theme_1000c130(dialog.yes, &dialog.theme);
    set_button_theme_1000c130(dialog.no, &dialog.theme);

    switch (dialog.mode) {
    case 0:
        show_dialog_item(&dialog.yes.window, SW_HIDE);
        show_dialog_item(&dialog.no.window, SW_HIDE);
        show_dialog_item(&dialog.cancel.window, SW_HIDE);
        break;
    case 1:
        show_dialog_item(&dialog.yes.window, SW_HIDE);
        show_dialog_item(&dialog.no.window, SW_HIDE);
        center_motd_button_pair(dialog, dialog.ok.window, dialog.cancel.window);
        break;
    case 3:
        show_dialog_item(&dialog.ok.window, SW_HIDE);
        break;
    case 4:
        show_dialog_item(&dialog.ok.window, SW_HIDE);
        show_dialog_item(&dialog.cancel.window, SW_HIDE);
        center_motd_button_pair(dialog, dialog.yes.window, dialog.no.window);
        break;
    default: {
        char message[] = "Error - Message Box Type not supported - Please contact the SierraUp dev team";
        MessageBoxA(dialog.dialog.window.hwnd, message, "Error", MB_OK);
        log_motd_100073f0(state, "%s\n", message);
        reinterpret_cast<const FrameworkDialogMethods*>(dialog.dialog.window.methods)->onCancel(object);
        break;
    }
    }
    return TRUE;
}

void __fastcall accept_motd_yes_1000f500(void* object)
{
    end_dialog_10058679(static_cast<MotdTimeoutDialog*>(object)->dialog.window, IDYES);
}

void __fastcall accept_motd_no_1000f510(void* object)
{
    end_dialog_10058679(static_cast<MotdTimeoutDialog*>(object)->dialog.window, IDNO);
}

constexpr WindowMessageMapEntry motd_timeout_entries_10069150[]{
    {WM_COMMAND, BN_CLICKED, IDYES, IDYES, 0xc, accept_motd_yes_1000f500},
    {WM_COMMAND, BN_CLICKED, IDNO, IDNO, 0xc, accept_motd_no_1000f510},
    {0x19, 0, 0, 0, 4, motd_control_color<MotdTimeoutDialog>}, // Shared native handler 10015900.
    {}
};
const FrameworkMessageMap motd_timeout_map_10069148{&dialog_message_map_1006b288, motd_timeout_entries_10069150};
const void* __fastcall motd_timeout_message_map_1000f150(void*) { return &motd_timeout_map_10069148; }

void __fastcall exchange_motd_body_10010030(void* object, void*, void* exchange)
{
    auto& dialog = *static_cast<MotdBodyDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, IDOK, &dialog.ok.window);
    exchange_control_1005dda1(data, IDCANCEL, &dialog.cancel.window);
}

BOOL __fastcall initialize_motd_body_10010070(void* object)
{
    auto& dialog = *static_cast<MotdBodyDialog*>(object);
    auto& window = dialog.dialog.window;
    initialize_dialog_1005879f(object);
    auto& state = updaterState();
    {
        ProxyControlText title;
        load_updater_string_10002790(&state, nullptr, &title.text, dialog.titleContext ? 0xed8 : 0xed9);
        set_window_text_1005b472(window, title.text);
    }
    const auto setCaption = [&](int button, UINT id) {
        ProxyControlText caption;
        load_updater_string_10002790(&state, nullptr, &caption.text, id);
        set_dialog_item_text_1005b3dc(window, button, caption.text);
    };
    setCaption(IDOK, 0x44e);
    setCaption(IDCANCEL, 0xb54);
    load_proxy_theme_10007cb0(&dialog.theme, nullptr, 0xfa0, 0xf3c);
    dialog.background.theme = &dialog.theme;
    dialog.background.window = GetDlgItem(window.hwnd, 0x283d);
    ShowWindow(dialog.background.window, SW_HIDE); // 10004FB0
    set_button_theme_1000c130(dialog.ok, &dialog.theme);
    set_button_theme_1000c130(dialog.cancel, &dialog.theme);
    dialog.message.create(dialog.theme, window, 0x2853, 0);
    return TRUE;
}

void __fastcall paint_motd_body_100101e0(void* object)
{
    auto& dialog = *static_cast<MotdBodyDialog*>(object);
    FrameworkPaintContext paint(dialog.dialog.window);
    dialog.background.paint_10006f40(&paint.base.dc);
}

constexpr WindowMessageMapEntry motd_body_entries_10069290[]{
    {WM_PAINT, 0, 0, 0, 0xc, paint_motd_body_100101e0},
    {WM_VSCROLL, 0, 0, 0, 0x1d, window_scroll_1005a8ce},
    {0x19, 0, 0, 0, 4, motd_control_color<MotdBodyDialog>}, // Shared native handler 1000D4B0.
    {}
};
const FrameworkMessageMap motd_body_map_10069288{&dialog_message_map_1006b288, motd_body_entries_10069290};
const void* __fastcall motd_body_message_map_10010060(void*) { return &motd_body_map_10069288; }

// The derived tables all keep CDialog's MFC runtime class (1005E3CB).
constexpr FrameworkDialogMethods motd_progress_methods_1006854c = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<MotdProgressDialog>; // 100010A0
    methods.window.messageMap = motd_progress_message_map_10001220;
    methods.window.doDataExchange = exchange_motd_progress_100011e0;
    methods.onInit = initialize_motd_progress_10001230;
    methods.onOK = signal_motd_progress<&MotdProgressDialog::skip>;
    methods.onCancel = signal_motd_progress<&MotdProgressDialog::abort>;
    return methods;
}();

constexpr FrameworkDialogMethods motd_timeout_methods_100691b4 = [] {
    // 1000F4F0 and 1000F520 are direct tail jumps to the inherited handlers.
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<MotdTimeoutDialog>; // 1000EFD0
    methods.window.messageMap = motd_timeout_message_map_1000f150;
    methods.window.doDataExchange = exchange_motd_timeout_1000f100;
    methods.window.preTranslate = motd_pre_translate<MotdTimeoutDialog>; // 1000F530
    methods.onInit = initialize_motd_timeout_1000f160;
    return methods;
}();

constexpr FrameworkDialogMethods motd_body_methods_100692f4 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<MotdBodyDialog>; // 1000FF40
    methods.window.messageMap = motd_body_message_map_10010060;
    methods.window.doDataExchange = exchange_motd_body_10010030;
    methods.window.preTranslate = motd_pre_translate<MotdBodyDialog>; // 10010240
    methods.onInit = initialize_motd_body_10010070;
    return methods;
}();

} // namespace

struct PatchCheckNode {
    PatchCheckNode* next;
    PatchCheckNode* previous;
    alignas(void*) std::byte entry[0x50];
};
static_assert(sizeof(PatchCheckNode) == 0x58 && offsetof(PatchCheckNode, entry) == 8);

struct PatchCheck {
    MotdObject* versionOperation;
    UpdaterState* state;
    BYTE stateAddressLowByte;
    PatchCheckNode* patches;
    unsigned patchCount;
    volatile BYTE cancel, versionRunning, patchRunning;
    BYTE reservedFlag;
    volatile int versionStatus, patchStatus;
    int selectionStatus;
};
static_assert(sizeof(PatchCheck) == 0x24 && offsetof(PatchCheck, state) == 4 &&
              offsetof(PatchCheck, patches) == 0xc && offsetof(PatchCheck, patchCount) == 0x10 &&
              offsetof(PatchCheck, cancel) == 0x14 && offsetof(PatchCheck, versionStatus) == 0x18 &&
              offsetof(PatchCheck, patchStatus) == 0x1c && offsetof(PatchCheck, selectionStatus) == 0x20);

using PatchCheckThread = unsigned (__stdcall*)(void*);
std::uintptr_t __cdecl crt_begin_thread_ex_1004a25e(
    void*, unsigned, PatchCheckThread, void*, unsigned, unsigned*);
int __fastcall check_patch_version_100116c0(PatchCheck*);
int __fastcall find_patch_candidates_10011ac0(PatchCheck*);

struct PatchVersionOperation;
struct PatchListOperation;

struct TransportNativeSocketAddress {
    BYTE keepHostName;
    SierraCountedString host;
    sockaddr_in address;
    BYTE valid;
};
static_assert(sizeof(TransportNativeSocketAddress) == 0x28);
TransportNativeSocketAddress* __fastcall construct_native_socket_address_1001e9d0(
    TransportNativeSocketAddress*, void*, const SierraCountedString*, USHORT);
std::int32_t __cdecl crt_decimal_100494e0(const char*);

// ECX is the native receiver. EDX is not consumed by these member-call bridges.
PatchVersionOperation* __fastcall construct_patch_version_10029510(
    void*, void*, DirectoryServerContext*, const CountedStartupText*);
PatchListOperation* __fastcall construct_patch_list_10024ec0(void*, void*, PatchVersionOperation*);

namespace {
extern const FrameworkDialogMethods download_source_methods_10069a74;
}

struct DownloadSourceDialog {
    // 10016640..10016765. EH map 10071F18 unwinds only completed members.
    explicit DownloadSourceDialog(UpdaterState& updater) : state(&updater)
    {
        dialog.window.methods = &download_source_methods_10069a74.window;
    }

    // 10016790..100168B1. EH map 10071F98 uses reverse member order.
    ~DownloadSourceDialog() noexcept(false)
    {
        dialog.window.methods = &download_source_methods_10069a74.window;
        if (image) DeleteObject(image);
        image = nullptr;
        state->activeValidationPatch = nullptr; // 100167D8
        selected = nullptr;
        state = nullptr;
    }

    FrameworkDialog dialog;
    UpdaterState* state;
    HBITMAP image = nullptr;
    ValidationPatch* selected = nullptr;
    ProxyTheme theme;
    ProxyBackground background;
    ProxyControlText existingFile;
    PatchListControl patchList;
    ThemedProxyButton help;
    ProxyStatic imageControl;
    PatchListBox templateList;
    ThemedProxyButton cancel, next, proxy, browse;
    ProxyStatic description;
};
static_assert(sizeof(DownloadSourceDialog) == 0x4e8 &&
              offsetof(DownloadSourceDialog, dialog) == 0 &&
              offsetof(DownloadSourceDialog, state) == 0x5c &&
              offsetof(DownloadSourceDialog, image) == 0x60 &&
              offsetof(DownloadSourceDialog, selected) == 0x64 &&
              offsetof(DownloadSourceDialog, theme) == 0x68 &&
              offsetof(DownloadSourceDialog, background) == 0x1ac &&
              offsetof(DownloadSourceDialog, existingFile) == 0x1b8 &&
              offsetof(DownloadSourceDialog, patchList) == 0x1bc &&
              offsetof(DownloadSourceDialog, patchList) + offsetof(PatchListControl, list) +
                  offsetof(FrameworkWindow, hwnd) == 0x214 &&
              offsetof(DownloadSourceDialog, help) == 0x2f4 &&
              offsetof(DownloadSourceDialog, imageControl) == 0x334 &&
              offsetof(DownloadSourceDialog, templateList) == 0x370 &&
              offsetof(DownloadSourceDialog, cancel) == 0x3ac &&
              offsetof(DownloadSourceDialog, next) == 0x3ec &&
              offsetof(DownloadSourceDialog, proxy) == 0x42c &&
              offsetof(DownloadSourceDialog, browse) == 0x46c &&
              offsetof(DownloadSourceDialog, description) == 0x4ac);

// 100575C9 uses the original 76-byte OPENFILENAME, not the newer Win32 layout.
struct PatchFileDialog;
struct PatchFileMethods {
    FrameworkDialogMethods dialog;
    UINT (__fastcall* shareViolation)(void*, void*, const char*);
    BOOL (__fastcall* fileOK)(void*);
    void (__fastcall* controlSelection)(void*, void*, WPARAM, UINT, UINT);
    FrameworkWindowMethods::Hook initialized;
    FrameworkWindowMethods::Hook selectionChanged;
    FrameworkWindowMethods::Hook folderChanged;
    FrameworkWindowMethods::Hook typeChanged;
};
struct PatchFileDialog {
    PatchFileDialog(BOOL, const char*, const char*, DWORD, const char*, FrameworkWindow&);

    FrameworkDialog dialog;
    OPENFILENAME_NT4A file{};
    BOOL open;
    ProxyControlText filter;
    char title[64];
    char path[MAX_PATH];
    LPARAM legacyFileOK = 0;
};
static_assert(sizeof(PatchFileDialog) == 0x1f8 &&
              offsetof(PatchFileDialog, file) == 0x5c &&
              offsetof(PatchFileDialog, open) == 0xa8 &&
              offsetof(PatchFileDialog, filter) == 0xac &&
              offsetof(PatchFileDialog, title) == 0xb0 &&
              offsetof(PatchFileDialog, path) == 0xf0 &&
              offsetof(PatchFileDialog, legacyFileOK) == 0x1f4);
static_assert(sizeof(PatchFileMethods) == 0xec);

const FrameworkMapRuntimeClass file_dialog_class_1006bf58{
    "CFileDialog", sizeof(PatchFileDialog), 0xffff, nullptr, &dialog_class_1006b268, nullptr
};

struct CommonDialogMessages {
    UINT setColor, help, colorOK, fileOK, shareViolation, selectionChanged;
};
CommonDialogMessages common_dialog_messages_10083300;

void send_file_dialog_help(HWND hwnd)
{
    SendMessageA(hwnd, WM_COMMAND, 0xe146, 0);
}

// 10058749 asks the active command target, then the app, about context help.
BOOL file_dialog_has_help_10058749()
{
    auto* const app = framework_module_1005f6c0()->app;
    if (!app) return FALSE;
    using Route = decltype(&route_command_1005b71a);
    void* found[2];
    if (auto* const active = active_framework_window_10048907()) {
        if (framework_method<Route>(active, 0xc)(active, nullptr, 0xe146, 0, nullptr, found)) return TRUE;
    }
    return framework_method<Route>(app, 0xc)(app, nullptr, 0xe146, 0, nullptr, found);
}

// 10057ABD, the file dialog path of the shared common-dialog hook.
UINT_PTR CALLBACK file_dialog_hook_10057abd(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (!hwnd) return FALSE;
    auto* const thread = framework_thread_1005f489();
    if (auto* const pending = load_framework_field<FrameworkWindow*>(thread, 0x18)) {
        subclass_window_1005b31b(pending, hwnd);
        store_framework_field(thread, 0x18, static_cast<FrameworkWindow*>(nullptr));
    }
    auto& ids = common_dialog_messages_10083300;
    if (message == WM_INITDIALOG) {
        ids.selectionChanged = RegisterWindowMessageA("commdlg_LBSelChangedNotify");
        ids.shareViolation = RegisterWindowMessageA("commdlg_ShareViolation");
        ids.fileOK = RegisterWindowMessageA("commdlg_FileNameOK");
        ids.colorOK = RegisterWindowMessageA("commdlg_ColorOK");
        ids.help = RegisterWindowMessageA("commdlg_help");
        ids.setColor = RegisterWindowMessageA("commdlg_SetRGBColor");
        return framework_dialog_proc_10057fe1(hwnd, message, wparam, lparam);
    }
    if (message == ids.help || (message == WM_COMMAND && LOWORD(wparam) == 0x40e)) {
        send_file_dialog_help(hwnd);
        return TRUE;
    }
    if (message < 0xc000) return FALSE;
    auto* const window = permanent_window_10058dd9(hwnd);
    const auto* const type = static_cast<const FrameworkMapRuntimeClass*>(window->methods->runtimeClass(window));
    if (type != &file_dialog_class_1006bf58) return FALSE;
    auto& picker = *reinterpret_cast<PatchFileDialog*>(window);
    const auto& methods = *reinterpret_cast<const PatchFileMethods*>(window->methods);
    if (picker.file.Flags & OFN_EXPLORER) return FALSE;
    if (message == ids.shareViolation)
        return methods.shareViolation(window, nullptr, reinterpret_cast<const char*>(lparam));
    if (message == ids.fileOK) {
        if (disable_ctl3d_subclass_100832e4) picker.legacyFileOK = lparam;
        const auto result = methods.fileOK(window);
        picker.legacyFileOK = 0;
        return result;
    }
    if (message == ids.selectionChanged)
        methods.controlSelection(window, nullptr, wparam, LOWORD(lparam), HIWORD(lparam));
    return FALSE;
}

BOOL __fastcall file_dialog_notify_1005793b(void* object, void*, WPARAM wparam, LPARAM lparam, LRESULT* result)
{
    if (window_notify_1005a1b0(object, nullptr, wparam, lparam, result)) return TRUE;
    const auto& picker = *static_cast<const PatchFileDialog*>(object);
    const auto& methods = *reinterpret_cast<const PatchFileMethods*>(picker.dialog.window.methods);
    const auto& event = *reinterpret_cast<const OFNOTIFYA*>(lparam);
    switch (event.hdr.code) {
        case CDN_INITDONE: methods.initialized(object); break;
        case CDN_SELCHANGE: methods.selectionChanged(object); break;
        case CDN_FOLDERCHANGE: methods.folderChanged(object); break;
        case CDN_SHAREVIOLATION: *result = methods.shareViolation(object, nullptr, event.pszFile); break;
        case CDN_HELP:
            if (!SendMessageA(picker.dialog.window.hwnd, WM_COMMAND, 0xe146, 0))
                SendMessageA(picker.dialog.window.hwnd, 0x365, 0, 0);
            break;
        case CDN_FILEOK: *result = methods.fileOK(object); break;
        case CDN_TYPECHANGE: methods.typeChanged(object); break;
        default: return FALSE;
    }
    return TRUE;
}

INT_PTR __fastcall file_dialog_modal_1005772b(void* object)
{
    auto& picker = *static_cast<PatchFileDialog*>(object);
    auto& file = picker.file;
    const auto start = lstrlenA(file.lpstrFile) + 1;
    std::memset(file.lpstrFile + start, 0, file.nMaxFile - start);
    const auto focus = GetFocus();
    file.hwndOwner = pre_dialog_modal_1005849d(picker.dialog);
    unhook_window_create_100592b0();
    const bool disabled = file.hwndOwner && IsWindowEnabled(file.hwndOwner);
    if (disabled) EnableWindow(file.hwndOwner, FALSE);
    auto* const thread = framework_thread_1005f489();
    if (file.Flags & OFN_EXPLORER)
        store_framework_field(thread, 0x18, &picker.dialog.window);
    else
        hook_window_create_10059264(&picker.dialog.window);
    auto* const options = reinterpret_cast<OPENFILENAMEA*>(&file);
    const auto result = picker.open ? GetOpenFileNameA(options) : GetSaveFileNameA(options);
    store_framework_field(thread, 0x18, static_cast<FrameworkWindow*>(nullptr));
    if (disabled) EnableWindow(file.hwndOwner, TRUE);
    if (IsWindow(focus)) SetFocus(focus);
    post_dialog_modal_100584d7(picker.dialog);
    return result ? result : IDCANCEL;
}

BOOL __fastcall file_dialog_help_10057c63(void* object, void*, HELPINFO*)
{
    return static_cast<BOOL>(default_window_message_10058d19(static_cast<FrameworkWindow*>(object)));
}

struct FileDialogHelpEntry {
    FrameworkMessageEntryFields fields;
    decltype(&file_dialog_help_10057c63) call;
};
constexpr FileDialogHelpEntry file_dialog_entries_1006c3e0[]{
    {{WM_HELP, 0, 0, 0, 0x2a}, file_dialog_help_10057c63}, {}
};
const FrameworkMessageMap file_dialog_map_1006c3d8{&dialog_message_map_1006b288, file_dialog_entries_1006c3e0};

constexpr PatchFileMethods file_dialog_methods_1006bf80 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.runtimeClass = proxy_runtime_class<file_dialog_class_1006bf58>;
    methods.window.destroy = delete_proxy_object<PatchFileDialog>;
    methods.window.messageMap = [](void*) -> const void* { return &file_dialog_map_1006c3d8; };
    methods.window.onNotify = file_dialog_notify_1005793b;
    methods.doModal = file_dialog_modal_1005772b;
    methods.onOK = [](void* object) {
        if (update_dialog_data_1005aa40(object, nullptr, TRUE))
            default_window_message_10058d19(static_cast<FrameworkWindow*>(object));
    };
    methods.onCancel = [](void* object) { default_window_message_10058d19(static_cast<FrameworkWindow*>(object)); };
    return PatchFileMethods{methods, [](void*, void*, const char*) -> UINT { return OFN_SHAREWARN; },
        [](void*) -> BOOL { return FALSE; }, [](void*, void*, WPARAM, UINT, UINT) {},
        [](void* object) {
            auto* const owner = window_from_handle_10058db2(GetParent(static_cast<FrameworkWindow*>(object)->hwnd));
            center_window_1005aaf8(owner, nullptr, nullptr);
        }, window_hook_100586c0, window_hook_100586c0, window_hook_100586c0};
}();

PatchFileDialog::PatchFileDialog(BOOL openFile, const char* extension, const char* name, DWORD flags,
                               const char* displayFilter, FrameworkWindow& owner)
    : open(openFile)
{
    dialog.parent = &owner;
    dialog.window.methods = &file_dialog_methods_1006bf80.dialog.window;
    dialog.helpId = open ? 0x7004 : 0x7005;
    title[0] = path[0] = '\0';
    file.lStructSize = sizeof file;
    file.lpstrFile = path;
    file.nMaxFile = sizeof path;
    file.lpstrFileTitle = title;
    file.nMaxFileTitle = sizeof title;
    file.lpstrDefExt = extension;
    file.Flags = flags | OFN_ENABLESIZING | OFN_ENABLEHOOK;
    if (!disable_ctl3d_subclass_100832e4 && file_dialog_has_help_10058749()) file.Flags |= OFN_SHOWHELP;
    if (disable_ctl3d_subclass_100832e4) {
        file.Flags |= OFN_EXPLORER;
        file.hInstance = load_framework_field<HINSTANCE>(framework_module_1005f6c0(), 0xc);
    }
    file.lpfnHook = file_dialog_hook_10057abd;
    if (name) lstrcpynA(path, name, sizeof path);
    if (displayFilter) {
        construct_framework_literal(filter.text, displayFilter);
        auto* next = prepare_cstring_buffer(filter.text, cstring_header(filter.text).length);
        while (auto* const separator = find_framework_path_byte<true>(next, '|')) {
            *separator = '\0';
            next = separator + 1;
        }
        file.lpstrFilter = filter.text;
    }
}

void file_dialog_path_10057806(PatchFileDialog& picker, ProxyControlText& path)
{
    if ((picker.file.Flags & OFN_EXPLORER) && picker.dialog.window.hwnd) {
        ProxyControlText query;
        const auto read = [&](UINT message) {
            auto* const parent = window_from_handle_10058db2(GetParent(picker.dialog.window.hwnd));
            auto* const buffer = prepare_cstring_buffer(query.text, MAX_PATH);
            if (SendMessageA(parent->hwnd, message, MAX_PATH, reinterpret_cast<LPARAM>(buffer)) < 0) return false;
            finish_cstring_buffer(query.text);
            return true;
        };
        if (read(CDM_GETSPEC) && cstring_header(query.text).length && read(CDM_GETFILEPATH)) {
            copy_version_text(path.text, query.text);
            return;
        }
    }
    construct_framework_literal(path.text, picker.file.lpstrFile);
}

// 10016A40..10016A87. The inner list, not the DDX template list, owns item data.
void __fastcall publish_download_source_selection_10016a40(DownloadSourceDialog* source)
{
    source->selected = nullptr;
    const auto index = SendMessageA(source->patchList.list.window.hwnd, LB_GETCURSEL, 0, 0);
    if (index != LB_ERR) {
        // This list stores patch pointers. Preserve all bits, including LB_ERR
        // from LB_GETITEMDATA; only LB_GETCURSEL has a stock error branch.
        source->selected = reinterpret_cast<ValidationPatch*>(
            SendMessageA(source->patchList.list.window.hwnd, LB_GETITEMDATA, index, 0));
    }
    source->state->activeValidationPatch = source->selected; // 10016A84
}

namespace {

void assign_framework_text(char*& text, const char* source);

void __fastcall accept_download_source_10016f70(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    assign_framework_text(source.existingFile.text, "");
    publish_download_source_selection_10016a40(&source);
    accept_dialog_10058804(&source.dialog);
}

// 10017110 opens the patch picker and restores the working directory on either result.
void __fastcall download_source_browse_10017110(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    ProxyControlText filter;
    load_updater_string_10002790(source.state, nullptr, &filter.text, 0x584);
    const auto& folder = source.state->patchFolder();
    constexpr char pattern[] = "*.exe";
    ProxyControlText initial;
    allocate_cstring_1005bb79(initial.text, static_cast<int>(folder.size() + sizeof pattern - 1));
    std::memcpy(initial.text, folder.data(), folder.size());
    std::memcpy(initial.text + folder.size(), pattern, sizeof pattern);

    PatchFileDialog picker(TRUE, pattern, initial.text, OFN_HIDEREADONLY, filter.text, source.dialog.window);
    char workingDirectory[MAX_PATH]{};
    GetCurrentDirectoryA(sizeof workingDirectory, workingDirectory);
    if (file_dialog_modal_1005772b(&picker) == IDOK) {
        publish_download_source_selection_10016a40(&source);
        {
            ProxyControlText path;
            file_dialog_path_10057806(picker, path);
            assign_motd_cstring_1005be01(source.existingFile.text, path.text);
        }
        accept_dialog_10058804(&source.dialog);
    }
    SetCurrentDirectoryA(workingDirectory);
}

// 10016EA0..10016F63. Custom system command 0x10 opens About modally.
void __fastcall download_source_system_command_10016ea0(void* object, void*, UINT command, LPARAM)
{
    auto& window = static_cast<DownloadSourceDialog*>(object)->dialog.window;
    if ((command & 0xfff0u) != 0x10u) {
        default_window_message_10058d19(&window);
        return;
    }
    AboutDialog about;
    setup_about_dialog_10001500(about, &window);
    do_dialog_modal_10058519(&about.dialog);
}

// 10016FA0..10017102. Ignore the modal result and keep this dialog as owner.
void __fastcall download_source_proxy_10016fa0(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    ProxyDialog proxy(*source.state);
    setup_proxy_dialog_10014fc0(proxy, &source.dialog.window);
    do_dialog_modal_10058519(&proxy.dialog);
}

void __fastcall exchange_download_source_10016a90(void* object, void*, void* exchange)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, 0x2848, &source.help.window);
    exchange_control_1005dda1(data, 0x283e, &source.imageControl.window);
    exchange_control_1005dda1(data, 0x283c, &source.templateList.window);
    exchange_control_1005dda1(data, IDOK, &source.next.window);
    exchange_control_1005dda1(data, IDCANCEL, &source.cancel.window);
    exchange_control_1005dda1(data, 0x2840, &source.proxy.window);
    exchange_control_1005dda1(data, 0x2858, &source.browse.window);
    exchange_control_1005dda1(data, 0x283f, &source.description.window);
}

// 100168C0..10016957. Copy the input before appending the mixed-site suffix.
void set_download_source_description_100168c0(DownloadSourceDialog& source, char* const* text)
{
    ProxyControlText description;
    copy_version_text(description.text, *text);
    if (source.state->mixedPatchSiteTypes) {
        ProxyControlText suffix;
        load_updater_string_10002790(source.state, nullptr, &suffix.text, 0x585);
        append_about_version(description, suffix);
    }
    set_window_text_1005b472(source.description.window, description.text);
}

// 10003EE0 replaces the template list with a frame and its two child windows.
void create_download_source_list_10003ee0(PatchListControl& list, ProxyTheme& theme,
                                         FrameworkWindow& parent, UINT id)
{
    list.theme = &theme;
    list.placeholderId = id;
    const auto placeholder = dialog_item_1005b384(parent, id)->hwnd;
    RECT bounds;
    GetWindowRect(placeholder, &bounds);
    map_motd_rect(parent, bounds, ScreenToClient);
    auto& window = list.base.window;
    if (create_child_window_100593d8(&window, nullptr, nullptr, "ColorListBox",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP, &bounds, &parent, 0, nullptr)) {
        const auto width = bounds.right - bounds.left;
        const RECT barBounds{width - GetSystemMetrics(SM_CXVSCROLL), 2,
                             width - 2, bounds.bottom - bounds.top - 2};
        list.scroll.field40 = 0;
        list.scroll.field3c = &theme;
        create_child_window_100593d8(&list.scroll.base.window, nullptr, nullptr, "ColorScrollBar",
            WS_CHILD | WS_VISIBLE, &barBounds, &window, 0, nullptr);
        show_dialog_item(&list.scroll.base.window, SW_SHOW);
        list.list.window.methods->create(&list.list.window, nullptr, "LISTBOX", nullptr, LBS_SORT,
            &bounds, &window, 0x29a, nullptr);
    }
    if (IsWindow(placeholder)) ShowWindow(placeholder, SW_HIDE);
}

// 10003DD0 invalidates the list interior and, for this theme, the parent first.
void redraw_download_source_list_10003dd0(PatchListControl& list)
{
    auto& window = list.base.window;
    if (!IsWindow(window.hwnd)) return;
    RECT bounds;
    GetClientRect(window.hwnd, &bounds);
    bounds.left += 2;
    bounds.top += 2;
    bounds.right -= 2;
    bounds.bottom -= 2;
    if (list.lastTopRow) bounds.right += 2 - GetSystemMetrics(SM_CXVSCROLL);
    if (list.theme->dialogBackground == list.theme->palette[69]) {
        RECT parentBounds = bounds;
        map_motd_rect(window, parentBounds, ClientToScreen);
        map_motd_rect(*window_from_handle_10058db2(GetParent(window.hwnd)), parentBounds, ScreenToClient);
        InvalidateRect(window_from_handle_10058db2(GetParent(window.hwnd))->hwnd, &parentBounds, TRUE);
    }
    InvalidateRect(window.hwnd, &bounds, FALSE);
}

// 10005560 also invalidates the two exposed strips beside the thumb for themed bars.
void redraw_patch_scroll_10005560(PatchScrollControl& scroll)
{
    const auto hwnd = scroll.base.window.hwnd;
    InvalidateRect(hwnd, nullptr, TRUE);
    {
        ProxyControlText styled;
        load_updater_string_10002790(&updaterState(), nullptr, &styled.text, 0x455);
        if (!cstring_header(styled.text).length) return;
    }
    const auto parent = [&]() { return window_from_handle_10058db2(GetParent(hwnd)); };
    const auto outer = [&]() { return window_from_handle_10058db2(GetParent(parent()->hwnd)); };
    RECT bounds;
    GetWindowRect(hwnd, &bounds);
    map_motd_rect(*parent(), bounds, ScreenToClient);
    const auto& colors = scroll.field3c->palette;
    if (colors[28] != colors[29]) ++bounds.left;
    if (colors[28] != colors[30]) --bounds.right;
    RECT top{bounds.left, bounds.top + scroll.top.bottom, bounds.right, bounds.top + scroll.thumb.top};
    RECT bottom{bounds.left, bounds.top + scroll.thumb.bottom, bounds.right, bounds.top + scroll.bottom.top};
    const auto& range = scroll.fields44;
    if (range[0] == range[1]) bottom.top = top.top;
    InvalidateRect(parent()->hwnd, &top, TRUE);
    InvalidateRect(parent()->hwnd, &bottom, TRUE);
    ProxyControlText title;
    get_control_text_10059760(parent(), nullptr, &title.text);
    if (std::strcmp(title.text, "ScrollText") && std::strcmp(title.text, "ColorListBox")) return;
    map_motd_rect(*parent(), top, ClientToScreen);
    map_motd_rect(*parent(), bottom, ClientToScreen);
    map_motd_rect(*outer(), top, ScreenToClient);
    map_motd_rect(*outer(), bottom, ScreenToClient);
    InvalidateRect(outer()->hwnd, &top, TRUE);
    InvalidateRect(outer()->hwnd, &bottom, TRUE);
}

// 10005850 updates the thumb unless the mouse is dragging it; redraw happens either way.
void position_patch_scroll_10005850(PatchScrollControl& scroll, unsigned position)
{
    auto& range = scroll.fields44;
    range[2] = position;
    const auto& client = scroll.client;
    const auto& top = scroll.top;
    const LONG travel = scroll.bottom.top - top.bottom - client.right + client.left - 1;
    const auto span = range[1] - range[0];
    // For an empty range, native x87 conversion yields a zero low dword.
    const auto offset = position && span ? static_cast<LONG>(
        static_cast<double>(travel) * position / span + 0.5) : 0;
    if (!scroll.flags50[1]) {
        const LONG start = top.bottom + offset;
        scroll.thumb = {client.left, start,
            range[0] != range[1] ? client.right : client.left,
            range[0] != range[1] ? start - client.left + client.right + 1 : start};
    }
    redraw_patch_scroll_10005560(scroll);
}

// 100057D0 records the range and initializes the arrow rectangles using the window width.
void range_patch_scroll_100057d0(PatchScrollControl& scroll, unsigned maximum)
{
    auto& range = scroll.fields44;
    range[0] = 0;
    range[1] = maximum;
    GetClientRect(scroll.base.window.hwnd, &scroll.client);
    const auto& bounds = scroll.client;
    const LONG width = bounds.right - bounds.left;
    scroll.top = {bounds.left, bounds.top, bounds.right, bounds.top + width + 1};
    scroll.bottom = {bounds.left, bounds.bottom - width - 1, bounds.right, bounds.bottom};
    position_patch_scroll_10005850(scroll, range[2]);
    redraw_patch_scroll_10005560(scroll);
}

// 10003BE0 reaches the dialog font through the framework device-context map.
void measure_download_source_list_10003be0(PatchListControl& list)
{
    const auto hwnd = list.base.window.hwnd;
    RECT bounds;
    GetClientRect(hwnd, &bounds);
    auto* const dc = dc_from_handle_1005d451(GetWindowDC(hwnd));
    const auto parent = window_from_handle_10058db2(GetParent(hwnd))->hwnd;
    const auto font = reinterpret_cast<HFONT>(SendMessageA(parent, WM_GETFONT, 0, 0));
    auto* const previous = dc->methods->selectObject(dc, nullptr, gdi_object_from_handle_1005dae1(font));
    TEXTMETRICA metrics{};
    GetTextMetricsA(dc->output, &metrics);
    list.lineHeight = metrics.tmHeight;
    dc->methods->selectObject(dc, nullptr, previous);
    list.visibleRows = (bounds.bottom - 5) / list.lineHeight;
    const int rowCount = SendMessageA(list.list.window.hwnd, LB_GETCOUNT, 0, 0);
    list.lastTopRow = rowCount - list.visibleRows;
    if (list.lastTopRow < 0) list.lastTopRow = 0;
    if (list.lastTopRow) {
        range_patch_scroll_100057d0(list.scroll, list.lastTopRow);
        show_dialog_item(&list.scroll.base.window, SW_SHOW);
    } else {
        show_dialog_item(&list.scroll.base.window, SW_HIDE);
    }
    ReleaseDC(hwnd, dc->output);
    list.layoutReady = 1;
}

void shift_download_source_list_10003d90(PatchListControl& list, int first)
{
    if (first < 0) first = 0;
    else if (first > list.lastTopRow) first = list.lastTopRow;
    if (list.topRow == first) return;
    list.topRow = first;
    position_patch_scroll_10005850(list.scroll, first);
    redraw_download_source_list_10003dd0(list);
}

void select_download_source_row_10003cf0(PatchListControl& list, int index)
{
    if (!list.layoutReady) measure_download_source_list_10003be0(list);
    if (list.topRow > index) shift_download_source_list_10003d90(list, index);
    if (list.visibleRows + list.topRow - 1 < index)
        shift_download_source_list_10003d90(list, index - list.visibleRows + 1);
    redraw_download_source_list_10003dd0(list);
    SendMessageA(list.list.window.hwnd, LB_SETCURSEL, index, 0);
}

// 10004A10 reads the current position from the embedded custom scrollbar.
void __fastcall patch_list_scroll_10004a10(void* object, void*, UINT code, UINT position, FrameworkWindow*)
{
    auto& list = *static_cast<PatchListControl*>(object);
    const int current = list.scroll.fields44[2];
    int next;
    switch (code) {
    case SB_LINEUP: next = current - 1; break;
    case SB_LINEDOWN: next = current + 1; break;
    case SB_PAGEUP: next = current - list.visibleRows + 1; break;
    case SB_PAGEDOWN: next = current + list.visibleRows - 1; break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK: next = static_cast<int>(position); break;
    case SB_TOP: next = 0; break;
    case SB_BOTTOM: next = list.scroll.fields44[1]; break;
    default: return;
    }
    shift_download_source_list_10003d90(list, next);
}

// 10003FF0 includes the right and bottom edges of the inset rectangle.
int patch_list_hit_10003ff0(const PatchListControl& list, POINT point)
{
    RECT bounds;
    GetClientRect(list.base.window.hwnd, &bounds);
    InflateRect(&bounds, -2, -2);
    if (list.lastTopRow) bounds.right += 2 - GetSystemMetrics(SM_CXVSCROLL);
    if (point.x < bounds.left || point.x > bounds.right ||
        point.y < bounds.top || point.y > bounds.bottom || !list.lineHeight) return LB_ERR;
    return list.topRow + (point.y - 2) / list.lineHeight;
}

void patch_list_click(PatchListControl& list, POINT point, UINT notification)
{
    auto& window = list.base.window;
    if (window.controlSite) {
        framework_method<FrameworkWindow* (__thiscall*)(void*)>(window.controlSite, 0xac)(window.controlSite);
    } else {
        window_from_handle_10058db2(SetFocus(window.hwnd)); // 1005B551
    }
    const int row = patch_list_hit_10003ff0(list, point);
    if (row == SendMessageA(list.list.window.hwnd, LB_GETCURSEL, 0, 0)) return;
    select_download_source_row_10003cf0(list, row);
    PostMessageA(GetParent(window.hwnd), WM_COMMAND, MAKEWPARAM(list.placeholderId, notification),
                 reinterpret_cast<LPARAM>(window.hwnd));
}

void __fastcall patch_list_double_click_10004ab0(void* object, void*, UINT, POINT point)
{
    patch_list_click(*static_cast<PatchListControl*>(object), point, LBN_DBLCLK);
}

void __fastcall patch_list_button_down_10004b20(void* object, void*, UINT, POINT point)
{
    patch_list_click(*static_cast<PatchListControl*>(object), point, LBN_SELCHANGE);
}

void __fastcall patch_list_key_10004b90(void* object, void*, UINT key, UINT, UINT)
{
    auto& list = *static_cast<PatchListControl*>(object);
    const auto hwnd = list.list.window.hwnd;
    const int selected = SendMessageA(hwnd, LB_GETCURSEL, 0, 0);
    const int count = SendMessageA(hwnd, LB_GETCOUNT, 0, 0);
    int next;
    switch (key) {
    case VK_UP:
    case VK_PRIOR:
        if (selected <= 0) return;
        next = key == VK_UP ? selected - 1 : (std::max)(0, selected - list.visibleRows + 1);
        if (list.topRow > next) shift_download_source_list_10003d90(list, next);
        break;
    case VK_DOWN:
    case VK_NEXT:
        if (SendMessageA(hwnd, LB_GETCURSEL, 0, 0) >= SendMessageA(hwnd, LB_GETCOUNT, 0, 0) - 1)
            return;
        next = key == VK_DOWN ? selected + 1 : (std::min)(count - 1, selected + list.visibleRows - 1);
        if (list.topRow + list.visibleRows - 1 < next)
            shift_download_source_list_10003d90(list, next - list.visibleRows + 1);
        break;
    default:
        default_window_message_10058d19(&list.base.window);
        return;
    }
    select_download_source_row_10003cf0(list, next);
}

UINT __fastcall patch_list_dialog_code_10004a00(void*, void*)
{
    return DLGC_WANTARROWS | DLGC_WANTCHARS;
}

void __fastcall patch_list_focus_10004cf0(void* object, void*, FrameworkWindow*)
{
    auto& list = *static_cast<PatchListControl*>(object);
    default_window_message_10058d19(&list.base.window);
    redraw_download_source_list_10003dd0(list);
}


void post_patch_scroll(PatchScrollControl& scroll, UINT code, UINT position = 0)
{
    const HWND hwnd = scroll.base.window.hwnd;
    PostMessageA(GetParent(hwnd), WM_VSCROLL, MAKEWPARAM(code, position), reinterpret_cast<LPARAM>(hwnd));
}

void repeat_patch_scroll_10006bb0(PatchScrollControl& scroll)
{
    const auto& flags = scroll.flags50;
    if (flags[2]) post_patch_scroll(scroll, SB_LINEUP);
    else if (flags[3]) post_patch_scroll(scroll, SB_LINEDOWN);
    else if (!flags[1] && flags[4]) post_patch_scroll(scroll, SB_PAGEUP);
    else if (!flags[1] && flags[5]) post_patch_scroll(scroll, SB_PAGEDOWN);
}

void __fastcall patch_scroll_down_10006c80(void* object, void*, UINT, POINT point)
{
    auto& scroll = *static_cast<PatchScrollControl*>(object);
    const HWND hwnd = scroll.base.window.hwnd;
    SetTimer(hwnd, 1, 30, nullptr);
    scroll.fields58[1] = GetTickCount();
    window_from_handle_10058db2(SetCapture(hwnd));
    auto& flags = scroll.flags50;
    flags[0] = 1;
    if (PtInRect(&scroll.top, point)) flags[2] = 1;
    else if (PtInRect(&scroll.bottom, point)) flags[3] = 1;
    else if (PtInRect(&scroll.thumb, point)) {
        flags[1] = 1;
        scroll.fields58[0] = point.y - scroll.thumb.top;
    } else if (PtInRect(&scroll.client, point)) {
        flags[point.y < scroll.thumb.top ? 4 : 5] = 1;
    }
    repeat_patch_scroll_10006bb0(scroll);
    redraw_patch_scroll_10005560(scroll);
}

void __fastcall patch_scroll_up_10006d40(void* object, void*, UINT, POINT)
{
    auto& scroll = *static_cast<PatchScrollControl*>(object);
    if (scroll.flags50[0]) {
        KillTimer(scroll.base.window.hwnd, 1);
        for (auto& flag : scroll.flags50) flag = 0;
        scroll.fields58[0] = scroll.fields58[1] = 0;
        ReleaseCapture();
    }
    redraw_patch_scroll_10005560(scroll);
}

void __fastcall patch_scroll_move_10006d90(void* object, void*, UINT, POINT point)
{
    auto& scroll = *static_cast<PatchScrollControl*>(object);
    if (!scroll.flags50[1]) return;
    const LONG height = scroll.client.right - scroll.client.left + 1;
    const LONG limit = scroll.bottom.top - height;
    const LONG start = (std::min)(limit, (std::max)(scroll.top.bottom, point.y - static_cast<LONG>(scroll.fields58[0])));
    scroll.thumb = {scroll.client.left, start, scroll.client.right, start + height};
    const LONG travel = limit - scroll.top.bottom;
    if (travel) {
        const auto next = static_cast<UINT>(
            static_cast<double>(start - scroll.top.bottom) * scroll.fields44[1] / travel + 0.5);
        if (next != scroll.fields44[2]) post_patch_scroll(scroll, SB_THUMBPOSITION, next);
    }
    redraw_patch_scroll_10005560(scroll);
}

void __fastcall patch_scroll_timer_10006e90(void* object, void*, UINT)
{
    auto& scroll = *static_cast<PatchScrollControl*>(object);
    if (GetTickCount() >= scroll.fields58[1] + 300) repeat_patch_scroll_10006bb0(scroll);
    default_window_message_10058d19(&scroll.base.window);
}

void patch_control_line(HDC dc, COLORREF color, LONG x1, LONG y1, LONG x2, LONG y2)
{
    SetDCPenColor(dc, color);
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
}

// 100040A0 and 10005930/10005DF0 share the eight edge coordinates.
void patch_control_edges(HDC dc, const RECT& r, const COLORREF* colors)
{
    const auto [l, t, right, b] = r;
    patch_control_line(dc, colors[4], l, b - 1, right, b - 1);
    patch_control_line(dc, colors[5], l + 1, b - 2, right - 1, b - 2);
    patch_control_line(dc, colors[6], right - 1, t, right - 1, b - 1);
    patch_control_line(dc, colors[7], right - 2, t + 1, right - 2, b - 2);
    patch_control_line(dc, colors[2], l, t, l, b - 1);
    patch_control_line(dc, colors[3], l + 1, t + 1, l + 1, b - 2);
    patch_control_line(dc, colors[0], l + 1, t, right - 1, t);
    patch_control_line(dc, colors[1], l + 2, t + 1, right - 2, t + 1);
}

void patch_control_fill(HDC dc, const RECT& bounds, COLORREF color)
{
    SetDCPenColor(dc, color);
    SetDCBrushColor(dc, color);
    Rectangle(dc, bounds.left, bounds.top, bounds.right, bounds.bottom);
}

// 100044C0 draws the label and the optional second tab-delimited column.
void paint_patch_list_row_100044c0(PatchListControl& list, HDC dc, RECT row, char* text, bool selected)
{
    const auto& theme = *list.theme;
    const auto background = theme.palette[selected ? 71 : 69];
    const auto foreground = theme.palette[selected ? 72 : 70];
    const auto focus = selected ? theme.inverseSelection : theme.palette[69];
    if (background != theme.dialogBackground) {
        patch_control_fill(dc, row, background);
        SetBkColor(dc, background);
    } else {
        SetBkMode(dc, TRANSPARENT);
    }
    SetTextColor(dc, foreground);
    auto* const tab = find_framework_path_byte<true>(text, '\t'); // 1005C14E -> 1004C355
    DrawTextA(dc, text, tab ? static_cast<int>(tab - text) : -1, &row, 0);
    if (tab && tab[1]) {
        row.left += list.labelWidth;
        DrawTextA(dc, tab + 1, -1, &row, 0);
    }
    if (background == focus || GetFocus() != list.base.window.hwnd) return;
    for (LONG x = row.left; x < row.right; x += 2) SetPixel(dc, x, row.top, focus);
    for (LONG x = row.left + !(list.lineHeight & 1); x < row.right; x += 2)
        SetPixel(dc, x, row.bottom - 1, focus);
    for (LONG y = row.top; y < row.bottom; y += 2) SetPixel(dc, row.left, y, focus);
    for (LONG y = row.top + !((row.right - row.left) & 1); y < row.bottom; y += 2)
        SetPixel(dc, row.right - 1, y, focus);
}

void __fastcall patch_list_paint_10004990(void* object)
{
    auto& list = *static_cast<PatchListControl*>(object);
    if (!list.theme) return;
    FrameworkPaintContext paint(list.base.window);
    const auto dc = paint.base.dc.output;
    SelectObject(dc, GetStockObject(DC_PEN));
    SelectObject(dc, GetStockObject(DC_BRUSH));
    RECT bounds;
    GetClientRect(list.base.window.hwnd, &bounds);
    patch_control_edges(dc, bounds, list.theme->palette + 61); // 100040A0
    if (!list.layoutReady) measure_download_source_list_10003be0(list);
    if (list.lastTopRow) bounds.right -= GetSystemMetrics(SM_CXVSCROLL);
    else bounds.right -= 2;
    const auto font = SendMessageA(GetParent(list.base.window.hwnd), WM_GETFONT, 0, 0);
    if (font) SelectObject(dc, reinterpret_cast<HFONT>(font));
    const auto hwnd = list.list.window.hwnd;
    const int count = SendMessageA(hwnd, LB_GETCOUNT, 0, 0);
    const int selected = SendMessageA(hwnd, LB_GETCURSEL, 0, 0);
    ProxyControlText overflow;
    for (int offset = 0, y = 2; offset <= list.visibleRows; ++offset, y += list.lineHeight) {
        const int index = list.topRow + offset;
        char buffer[1000];
        char* text = buffer;
        text[0] = '\0';
        if (index < count) {
            const auto length = SendMessageA(hwnd, LB_GETTEXTLEN, index, 0);
            if (length >= static_cast<int>(sizeof(buffer))) text = prepare_cstring_buffer(overflow.text, length);
            if (length > 0) SendMessageA(hwnd, LB_GETTEXT, index, reinterpret_cast<LPARAM>(text));
        }
        paint_patch_list_row_100044c0(list, dc,
            {2, y, bounds.right, (std::min)(bounds.bottom - 2, static_cast<LONG>(y + list.lineHeight))},
            text, selected == index);
    }
}

void paint_patch_scroll_button(HDC dc, const RECT& bounds, const COLORREF* colors)
{
    RECT fill = bounds;
    InflateRect(&fill, -2, -2);
    patch_control_fill(dc, fill, colors[8]);
    patch_control_edges(dc, bounds, colors);
}

// 100062C0/100063E0 and 10006500/10006620 draw the three pixel rows of each arrow.
void paint_patch_scroll_arrow(HDC dc, const RECT& bounds, const COLORREF* colors, bool up, bool pressed)
{
    paint_patch_scroll_button(dc, bounds, colors + (pressed ? 18 : 8));
    const LONG x = bounds.left + (bounds.right - bounds.left) / 2 - !pressed;
    const LONG y = bounds.top + (bounds.bottom - bounds.top) / 2 - (up ? 2 : 1) + pressed;
    const auto color = colors[pressed ? 27 : 17];
    for (LONG row = 0; row < 3; ++row) {
        const LONG halfWidth = up ? row : 2 - row;
        patch_control_line(dc, color, x - halfWidth, y + row, x + halfWidth + 1, y + row);
    }
}

void __fastcall patch_scroll_paint_10006740(void* object)
{
    auto& scroll = *static_cast<PatchScrollControl*>(object);
    FrameworkPaintContext paint(scroll.base.window);
    if (!scroll.field3c || IsRectEmpty(&scroll.client)) return;
    const auto dc = paint.base.dc.output;
    const auto* const colors = scroll.field3c->palette;
    SelectObject(dc, GetStockObject(DC_PEN));
    SelectObject(dc, GetStockObject(DC_BRUSH));
    ProxyControlText styled;
    load_updater_string_10002790(&updaterState(), nullptr, &styled.text, 0x455); // 100079A0
    const bool transparent = cstring_header(styled.text).length != 0;
    const auto left = scroll.client.left, right = scroll.client.right;
    if (!transparent) {
        patch_control_fill(dc, {left, scroll.top.bottom, right, scroll.thumb.top}, colors[28]);
        patch_control_fill(dc, {left, scroll.thumb.bottom, right, scroll.bottom.top}, colors[28]);
    }
    if (!transparent || colors[28] != colors[29])
        patch_control_line(dc, colors[29], left, scroll.top.bottom, left, scroll.bottom.top);
    if (!transparent || colors[28] != colors[30])
        patch_control_line(dc, colors[30], right - 1, scroll.top.bottom, right - 1, scroll.bottom.top);
    paint_patch_scroll_arrow(dc, scroll.top, colors, true, scroll.flags50[2] != 0);
    paint_patch_scroll_arrow(dc, scroll.bottom, colors, false, scroll.flags50[3] != 0);
    if (scroll.fields44[0] != scroll.fields44[1]) paint_patch_scroll_button(dc, scroll.thumb, colors + 8);
}

struct PatchControlMessageEntry {
    FrameworkMessageEntryFields fields;
    union Handler {
        constexpr Handler() : paint(nullptr) {}
        constexpr Handler(FrameworkWindowMethods::Hook value) : paint(value) {}
        constexpr Handler(decltype(&patch_list_scroll_10004a10) value) : scroll(value) {}
        constexpr Handler(decltype(&patch_list_button_down_10004b20) value) : mouse(value) {}
        constexpr Handler(decltype(&patch_list_key_10004b90) value) : key(value) {}
        constexpr Handler(decltype(&patch_list_dialog_code_10004a00) value) : dialogCode(value) {}
        constexpr Handler(decltype(&patch_list_focus_10004cf0) value) : focus(value) {}
        constexpr Handler(decltype(&patch_scroll_timer_10006e90) value) : timer(value) {}

        FrameworkWindowMethods::Hook paint;
        decltype(&patch_list_scroll_10004a10) scroll;
        decltype(&patch_list_button_down_10004b20) mouse;
        decltype(&patch_list_key_10004b90) key;
        decltype(&patch_list_dialog_code_10004a00) dialogCode;
        decltype(&patch_list_focus_10004cf0) focus;
        decltype(&patch_scroll_timer_10006e90) timer;
    } handler;
};
static_assert(offsetof(PatchControlMessageEntry, handler) == 0x14);
static_assert(sizeof(PatchControlMessageEntry) == frameworkMessageEntrySize);

constexpr PatchControlMessageEntry patch_list_entries_10068810[]{
    {{WM_PAINT, 0, 0, 0, 0x0c}, patch_list_paint_10004990},
    {{WM_VSCROLL, 0, 0, 0, 0x1d}, patch_list_scroll_10004a10},
    {{WM_LBUTTONDBLCLK, 0, 0, 0, 0x31}, patch_list_double_click_10004ab0},
    {{WM_LBUTTONDOWN, 0, 0, 0, 0x31}, patch_list_button_down_10004b20},
    {{WM_KEYDOWN, 0, 0, 0, 0x10}, patch_list_key_10004b90},
    {{WM_GETDLGCODE, 0, 0, 0, 0x23}, patch_list_dialog_code_10004a00},
    {{WM_KILLFOCUS, 0, 0, 0, 0x17}, patch_list_focus_10004cf0},
    {{WM_SETFOCUS, 0, 0, 0, 0x17}, patch_list_focus_10004cf0},
    {},
};
const FrameworkMessageMap patch_list_map_10068808{&window_map_1006b4b8, patch_list_entries_10068810};

constexpr PatchControlMessageEntry patch_scroll_entries_10068ae0[]{
    {{WM_PAINT, 0, 0, 0, 0x0c}, patch_scroll_paint_10006740},
    {{WM_LBUTTONDOWN, 0, 0, 0, 0x31}, patch_scroll_down_10006c80},
    {{WM_LBUTTONUP, 0, 0, 0, 0x31}, patch_scroll_up_10006d40},
    {{WM_MOUSEMOVE, 0, 0, 0, 0x31}, patch_scroll_move_10006d90},
    {{WM_TIMER, 0, 0, 0, 0x0d}, patch_scroll_timer_10006e90},
    {},
};
const FrameworkMessageMap patch_scroll_map_10068ad8{&window_map_1006b4b8, patch_scroll_entries_10068ae0};

// 1005C189 / 1004C481 use the DLL's private multibyte case table and locale.
void lower_download_host_1005c189(ProxyControlText& host)
{
    const auto length = cstring_header(host.text).length;
    auto* p = length ? prepare_cstring_buffer(host.text, length) : host.text;
    crt_lock_1004cefe(25);
    while (*p) {
        const auto byte = static_cast<BYTE>(*p);
        const auto type = crt_multibyte_type_10083940[byte + 1];
        if (type & 4) {
            char lower[2];
            const auto n = crt_map_string_10050767(crt_multibyte_locale_10083a44, LCMAP_LOWERCASE,
                                                  p, 2, lower, 2, crt_multibyte_page_10083824, 1);
            if (!n) break;
            *p = lower[0];
            if (n > 1) *++p = lower[1];
        } else if (type & 0x10) {
            *p = static_cast<char>(crt_multibyte_case_10083840[byte]);
        }
        ++p;
    }
    crt_unlock_1004cf5f(25);
}

void append_download_label_1005c063(ProxyControlText& label, const char* suffix)
{
    const auto length = lstrlenA(suffix);
    const auto previous = cstring_header(label.text).length;
    if (length) std::memcpy(prepare_cstring_buffer(label.text, previous + length) + previous,
                            suffix, length);
}

// 1004959A / 100495A7 use the same thread block as the private errno accessor.
int choose_download_source_row(int count)
{
    const auto seed = [] {
        return reinterpret_cast<std::uint32_t*>(reinterpret_cast<ULONG_PTR>(crt_errno_1004ccf7()) + 0xc);
    };
    const auto tick = GetTickCount();
    *seed() = tick;
    auto* const state = seed();
    *state = *state * 0x343fdu + 0x269ec3u;
    return static_cast<int>((*state >> 16) & 0x7fff) % count;
}

// 10002F00 computes the flag across the entire bank, then filters the displayed rows.
void populate_download_sources_10002f00(UpdaterState& state, PatchListControl& list)
{
    const auto send = [&](UINT message, WPARAM wparam = 0, LPARAM lparam = 0) {
        return SendMessageA(list.list.window.hwnd, message, wparam, lparam);
    };
    send(LB_RESETCONTENT);
    list.layoutReady = 0;
    redraw_download_source_list_10003dd0(list);
    char profile[MAX_PATH];
    state.readDefaultDownloadHost(profile);
    ProxyControlText defaultHost;
    construct_framework_literal(defaultHost.text, profile);
    lower_download_host_1005c189(defaultHost);
    const auto* const head = state.validationPatches.head();
    bool hosted = false, direct = false;
    for (auto* node = head->next; node != head; node = node->next) {
        if (const auto* patch = node->patch) {
            if (patch->visitHost) hosted = true;
            else direct = true;
        }
    }
    state.mixedPatchSiteTypes = hosted && direct;
    for (auto* node = head->next; node != head; node = node->next) {
        auto* const patch = node->patch;
        if (!patch || std::strcmp(patch->targetVersion, state.patchVersion.c_str())) continue;
        ProxyControlText label;
        copy_version_text(label.text, patch->patchName);
        if (patch->visitHost && state.mixedPatchSiteTypes) append_download_label_1005c063(label, " *");
        append_download_label_1005c063(label, "\t");
        if (patch->failures || patch->aborts) {
            char status[1024];
            {
                ProxyControlText format;
                load_updater_string_10002790(&state, nullptr, &format.text, patch->failures ? 0x233c : 0x233d);
                wsprintfA(status, format.text, patch->failures ? patch->failures : patch->aborts);
            }
            append_download_label_1005c063(label, status);
        }
        list.layoutReady = 0;
        redraw_download_source_list_10003dd0(list);
        const auto index = send(LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label.text));
        send(LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(patch));
        ProxyControlText host;
        copy_version_text(host.text, patch->hostName);
        lower_download_host_1005c189(host);
        if (!std::strcmp(defaultHost.text, host.text)) select_download_source_row_10003cf0(list, index);
    }
    const int count = send(LB_GETCOUNT);
    if (count && send(LB_GETCURSEL) == LB_ERR)
        select_download_source_row_10003cf0(list, choose_download_source_row(count));
}

// 10002600 tries the alternate bitmap only in the custom module.
HBITMAP load_download_source_bitmap_10002600(const UpdaterState& state, WORD alternate, WORD standard)
{
    const auto [custom, language, builtin] = state.resourceModules();
    if (custom) {
        if (const auto image = LoadBitmapA(custom, MAKEINTRESOURCEA(alternate))) return image;
        if (const auto image = LoadBitmapA(custom, MAKEINTRESOURCEA(standard))) return image;
    }
    if (language) {
        if (const auto image = LoadBitmapA(language, MAKEINTRESOURCEA(standard))) return image;
    }
    return LoadBitmapA(builtin, MAKEINTRESOURCEA(standard));
}

// 10016960 takes ownership of the bitmap, then places its control within the frame.
void set_download_source_bitmap_10016960(DownloadSourceDialog& source, HBITMAP bitmap)
{
    if (source.image) DeleteObject(source.image);
    source.image = bitmap;
    auto& control = source.imageControl.window;
    if (bitmap) SendMessageA(control.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(bitmap));
    const auto& window = source.dialog.window;
    RECT description, frame, image, dialog;
    GetWindowRect(source.description.window.hwnd, &description);
    GetWindowRect(GetDlgItem(window.hwnd, 0x283d), &frame);
    GetWindowRect(control.hwnd, &image);
    GetWindowRect(window.hwnd, &dialog);
    map_motd_rect(window, description, ScreenToClient);
    map_motd_rect(window, frame, ScreenToClient);
    const auto width = image.right - image.left, height = image.bottom - image.top;
    set_window_position_1005b499(control, nullptr, (description.left - width) / 2,
                                 (frame.top - height) / 2, width, height, SWP_NOZORDER);
}

BOOL __fastcall initialize_download_source_10016b40(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    auto& window = source.dialog.window;
    initialize_dialog_1005879f(&source.dialog);
    auto& globals = updaterState();
    if (const auto* menu = menu_from_handle_1005c291(GetSystemMenu(window.hwnd, FALSE))) {
        ProxyControlText about;
        load_updater_string_10002790(&globals, nullptr, &about.text, 0x233f);
        if (cstring_header(about.text).length) {
            AppendMenuA(menu->handle, MF_SEPARATOR, 0, nullptr);
            AppendMenuA(menu->handle, MF_STRING, 0x10, about.text);
        }
    }
    if (const auto icon = load_updater_icon_10002730(globals, 0x2710)) {
        SendMessageA(window.hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageA(window.hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    }
    const auto label = [&](FrameworkWindow& control, UINT id) {
        ProxyControlText text;
        load_updater_string_10002790(source.state, nullptr, &text.text, id);
        set_window_text_1005b472(control, text.text);
    };
    label(window, 0x578);
    label(source.proxy.window, 0x580);
    label(source.browse.window, 0x583);
    label(source.help.window, 0x581);
    label(source.next.window, 0x582);
    {
        ProxyControlText cancel;
        load_updater_string_10002790(source.state, nullptr, &cancel.text, 0x44f);
        set_dialog_item_text_1005b3dc(window, IDCANCEL, cancel.text);
    }
    load_proxy_theme_10007cb0(&source.theme, nullptr, 0x640, 0x5dc);
    create_download_source_list_10003ee0(source.patchList, source.theme, window, 0x283c);
    source.background.theme = &source.theme;
    source.background.window = GetDlgItem(window.hwnd, 0x283d);
    ShowWindow(source.background.window, SW_HIDE); // 10004FB0
    set_button_theme_1000c130(source.help, &source.theme);
    set_button_theme_1000c130(source.cancel, &source.theme);
    set_button_theme_1000c130(source.next, &source.theme);
    set_button_theme_1000c130(source.proxy, &source.theme);
    set_button_theme_1000c130(source.browse, &source.theme);
    RECT bounds;
    GetClientRect(source.patchList.base.window.hwnd, &bounds);
    source.patchList.layoutReady = 0;
    redraw_download_source_list_10003dd0(source.patchList);
    source.patchList.labelWidth = 2 * bounds.right / 3; // 10003B80 mode 0
    populate_download_sources_10002f00(*source.state, source.patchList);
    const auto selection = SendMessageA(source.patchList.list.window.hwnd, LB_GETCURSEL, 0, 0);
    enable_proxy_control_1005b52a(source.next.window, selection > LB_ERR);
    publish_download_source_selection_10016a40(&source);
    set_download_source_bitmap_10016960(source, load_download_source_bitmap_10002600(*source.state, 0x642, 0x516));
    {
        ProxyControlText text;
        set_download_source_description_100168c0(source,
            format_active_validation_patch_10002d00(source.state, nullptr, &text.text, 0x579));
    }
    if (source.state->selectHelp) show_dialog_item(&source.help.window, SW_SHOW);
    return TRUE;
}

void __fastcall download_source_selection_changed_100172f0(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    publish_download_source_selection_10016a40(&source);
    enable_proxy_control_1005b52a(source.next.window, source.selected != nullptr);
    ProxyControlText text;
    set_download_source_description_100168c0(source,
        format_active_validation_patch_10002d00(source.state, nullptr, &text.text, 0x579));
}

void __fastcall download_source_help_10017370(void* object)
{
    const auto& source = *static_cast<DownloadSourceDialog*>(object);
    if (const auto help = source.state->selectHelp) help();
}

void __fastcall paint_download_source_10017380(void* object)
{
    auto& source = *static_cast<DownloadSourceDialog*>(object);
    FrameworkPaintContext paint(source.dialog.window);
    source.background.paint_10006f40(&paint.base.dc);
}

void __fastcall resize_patch_dialog_100187b0(void* object, void*, UINT type, int, int)
{
    auto& window = static_cast<FrameworkDialog*>(object)->window;
    default_window_message_10058d19(&window);
    if (type == SIZE_MINIMIZED) {
        const auto* const parent = window_from_handle_10058db2(GetParent(window.hwnd));
        PostMessageA(parent->hwnd, WM_USER + 0x14, reinterpret_cast<WPARAM>(window.hwnd), 0);
    }
}

constexpr ProxyMessageEntry download_source_entries_10069998[]{
    {{WM_SYSCOMMAND, 0, 0, 0, 0x12}, download_source_system_command_10016ea0},
    {{WM_COMMAND, BN_CLICKED, 0x2840, 0x2840, 0xc}, download_source_proxy_10016fa0},
    {{WM_COMMAND, BN_CLICKED, 0x2858, 0x2858, 0xc}, download_source_browse_10017110},
    {{WM_COMMAND, LBN_SELCHANGE, 0x283c, 0x283c, 0xc}, download_source_selection_changed_100172f0},
    {{WM_COMMAND, BN_CLICKED, 0x2848, 0x2848, 0xc}, download_source_help_10017370},
    {{0x19, 0, 0, 0, 4}, motd_control_color<DownloadSourceDialog>}, // 10001340
    {{WM_PAINT, 0, 0, 0, 0xc}, paint_download_source_10017380},
    {{WM_SIZE, 0, 0, 0, 0x11}, resize_patch_dialog_100187b0},
    {}
};
const FrameworkMessageMap download_source_map_10069990{
    &dialog_message_map_1006b288, download_source_entries_10069998
};

const void* __fastcall get_download_source_map_10016b30(void*) { return &download_source_map_10069990; }

const FrameworkDialogMethods download_source_methods_10069a74 = [] {
    // The 52 slots match CDialog except 1, 10, 33, 47, 49 and 50.
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<DownloadSourceDialog>; // 10016770
    methods.window.messageMap = get_download_source_map_10016b30;
    methods.window.doDataExchange = exchange_download_source_10016a90;
    methods.onInit = initialize_download_source_10016b40;
    methods.onOK = accept_download_source_10016f70;
    methods.onCancel = optional_patch_cancel_1000f520; // Direct tail jump to CDialog.
    return methods;
}();

} // namespace

namespace {
extern const FrameworkDialogMethods visit_download_host_methods_10069cdc;
extern const FrameworkDialogMethods validate_download_methods_10069074;
}

struct VisitDownloadHostDialog {
    explicit VisitDownloadHostDialog(UpdaterState* updater) : state(updater)
    {
        dialog.window.methods = &visit_download_host_methods_10069cdc.window;
    }

    ~VisitDownloadHostDialog() noexcept(false)
    {
        dialog.window.methods = &visit_download_host_methods_10069cdc.window;
        if (image) DeleteObject(image);
    }

    FrameworkDialog dialog;
    UpdaterState* state;
    HBITMAP image = nullptr;
    ProxyTheme theme;
    ProxyBackground background;
    ThemedProxyButton help, back, visit;
    ProxyStatic description, imageControl;
};
static_assert(sizeof(VisitDownloadHostDialog) == 0x2ec &&
              offsetof(VisitDownloadHostDialog, dialog) == 0 &&
              offsetof(VisitDownloadHostDialog, state) == 0x5c &&
              offsetof(VisitDownloadHostDialog, image) == 0x60 &&
              offsetof(VisitDownloadHostDialog, theme) == 0x64 &&
              offsetof(VisitDownloadHostDialog, background) == 0x1a8 &&
              offsetof(VisitDownloadHostDialog, help) == 0x1b4 &&
              offsetof(VisitDownloadHostDialog, back) == 0x1f4 &&
              offsetof(VisitDownloadHostDialog, visit) == 0x234 &&
              offsetof(VisitDownloadHostDialog, description) == 0x274 &&
              offsetof(VisitDownloadHostDialog, imageControl) == 0x2b0);

struct ValidateDownloadDialog {
    ValidateDownloadDialog() : dialog(0x27dd)
    {
        dialog.window.methods = &validate_download_methods_10069074.window;
    }

    FrameworkDialog dialog;
    ProxyControlText title;
    ProxyTheme theme;
    ProxyStatic label;
};
static_assert(sizeof(ValidateDownloadDialog) == 0x1e0 &&
              offsetof(ValidateDownloadDialog, dialog) == 0 &&
              offsetof(ValidateDownloadDialog, title) == 0x5c &&
              offsetof(ValidateDownloadDialog, theme) == 0x60 &&
              offsetof(ValidateDownloadDialog, label) == 0x1a4);
namespace {

extern const FrameworkDialogMethods fetch_download_methods_10068da4;

const FrameworkMapRuntimeClass progress_class_1006beb8{
    "CProgressCtrl", sizeof(FrameworkWindow), 0xffff, nullptr, &window_class_1006b498, nullptr
};
using FetchProgressControl = ProxyControl<progress_class_1006beb8>; // 10068E78

struct FetchProgressPaint {
    using Delete = void* (__fastcall*)(void*, void*, unsigned);
    static constexpr Delete methods[]{delete_proxy_object<FetchProgressPaint>};
    const Delete* vtable = methods; // 10068AAC
    ProxyTheme* theme = nullptr;
    HWND window = nullptr;
    DWORD minimum = 0, maximum = 0, position = 0;

    ~FetchProgressPaint() { vtable = methods; } // 10004EE0
    void paint_10004fd0(FrameworkDeviceContext* dc) const;
};
static_assert(sizeof(FetchProgressPaint) == 0x18);

struct FetchTemporaryPath {
    char* text;
    FetchTemporaryPath() { construct_framework_literal(text, ""); } // 10080230
    ~FetchTemporaryPath() { destroy_framework_string_1005bd0c(text); }
};

struct FetchTransferRef {
    TransportOperation* operation = nullptr;
    ~FetchTransferRef() { assign(nullptr); }

    void assign(TransportOperation* next)
    {
        auto* object = reinterpret_cast<MotdObject*>(operation);
        MotdRef::assign(object, reinterpret_cast<MotdObject*>(next));
        operation = next;
    }
};

} // namespace

struct FetchDownloadDialog {
    explicit FetchDownloadDialog(UpdaterState* updater) : state(updater)
    {
        dialog.window.methods = &fetch_download_methods_10068da4.window;
    }
    ~FetchDownloadDialog() noexcept(false);

    FrameworkDialog dialog;
    UpdaterState* state;
    HBITMAP image = nullptr, hostImage = nullptr;
    FetchTemporaryPath temporaryPath;
    FetchTransferRef bannerHttp, bannerFtp, patchHttp, patchFtp;
    BYTE patchFinished = 0, bannerFinished = 0, ready = 0;
    DWORD startTick = 0, resumedBytes = 0;
    BYTE transferFlags88[2]{};
    BYTE prompting = 0, aborting = 0, mouseDownOnHost = 0, mouseOverHost = 0;
    HCURSOR hostCursor = nullptr;
    ProxyTheme theme;
    FetchProgressPaint progressPaint;
    ProxyBackground background;
    UINT_PTR timer = 0;
    ThemedProxyButton help, cancel, back;
    ProxyStatic timeCaption, status, hostImageControl;
    ThemedProxyButton host;
    ProxyStatic description, progressCaption;
    FetchProgressControl progress;
    ProxyStatic timeRemaining, imageControl;
};
static_assert(sizeof(FetchDownloadDialog) == 0x4e0 &&
              offsetof(FetchDownloadDialog, dialog) == 0 &&
              offsetof(FetchDownloadDialog, state) == 0x5c &&
              offsetof(FetchDownloadDialog, image) == 0x60 &&
              offsetof(FetchDownloadDialog, hostImage) == 0x64 &&
              offsetof(FetchDownloadDialog, temporaryPath) == 0x68 &&
              offsetof(FetchDownloadDialog, bannerHttp) == 0x6c &&
              offsetof(FetchDownloadDialog, bannerFtp) == 0x70 &&
              offsetof(FetchDownloadDialog, patchHttp) == 0x74 &&
              offsetof(FetchDownloadDialog, patchFtp) == 0x78 &&
              offsetof(FetchDownloadDialog, patchFinished) == 0x7c &&
              offsetof(FetchDownloadDialog, startTick) == 0x80 &&
              offsetof(FetchDownloadDialog, transferFlags88) == 0x88 &&
              offsetof(FetchDownloadDialog, prompting) == 0x8a &&
              offsetof(FetchDownloadDialog, hostCursor) == 0x90 &&
              offsetof(FetchDownloadDialog, theme) == 0x94 &&
              offsetof(FetchDownloadDialog, progressPaint) == 0x1d8 &&
              offsetof(FetchDownloadDialog, background) == 0x1f0 &&
              offsetof(FetchDownloadDialog, timer) == 0x1fc &&
              offsetof(FetchDownloadDialog, help) == 0x200 &&
              offsetof(FetchDownloadDialog, cancel) == 0x240 &&
              offsetof(FetchDownloadDialog, back) == 0x280 &&
              offsetof(FetchDownloadDialog, timeCaption) == 0x2c0 &&
              offsetof(FetchDownloadDialog, status) == 0x2fc &&
              offsetof(FetchDownloadDialog, hostImageControl) == 0x338 &&
              offsetof(FetchDownloadDialog, host) == 0x374 &&
              offsetof(FetchDownloadDialog, description) == 0x3b4 &&
              offsetof(FetchDownloadDialog, progressCaption) == 0x3f0 &&
              offsetof(FetchDownloadDialog, progress) == 0x42c &&
              offsetof(FetchDownloadDialog, timeRemaining) == 0x468 &&
              offsetof(FetchDownloadDialog, imageControl) == 0x4a4);

namespace {
FetchDownloadDialog* active_fetch_download_10080694 = nullptr;
}

FetchDownloadDialog::~FetchDownloadDialog() noexcept(false) // 10009430
{
    dialog.window.methods = &fetch_download_methods_10068da4.window;
    active_fetch_download_10080694 = nullptr;
    DestroyCursor(hostCursor);
    hostCursor = nullptr;
    if (image) DeleteObject(image);
    image = nullptr;
    if (hostImage) DeleteObject(hostImage);
    hostImage = nullptr;
    if (!equal_optional_patch_text_100494eb(temporaryPath.text, "")) DeleteFileA(temporaryPath.text);
    state = nullptr;
}

DownloadSourceDialog* __fastcall construct_download_source_10016640(
    DownloadSourceDialog* object, void*, UpdaterState* state)
{
    return ::new (object) DownloadSourceDialog(*state);
}

void __fastcall destroy_download_source_10016790(DownloadSourceDialog* object)
{
    object->~DownloadSourceDialog();
}
namespace {

void build_visit_download_host_description_10018090(VisitDownloadHostDialog& visit)
{
    ProxyControlText description;
    auto* const state = visit.state;
    load_updater_string_10002790(state, nullptr, &description.text, 0x1005);
    const auto appendFragment = [&](UINT id, bool indent) {
        ProxyControlText fragment, joined;
        load_updater_string_10002790(state, nullptr, &fragment.text, id);
        const auto length = cstring_header(fragment.text).length;
        allocate_cstring_1005bb79(joined.text, length + 2);
        if (indent) {
            std::memcpy(joined.text, "  ", 2);
            std::memcpy(joined.text + 2, fragment.text, length);
        } else {
            std::memcpy(joined.text, fragment.text, length);
            std::memcpy(joined.text + length, "\n\n", 2);
        }
        append_about_version(description, joined);
    };
    if (state->mixedPatchSiteTypes) appendFragment(0x1006, true);
    append_download_label_1005c063(description, "\n\n");
    for (UINT id = 0x1007; id <= 0x1009; ++id) appendFragment(id, false);
    {
        ProxyControlText ending;
        load_updater_string_10002790(state, nullptr, &ending.text, 0x100a);
        append_about_version(description, ending);
    }
    set_window_text_1005b472(visit.description.window, description.text);
}

void set_visit_download_host_bitmap_10018280(VisitDownloadHostDialog& visit, HBITMAP bitmap)
{
    if (visit.image) DeleteObject(visit.image);
    visit.image = bitmap;
    auto& control = visit.imageControl.window;
    if (bitmap) SendMessageA(control.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(bitmap));

    auto& window = visit.dialog.window;
    RECT description, frame, image, bounds;
    GetWindowRect(visit.description.window.hwnd, &description);
    GetWindowRect(GetDlgItem(window.hwnd, 0x283d), &frame);
    GetWindowRect(control.hwnd, &image);
    GetWindowRect(window.hwnd, &bounds);
    map_motd_rect(window, description, ScreenToClient);
    map_motd_rect(window, frame, ScreenToClient);
    const auto width = image.right - image.left, height = image.bottom - image.top;
    set_window_position_1005b499(control, nullptr, (description.left - width) / 2,
                                 (frame.top - height) / 2, width, height, SWP_NOZORDER);
}

} // namespace

// 100183E0..10018612 returns TRUE regardless of the base result.
BOOL __fastcall initialize_visit_download_host_100183e0(void* object)
{
    auto& visit = *static_cast<VisitDownloadHostDialog*>(object);
    auto& window = visit.dialog.window;
    initialize_dialog_1005879f(&visit.dialog);

    auto& globals = updaterState();
    if (const auto* menu = menu_from_handle_1005c291(GetSystemMenu(window.hwnd, FALSE))) {
        ProxyControlText about;
        load_updater_string_10002790(&globals, nullptr, &about.text, 0x233f);
        if (cstring_header(about.text).length) {
            AppendMenuA(menu->handle, MF_SEPARATOR, 0, nullptr);
            AppendMenuA(menu->handle, MF_STRING, 0x10, about.text);
        }
    }
    if (const auto icon = load_updater_icon_10002730(globals, 0x2710)) {
        SendMessageA(window.hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageA(window.hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    }
    set_visit_download_host_bitmap_10018280(visit, load_download_source_bitmap_10002600(*visit.state, 0x10ce, 0x516));
    if (visit.state->visitHostHelp) show_dialog_item(&visit.help.window, SW_SHOW);

    const auto label = [&](FrameworkWindow& control, UINT id) {
        ProxyControlText text;
        load_updater_string_10002790(visit.state, nullptr, &text.text, id);
        set_window_text_1005b472(control, text.text);
    };
    label(window, 0x1004);
    build_visit_download_host_description_10018090(visit);
    label(visit.help.window, 0x100b);
    label(visit.back.window, 0x100c);
    label(visit.visit.window, 0x100d);

    load_proxy_theme_10007cb0(&visit.theme, nullptr, 0x10cc, 0x1068);
    const auto frame = GetDlgItem(window.hwnd, 0x283d);
    visit.background.theme = &visit.theme; // 10004FB0
    visit.background.window = frame;
    ShowWindow(frame, SW_HIDE);
    set_button_theme_1000c130(visit.help, &visit.theme);
    set_button_theme_1000c130(visit.back, &visit.theme);
    set_button_theme_1000c130(visit.visit, &visit.theme);
    return TRUE;
}

namespace {

void __fastcall exchange_visit_download_host_10018360(void* object, void*, void* exchange)
{
    auto& visit = *static_cast<VisitDownloadHostDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, 0x2848, &visit.help.window);
    exchange_control_1005dda1(data, 0x2847, &visit.back.window);
    exchange_control_1005dda1(data, 0x2859, &visit.visit.window);
    exchange_control_1005dda1(data, 0x283f, &visit.description.window);
    exchange_control_1005dda1(data, 0x283e, &visit.imageControl.window);
}

void __fastcall visit_download_host_about_10018620(void* object, void*, UINT command, LPARAM)
{
    auto& window = static_cast<VisitDownloadHostDialog*>(object)->dialog.window;
    if ((command & 0xfff0u) != 0x10u) {
        default_window_message_10058d19(&window);
        return;
    }
    AboutDialog about;
    setup_about_dialog_10001500(about, &window);
    do_dialog_modal_10058519(&about.dialog);
}

void __fastcall visit_download_host_help_10018740(void* object)
{
    if (const auto help = static_cast<VisitDownloadHostDialog*>(object)->state->visitHostHelp) help();
}

void __fastcall visit_download_host_back_100186f0(void* object)
{
    end_dialog_10058679(static_cast<VisitDownloadHostDialog*>(object)->dialog.window, -5);
}

void __fastcall visit_download_host_open_10018700(void* object)
{
    auto& visit = *static_cast<VisitDownloadHostDialog*>(object);
    if (auto* const patch = visit.state->activeValidationPatch) {
        SP_BrowseToWebPage(patch->field10);
    }
    end_dialog_10058679(visit.dialog.window, IDCANCEL);
}

void __fastcall visit_download_host_cancel_10018730(void* object)
{
    end_dialog_10058679(static_cast<VisitDownloadHostDialog*>(object)->dialog.window, -2);
}

void __fastcall paint_visit_download_host_10018750(void* object)
{
    auto& visit = *static_cast<VisitDownloadHostDialog*>(object);
    FrameworkPaintContext paint(visit.dialog.window);
    visit.background.paint_10006f40(&paint.base.dc);
}

constexpr ProxyMessageEntry visit_download_host_entries_10069c18[]{
    {{WM_SYSCOMMAND, 0, 0, 0, 0x12}, visit_download_host_about_10018620},
    {{WM_COMMAND, BN_CLICKED, 0x2848, 0x2848, 0xc}, visit_download_host_help_10018740},
    {{WM_COMMAND, BN_CLICKED, 0x2847, 0x2847, 0xc}, visit_download_host_back_100186f0},
    {{WM_COMMAND, BN_CLICKED, 0x2859, 0x2859, 0xc}, visit_download_host_open_10018700},
    {{0x19, 0, 0, 0, 4}, motd_control_color<VisitDownloadHostDialog>}, // 10015900
    {{WM_PAINT, 0, 0, 0, 0xc}, paint_visit_download_host_10018750},
    {{WM_SIZE, 0, 0, 0, 0x11}, resize_patch_dialog_100187b0},
    {}
};
const FrameworkMessageMap visit_download_host_map_10069c10{
    &dialog_message_map_1006b288, visit_download_host_entries_10069c18
};

const void* __fastcall get_visit_download_host_map_100183d0(void*) { return &visit_download_host_map_10069c10; }

constexpr FrameworkDialogMethods visit_download_host_methods_10069cdc = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<VisitDownloadHostDialog>; // 10017F80
    methods.window.messageMap = get_visit_download_host_map_100183d0;
    methods.window.doDataExchange = exchange_visit_download_host_10018360;
    methods.onInit = initialize_visit_download_host_100183e0;
    methods.onCancel = visit_download_host_cancel_10018730;
    return methods;
}();

void __fastcall exchange_validate_download_1000d430(void* object, void*, void* exchange)
{
    auto& validate = *static_cast<ValidateDownloadDialog*>(object);
    exchange_control_1005dda1(static_cast<FrameworkDataExchange*>(exchange), 0x284e, &validate.label.window);
}

BOOL __fastcall initialize_validate_download_1000d480(void* object)
{
    initialize_dialog_1005879f(object);
    load_proxy_theme_10007cb0(&static_cast<ValidateDownloadDialog*>(object)->theme, nullptr, 0x9c4, 0x960);
    return TRUE;
}

constexpr ProxyMessageEntry validate_download_entries_10069040[]{
    {{0x19, 0, 0, 0, 4}, motd_control_color<ValidateDownloadDialog>}, // 1000D4B0
    {}
};
const FrameworkMessageMap validate_download_map_10069038{
    &dialog_message_map_1006b288, validate_download_entries_10069040
};

const void* __fastcall get_validate_download_map_1000d470(void*) { return &validate_download_map_10069038; }

constexpr FrameworkDialogMethods validate_download_methods_10069074 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<ValidateDownloadDialog>; // 1000D370
    methods.window.messageMap = get_validate_download_map_1000d470;
    methods.window.doDataExchange = exchange_validate_download_1000d430;
    methods.onInit = initialize_validate_download_1000d480;
    return methods;
}();

} // namespace

VisitDownloadHostDialog* __fastcall construct_visit_download_host_10017eb0(
    VisitDownloadHostDialog* object, void*, UpdaterState* state)
{
    return ::new (object) VisitDownloadHostDialog(state);
}

void __fastcall destroy_visit_download_host_10017fa0(VisitDownloadHostDialog* object)
{
    object->~VisitDownloadHostDialog();
}

void __fastcall setup_visit_download_host_10018060(
    VisitDownloadHostDialog* object, void*, FrameworkWindow* parent)
{
    const auto resource = load_updater_dialog_10002570(updaterState(), 0x27e2);
    if (!object->dialog.parent) object->dialog.parent = parent;
    object->dialog.templateResource = resource;
}
FetchDownloadDialog* __fastcall construct_fetch_download_10009220(
    FetchDownloadDialog* object, void*, UpdaterState* state)
{
    return ::new (object) FetchDownloadDialog(state);
}

void __fastcall destroy_fetch_download_10009430(FetchDownloadDialog* object)
{
    object->~FetchDownloadDialog();
}

namespace {
BOOL __fastcall set_dialog_resource_10058483(
    FrameworkDialog* dialog, void*, HGLOBAL resource, FrameworkWindow* parent)
{
    if (!dialog->parent) dialog->parent = parent;
    dialog->templateResource = resource;
    return TRUE;
}
}

void __fastcall setup_fetch_download_10009670(
    FetchDownloadDialog* object, void*, FrameworkWindow* parent)
{
    const auto resource = load_updater_dialog_10002570(updaterState(), 0x27d9);
    set_dialog_resource_10058483(&object->dialog, nullptr, resource, parent);
}

// 1000B0E0 starts the two retained get operations before it installs the timer.
void __fastcall start_fetch_transfers_1000a7a0(FetchDownloadDialog*);

namespace {

constexpr UINT_PTR fetchTimerId = 0x270f;
constexpr UINT finishFetchMessage = WM_USER + 0x0a;

void FetchProgressPaint::paint_10004fd0(FrameworkDeviceContext* dc) const
{
    if (!theme) return;
    COLORREF colors[6];
    std::memcpy(colors, theme->palette + 2, sizeof colors);
    const auto parent = GetParent(window);
    RECT bounds;
    GetWindowRect(window, &bounds);
    POINT topLeft{bounds.left, bounds.top}, bottomRight{bounds.right, bounds.bottom};
    ScreenToClient(parent, &topLeft);
    ScreenToClient(parent, &bottomRight);
    const auto [left, top] = topLeft;
    const auto [right, bottom] = bottomRight;

    FrameworkPen pens[6];
    for (std::size_t i = 0; i < std::size(pens); ++i)
        attach_gdi_object_1005daf6(&pens[i], nullptr, CreatePen(PS_SOLID, 0, colors[i]));
    FrameworkBrush fill, track;
    attach_gdi_object_1005daf6(&fill, nullptr, CreateSolidBrush(colors[4]));
    attach_gdi_object_1005daf6(&track, nullptr, CreateSolidBrush(colors[5]));

    const auto stroke = [&](int index, LONG x, LONG y, LONG endX, LONG endY) {
        const auto* const previous = select_dc_object_1005d5cd(dc, nullptr, &pens[index]);
        POINT unused;
        set_dc_pair<POINT, MoveToEx, int, int>(dc, nullptr, &unused, x, y);
        dc_line_to_1005d909(dc, nullptr, endX, endY);
        return previous;
    };
    const auto* const oldPen = stroke(2, left, bottom - 1, right, bottom - 1);
    stroke(3, right - 1, top, right - 1, bottom - 1);
    stroke(1, left, top, left, bottom - 1);
    stroke(0, left + 1, top, right - 1, top);
    const auto* const oldBrush = select_dc_object_1005d5cd(dc, nullptr, &track);
    select_dc_object_1005d5cd(dc, nullptr, &pens[5]);
    if (theme->palette[7] != GetSysColor(COLOR_WINDOW))
        Rectangle(dc->output, left + 1, top + 1, right - 1, bottom - 1);

    if (position != minimum) {
        const auto width = static_cast<DWORD>(right - left - 5);
        const double scaled = (static_cast<double>(position) - minimum) * width / (maximum - minimum) + 0.5;
        const LONG fillWidth = static_cast<LONG>(static_cast<std::int64_t>(scaled));
        select_dc_object_1005d5cd(dc, nullptr, &fill);
        select_dc_object_1005d5cd(dc, nullptr, &pens[4]);
        Rectangle(dc->output, left + 2, top + 2, left + 2 + fillWidth, bottom - 2);
    }
    select_dc_object_1005d5cd(dc, nullptr, oldBrush);
    select_dc_object_1005d5cd(dc, nullptr, oldPen);
}

void set_fetch_bitmap_100096c0(FetchDownloadDialog& fetch, HBITMAP bitmap)
{
    if (fetch.image) DeleteObject(fetch.image);
    fetch.image = bitmap;
    auto& imageControl = fetch.imageControl.window;
    if (bitmap) SendMessageA(imageControl.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(bitmap));

    auto& window = fetch.dialog.window;
    RECT description, frame, image, dialog;
    GetWindowRect(fetch.description.window.hwnd, &description);
    GetWindowRect(GetDlgItem(window.hwnd, 0x283d), &frame);
    GetWindowRect(imageControl.hwnd, &image);
    GetWindowRect(window.hwnd, &dialog);
    map_motd_rect(window, description, ScreenToClient);
    map_motd_rect(window, frame, ScreenToClient);
    const auto width = image.right - image.left, height = image.bottom - image.top;
    set_window_position_1005b499(imageControl, nullptr, (description.left - width) / 2,
                                 (frame.top - height) / 2, width, height, SWP_NOZORDER);
}

void __fastcall exchange_fetch_download_100098b0(void* object, void*, void* exchange)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    auto* const data = static_cast<FrameworkDataExchange*>(exchange);
    exchange_control_1005dda1(data, 0x2848, &fetch.help.window);
    exchange_control_1005dda1(data, IDCANCEL, &fetch.cancel.window);
    exchange_control_1005dda1(data, 0x2847, &fetch.back.window);
    exchange_control_1005dda1(data, 0x2846, &fetch.status.window);
    exchange_control_1005dda1(data, 0x2844, &fetch.hostImageControl.window);
    exchange_control_1005dda1(data, 0x2845, &fetch.host.window);
    exchange_control_1005dda1(data, 0x283f, &fetch.description.window);
    exchange_control_1005dda1(data, 0x2842, &fetch.progressCaption.window);
    exchange_control_1005dda1(data, 0x2841, &fetch.progress.window);
    exchange_control_1005dda1(data, 0x2850, &fetch.timeCaption.window);
    exchange_control_1005dda1(data, 0x2843, &fetch.timeRemaining.window);
    exchange_control_1005dda1(data, 0x283e, &fetch.imageControl.window);
}

HCURSOR load_fetch_cursor_100026d0(const UpdaterState& state)
{
    const auto modules = state.resourceModules();
    const auto name = MAKEINTRESOURCEA(0x2774);
    for (std::size_t i = 0; i != modules.size() - 1; ++i) {
        if (modules[i]) {
            if (const auto cursor = LoadCursorA(modules[i], name)) return cursor;
        }
    }
    return LoadCursorA(modules.back(), name);
}

BOOL __fastcall initialize_fetch_download_1000b0e0(void* object)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    auto& window = fetch.dialog.window;
    initialize_dialog_1005879f(&fetch.dialog);
    const auto label = [&](FrameworkWindow& control, UINT id) {
        ProxyControlText text;
        load_updater_string_10002790(fetch.state, nullptr, &text.text, id);
        set_window_text_1005b472(control, text.text);
    };
    label(fetch.status.window, 0x7de);
    label(fetch.host.window, 0x7dd);
    set_fetch_bitmap_100096c0(fetch, load_download_source_bitmap_10002600(*fetch.state, 0x89a, 0x516));
    {
        ProxyControlText text;
        format_active_validation_patch_10002d00(fetch.state, nullptr, &text.text, 0x7d1);
        set_window_text_1005b472(fetch.description.window, text.text); // 100096A0
    }
    active_fetch_download_10080694 = &fetch;
    auto& globals = updaterState();
    fetch.hostCursor = load_fetch_cursor_100026d0(globals);
    if (const auto* menu = menu_from_handle_1005c291(GetSystemMenu(window.hwnd, FALSE))) {
        ProxyControlText about;
        load_updater_string_10002790(&globals, nullptr, &about.text, 0x233f);
        if (cstring_header(about.text).length) {
            AppendMenuA(menu->handle, MF_SEPARATOR, 0, nullptr);
            AppendMenuA(menu->handle, MF_STRING, 0x10, about.text);
        }
    }
    if (const auto icon = load_updater_icon_10002730(globals, 0x2710)) {
        SendMessageA(window.hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageA(window.hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    }
    if (fetch.state->downloadHelp) show_dialog_item(&fetch.help.window, SW_SHOW);
    label(window, 0x7d0);
    label(fetch.status.window, 0x7d7);
    label(fetch.progressCaption.window, 0x7da);
    label(fetch.timeCaption.window, 0x7d8);
    label(fetch.timeRemaining.window, 0x7d9);
    label(fetch.help.window, 0x7db);
    label(fetch.back.window, 0x7dc);
    {
        ProxyControlText cancel;
        load_updater_string_10002790(fetch.state, nullptr, &cancel.text, 0x44f);
        set_dialog_item_text_1005b3dc(window, IDCANCEL, cancel.text);
    }
    load_proxy_theme_10007cb0(&fetch.theme, nullptr, 0x898, 0x834);
    fetch.progressPaint.theme = &fetch.theme;
    fetch.progressPaint.window = fetch.progress.window.hwnd;
    ShowWindow(fetch.progressPaint.window, SW_HIDE);
    const auto frame = GetDlgItem(window.hwnd, 0x283d);
    fetch.background.theme = &fetch.theme;
    fetch.background.window = frame;
    ShowWindow(frame, SW_HIDE);
    set_button_theme_1000c130(fetch.help, &fetch.theme);
    set_button_theme_1000c130(fetch.cancel, &fetch.theme);
    set_button_theme_1000c130(fetch.back, &fetch.theme);
    set_button_theme_1000c130(fetch.host, &fetch.theme);
    start_fetch_transfers_1000a7a0(&fetch);
    fetch.timer = SetTimer(window.hwnd, fetchTimerId, 30000, nullptr);
    return TRUE;
}

INT_PTR show_fetch_prompt_1000ee00(FetchDownloadDialog& fetch, ProxyControlText& body,
                                  ProxyControlText& title, unsigned mode)
{
    MotdTimeoutDialog prompt(&body.text, &title.text, mode);
    const auto resource = load_updater_dialog_10002570(updaterState(), 0x27de); // 1000F0D0
    set_dialog_resource_10058483(&prompt.dialog, nullptr, resource, &fetch.dialog.window);
    return do_dialog_modal_10058519(&prompt.dialog);
}

void stop_fetch_pair(const FetchTransferRef& http, const FetchTransferRef& ftp)
{
    if (http.operation) kill_transport_op_1002faa0(http.operation, nullptr, 1);
    if (ftp.operation) kill_transport_op_1002faa0(ftp.operation, nullptr, 1);
}

void abort_fetch_download_1000b060(FetchDownloadDialog& fetch)
{
    fetch.aborting = 1;
    if (!fetch.patchFinished) stop_fetch_pair(fetch.patchHttp, fetch.patchFtp);
    if (!fetch.bannerFinished) stop_fetch_pair(fetch.bannerHttp, fetch.bannerFtp);
    active_fetch_download_10080694 = nullptr;
    if (auto* const patch = fetch.state->activeValidationPatch) ++patch->aborts;
}

void confirm_fetch_exit(FetchDownloadDialog& fetch, UINT textId, int result)
{
    ProxyControlText body, title;
    load_updater_string_10002790(fetch.state, nullptr, &body.text, textId);
    load_updater_string_10002790(fetch.state, nullptr, &title.text, 0x7ee);
    fetch.prompting = 1;
    const auto answer = show_fetch_prompt_1000ee00(fetch, body, title, 4);
    if (fetch.ready) {
        PostMessageA(fetch.dialog.window.hwnd, finishFetchMessage, IDCANCEL, 0);
    } else if (answer == IDYES) {
        abort_fetch_download_1000b060(fetch);
        PostMessageA(fetch.dialog.window.hwnd, finishFetchMessage, static_cast<WPARAM>(result), 0);
    }
    fetch.prompting = 0;
}

void __fastcall back_from_fetch_1000b5d0(void* object)
{
    confirm_fetch_exit(*static_cast<FetchDownloadDialog*>(object), 0x7ef, -5);
}

void __fastcall cancel_fetch_download_1000b6c0(void* object)
{
    confirm_fetch_exit(*static_cast<FetchDownloadDialog*>(object), 0x7f0, -2);
}

void __fastcall fetch_system_command_1000b4e0(void* object, void*, UINT command, LPARAM)
{
    auto& window = static_cast<FetchDownloadDialog*>(object)->dialog.window;
    if ((command & 0xfff0u) == 0x10) {
        AboutDialog about;
        setup_about_dialog_10001500(about, &window);
        do_dialog_modal_10058519(&about.dialog);
    } else {
        default_window_message_10058d19(&window);
    }
}

void __fastcall open_fetch_host_1000b5b0(void* object)
{
    if (auto* const patch = static_cast<FetchDownloadDialog*>(object)->state->activeValidationPatch)
        SP_BrowseToWebPage(patch->field10); // 10017620
}

void stop_fetch_timer(FetchDownloadDialog& fetch)
{
    if (fetch.timer) {
        KillTimer(fetch.dialog.window.hwnd, fetchTimerId);
        fetch.timer = 0;
    }
}

LRESULT __fastcall finish_fetch_download_1000b7b0(void* object, void*, WPARAM status, LPARAM)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    stop_fetch_timer(fetch);
    if (!fetch.bannerFinished) stop_fetch_pair(fetch.bannerHttp, fetch.bannerFtp);
    end_dialog_10058679(fetch.dialog.window, static_cast<int>(status));
    return TRUE;
}

void __fastcall fetch_mouse_down_1000b810(void* object, void*, UINT, POINT)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    fetch.mouseDownOnHost = fetch.mouseOverHost;
    default_window_message_10058d19(&fetch.dialog.window);
}

void __fastcall fetch_mouse_up_1000b830(void* object, void*, UINT, POINT)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    if (fetch.mouseOverHost && fetch.mouseDownOnHost) open_fetch_host_1000b5b0(object);
    default_window_message_10058d19(&fetch.dialog.window);
}

void __fastcall fetch_mouse_move_1000b860(void* object, void*, UINT, POINT point)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    const auto image = fetch.hostImageControl.window.hwnd;
    const auto window = fetch.dialog.window.hwnd;
    RECT bounds;
    GetWindowRect(IsWindowVisible(image) ? image : fetch.host.window.hwnd, &bounds);
    ClientToScreen(window, &point);
    fetch.mouseOverHost = point.x >= bounds.left && point.x <= bounds.right &&
                          point.y >= bounds.top && point.y <= bounds.bottom;
    ScreenToClient(window, &point);
    default_window_message_10058d19(&fetch.dialog.window);
}

BOOL __fastcall fetch_set_cursor_1000b900(void* object, void*, FrameworkWindow*, int, UINT)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    if (fetch.mouseOverHost) {
        SetCursor(fetch.hostCursor);
        return TRUE;
    }
    return static_cast<BOOL>(default_window_message_10058d19(&fetch.dialog.window));
}

void __fastcall fetch_help_1000b930(void* object)
{
    if (const auto help = static_cast<FetchDownloadDialog*>(object)->state->downloadHelp) help();
}

void __fastcall paint_fetch_download_1000b970(void* object)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    FrameworkPaintContext paint(fetch.dialog.window);
    fetch.background.paint_10006f40(&paint.base.dc);
    fetch.progressPaint.paint_10004fd0(&paint.base.dc);
}

void __fastcall fetch_timer_1000b9e0(void* object, void*, UINT)
{
    auto& fetch = *static_cast<FetchDownloadDialog*>(object);
    if (fetch.prompting) return;
    stop_fetch_timer(fetch);
    if (fetch.progressPaint.position) return;
    ProxyControlText title, body;
    load_updater_string_10002790(fetch.state, nullptr, &title.text, 0x236f);
    load_updater_string_10002790(fetch.state, nullptr, &body.text, 0x7f5);
    show_fetch_prompt_1000ee00(fetch, body, title, 0);
}

struct FetchMessageEntry {
    FrameworkMessageEntryFields fields;
    union Handler {
        constexpr Handler() : command(nullptr) {}
        constexpr Handler(FrameworkWindowMethods::Hook fn) : command(fn) {}
        constexpr Handler(decltype(&fetch_system_command_1000b4e0) fn) : system(fn) {}
        constexpr Handler(decltype(&finish_fetch_download_1000b7b0) fn) : finish(fn) {}
        constexpr Handler(decltype(&fetch_mouse_down_1000b810) fn) : mouse(fn) {}
        constexpr Handler(decltype(&fetch_set_cursor_1000b900) fn) : cursor(fn) {}
        constexpr Handler(decltype(&motd_control_color<FetchDownloadDialog>) fn) : color(fn) {}
        constexpr Handler(decltype(&fetch_timer_1000b9e0) fn) : timer(fn) {}
        constexpr Handler(decltype(&resize_patch_dialog_100187b0) fn) : resize(fn) {}

        FrameworkWindowMethods::Hook command;
        decltype(&fetch_system_command_1000b4e0) system;
        decltype(&finish_fetch_download_1000b7b0) finish;
        decltype(&fetch_mouse_down_1000b810) mouse;
        decltype(&fetch_set_cursor_1000b900) cursor;
        decltype(&motd_control_color<FetchDownloadDialog>) color;
        decltype(&fetch_timer_1000b9e0) timer;
        decltype(&resize_patch_dialog_100187b0) resize;
    } handler;
};
static_assert(offsetof(FetchMessageEntry, handler) == 0x14 &&
              sizeof(FetchMessageEntry) == frameworkMessageEntrySize);

constexpr FetchMessageEntry fetch_download_entries_10068c50[]{
    {{WM_SYSCOMMAND, 0, 0, 0, 0x12}, fetch_system_command_1000b4e0},
    {{WM_COMMAND, BN_CLICKED, 0x2845, 0x2845, 0xc}, open_fetch_host_1000b5b0},
    {{WM_COMMAND, BN_CLICKED, 0x2847, 0x2847, 0xc}, back_from_fetch_1000b5d0},
    {{finishFetchMessage, 0, 0, 0, 0xa}, finish_fetch_download_1000b7b0},
    {{WM_LBUTTONDOWN, 0, 0, 0, 0x31}, fetch_mouse_down_1000b810},
    {{WM_LBUTTONUP, 0, 0, 0, 0x31}, fetch_mouse_up_1000b830},
    {{WM_MOUSEMOVE, 0, 0, 0, 0x31}, fetch_mouse_move_1000b860},
    {{WM_SETCURSOR, 0, 0, 0, 3}, fetch_set_cursor_1000b900},
    {{WM_COMMAND, BN_CLICKED, 0x2848, 0x2848, 0xc}, fetch_help_1000b930},
    {{0x19, 0, 0, 0, 4}, motd_control_color<FetchDownloadDialog>}, // 1000B940
    {{WM_PAINT, 0, 0, 0, 0xc}, paint_fetch_download_1000b970},
    {{WM_TIMER, 0, 0, 0, 0xd}, fetch_timer_1000b9e0},
    {{WM_SIZE, 0, 0, 0, 0x11}, resize_patch_dialog_100187b0},
    {}
};
const FrameworkMessageMap fetch_download_map_10068c48{
    &dialog_message_map_1006b288, fetch_download_entries_10068c50
};
const void* __fastcall get_fetch_download_map_1000b0d0(void*) { return &fetch_download_map_10068c48; }

constexpr FrameworkDialogMethods fetch_download_methods_10068da4 = [] {
    auto methods = dialog_methods_1006b374;
    methods.window.destroy = delete_proxy_object<FetchDownloadDialog>; // 10009410
    methods.window.messageMap = get_fetch_download_map_1000b0d0;
    methods.window.doDataExchange = exchange_fetch_download_100098b0;
    methods.onInit = initialize_fetch_download_1000b0e0;
    methods.onCancel = cancel_fetch_download_1000b6c0;
    return methods;
}();

} // namespace

ValidateDownloadDialog* __fastcall construct_validate_download_1000d2f0(ValidateDownloadDialog* object)
{
    return ::new (object) ValidateDownloadDialog;
}

void __fastcall destroy_validate_download_1000d390(ValidateDownloadDialog* object)
{
    object->~ValidateDownloadDialog();
}

bool __cdecl run_download_1000dc10(int*);

namespace {

struct MotdCountedText : MotdOwnedCountedText {
    // 100146A0 uses the low byte of the source pointer as the allocator marker.
    explicit MotdCountedText(const char* bytes)
        : MotdOwnedCountedText(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(bytes))) {
        assign_transport_text(text, bytes, static_cast<std::uint32_t>(std::strlen(bytes)));
    }
};

template<unsigned HeaderSize>
struct PatchOwnedText {
    CountedStartupText text;

    ~PatchOwnedText() {
        if (text.bytes) {
            auto* const refs = reinterpret_cast<BYTE*>(text.bytes) - 1;
            if (*refs) --*refs;
            else crt_free_1004be04(text.bytes - HeaderSize);
        }
        text.bytes = nullptr;
        text.length = 0;
        text.capacity = 0;
    }
};
static_assert(sizeof(PatchOwnedText<1>) == 0x10);

struct PatchOwnedReference {
    MotdObject* object;

    ~PatchOwnedReference() noexcept(false) {
        if (object && InterlockedDecrement(&object->references) <= 0)
            release_framework_object(object, 0);
    }
};

struct PatchTreeNode {
    PatchTreeNode* left;
    PatchTreeNode* parent;
    PatchTreeNode* right;
    struct Value {
        PatchOwnedText<1> key;
        PatchOwnedReference target;
    } value;
    BYTE color, isNil;
};
static_assert(sizeof(PatchTreeNode) == 0x24 && offsetof(PatchTreeNode, value) == 0xc);

struct PatchTree {
    std::uint32_t reserved;
    PatchTreeNode* head;
    PatchTreeNode* nil;
    std::uint32_t reserved0c;
    unsigned size;

    // 1000EC00 and 1000EC90. Destroy the right branch before each node.
    void destroy_branch(PatchTreeNode* node) {
        while (node != nil) {
            destroy_branch(node->right);
            auto* const left = node->left;
            node->value.~Value();
            crt_free_1004be04(node);
            node = left;
        }
    }

    // The destructor passes the entire range to 1000E770.
    ~PatchTree() noexcept(false) {
        if (size) {
            destroy_branch(head->parent);
            head->parent = nil;
            size = 0;
            head->left = head;
            head->right = head;
        }
        crt_free_1004be04(head);
        head = nullptr;
        size = 0;
        crt_free_1004be04(nil);
        nil = nullptr;
    }
};

struct OwnedPatchEntry {
    PatchOwnedText<1> first;
    PatchOwnedText<1> second;
    PatchOwnedText<2> name;
    std::uint32_t reserved30[2];
    PatchOwnedReference target;
    PatchTree tree;
};
static_assert(sizeof(OwnedPatchEntry) == 0x50 && offsetof(OwnedPatchEntry, name) == 0x20 &&
              offsetof(OwnedPatchEntry, target) == 0x38 && offsetof(OwnedPatchEntry, tree) == 0x3c);

// 1000E610. Tree, reference, and text are released in reverse order.
void destroy_patch_check_entry_1000e610(void* entry) {
    static_cast<OwnedPatchEntry*>(entry)->~OwnedPatchEntry();
}

struct MotdText {
    char* bytes = empty_cstring_chars_1007e2ec;
    MotdText() = default;
    explicit MotdText(const std::string& resource) { construct_framework_literal(bytes, resource.c_str()); }
    ~MotdText() { destroy_framework_string_1005bd0c(bytes); }
    MotdText(const MotdText&) = delete;
    MotdText& operator=(const MotdText&) = delete;
};

template<class Dialog, std::size_t Size, auto Construct, auto Destroy>
struct MotdDialogStorage {
    alignas(FrameworkDialog) std::byte storage[Size];
    Dialog* get() { return reinterpret_cast<Dialog*>(storage); }
    FrameworkDialog& base() { return *std::launder(reinterpret_cast<FrameworkDialog*>(storage)); }

    template<class... Args>
    explicit MotdDialogStorage(Args... args) { Construct(get(), args...); }
    ~MotdDialogStorage() noexcept(false) { Destroy(get()); }
    MotdDialogStorage(const MotdDialogStorage&) = delete;
    MotdDialogStorage& operator=(const MotdDialogStorage&) = delete;
};

void log_motd_100073f0(const UpdaterState& state, const char* format, ...)
{
    if (!state.debug) return;
    if (auto* stream = crt_open_stream_10049769("C:\\SierraUpdate.log", "at+")) {
        char message[0x2000];
        std::va_list arguments;
        va_start(arguments, format);
        wvsprintfA(message, format, arguments);
        va_end(arguments);
        crt_print_stream_100496fc(stream, "%s", message);
        crt_close_stream_1004967f(stream);
    }
}

void show_motd_window(FrameworkWindow& window, int command)
{
    if (auto* site = window.controlSite) {
        framework_method<BOOL (__thiscall*)(void*, int)>(site, 0xa0)(site, command);
    } else {
        ShowWindow(window.hwnd, command);
    }
}

void set_motd_window_text(FrameworkWindow& window, const char* text)
{
    if (auto* site = window.controlSite) {
        framework_method<void (__thiscall*)(void*, const char*)>(site, 0x80)(site, text);
    } else {
        SetWindowTextA(window.hwnd, text);
    }
}

void pump_motd_messages_10014050()
{
    const DWORD deadline = GetTickCount();
    do {
        MSG message;
        while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    } while (GetTickCount() < deadline);
}

struct MotdCheck;
MotdCheck* activeMotdCheck;

struct MotdCheck {
    UpdaterState* state;
    volatile BYTE abort = 0;
    volatile BYTE skip = 0;
    volatile BYTE running = 0;
    bool proceed;
    MotdRef systemText, productText;

    explicit MotdCheck(UpdaterState& state) : state(&state) { activeMotdCheck = this; }
    ~MotdCheck() { activeMotdCheck = nullptr; }
};
static_assert(sizeof(MotdCheck) == 0x10 && offsetof(MotdCheck, systemText) == 0x08);

// 1000F7E0 takes one owned AsyncOpPtr stack word. 1000BAB0 makes that
// extra reference before calling it. This completion is installed only on GetMOTDOp.
void __cdecl motd_completed_1000f7e0(MotdObject* retained)
{
    const MotdRef argument(retained);
    auto* check = activeMotdCheck;
    if (!check) return;
    if (!load_framework_field<BYTE>(retained, 0x39)) {
        auto* const operation = reinterpret_cast<MotdOperation*>(retained);
        if (load_framework_field<BYTE>(operation, 0xa9)) {
            MotdRef text;
            read_motd_payload_10028700(operation, nullptr, &text.object, 1);
            check->productText.assign(text.object);
        }
        if (load_framework_field<BYTE>(operation, 0xa8)) {
            MotdRef text;
            read_motd_payload_10028700(operation, nullptr, &text.object, 0);
            check->systemText.assign(text.object);
        }
        check->proceed = true;
    }
    check->running = 0;
}

struct MotdCompletion {
    struct Methods {
        void* (__fastcall* destroy)(MotdCompletion*, void*, unsigned);
        void (__fastcall* complete)(MotdCompletion*, void*, MotdObject*);
    };
    const Methods* methods;
    LONG references = 0;
    decltype(&motd_completed_1000f7e0) function = motd_completed_1000f7e0;
};
static_assert(sizeof(MotdCompletion) == 0xc);

void* __fastcall delete_motd_completion_1000bb30(MotdCompletion* completion, void*, unsigned flags)
{
    if (flags & 1) crt_free_1004be04(completion);
    return completion;
}

void __fastcall complete_motd_operation_1000bab0(MotdCompletion* completion, void*, MotdObject* operation)
{
    const MotdRef argument(operation);
    if (operation) InterlockedIncrement(&operation->references);
    completion->function(operation);
}

const MotdCompletion::Methods motdCompletionMethods{
    delete_motd_completion_1000bb30, complete_motd_operation_1000bab0
};

bool run_motd_check_1000f890(MotdCheck& check, bool showProgress)
{
    auto& state = *check.state;
    log_motd_100073f0(state, "Checking MotD...\n");
    auto* const parent = select_updater_parent_10002050(state);
    MotdDialogStorage<MotdProgressDialog, 0x268, construct_motd_progress_10001000,
                      destroy_motd_progress_100010c0> progress;
    auto& controls = *std::launder(progress.get());
    auto& window = controls.dialog.window;
    if (showProgress) {
        {
            MotdText title(message_dialog::loadUpdaterText(state, 0x232a));
            controls.abort = &check.abort;
            assign_motd_cstring_1005be01(controls.title.text, title.bytes);
            const auto resource = load_updater_dialog_10002570(state, 0x27da);
            const auto* data = static_cast<LPCDLGTEMPLATE>(LockResource(resource));
            auto* owner = parent ? parent : static_cast<FrameworkWindow*>(active_framework_window_10048907());
            create_dialog_indirect_1005821b(&controls.dialog, nullptr, data, owner, nullptr);
        }
        set_window_text_1005b472(controls.status.window, message_dialog::loadUpdaterText(state, 0x2367).c_str());
        auto& skip = controls.continueWithoutMotd.window;
        const auto label = message_dialog::loadUpdaterText(state, 0x236e);
        controls.skip = &check.skip;
        show_motd_window(skip, SW_SHOW);
        set_window_text_1005b472(skip, label.c_str());
        show_motd_window(window, SW_SHOWNORMAL);
    }

    check.running = 1;
    const DWORD start = GetTickCount();
    MotdRef operationRef;
    auto* operation = static_cast<MotdOperation*>(framework_allocate_1005c1eb(sizeof(MotdOperation)));
    if (operation) {
        try {
            MotdCountedText product(state.productName.c_str());
            operation = construct_motd_operation_10027e30(operation, nullptr, &product.text);
            operationRef.assign(reinterpret_cast<MotdObject*>(operation));
        } catch (...) {
            crt_free_1004be04(operation);
            throw;
        }
    }
    auto* completionStorage = framework_allocate_1005c1eb(sizeof(MotdCompletion));
    auto* completion = completionStorage
        ? ::new (completionStorage) MotdCompletion{&motdCompletionMethods} : nullptr;
    auto* currentCompletion = load_framework_field<MotdObject*>(operation, 0x20);
    MotdRef::assign(currentCompletion, reinterpret_cast<MotdObject*>(completion)); // 10012FB0
    store_framework_field(operation, 0x20, currentCompletion);
    if (const char* extra = state.extraConfig.c_str(); *extra) {
        assign_transport_text(operation->extra, extra, static_cast<std::uint32_t>(std::strlen(extra)));
    }
    auto* const transport = as_transport_operation(operation);
    start_transport_op_1002fd90(transport, nullptr, 1, state.motdTimeout); // 1002FE90
    bool timedOut = false;
    while (check.running) {
        const bool abort = check.abort != 0;
        const bool skip = !abort && check.skip != 0;
        const DWORD timeout = state.motdTimeout;
        timedOut = !abort && !skip && GetTickCount() > start + timeout;
        if (!abort && !skip && !timedOut) {
            pump_motd_messages_10014050();
            continue;
        }
        kill_transport_op_1002faa0(transport, nullptr, 1);
        check.running = 0;
        check.proceed = skip;
        if (abort) log_motd_100073f0(state, "Abort selected on MotD dialog\n");
        else if (skip) log_motd_100073f0(state, "MotD skipped\n");
        else log_motd_100073f0(state, "MotD download timed out (%d ms)\n", static_cast<int>(state.motdTimeout));
    }
    if (showProgress) show_motd_window(window, SW_HIDE);
    destroy_window_handle_100595e1(&window);

    if (timedOut) {
        const MotdText title(message_dialog::loadUpdaterText(state, 0x236d));
        const MotdText text(message_dialog::loadUpdaterText(state, 0x236c));
        MotdDialogStorage<MotdTimeoutDialog, 0x3bc, construct_motd_timeout_1000eff0,
                          destroy_motd_timeout_1000ef20> dialog(nullptr, &text.bytes, &title.bytes, 1u);
        const auto resource = load_updater_dialog_10002570(state, 0x27de);
        if (!dialog.base().parent) dialog.base().parent = parent;
        dialog.base().templateResource = resource;
        if (do_dialog_modal_10058519(&dialog.base()) == IDOK) check.proceed = true;
    }

    const auto payload = [](const MotdRef& ref) -> const char* {
        return ref.object ? load_framework_field<const char*>(ref.object, 8) : nullptr;
    };
    const char* const system = payload(check.systemText);
    const char* const product = payload(check.productText);
    const int systemLength = lstrlenA(system);
    const int productLength = lstrlenA(product);
    const int separator = systemLength && check.productText.object ? 2 : 0;
    if (const int length = systemLength + separator + productLength) {
        MotdText body;
        allocate_cstring_1005bb79(body.bytes, length);
        if (systemLength) std::memcpy(body.bytes, system, systemLength);
        if (separator) std::memcpy(body.bytes + systemLength, "\n\n", separator);
        if (productLength) std::memcpy(body.bytes + systemLength + separator, product, productLength);

        MotdDialogStorage<MotdBodyDialog, 0x344, construct_motd_body_1000fe70,
                          destroy_motd_body_1000ff60> dialog(nullptr, nullptr, body.bytes);
        const auto resource = load_updater_dialog_10002570(state, 0x27e1);
        if (!dialog.base().parent) dialog.base().parent = parent;
        dialog.base().templateResource = resource;
        if (do_dialog_modal_10058519(&dialog.base()) != IDOK) check.proceed = false;
    }
    return check.proceed;
}

unsigned __stdcall patch_version_thread_10012900(void* argument)
{
    return static_cast<unsigned>(check_patch_version_100116c0(static_cast<PatchCheck*>(argument)));
}

unsigned __stdcall patch_candidates_thread_10012910(void* argument)
{
    return static_cast<unsigned>(find_patch_candidates_10011ac0(static_cast<PatchCheck*>(argument)));
}

int run_patch_check_phase(PatchCheck& check, PatchCheckThread entry,
                          volatile BYTE& running, volatile int& status, unsigned& threadId)
{
    running = 1;
    const auto thread = reinterpret_cast<HANDLE>(
        crt_begin_thread_ex_1004a25e(nullptr, 0, entry, &check, 0, &threadId));
    while (running) {
        if (check.cancel) {
            TerminateThread(thread, 1);
            running = 0;
            status = -2;
        } else {
            pump_motd_messages_10014050();
        }
    }
    CloseHandle(thread);
    return status;
}

int run_patch_check_10012920(PatchCheck& check, bool showProgress, bool askForOptional)
{
    auto& state = *check.state;
    check.cancel = 0;
    MotdDialogStorage<MotdProgressDialog, 0x268, construct_motd_progress_10001000,
                      destroy_motd_progress_100010c0> progress;
    auto& controls = *std::launder(progress.get());
    const auto setStatus = [&](UINT id) {
        const MotdText text(message_dialog::loadUpdaterText(state, id));
        set_window_text_1005b472(controls.status.window, text.bytes);
    };
    if (showProgress) {
        auto* parent = select_updater_parent_10002050(state);
        {
            const MotdText title(message_dialog::loadUpdaterText(state, 0x232a));
            controls.abort = &check.cancel;
            assign_motd_cstring_1005be01(controls.title.text, title.bytes);
            const auto resource = load_updater_dialog_10002570(state, 0x27da);
            const auto* data = static_cast<LPCDLGTEMPLATE>(LockResource(resource));
            if (!parent) parent = static_cast<FrameworkWindow*>(active_framework_window_10048907());
            controls.dialog.dialogInit = nullptr;
            create_dialog_indirect_1005821b(&controls.dialog, nullptr, data, parent, nullptr);
        }
        setStatus(0x2328);
        show_motd_window(controls.dialog.window, SW_SHOWNORMAL);
    }

    unsigned threadId = 0;
    int result = run_patch_check_phase(check, patch_version_thread_10012900,
                                       check.versionRunning, check.versionStatus, threadId);
    if (result == 3) {
        if (!askForOptional) {
            result = 0;
        } else {
            bool declined;
            {
                const MotdText caption(message_dialog::loadUpdaterText(state, 0x2384));
                const MotdText text(message_dialog::loadUpdaterText(state, 0x2385));
                declined = SP_MessageBox(state.parentWindow, text.bytes, caption.bytes, MB_YESNO) == IDNO;
            }
            if (declined) {
                log_motd_100073f0(state, "User declined to look for optional updates.\n");
                result = 0;
            }
        }
    }
    if (result == 1 || result == 3) {
        if (showProgress) setStatus(0x2329);
        const int patchStatus = run_patch_check_phase(check, patch_candidates_thread_10012910,
                                                     check.patchRunning, check.patchStatus, threadId);
        if (result != 3 || patchStatus != 1) result = patchStatus;
    }
    if (showProgress) show_motd_window(controls.dialog.window, SW_HIDE);
    return result;
}

void clear_patch_candidates(PatchCheck& check) {
    auto* const head = check.patches;
    while (head->next != head) {
        auto* const node = head->next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        destroy_patch_check_entry_1000e610(node->entry);
        crt_free_1004be04(node);
        --check.patchCount;
    }
}

int check_for_patch_1000db80(UpdaterState& state, bool showProgress, bool askForOptional)
{
    PatchCheck check{nullptr, &state, static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&state)),
                     nullptr, 0, 0, 0, 0, 0, -1, -1, -1};
    auto* const sentinel = static_cast<PatchCheckNode*>(allocate_framework_cpp_1005c1eb(sizeof(PatchCheckNode)));
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    check.patches = sentinel;

    // The export has no unwind frame. Cleanup runs only after the worker returns.
    const int result = run_patch_check_10012920(check, showProgress, askForOptional);
    clear_patch_candidates(check);
    crt_free_1004be04(check.patches);
    auto* const operation = check.versionOperation;
    check.patches = nullptr;
    check.patchCount = 0;
    if (operation && InterlockedDecrement(&operation->references) <= 0)
        release_framework_object(operation, 0);
    return result;
}

// 1005BE51, 1005BDD4, 1005BCE3. Reuse storage only when it is private and large enough.
void assign_framework_text(char*& text, const char* source)
{
    const int length = source ? lstrlenA(source) : 0;
    const auto& header = cstring_header(text);
    if (header.references > 1 || length > header.capacity) {
        destroy_framework_string_1005bd0c(text);
        allocate_cstring_1005bb79(text, length);
    }
    std::memmove(text, source ? source : "", length);
    cstring_header(text).length = length;
    text[length] = '\0';
}

// 10057461, 1005BCB5. The retained input includes the terminator.
int erase_framework_text(char*& text, int first, int count)
{
    if (first < 0) first = 0;
    const int length = cstring_header(text).length;
    if (count <= 0 || first >= length) return length;
    if (cstring_header(text).references > 1) {
        auto* const shared = text;
        destroy_framework_string_1005bd0c(text);
        allocate_cstring_1005bb79(text, length);
        std::memmove(text, shared, length + 1);
    }
    std::memmove(text + first, text + first + count, length - first - count + 1);
    cstring_header(text).length = length - count;
    return length;
}

// 1005BA81. Locked strings are copied rather than shared.
char* copy_download_string(char* text)
{
    auto& header = cstring_header(text);
    if (header.references >= 0) {
        InterlockedIncrement(&header.references);
        return text;
    }
    char* copy = empty_cstring_chars_1007e2ec;
    assign_framework_text(copy, text);
    return copy;
}

// 10014240. A bare drive uses the drive type, not file attributes.
bool patch_folder_exists_10014240(char* folder)
{
    const int length = cstring_header(folder).length;
    if (!length) return false;
    const auto colon = find_framework_path_byte<true>(folder, ':');
    if (length == 2 && colon == folder + 1) return GetDriveTypeA(folder) != DRIVE_UNKNOWN;
    const auto attrs = GetFileAttributesA(folder);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

// 100142A0. Create missing parents before the leaf.
bool prepare_patch_folder_100142a0(char* folder)
{
    if (patch_folder_exists_10014240(folder)) return true;
    MotdText parent;
    parent.bytes = copy_download_string(folder);
    const auto separator = find_framework_path_byte<false>(parent.bytes, '\\');
    if (!separator) return false;
    const int index = static_cast<int>(separator - parent.bytes);
    erase_framework_text(parent.bytes, index, cstring_header(parent.bytes).length - index);
    return prepare_patch_folder_100142a0(parent.bytes) && CreateDirectoryA(folder, nullptr) != FALSE;
}

// 10008F70 lowercases the copy before keeping at most six bytes.
bool optional_description_uses_ftp(char* url)
{
    ProxyControlText prefix;
    prefix.text = copy_download_string(url);
    lower_download_host_1005c189(prefix);
    const int length = cstring_header(prefix.text).length;
    if (length > 6) erase_framework_text(prefix.text, 6, length - 6);
    return equal_optional_patch_text_100494eb(prefix.text, "ftp://") ||
           equal_optional_patch_text_100494eb(prefix.text, "ftp:\\\\");
}

// 10010510 / 10010550 have identical bodies. Both completion entries consume
// the retained argument and ignore a killed operation (+0x39).
void finish_optional_description(MotdObject* operation)
{
    const MotdRef argument(operation);
    if (load_framework_field<BYTE>(operation, 0x39)) return;
    if (auto* dialog = active_optional_patch_dialog_1008069c) {
        if (load_framework_field<DWORD>(operation, 0x34)) dialog->descriptionFailed = 1;
        else dialog->descriptionDownloaded = 1;
        dialog->descriptionPending = 0;
    }
}

void __cdecl complete_optional_http_10011480(MotdObject* operation) { finish_optional_description(operation); }
void __cdecl complete_optional_ftp_10011500(MotdObject* operation) { finish_optional_description(operation); }

TransportOperation* start_optional_description(MotdRef& reference, char* url, const char* path)
{
    const bool ftp = optional_description_uses_ftp(url);
    auto* storage = allocate_framework_cpp_1005c1eb(ftp ? 0x144 : 0x128);
    TransportOperation* operation = nullptr;
    if (storage) {
        try {
            const MotdCountedText address(url);
            operation = ftp ? construct_ftp_get_10026070(storage, nullptr, &address.text, 1)
                            : construct_http_get_1002a4b0(storage, nullptr, &address.text);
            reference.assign(reinterpret_cast<MotdObject*>(operation));
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    if (ftp) store_framework_field<BYTE>(operation, 0x139, 0);
    // 1000BB50 assigns the entire path to the constructor's empty output field.
    MotdCountedText output(path);
    auto* const destination = reinterpret_cast<CountedStartupText*>(
        reinterpret_cast<std::byte*>(operation) + (ftp ? 0xb0 : 0xac));
    if (ftp) {
        destination->bytes = std::exchange(output.text.bytes, nullptr);
        destination->length = output.text.length;
        destination->capacity = output.text.capacity;
    } else {
        assign_motd_counted(*destination, output.text);
    }

    auto* completionStorage = allocate_framework_cpp_1005c1eb(sizeof(MotdCompletion));
    auto* completion = completionStorage ? ::new (completionStorage) MotdCompletion{
        &motdCompletionMethods, 0, ftp ? complete_optional_ftp_10011500 : complete_optional_http_10011480
    } : nullptr;
    reinterpret_cast<MotdRef*>(reinterpret_cast<std::byte*>(operation) + 0x20)
        ->assign(reinterpret_cast<MotdObject*>(completion));
    start_transport_op_1002fd90(operation, nullptr, 1, INFINITE); // 1002FE90
    return operation;
}

} // namespace

namespace {

template<class T>
T& patch_operation_member(void* operation, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(operation) + offset);
}

std::string_view counted_patch_text(const SierraCountedString& text) {
    return {motd_counted_chars(text), text.length};
}

// 10002460 resets the shared address set and resolves the configured names in order.
void prepare_patch_directory_10002460(UpdaterState& state) {
    auto& context = *state.directoryContext;
    context.clear();
    for (const auto& name : state.directoryServers) {
        const auto* const colon = std::strchr(name.c_str(), ':');
        if (!colon) continue;
        MotdOwnedCountedText host(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(name.c_str())));
        assign_transport_text(host.text, name.c_str(), static_cast<std::uint32_t>(colon - name.c_str()));
        TransportNativeSocketAddress endpoint;
        construct_native_socket_address_1001e9d0(&endpoint, nullptr, &host.text,
            static_cast<USHORT>(crt_decimal_100494e0(colon + 1)));
        if (!endpoint.valid) continue;
        DirectoryServerContext::Endpoint address;
        std::memcpy(address.data(), &endpoint.address.sin_port, sizeof endpoint.address.sin_port);
        std::memcpy(address.data() + 2, &endpoint.address.sin_addr, sizeof endpoint.address.sin_addr);
        const std::lock_guard<std::recursive_mutex> lock(context.mutex);
        auto& endpoints = context.endpoints;
        if (std::find(endpoints.begin(), endpoints.end(), address) == endpoints.end())
            endpoints.push_back(address);
    }
}

template<class T, class Constructor, class... Args>
T* make_patch_operation(std::uint32_t size, Constructor construct, Args... args) {
    auto* const storage = framework_allocate_1005c1eb(size);
    if (!storage) return nullptr;
    try {
        return construct(storage, nullptr, args...);
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
}

void set_patch_extra_config(void* operation, const std::string& extra) {
    if (!extra.empty()) {
        MotdCountedText text(extra.c_str());
        assign_motd_counted(patch_operation_member<CountedStartupText>(operation, 0x98), text.text);
    }
}

struct PatchVersionSetNode {
    PatchVersionSetNode *left, *parent, *right;
    SierraCountedString key;
    BYTE color, isNil;
};
struct PatchVersionSet {
    DWORD marker;
    PatchVersionSetNode *head, *nil;
    BYTE duplicates;
    unsigned size;
};
static_assert(sizeof(PatchVersionSetNode) == 0x20 && sizeof(PatchVersionSet) == 0x14);

// The native sets and maps share the same head/nil links and color rules.
template<class Node>
void rotate_patch_tree(Node* head, Node* nil, Node* lower, bool left) {
    auto*& child = left ? lower->right : lower->left;
    auto* const upper = child;
    auto*& inner = left ? upper->left : upper->right;
    child = inner;
    if (inner != nil) inner->parent = lower;
    auto* const parent = lower->parent;
    upper->parent = parent;
    if (parent == head) head->parent = upper;
    else if (lower == parent->left) parent->left = upper;
    else parent->right = upper;
    inner = lower;
    lower->parent = upper;
}

template<class Node, class GetKey, class Construct>
Node* insert_patch_tree(Node* head, Node* nil, unsigned& size, bool duplicates,
                        std::string_view key, GetKey getKey, Construct construct) {
    auto* parent = head;
    bool left = true;
    for (auto* candidate = head->parent; candidate != nil;
         candidate = left ? candidate->left : candidate->right) {
        parent = candidate;
        const auto order = key.compare(getKey(*candidate));
        if (!order && !duplicates) return candidate;
        left = order < 0;
    }
    auto* node = construct(parent, nil);
    auto* const inserted = node;
    ++size;
    if (parent == head) {
        head->parent = head->left = head->right = node;
    } else if (left) {
        parent->left = node;
        if (parent == head->left) head->left = node;
    } else {
        parent->right = node;
        if (parent == head->right) head->right = node;
    }
    while (node != head->parent && !node->parent->color) {
        parent = node->parent;
        auto* grandparent = parent->parent;
        const bool parentOnLeft = parent == grandparent->left;
        auto* const uncle = parentOnLeft ? grandparent->right : grandparent->left;
        if (!uncle->color) {
            parent->color = uncle->color = 1;
            grandparent->color = 0;
            node = grandparent;
        } else {
            if (node == (parentOnLeft ? parent->right : parent->left)) {
                node = parent;
                rotate_patch_tree(head, nil, node, parentOnLeft);
                parent = node->parent;
                grandparent = parent->parent;
            }
            parent->color = 1;
            grandparent->color = 0;
            rotate_patch_tree(head, nil, grandparent, !parentOnLeft);
        }
    }
    head->parent->color = 1;
    return inserted;
}

void clear_patch_type_branch(PatchVersionSetNode* node, const PatchVersionSetNode* nil) {
    while (node != nil) {
        clear_patch_type_branch(node->right, nil);
        auto* const left = node->left;
        reset_counted_string_10017be0(node->key);
        crt_free_1004be04(node);
        node = left;
    }
}

// 10029480/10029360. Empty input clears the set. Empty comma-separated fields are keys.
void set_patch_types_10029480(PatchVersionOperation* operation, const CountedStartupText& input) {
    MotdOwnedCountedText lower(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&input)));
    lower_motd_counted_10031bc0(lower.text, input);
    auto& types = patch_operation_member<PatchVersionSet>(operation, 0xac);
    clear_patch_type_branch(types.head->parent, types.nil);
    types.head->parent = types.nil;
    types.head->left = types.head->right = types.head;
    types.size = 0;
    auto remaining = counted_patch_text(lower.text);
    if (remaining.empty()) return;
    for (;;) {
        const auto comma = remaining.find(',');
        const auto key = remaining.substr(0, comma);
        insert_patch_tree(types.head, types.nil, types.size, types.duplicates != 0, key,
            [](const auto& node) { return counted_patch_text(node.key); },
            [&](auto* parent, auto* nil) {
                auto* const storage = framework_allocate_1005c1eb(sizeof(PatchVersionSetNode));
                auto* const node = ::new (storage) PatchVersionSetNode{nil, parent, nil, {}};
                node->key.allocator = lower.text.allocator;
                try {
                    assign_transport_text(node->key, key.data(), static_cast<DWORD>(key.size()));
                } catch (...) {
                    crt_free_1004be04(node);
                    throw;
                }
                return node;
            });
        if (comma == remaining.npos) break;
        remaining.remove_prefix(comma + 1);
    }
}

const PatchVersionSetNode* find_patch_version(const PatchVersionSet& versions,
                                              const SierraCountedString& version) {
    const auto key = counted_patch_text(version);
    for (auto* node = versions.head->parent; node != versions.nil;) {
        const auto order = key.compare(counted_patch_text(node->key));
        if (!order) return node;
        node = order < 0 ? node->left : node->right;
    }
    return nullptr;
}

// 100292A0. Membership is byte-exact, not a numeric version comparison.
int classify_patch_version_100292a0(PatchVersionOperation* operation,
                                   const CountedStartupText& version) {
    const auto& versions = patch_operation_member<PatchVersionSet>(operation, 0xc0);
    if (!find_patch_version(versions, version)) return 0;
    return counted_patch_text(version) == counted_patch_text(
        patch_operation_member<CountedStartupText>(operation, 0xe8)) ? 2 : 1;
}

struct PatchDescriptionNode {
    PatchDescriptionNode *left, *parent, *right;
    PatchOwnedText<1> version, description;
    BYTE color, nil;
};
static_assert(sizeof(PatchDescriptionNode) == 0x30);

struct PatchDescriptionMap {
    DWORD flags;
    PatchDescriptionNode *head, *nil;
    DWORD duplicates, size;
};
static_assert(sizeof(PatchDescriptionMap) == 0x14);

// 10012C30. The candidate phase owns a copy of the version description tree.
class PatchDescriptions {
public:
    explicit PatchDescriptions(const PatchDescriptionMap& source) {
        try {
            nil_ = allocate_node(nullptr, 1, 1);
            head_ = allocate_node(nil_, 0, 0);
            head_->parent = copy_branch(source.head->parent, head_);
        } catch (...) {
            destroy();
            throw;
        }
    }
    ~PatchDescriptions() { destroy(); }
    PatchDescriptions(const PatchDescriptions&) = delete;
    PatchDescriptions& operator=(const PatchDescriptions&) = delete;

    const CountedStartupText* find(const SierraCountedString& version) const {
        const auto key = counted_patch_text(version);
        const PatchDescriptionNode* match = nullptr;
        for (auto* node = head_->parent; node != nil_;) {
            const auto order = key.compare(counted_patch_text(node->version.text));
            if (!order) match = node;
            node = order <= 0 ? node->left : node->right;
        }
        return match ? &match->description.text : nullptr;
    }

private:
    PatchDescriptionNode *head_ = nullptr, *nil_ = nullptr;

    PatchDescriptionNode* allocate_node(PatchDescriptionNode* parent, BYTE color, BYTE nil) {
        return ::new (framework_allocate_1005c1eb(sizeof(PatchDescriptionNode)))
            PatchDescriptionNode{nil_, parent, nil_, {}, {}, color, nil};
    }
    PatchDescriptionNode* copy_branch(const PatchDescriptionNode* source, PatchDescriptionNode* parent) {
        if (source->nil) return nil_;
        auto* const node = allocate_node(parent, source->color, 0);
        try {
            node->version.text.allocator = source->version.text.allocator;
            assign_motd_counted(node->version.text, source->version.text);
            node->description.text.allocator = source->description.text.allocator;
            assign_motd_counted(node->description.text, source->description.text);
            node->left = copy_branch(source->left, node);
            node->right = copy_branch(source->right, node);
        } catch (...) {
            destroy_branch(node);
            throw;
        }
        return node;
    }
    void destroy_branch(PatchDescriptionNode* node) {
        while (node != nil_) {
            destroy_branch(node->right);
            auto* const left = node->left;
            node->~PatchDescriptionNode();
            crt_free_1004be04(node);
            node = left;
        }
    }
    void destroy() {
        if (head_) destroy_branch(head_->parent);
        crt_free_1004be04(head_);
        crt_free_1004be04(nil_);
    }
};

PatchTreeNode* clone_candidate_attributes(PatchTree& destination, const PatchTree& source,
                                          PatchTreeNode* node, PatchTreeNode* parent) {
    if (node == source.nil) return destination.nil;
    auto* const copied = ::new (framework_allocate_1005c1eb(sizeof(PatchTreeNode)))
        PatchTreeNode{destination.nil, parent, destination.nil, {}, node->color, 0};
    try {
        copied->value.key.text.allocator = node->value.key.text.allocator;
        assign_motd_counted(copied->value.key.text, node->value.key.text);
        copied->value.target.object = node->value.target.object;
        if (auto* const object = copied->value.target.object)
            InterlockedIncrement(&object->references);
        copied->left = clone_candidate_attributes(destination, source, node->left, copied);
        copied->right = clone_candidate_attributes(destination, source, node->right, copied);
    } catch (...) {
        destination.destroy_branch(copied);
        throw;
    }
    return copied;
}

// 1002F320 copies the counted versions, wide name, payload reference, and attribute tree.
void copy_candidate_entry(OwnedPatchEntry& destination, const OwnedPatchEntry& source) {
    destination.first.text.allocator = source.first.text.allocator;
    assign_motd_counted(destination.first.text, source.first.text);
    destination.second.text.allocator = source.second.text.allocator;
    assign_motd_counted(destination.second.text, source.second.text);
    const auto& name = source.name.text;
    destination.name.text.allocator = name.allocator;
    if (name.length) {
        constexpr DWORD width = sizeof(wchar_t);
        if (name.length > 0x7ffffffd) throw_transport_string_length_10056720();
        const auto rounded = name.length | 0x1fu;
        const auto capacity = rounded <= 0x7ffffffd ? rounded : name.length;
        auto* const storage = static_cast<char*>(framework_allocate_1005c1eb(width * (capacity + 2)));
        storage[1] = 0;
        std::memcpy(storage + 2, name.bytes, width * name.length);
        std::memset(storage + 2 + width * name.length, 0, width);
        destination.name.text = {name.allocator, storage + 2, name.length, capacity};
    }
    destination.reserved30[0] = source.reserved30[0];
    destination.reserved30[1] = source.reserved30[1];
    if (auto* const object = source.target.object) InterlockedIncrement(&object->references);
    destination.target.object = source.target.object;
    auto& tree = destination.tree;
    tree.reserved = source.tree.reserved;
    tree.reserved0c = source.tree.reserved0c;
    tree.nil = ::new (framework_allocate_1005c1eb(sizeof(PatchTreeNode)))
        PatchTreeNode{nullptr, nullptr, nullptr, {}, 1, 1};
    tree.head = ::new (framework_allocate_1005c1eb(sizeof(PatchTreeNode)))
        PatchTreeNode{nullptr, tree.nil, nullptr, {}, 0, 0};
    tree.head->left = tree.head->right = tree.head;
    auto* const root = clone_candidate_attributes(tree, source.tree, source.tree.head->parent, tree.head);
    tree.head->parent = root;
    tree.size = source.tree.size;
    if (root != tree.nil) {
        auto* left = root;
        while (left->left != tree.nil) left = left->left;
        auto* right = root;
        while (right->right != tree.nil) right = right->right;
        tree.head->left = left;
        tree.head->right = right;
    }
}

void append_patch_check_entry(PatchCheck& check, const OwnedPatchEntry& source) {
    auto* const head = check.patches;
    auto* const node = ::new (framework_allocate_1005c1eb(sizeof(PatchCheckNode))) PatchCheckNode;
    node->next = head;
    node->previous = head->previous;
    auto* const field = ::new (node->entry) OwnedPatchEntry{};
    try {
        copy_candidate_entry(*field, source);
    } catch (...) {
        field->~OwnedPatchEntry();
        crt_free_1004be04(node);
        throw;
    }
    head->previous = node;
    node->previous->next = node;
    ++check.patchCount;
}

// 10025320 and 10025440/10025670. Required patches keep the highest target.
// For one required target, entries with an explicit source replace generic entries.
void select_patch_candidates(PatchCheck& check, PatchListOperation* operation,
                             const CountedStartupText& version, bool optional) {
    clear_patch_candidates(check);
    const auto* const head = patch_operation_member<PatchCheckNode*>(operation, 0x128);
    const auto& versions = patch_operation_member<PatchVersionSet>(operation, optional ? 0xc0 : 0xd4);
    const auto& minimum = patch_operation_member<CountedStartupText>(operation, 0xe8);
    using Compare = int (__cdecl*)(const SierraCountedString*, const SierraCountedString*);
    const auto compare = patch_operation_member<Compare>(operation, 0xf8);
    const SierraCountedString* best = nullptr;
    bool explicitSource = false;
    for (auto* node = head->next; node != head; node = node->next) {
        const auto& entry = *reinterpret_cast<const OwnedPatchEntry*>(node->entry);
        const auto& from = entry.first.text;
        const auto& to = entry.second.text;
        if (counted_patch_text(from) != counted_patch_text(version)
            && (from.length || compare(&to, &version) <= 0)) continue;
        if (optional) {
            if (find_patch_version(versions, to)) append_patch_check_entry(check, entry);
            continue;
        }
        if (compare(&to, &minimum) <= 0 || find_patch_version(versions, to)) continue;
        const auto order = best ? compare(&to, best) : 1;
        if (order < 0 || (!order && explicitSource && !from.length)) continue;
        if (order > 0 || (!explicitSource && from.length)) {
            clear_patch_candidates(check);
            best = &to;
            explicitSource = from.length != 0;
        }
        append_patch_check_entry(check, entry);
    }
}

// 10012DC0 and 10013660 insert a null value when the attribute is missing.
MotdObject* get_candidate_attribute(PatchTree& tree, const char* key) {
    const std::string_view name(key);
    auto* const node = insert_patch_tree(tree.head, tree.nil, tree.size,
        static_cast<BYTE>(tree.reserved0c) != 0, name,
        [](const auto& item) { return counted_patch_text(item.value.key.text); },
        [&](auto* parent, auto* nil) {
            auto* const storage = framework_allocate_1005c1eb(sizeof(PatchTreeNode));
            auto* const item = ::new (storage) PatchTreeNode{nil, parent, nil, {}};
            item->value.key.text.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(key));
            try {
                assign_transport_text(item->value.key.text, key, static_cast<DWORD>(name.size()));
            } catch (...) {
                crt_free_1004be04(item);
                throw;
            }
            return item;
        });
    auto* const payload = node->value.target.object;
    if (payload) InterlockedIncrement(&payload->references);
    return payload;
}

void assign_candidate_bytes(char*& destination, const MotdObject* payload) {
    const auto* const buffer = reinterpret_cast<const MotdByteBuffer*>(payload);
    MotdText text;
    if (buffer && buffer->length) {
        allocate_cstring_1005bb79(text.bytes, static_cast<int>(buffer->length));
        std::memcpy(text.bytes, buffer->bytes, buffer->length);
    }
    assign_motd_cstring_1005be01(destination, text.bytes);
}

// 1001227D..10012399. The native scan tests LF before CR and only accepts a prefix.
void read_candidate_details_url(char*& destination, const CountedStartupText& description) {
    constexpr char prefix[] = "urlds ";
    MotdText remaining;
    construct_framework_literal(remaining.bytes, motd_counted_chars(description));
    while (const int length = cstring_header(remaining.bytes).length) {
        MotdText line;
        assign_motd_cstring_1005be01(line.bytes, remaining.bytes);
        auto* const cr = find_framework_path_byte<true>(remaining.bytes, '\n')
            ? find_framework_path_byte<true>(remaining.bytes, '\r') : nullptr;
        if (cr) {
            const auto split = static_cast<int>(cr - remaining.bytes);
            erase_framework_text(line.bytes, split, length - split);
            erase_framework_text(remaining.bytes, 0, split + 1);
        } else {
            assign_motd_cstring_1005be01(remaining.bytes, empty_cstring_chars_1007e2ec);
        }
        if (find_framework_substring_1004c522(line.bytes, prefix) == line.bytes) {
            erase_framework_text(line.bytes, 0, sizeof prefix - 1);
            assign_motd_cstring_1005be01(destination, line.bytes);
            break;
        }
    }
}

void append_candidate_10011d20(UpdaterState& state, OwnedPatchEntry& entry,
                              const PatchDescriptions& descriptions) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(ValidationPatch));
    auto* const patch = storage ? ::new (storage) ValidationPatch{
        empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec,
        empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec,
        empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec, empty_cstring_chars_1007e2ec
    } : nullptr;
    const auto* const wideName = entry.name.text.bytes
        ? reinterpret_cast<const wchar_t*>(entry.name.text.bytes) : L"";
    {
        MotdText name;
        const auto capacity = 2 * lstrlenW(wideName);
        if (capacity) {
            allocate_cstring_1005bb79(name.bytes, capacity);
            WideCharToMultiByte(CP_ACP, 0, wideName, -1, name.bytes, capacity + 1, nullptr, nullptr);
            cstring_header(name.bytes).length = lstrlenA(name.bytes);
        }
        assign_motd_cstring_1005be01(patch->patchName, name.bytes);
    }
    MotdRef bitmap(get_candidate_attribute(entry.tree, "hostbmp"));
    if (bitmap.object) assign_candidate_bytes(patch->field08, bitmap.object);
    MotdRef hostName(get_candidate_attribute(entry.tree, "hostname"));
    if (hostName.object) assign_candidate_bytes(patch->hostName, hostName.object);
    if (!*patch->hostName) {
        MotdText fallback(message_dialog::loadUpdaterText(state, 0x237d));
        assign_motd_cstring_1005be01(patch->hostName, fallback.bytes);
    }
    MotdRef hostUrl(get_candidate_attribute(entry.tree, "hosturl"));
    if (hostUrl.object) assign_candidate_bytes(patch->field10, hostUrl.object);
    assign_framework_text(patch->targetVersion, motd_counted_chars(entry.second.text));
    assign_framework_text(patch->sourceVersion, motd_counted_chars(entry.first.text));
    if (const auto* description = descriptions.find(entry.second.text))
        read_candidate_details_url(patch->field20, *description);
    patch->visitHost = 0;
    MotdRef mustVisit(get_candidate_attribute(entry.tree, "mustvisit"));
    if (mustVisit.object && reinterpret_cast<const MotdByteBuffer*>(mustVisit.object)->bytes[0] == 1)
        patch->visitHost = 1;
    MotdRef hostText(get_candidate_attribute(entry.tree, "hosttxt"));
    if (hostText.object) assign_candidate_bytes(patch->hostText, hostText.object);
    if (!*patch->hostText) {
        MotdText prefix(message_dialog::loadUpdaterText(state, 0x232b));
        MotdText fallback;
        const auto prefixLength = cstring_header(prefix.bytes).length;
        const auto nameLength = cstring_header(patch->hostName).length;
        allocate_cstring_1005bb79(fallback.bytes, prefixLength + nameLength);
        std::memcpy(fallback.bytes, prefix.bytes, prefixLength);
        std::memcpy(fallback.bytes + prefixLength, patch->hostName, nameLength);
        assign_motd_cstring_1005be01(patch->hostText, fallback.bytes);
    }
    assign_candidate_bytes(patch->downloadPath, entry.target.object);
    patch->size = entry.reserved30[1];
    patch->checksum = entry.reserved30[0];
    state.validationPatches.append(patch);
}

} // namespace

int __fastcall check_patch_version_100116c0(PatchCheck* check) {
    auto& state = *check->state;
    log_motd_100073f0(state, "Checking version for %s\n", state.productName.c_str());
    check->versionStatus = -1;
    PatchVersionOperation* operation = nullptr;
    if (auto* const storage = framework_allocate_1005c1eb(0x124)) {
        try {
            MotdCountedText product(state.productName.c_str());
            prepare_patch_directory_10002460(state);
            operation = construct_patch_version_10029510(
                storage, nullptr, state.directoryContext.get(), &product.text);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    MotdRef::assign(check->versionOperation, reinterpret_cast<MotdObject*>(operation));
    {
        MotdCountedText types(state.patchTypes.c_str());
        set_patch_types_10029480(operation, types.text);
    }
    set_patch_extra_config(operation, state.extraConfig);
    if (start_transport_op_1002fd90(reinterpret_cast<TransportOperation*>(operation),
                                   nullptr, 2, state.versionTimeout) != 0) {
        log_motd_100073f0(state, "No version info returned.\n");
        check->versionStatus = -3;
    } else {
        const auto& current = state.currentVersion;
        const MotdCountedText version(current.c_str());
        switch (classify_patch_version_100292a0(operation, version.text)) {
        case 0:
            log_motd_100073f0(state, "Version %s is invalid.\n", current.c_str());
            assignConfigString(state.patchVersion, motd_counted_chars(
                patch_operation_member<CountedStartupText>(operation, 0xe8)));
            check->versionStatus = 1;
            break;
        case 1:
            log_motd_100073f0(state, "Version %s is valid (but not the latest).\n", current.c_str());
            state.patchVersion = current;
            check->versionStatus = 3;
            break;
        case 2:
            log_motd_100073f0(state, "Version %s is the latest.\n", current.c_str());
            state.patchVersion = current;
            check->versionStatus = 0;
            break;
        }
    }
    const int result = check->versionStatus;
    check->versionRunning = 0;
    return result;
}

int __fastcall find_patch_candidates_10011ac0(PatchCheck* check) {
    auto& state = *check->state;
    check->patchStatus = -4;
    state.validationPatches.clear();
    auto* const version = reinterpret_cast<PatchVersionOperation*>(check->versionOperation);
    auto* const operation = make_patch_operation<PatchListOperation>(0x130, construct_patch_list_10024ec0, version);
    MotdRef retained;
    retained.assign(reinterpret_cast<MotdObject*>(operation));
    set_patch_extra_config(operation, state.extraConfig);
    if (start_transport_op_1002fd90(reinterpret_cast<TransportOperation*>(operation),
                                   nullptr, 2, state.patchTimeout) == 0) {
        const bool optional = check->versionStatus == 3;
        {
            MotdCountedText current(state.currentVersion.c_str());
            select_patch_candidates(*check, operation, current.text, optional);
        }
        if (optional) {
            check->patchStatus = 0;
        } else if (check->patches->next != check->patches) {
            const auto& first = *reinterpret_cast<const OwnedPatchEntry*>(check->patches->next->entry);
            assignConfigString(state.patchVersion, motd_counted_chars(first.second.text));
        }
        const PatchDescriptions descriptions(patch_operation_member<PatchDescriptionMap>(version, 0xfc));
        for (auto* node = check->patches->next; node != check->patches; node = node->next) {
            append_candidate_10011d20(state, *reinterpret_cast<OwnedPatchEntry*>(node->entry), descriptions);
            check->patchStatus = 1;
        }
    }
    check->patchRunning = 0;
    return check->patchStatus;
}

void __fastcall show_optional_patch_details_10010c60(void* object)
{
    auto& dialog = *static_cast<OptionalPatchDialog*>(object);
    const auto list = dialog.patchList.list.window.hwnd;
    const auto row = SendMessageA(list, LB_GETCURSEL, 0, 0);
    if (row == LB_ERR) return;
    const auto* patch = reinterpret_cast<const ValidationPatch*>(SendMessageA(list, LB_GETITEMDATA, row, 0));
    if (!patch) return;

    const auto buttons = [&](BOOL enable) {
        enable_proxy_control_1005b52a(dialog.help.window, enable);
        enable_proxy_control_1005b52a(dialog.cancel.window, enable);
        enable_proxy_control_1005b52a(dialog.next.window, enable);
        enable_proxy_control_1005b52a(dialog.details.window, enable);
    };
    buttons(FALSE);
    auto& state = *dialog.state;
    volatile BYTE abort = 0;
    MotdProgressDialog progress;
    {
        ProxyControlText title;
        load_updater_string_10002790(&state, nullptr, &title.text, 0x113b);
        progress.abort = &abort;
        assign_motd_cstring_1005be01(progress.title.text, title.text);
        const auto resource = load_updater_dialog_10002570(updaterState(), 0x27da);
        const auto* data = static_cast<LPCDLGTEMPLATE>(LockResource(resource));
        progress.dialog.dialogInit = nullptr;
        create_dialog_indirect_1005821b(&progress.dialog, nullptr, data, &dialog.dialog.window, nullptr);
    }
    {
        ProxyControlText status;
        load_updater_string_10002790(&state, nullptr, &status.text, 0x113c);
        set_window_text_1005b472(progress.status.window, status.text);
    }
    show_motd_window(progress.dialog.window, SW_SHOWNORMAL);
    dialog.descriptionDownloaded = 0;
    dialog.descriptionFailed = 0;
    dialog.descriptionPending = 1;
    const DWORD start = GetTickCount();
    {
        const auto& folder = state.patchFolder();
        MotdText directory(folder);
        prepare_patch_folder_100142a0(directory.bytes);
    }
    MotdText url;
    url.bytes = copy_download_string(patch->field20);
    MotdText path;
    {
        // 1005BEB6 / 1005BF1C concatenate the counted folder and version before ".txt".
        const auto& folder = state.patchFolder();
        const auto versionLength = cstring_header(patch->targetVersion).length;
        const auto length = folder.size() + versionLength;
        allocate_cstring_1005bb79(path.bytes, static_cast<int>(length + 4));
        std::memcpy(path.bytes, folder.data(), folder.size());
        std::memcpy(path.bytes + folder.size(), patch->targetVersion, versionLength);
        std::memcpy(path.bytes + length, ".txt", 4);
    }
    auto& globals = updaterState();
    log_motd_100073f0(globals, "Downloading patch description file, %s, to %s\n", url.bytes, path.bytes);
    MotdRef transfer;
    auto* operation = start_optional_description(transfer, url.bytes, path.bytes);
    bool timedOut = false;
    while (dialog.descriptionPending) {
        if (abort || (timedOut = GetTickCount() > start + dialog.state->patchDescriptionTimeout)) {
            kill_transport_op_1002faa0(operation, nullptr, 1);
            dialog.descriptionPending = 0;
        } else {
            Sleep(50);
            pump_motd_messages_10014050();
        }
    }
    show_motd_window(progress.dialog.window, SW_HIDE);
    destroy_window_handle_100595e1(&progress.dialog.window);
    buttons(TRUE);

    if (dialog.descriptionDownloaded) {
        const auto& editor = globals.patchDescriptionExe; // 10011620
        char command[MAX_PATH];
        wsprintfA(command, "%s %s", editor.empty() ? "notepad.exe" : editor.c_str(), path.bytes);
        if (static_cast<int>(WinExec(command, SW_SHOW)) >= 32) return;
        wsprintfA(command, "notepad.exe %s", path.bytes);
        if (static_cast<int>(WinExec(command, SW_SHOW)) >= 32) return;
        ProxyControlText format, caption;
        load_updater_string_10002790(&globals, nullptr, &format.text, 0x113a);
        char error[2 * MAX_PATH];
        wsprintfA(error, format.text, path.bytes);
        load_updater_string_10002790(&globals, nullptr, &caption.text, 0x237c);
        SP_MessageBox(nullptr, error, caption.text, MB_OK);
    } else if (timedOut || dialog.descriptionFailed) {
        ProxyControlText caption, message;
        load_updater_string_10002790(&globals, nullptr, &caption.text, 0x237c);
        load_updater_string_10002790(&globals, nullptr, &message.text, timedOut ? 0x113d : 0x113e);
        SP_MessageBox(nullptr, message.text, caption.text, MB_OK);
    }
}

namespace {

constexpr int retry_download = -5;

// 100141F0 tests the CString length before opening the file.
DWORD validation_file_size(char* path)
{
    if (!cstring_header(path).length) return 0;
    const auto file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                  FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return 0;
    const DWORD size = GetFileSize(file, nullptr);
    CloseHandle(file);
    return size;
}

// 10023760 maps WON status codes to names. Unlisted codes print as signed decimals.
const char* fetch_status_name_10023760(int status, char (&unknown)[48])
{
    if (const auto* const name = nr2003::runtime::find_won_status_name(status)) return name;
    wsprintfA(unknown, status >= -2999 && status <= -2900 ? "DBProxyServ_GameSpecificError%d" : "%d", status);
    return unknown;
}

// 10004EF0 invalidates the painted progress rectangle in its parent's coordinates.
void invalidate_fetch_progress(const FetchProgressPaint& progress)
{
    const auto parent = GetParent(progress.window);
    RECT bounds{};
    GetWindowRect(progress.window, &bounds);
    POINT topLeft{bounds.left, bounds.top}, bottomRight{bounds.right, bounds.bottom};
    ScreenToClient(parent, &topLeft);
    ScreenToClient(parent, &bottomRight);
    bounds = {topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
    InvalidateRect(parent, &bounds, FALSE);
}

void replace_fetch_token(std::string& text, const char* token, const char* value)
{
    const auto width = std::strlen(token);
    for (;;) {
        auto position = text.find('%');
        while (position != std::string::npos &&
               _strnicmp(text.c_str() + position, token, width) != 0)
            position = text.find('%', position + 1);
        if (position == std::string::npos) return;
        text.replace(position, width, value);
    }
}

void format_fetch_byte_count_10014380(DWORD value, char (&digits)[32])
{
    const int signedValue = static_cast<int>(value);
    if (!value) {
        std::strcpy(digits, "0");
        return;
    }
    char* out = digits;
    if (signedValue < 0) {
        *out++ = '-';
        value = 0u - value;
    }
    std::setlocale(LC_ALL, "");
    const int sep = *std::localeconv()->mon_thousands_sep;
    const auto ones = value % 1000, thousands = (value / 1000) % 1000;
    const auto millions = (value / 1000000) % 1000, billions = value / 1000000000;
    if (billions)
        wsprintfA(out, "%u%c%03u%c%03u%c%03u", billions, sep, millions, sep, thousands, sep, ones);
    else if (millions)
        wsprintfA(out, "%u%c%03u%c%03u", millions, sep, thousands, sep, ones);
    else if (thousands)
        wsprintfA(out, "%u%c%03u", thousands, sep, ones);
    else
        wsprintfA(out, "%u", ones);
}

void update_fetch_progress_100099a0(FetchDownloadDialog& fetch, DWORD total, DWORD received)
{
    if (fetch.aborting) return;
    auto& paint = fetch.progressPaint;
    paint.minimum = 0;
    paint.maximum = total;
    invalidate_fetch_progress(paint);
    paint.position = received;
    invalidate_fetch_progress(paint);

    const DWORD elapsed = GetTickCount() - fetch.startTick;
    if (!total) total = received;
    const int percent = received ? static_cast<int>(static_cast<std::int64_t>(100.0 * received / total)) : 0;
    const int seconds = percent ? 1 - static_cast<int>((elapsed * 100.0 / percent - elapsed) * -0.001) : 0;

    std::string caption;
    char digits[32];
    if (total != received) {
        if (!seconds || seconds >= 86400) {
            caption = message_dialog::loadUpdaterText(*fetch.state, 0x7da);
        } else {
            const int hours = seconds / 3600, minutes = seconds / 60 % 60, remainder = seconds % 60;
            const UINT id = hours >= 2 ? 0x7f9 : hours ? 0x7fa :
                            minutes >= 2 ? 0x7fb : minutes ? 0x7fc : 0x7fd;
            caption = message_dialog::loadUpdaterText(*fetch.state, id);
            wsprintfA(digits, "%d", hours);
            replace_fetch_token(caption, "%HOURS%", digits);
            wsprintfA(digits, "%d", minutes);
            replace_fetch_token(caption, "%MINUTES%", digits);
            wsprintfA(digits, "%d", remainder);
            replace_fetch_token(caption, "%SECONDS%", digits);
        }
    }
    set_window_text_1005b472(fetch.progressCaption.window, caption.c_str());

    caption = message_dialog::loadUpdaterText(*fetch.state, 0x7df);
    wsprintfA(digits, "%d", percent);
    replace_fetch_token(caption, "%PERCENT_DONE%", digits);
    format_fetch_byte_count_10014380(received, digits);
    replace_fetch_token(caption, "%RECEIVED%", digits);
    format_fetch_byte_count_10014380(total, digits);
    replace_fetch_token(caption, "%TOTAL_SIZE%", digits);
    set_window_text_1005b472(fetch.timeRemaining.window, caption.c_str());
}

// 10009010 receives a retained RecvChunkOp. Its +44 holds the receive operation.
void __cdecl fetch_progress_10009010(MotdObject* chunk)
{
    const MotdRef retained(chunk);
    const auto* const receive = chunk ? load_framework_field<const void*>(chunk, 0x44) : nullptr;
    if (auto* const fetch = active_fetch_download_10080694; fetch && receive) {
        const DWORD total = fetch->patchFtp.operation
            ? fetch->state->activeValidationPatch->size - fetch->resumedBytes
            : load_framework_field<DWORD>(receive, 0x74);
        update_fetch_progress_100099a0(*fetch, total, load_framework_field<DWORD>(receive, 0x78));
    }
}

void set_fetch_host_bitmap_100097a0(FetchDownloadDialog& fetch)
{
    if (fetch.hostImage) DeleteObject(fetch.hostImage);
    const auto* const path = fetch.temporaryPath.text;
    fetch.hostImage = *path
        ? static_cast<HBITMAP>(LoadImageA(nullptr, path, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE))
        : nullptr;
    if (!fetch.hostImage)
        fetch.hostImage = static_cast<HBITMAP>(LoadImageA(builtinResourceModule(), MAKEINTRESOURCEA(0x516),
                                                          IMAGE_BITMAP, 0, 0, 0));
    auto& image = fetch.hostImageControl.window;
    if (fetch.hostImage) {
        SendMessageA(image.hwnd, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(fetch.hostImage));
        RECT bounds{};
        GetClientRect(image.hwnd, &bounds);
        if (bounds.bottom > 40 || bounds.right > 308) {
            log_motd_100073f0(updaterState(), "Host bitmap (%s) image too large, disabled\n", path);
            SendMessageA(image.hwnd, STM_SETIMAGE, IMAGE_BITMAP, 0);
            DeleteObject(fetch.hostImage);
            fetch.hostImage = nullptr;
        }
    }
    show_dialog_item(&fetch.host.window, fetch.hostImage ? SW_HIDE : SW_SHOW);
    show_dialog_item(&image, fetch.hostImage ? SW_SHOW : SW_HIDE);
}

// 1000AF20 and 1000AFC0 both dispatch to 1000A770.
void __cdecl finish_fetch_banner(MotdObject* operation)
{
    const MotdRef retained(operation);
    if (load_framework_field<BYTE>(operation, 0x39)) return;
    if (auto* const fetch = active_fetch_download_10080694) {
        if (!load_framework_field<DWORD>(operation, 0x34)) set_fetch_host_bitmap_100097a0(*fetch);
        fetch->bannerFinished = 1;
    }
}

std::string fetch_profile_path(UpdaterState& state)
{
    auto path = state.patchFolder();
    path += "PatchSettings.cfg";
    return path;
}

void show_fetch_error(FetchDownloadDialog& fetch, const MotdObject* operation, bool ftp, int status)
{
    UINT message;
    bool useReply = false, useStatusName = false;
    int reply = 0;
    if (status == WSAECONNREFUSED) message = 0x7e6;
    else if (ftp) {
        switch (status) {
        case 0x186f8: message = 0x7f3; break;
        case 0x186f9:
            reply = load_framework_field<int>(operation, 0x104);
            switch (reply) {
            case 500: message = 0x7f7; break;
            case 530: message = 0x7f8; break;
            case 550: message = 0x7f6; break;
            default: message = 0x7f2; useReply = true; break;
            }
            break;
        case 0x186fa: message = 0x7f4; break;
        default: message = 0x7f1; useStatusName = true; break;
        }
    } else {
        switch (status) {
        case 0x186fb: message = 0x7e7; break;
        case 0x186fc:
            reply = load_framework_field<int>(operation, 0x114);
            switch (reply) {
            case 404: message = 0x7ed; break;
            case 421: message = 0x7fe; break;
            default: message = 0x7ec; useReply = true; break;
            }
            break;
        case 0x186fd: message = 0x7e8; break;
        case 0x186fe: message = 0x7e9; break;
        default: message = 0x7eb; useStatusName = true; break;
        }
    }
    ProxyControlText title, body;
    load_updater_string_10002790(fetch.state, nullptr, &title.text, 0x7ea);
    load_updater_string_10002790(fetch.state, nullptr, &body.text, message);
    if (useReply || useStatusName) {
        char formatted[1024], unknown[48];
        if (useReply) wsprintfA(formatted, body.text, reply);
        else wsprintfA(formatted, body.text, fetch_status_name_10023760(status, unknown));
        assign_framework_text(body.text, formatted);
    }
    show_fetch_prompt_1000ee00(fetch, body, title, 0);
}

// 100090E0 / 10009EB0 and 10009180 / 1000A310 differ only in error text.
template<bool Ftp>
void __cdecl finish_fetch_patch(MotdObject* operation)
{
    const MotdRef retained(operation);
    if (load_framework_field<BYTE>(operation, 0x39)) return;
    auto* const fetch = active_fetch_download_10080694;
    if (!fetch) return;
    stop_fetch_timer(*fetch);
    auto& state = *fetch->state;
    auto* const patch = state.activeValidationPatch;
    const int status = load_framework_field<int>(operation, 0x34);
    if (status == 0) {
        const DWORD total = fetch->progressPaint.maximum;
        update_fetch_progress_100099a0(*fetch, total, total);
        if (patch)
            WritePrivateProfileStringA("PatchList", "DefaultHost", patch->hostName, fetch_profile_path(state).c_str());
        fetch->ready = 1;
    } else if (!fetch->aborting) {
        state.patchFile.clear();
        if (patch) ++patch->failures;
        show_fetch_error(*fetch, operation, Ftp, status);
    }
    if (!fetch->prompting && !fetch->aborting)
        PostMessageA(fetch->dialog.window.hwnd, finishFetchMessage,
                     status == 0 ? IDCANCEL : static_cast<WPARAM>(retry_download), 0);
    fetch->patchFinished = 1;
}

TransportOperation* make_fetch_get(FetchTransferRef& reference, const char* url, bool ftp)
{
    auto* const storage = allocate_framework_cpp_1005c1eb(ftp ? 0x144 : 0x128);
    TransportOperation* operation = nullptr;
    if (storage) {
        try {
            const MotdCountedText address(url);
            operation = ftp ? construct_ftp_get_10026070(storage, nullptr, &address.text, 1)
                            : construct_http_get_1002a4b0(storage, nullptr, &address.text);
            reference.assign(operation);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    } else {
        reference.assign(nullptr);
    }
    return operation;
}

void set_fetch_output(TransportOperation* operation, bool ftp, const char* path)
{
    auto* const field = reinterpret_cast<SierraCountedString*>(
        reinterpret_cast<std::byte*>(operation) + (ftp ? 0xb0 : 0xac));
    assign_transport_text(*field, path, static_cast<std::uint32_t>(std::strlen(path)));
}

MotdCompletion* make_fetch_completion(decltype(MotdCompletion::function) callback)
{
    auto* const storage = allocate_framework_cpp_1005c1eb(sizeof(MotdCompletion));
    return storage ? ::new (storage) MotdCompletion{&motdCompletionMethods, 0, callback} : nullptr;
}

void set_fetch_completion(TransportOperation* operation, decltype(MotdCompletion::function) callback)
{
    auto* const completion = make_fetch_completion(callback);
    auto* const slot = reinterpret_cast<MotdRef*>(reinterpret_cast<std::byte*>(operation) + 0x20);
    slot->assign(reinterpret_cast<MotdObject*>(completion));
}

void prepare_fetch_resume(FetchDownloadDialog& fetch, const ValidationPatch& patch, char* output)
{
    auto& state = *fetch.state;
    const auto profile = fetch_profile_path(state);
    char suffix[29], existing[MAX_PATH];
    const int length = wsprintfA(suffix, " - %d - %d", static_cast<int>(patch.size),
                                 static_cast<int>(patch.checksum));
    std::string expected;
    const auto versionLength = std::strlen(state.patchVersion.c_str());
    expected.reserve(versionLength + length);
    expected.append(state.patchVersion.c_str(), versionLength);
    expected.append(suffix, length);
    GetPrivateProfileStringA("FtpPatchInto", output, "", existing, MAX_PATH, profile.c_str());
    if (lstrcmpA(existing, expected.c_str()) == 0) fetch.resumedBytes = validation_file_size(output);
    else DeleteFileA(output);
    WritePrivateProfileStringA("FtpPatchInto", output, expected.c_str(), profile.c_str());
}

} // namespace

void __fastcall start_fetch_transfers_1000a7a0(FetchDownloadDialog* object)
{
    auto& fetch = *object;
    auto& state = *fetch.state;
    auto* const patch = state.activeValidationPatch;
    if (!patch) return;

    MotdText leaf;
    leaf.bytes = copy_download_string(patch->downloadPath);
    const auto* separator = find_framework_path_byte<false>(leaf.bytes, '/');
    if (!separator) separator = find_framework_path_byte<false>(leaf.bytes, '\\');
    if (separator) erase_framework_text(leaf.bytes, 0, static_cast<int>(separator - leaf.bytes + 1));
    else assign_framework_text(leaf.bytes, "Update.exe");

    // 100140C0 returns the original temp filename, not its extension-replaced copy.
    char temporaryFolder[MAX_PATH]{}, temporaryFile[MAX_PATH]{};
    GetTempPathA(MAX_PATH, temporaryFolder);
    GetTempFileNameA(temporaryFolder, "FS", 0, temporaryFile);
    DeleteFileA(temporaryFile);
    assign_framework_text(fetch.temporaryPath.text, temporaryFile);

    const auto& folder = state.patchFolder();
    {
        MotdText directory(folder);
        prepare_patch_folder_100142a0(directory.bytes);
    }
    MotdText output;
    const auto leafLength = cstring_header(leaf.bytes).length;
    allocate_cstring_1005bb79(output.bytes, static_cast<int>(folder.size()) + leafLength);
    std::memcpy(output.bytes, folder.data(), folder.size());
    std::memcpy(output.bytes + folder.size(), leaf.bytes, leafLength);
    state.patchFile.assign(output.bytes, cstring_header(output.bytes).length);

    const bool bannerFtp = optional_description_uses_ftp(patch->field08);
    if (bannerFtp) DeleteFileA(fetch.temporaryPath.text);
    auto* const banner = make_fetch_get(bannerFtp ? fetch.bannerFtp : fetch.bannerHttp, patch->field08, bannerFtp);
    set_fetch_output(banner, bannerFtp, fetch.temporaryPath.text);
    set_fetch_completion(banner, finish_fetch_banner);
    start_transport_op_1002fd90(banner, nullptr, 1, INFINITE); // 1002FE90

    fetch.startTick = GetTickCount();
    fetch.resumedBytes = 0;
    const bool patchFtp = optional_description_uses_ftp(patch->downloadPath);
    if (patchFtp) prepare_fetch_resume(fetch, *patch, output.bytes);
    auto* const operation = make_fetch_get(patchFtp ? fetch.patchFtp : fetch.patchHttp, patch->downloadPath, patchFtp);
    if (patchFtp) store_framework_field<BYTE>(operation, 0x139, 1);
    set_fetch_output(operation, patchFtp, output.bytes);
    auto* const progress = reinterpret_cast<TransportCompletion*>(make_fetch_completion(fetch_progress_10009010));
    if (patchFtp) set_ftp_get_progress_10026780(operation, nullptr, progress, 10000);
    else set_http_get_progress_1002a8f0(operation, nullptr, progress, 10000);
    set_fetch_completion(operation, patchFtp ? finish_fetch_patch<true> : finish_fetch_patch<false>);
    start_transport_op_1002fd90(operation, nullptr, 1, INFINITE);
}

namespace {

// 1000EE00 and 1000F0D0 use the same dialog class as the MotD timeout.
INT_PTR prompt_invalid_download(UpdaterState& state, UINT textId)
{
    const MotdText title(message_dialog::loadUpdaterText(state, 0x2334));
    const MotdText text(message_dialog::loadUpdaterText(state, textId));
    auto* const parent = select_updater_parent_10002050(state);
    MotdDialogStorage<MotdTimeoutDialog, 0x3bc, construct_motd_timeout_1000eff0,
                      destroy_motd_timeout_1000ef20> warning(nullptr, &text.bytes, &title.bytes, 4u);
    const auto resource = load_updater_dialog_10002570(state, 0x27de);
    if (!warning.base().parent) warning.base().parent = parent;
    warning.base().templateResource = resource;
    return do_dialog_modal_10058519(&warning.base());
}

int run_selected_download()
{
    int result;
    run_download_1000dc10(&result);
    return result;
}

int visit_selected_download(const void* selected, UpdaterState& state, FrameworkWindow* parent)
{
    log_motd_100073f0(state, "Update requires user to visit host: %s\n",
                    load_framework_field<const char*>(selected, 4));
    char* leaf = copy_download_string(load_framework_field<char*>(selected, 0x14));
    const char* separator = find_framework_path_byte<false>(leaf, '/');
    if (!separator) separator = find_framework_path_byte<false>(leaf, '\\');
    if (separator) {
        erase_framework_text(leaf, 0, static_cast<int>(separator - leaf + 1));
    } else {
        assign_framework_text(leaf, "Update.exe");
    }
    {
        MotdText folder(state.patchFolder());
        prepare_patch_folder_100142a0(folder.bytes);
    }
    state.patchFile.assign(state.patchFolder());
    state.patchFile.append(leaf, cstring_header(leaf).length);

    INT_PTR status;
    {
        MotdDialogStorage<VisitDownloadHostDialog, 0x2ec, construct_visit_download_host_10017eb0,
                          destroy_visit_download_host_10017fa0> lifetime(nullptr, &state);
        setup_visit_download_host_10018060(lifetime.get(), nullptr, parent);
        status = do_dialog_modal_10058519(&lifetime.get()->dialog);
    }
    destroy_framework_string_1005bd0c(leaf);
    if (status == -2) return -2;
    return status == IDCANCEL ? -6 : retry_download;
}

int fetch_selected_download(const void* selected, UpdaterState& state, FrameworkWindow* parent)
{
    log_motd_100073f0(state, "Host Selected: %s\n", load_framework_field<const char*>(selected, 4));
    MotdDialogStorage<FetchDownloadDialog, 0x4e0, construct_fetch_download_10009220,
                      destroy_fetch_download_10009430> lifetime(nullptr, &state);
    auto* const dialog = std::launder(lifetime.get());
    setup_fetch_download_10009670(dialog, nullptr, parent);
    const auto status = do_dialog_modal_10058519(&dialog->dialog);
    if (status == -2) return -2;
    return status == IDCANCEL ? run_selected_download() : retry_download;
}

// 1000E1E0. Retry reconstructs the selector but keeps the original parent.
int download_patch_1000e1e0(UpdaterState& state)
{
    auto* const parent = select_updater_parent_10002050(state);
    for (;;) {
        MotdDialogStorage<DownloadSourceDialog, 0x4e8, construct_download_source_10016640,
                          destroy_download_source_10016790> lifetime(nullptr, &state);
        const auto& dialog = *lifetime.get();
        auto* const base = &lifetime.base();
        const auto resource = load_updater_dialog_10002570(state, 0x27d8);
        if (!base->parent) base->parent = parent;
        base->templateResource = resource;
        if (do_dialog_modal_10058519(base) == IDCANCEL) return -2;

        const auto* const selected = dialog.selected;
        MotdText existing;
        existing.bytes = copy_download_string(dialog.existingFile.text);
        const auto length = cstring_header(existing.bytes).length;
        int result;
        if (length) {
            log_motd_100073f0(state, "Attempting use existing download: %s\n", existing.bytes);
            state.patchFile.assign(existing.bytes, length);
            result = run_selected_download();
        } else if (selected && selected->visitHost) {
            result = visit_selected_download(selected, state, parent);
        } else {
            result = fetch_selected_download(selected, state, parent);
        }
        if (result != retry_download) return result;
    }
}

// 1000D990 uses the same message dialog and template as the timeout prompt.
int show_message_box_1000d990(HWND owner, const char* text, const char* caption, UINT type)
{
    auto& state = updaterState();
    auto* const configured = select_updater_parent_10002050(state);
    const auto show = [&](FrameworkWindow* parent, bool detach) {
        auto dialog = [&] {
            ProxyControlText title;
            construct_motd_cstring_1005bd36(title.text, caption);
            ProxyControlText message;
            construct_motd_cstring_1005bd36(message.text, text);
            return MotdTimeoutDialog(&message.text, &title.text, type);
        }();
        const auto resource = load_updater_dialog_10002570(state, 0x27de);
        set_dialog_resource_10058483(&dialog.dialog, nullptr, resource, parent);
        const auto result = do_dialog_modal_10058519(&dialog.dialog);
        if (detach) detach_window_10058e30(parent);
        return static_cast<int>(result);
    };
    if (configured && configured->hwnd == owner) return show(configured, false);

    struct BorrowedParent {
        FrameworkWindow window;
        BorrowedParent() { construct_window_10058a14(&window); }
        ~BorrowedParent() noexcept(false) {
            if (window.hwnd) detach_window_10058e30(&window);
            destroy_window_10059424(&window);
        }
    } parent;
    attach_window_10058df7(&parent.window, nullptr, owner);
    return show(&parent.window, true);
}

} // namespace

bool __cdecl run_download_1000dc10(int* result)
{
    auto& state = updaterState();
    auto* const patch = state.activeValidationPatch;
    if (patch) {
        auto* parent = select_updater_parent_10002050(state);
        MotdDialogStorage<ValidateDownloadDialog, 0x1e0, construct_validate_download_1000d2f0,
                          destroy_validate_download_1000d390> progress;
        {
            MotdText title(message_dialog::loadUpdaterText(state, 0x2335));
            if (title.bytes != empty_cstring_chars_1007e2ec)
                progress.get()->title.text = copy_download_string(title.bytes);
            const auto resource = load_updater_dialog_10002570(state, 0x27dd);
            const auto* data = static_cast<LPCDLGTEMPLATE>(LockResource(resource));
            if (!parent) parent = static_cast<FrameworkWindow*>(active_framework_window_10048907());
            progress.base().dialogInit = nullptr;
            create_dialog_indirect_1005821b(&progress.base(), nullptr, data, parent, nullptr);
        }
        show_motd_window(progress.base().window, SW_SHOW);
        {
            const MotdText text(message_dialog::loadUpdaterText(state, 0x2336));
            set_motd_window_text(progress.get()->label.window, text.bytes);
        }

        MotdText path;
        if (const auto length = state.patchFile.size()) {
            allocate_cstring_1005bb79(path.bytes, static_cast<int>(length));
            std::memcpy(path.bytes, state.patchFile.data(), length);
        }
        log_motd_100073f0(state, "Validating update file: %s\n", path.bytes);
        const DWORD expectedSize = patch->size;
        const DWORD expectedChecksum = patch->checksum;
        const DWORD size = validation_file_size(path.bytes);
        const auto checksum = patchFileChecksum_10007300(path.bytes, 0xffffffffu);
        show_motd_window(progress.base().window, SW_HIDE);

        UINT textId;
        if (size != expectedSize) {
            log_motd_100073f0(state, "Validation failed, expected %d bytes, file is %d\n",
                             static_cast<int>(expectedSize), static_cast<int>(size));
            textId = 0x2332;
        } else if (expectedChecksum && checksum != expectedChecksum) {
            log_motd_100073f0(state, "Validation failed, incorrect checksum\n");
            textId = 0x2333;
        } else {
            log_motd_100073f0(state, "Validation succeeded\n");
            *result = 2;
            return true;
        }
        ++patch->failures;
        const auto response = prompt_invalid_download(state, textId);
        if (response == IDYES) {
            DeleteFileA(path.bytes);
            *result = retry_download;
            return false;
        }
        if (response == IDNO) {
            *result = -2;
            return false;
        }
    }
    *result = retry_download;
    return false;
}

bool check_message_of_the_day(UpdaterState& state, bool showProgress)
{
    MotdCheck check(state);
    return run_motd_check_1000f890(check, showProgress);
}

} // namespace sierra_pt

using sierra_pt::updaterState;

extern "C" void __cdecl SP_AddDirectoryServer(const char* server)
{
    // 0x1000D670 appends raw names. Lookup resolves them later at 0x10002460.
    std::string name;
    sierra_pt::assignConfigString(name, server);
    updaterState().directoryServers.push_back(std::move(name));
}

extern "C" int __cdecl SP_CheckForPatch(bool showProgress, bool askForOptional)
{
    return sierra_pt::check_for_patch_1000db80(updaterState(), showProgress, askForOptional);
}

extern "C" bool __cdecl SP_CheckMessageOfTheDay(bool showProgress)
{
    return sierra_pt::check_message_of_the_day(updaterState(), showProgress);
}

extern "C" bool __cdecl SP_ConfigureProxy()
{
    return sierra_pt::configure_proxy_1000d8b0(updaterState());
}

extern "C" int __cdecl SP_DownloadPatch()
{
    return sierra_pt::download_patch_1000e1e0(updaterState());
}

extern "C" bool __cdecl SP_SelectOptionalPatch()
{
    return sierra_pt::select_optional_patch_1000e180(updaterState());
}

extern "C" void __cdecl SP_ClearDirectoryServers()
{
    auto& state = updaterState();
    state.directoryServers.clear();
    state.directoryContext->clear();
}

extern "C" int __cdecl SP_GetPatchFile(char* destination, int capacity)
{
    const auto& file = updaterState().patchFile;
    const auto length = static_cast<int>(file.size());
    // 0x1000E540 reports the full length even when nothing fits.
    lstrcpyA(destination, length < capacity ? file.c_str() : "");
    return length;
}

extern "C" int __cdecl SP_GetPatchVersion(char* destination, int capacity)
{
    const auto& version = updaterState().patchVersion;
    if (static_cast<int>(version.size()) < capacity) {
        lstrcpyA(destination, version.c_str());
        return static_cast<int>(std::strlen(destination));
    }

    // 0x1000E4E0 uses strncpy and then writes the final terminator.
    const auto limit = static_cast<std::size_t>(capacity) - 1;
    std::size_t copied = 0;
    for (; copied < limit && version[copied] != '\0'; ++copied) {
        destination[copied] = version[copied];
    }
    std::memset(destination + copied, 0, limit - copied + 1);
    return static_cast<int>(copied);
}

extern "C" void __cdecl SP_SetCurrentVersion(const char* version)
{
    sierra_pt::assignConfigString(updaterState().currentVersion, version);
}

extern "C" BOOL __cdecl SP_SetCustomResourceDll(const char* name)
{
    return updaterState().setCustomResourceDll(name);
}

extern "C" void __cdecl SP_SetDebug(int enabled)
{
    updaterState().debug = enabled == 1;
}

extern "C" void __cdecl SP_SetDisplayName(const char* name)
{
    sierra_pt::assignConfigString(updaterState().displayName, name);
}

extern "C" void __cdecl SP_SetDownloadDlgHelpCallback(sierra_pt::HelpCallback callback)
{
    updaterState().downloadHelp = callback;
}

extern "C" void __cdecl SP_SetLanguage(const char* config)
{
    sierra_pt::assignConfigString(updaterState().extraConfig, config);
}

extern "C" BOOL __cdecl SP_SetLanguageDll(const char* name)
{
    return updaterState().setLanguageDll(name);
}

extern "C" void __cdecl SP_SetMotdTimeout(DWORD milliseconds)
{
    updaterState().motdTimeout = milliseconds;
}

extern "C" void __cdecl SP_SetOptionalPatchDlgHelpCallback(sierra_pt::HelpCallback callback)
{
    updaterState().optionalPatchHelp = callback;
}

extern "C" void __cdecl SP_SetParentWindow(HWND window)
{
    // 0x10002030 detaches the cached wrapper on clear, not the caller's window.
    auto& state = updaterState();
    state.parentWindow = window;
    if (!window) sierra_pt::select_updater_parent_10002050(state);
}

extern "C" void __cdecl SP_SetPatchDescriptionExe(const char* name)
{
    sierra_pt::assignConfigString(updaterState().patchDescriptionExe, name);
}

extern "C" void __cdecl SP_SetPatchDescriptionTimeout(DWORD milliseconds)
{
    updaterState().patchDescriptionTimeout = milliseconds;
}

extern "C" void __cdecl SP_SetPatchFolder(const char* folder)
{
    updaterState().setPatchFolder(folder);
}

extern "C" void __cdecl SP_SetPatchTimeout(DWORD milliseconds)
{
    updaterState().patchTimeout = milliseconds;
}

extern "C" void __cdecl SP_SetPatchTypes(const char* types)
{
    sierra_pt::assignConfigString(updaterState().patchTypes, types);
}

extern "C" void __cdecl SP_SetProductName(const char* name)
{
    sierra_pt::assignConfigString(updaterState().productName, name);
}

extern "C" void __cdecl SP_SetProxyDlgHelpCallback(sierra_pt::HelpCallback callback)
{
    updaterState().proxyHelp = callback;
}

extern "C" void __cdecl SP_SetSelectDlgHelpCallback(sierra_pt::HelpCallback callback)
{
    updaterState().selectHelp = callback;
}

extern "C" void __cdecl SP_SetVersionTimeout(DWORD milliseconds)
{
    updaterState().versionTimeout = milliseconds;
}

extern "C" void __cdecl SP_SetVisitHostDlgHelpCallback(sierra_pt::HelpCallback callback)
{
    updaterState().visitHostHelp = callback;
}

extern "C" int __cdecl SP_MessageBox(HWND owner, const char* text, const char* caption, UINT type)
{
    return sierra_pt::show_message_box_1000d990(owner, text, caption, type);
}
