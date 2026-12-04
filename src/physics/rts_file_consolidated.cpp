#include "rts_file_scalar_read.h"
#include "rts_startup_providers.h"
#include "rts_file_create.h"
#include "../network/rts_runtime_file_lifecycle.h"
#include "../network/rts_message_format.h"
#include "rts_directory_operation.h"
#include "rts_file_mutations.h"

// === src/physics/rts_file_scalar_read.cpp ===
namespace nr::physics {
// rts.dll 10006720, 100067A0, and 100067C0. Only the full status word 1 means success.
std::uint32_t __cdecl rts_read_float_10006720(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 4) == 1;
}

std::uint32_t __cdecl rts_read_uint8_100067a0(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 1) == 1;
}

std::uint32_t __cdecl rts_read_uint16_100067c0(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 2) == 1;
}

// rts.dll 10006A60, 9 bytes. Virtual slot 0x28 returns the file name.
const char* __cdecl rts_file_name_10006a60(void* file) {
    using GetNameFn = const char* (__thiscall*)(void*);
    const auto* vtable = *reinterpret_cast<const std::uint8_t* const*>(file);
    return (*reinterpret_cast<const GetNameFn*>(vtable + 0x28))(file);
}
}

// === src/physics/rts_file_create.cpp ===
namespace nr::physics {

namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
nr2003::network::RtsOpenFilePool* pool() {
    return reinterpret_cast<nr2003::network::RtsOpenFilePool*>(nr2003::network::rts_file_pool_1003bd80);
}
}

// rts.dll 10005660, 5 bytes.
std::uint32_t __cdecl rts_directory_raw_10005660(std::uint32_t output, std::uint32_t name) {
    return rts_file_create_10006df0(reinterpret_cast<void**>(output), reinterpret_cast<const char*>(name));
}

// rts.dll 10006DF0, 139 bytes. Registry exhaustion does not change native creation success.
std::uint32_t __cdecl rts_file_create_10006df0(void** output, const char* name) {
    void* memory;
    if (rts_memory_allocate_1000c530(&memory, 0x111) == 0) return 0;
    auto* allocation = *reinterpret_cast<RtsRawFileOpaque* volatile*>(&memory);
    if (allocation == nullptr) return 0;
    const auto* filename = *reinterpret_cast<const char* volatile*>(&name);
    auto* file = allocation->construct_base_10006cf0(filename, 0);
    if (file == nullptr) return 0;
    if (file->open_10006e80(filename, 0, 1) != 1) {
        using Delete = RtsRawFileOpaque* (__thiscall*)(void*, std::uint32_t);
        auto* table = field<void**>(file, 0);
        reinterpret_cast<Delete>(*reinterpret_cast<void* volatile*>(table))(file, 1);
        return 0;
    }
    pool()->add_10007940(file, filename);
    auto* slot = *reinterpret_cast<void** volatile*>(&output);
    field<std::uint8_t>(file, 0x110) = 1;
    *reinterpret_cast<void* volatile*>(slot) = file;
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_file_create_log_1002b2d4, filename);
    return 1;
}

// rts.dll 10006D60, 136 bytes.
std::uint32_t RtsRawFileOpaque::close_10006d60() {
    const auto mode = field<std::uint32_t>(this, 0x10c);
    if (mode != 0 && mode != 1 && mode != 2) return 0;
    if (field<std::uint8_t>(this, 0x110) != 0) {
        auto* stream = field<RtsFile*>(this, 0x108);
        if (stream != nullptr) {
            const auto close_status = rts_fclose(stream);
            field<void*>(this, 0x108) = nullptr;
            if (close_status != 0) return 0;
        }
        if (rts_file_log_enabled_10007a70() != 0) {
            using GetName = const char* (__thiscall*)(void*);
            auto* table = field<void**>(this, 0);
            const auto* name = reinterpret_cast<GetName>(*reinterpret_cast<void* volatile*>(table + 10))(this);
            rts_file_log_10007a80(rts_file_close_log_1002b2cc, name);
        }
        pool()->remove_100079d0(this);
        field<std::uint8_t>(this, 0x110) = 0;
    }
    return 1;
}

// rts.dll 10006D40, 32 bytes.
void RtsRawFileOpaque::destroy_10006d40() {
    const auto open = field<std::uint8_t>(this, 0x110);
    field<const std::uintptr_t*>(this, 0) = rts_file_stream_table_10025284;
    if (open != 0) close_10006d60();
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
}

// rts.dll 10007B20, 32 bytes. Read the native flags BYTE before the table store.
RtsRawFileOpaque* RtsRawFileOpaque::delete_base_10007b20(std::uint32_t flags) {
    const auto bits = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    if ((bits & 1u) != 0) rts_memory_free_1000c5b0(this);
    return this;
}

// rts.dll 10007B40, 34 bytes.
RtsRawFileOpaque* RtsRawFileOpaque::delete_stream_10007b40(std::uint32_t flags) {
    destroy_10006d40();
    if ((static_cast<std::uint8_t>(flags) & 1u) != 0 && this != nullptr) {
        rts_memory_free_1000c5b0(this);
    }
    return this;
}

}

// === src/physics/rts_file_registry.cpp ===
namespace nr::physics {
}

namespace nr2003::network {

// rts.dll 10007940, 133 bytes. The native pool has twenty packed five-byte slots.
std::uint32_t RtsOpenFilePool::add_10007940(void* file, const char* name) {
    auto* slot = reinterpret_cast<volatile std::uint8_t*>(this);
    for (std::uint32_t index = 0; index != 20; ++index, slot += 5) {
        if (slot[4] == 0) {
            slot[4] = 1;
            *reinterpret_cast<void* volatile*>(slot) = file;
            return 1;
        }
    }
    char buffer[512];
    if (name == nullptr) rts_format_buffer_100166e0(buffer, nr::physics::rts_file_pool_unknown_error_1002b338);
    else rts_format_buffer_100166e0(buffer, nr::physics::rts_file_pool_named_error_1002b380, name);
    return 0;
}

// rts.dll 100079D0, 38 bytes. Remove every matching slot with an exact active BYTE of one.
void RtsOpenFilePool::remove_100079d0(void* file) {
    auto* target = *reinterpret_cast<void* volatile*>(&file);
    auto* slot = reinterpret_cast<volatile std::uint8_t*>(this);
    for (std::uint32_t index = 0; index != 20; ++index, slot += 5) {
        if (slot[4] == 1 && *reinterpret_cast<void* volatile*>(slot) == target) {
            slot[4] = 0;
            *reinterpret_cast<void* volatile*>(slot) = nullptr;
        }
    }
}

}

// === src/physics/rts_file_operation_dispatch.cpp ===
namespace nr::physics {
namespace {

template <typename Fn>
Fn vtable_slot(void* object, std::size_t byte_offset) {
    const auto* vtable = *reinterpret_cast<const std::uint8_t* const*>(object);
    return *reinterpret_cast<const Fn*>(vtable + byte_offset);
}

}

// rts.dll 10005870, 9 bytes. Virtual dispatch to slot 0x20.
std::uint32_t __cdecl rts_directory_raw_10005870(std::uint32_t object) {
    using Method = std::uint32_t (__thiscall*)(void*);
    auto* self = reinterpret_cast<void*>(object);
    return vtable_slot<Method>(self, 0x20)(self);
}

// rts.dll 10005A90, 25 bytes. Virtual dispatch to slot 0x0c with three arguments.
std::uint32_t __cdecl rts_directory_raw_10005a90(
    std::uint32_t object, std::uint32_t arg1, std::uint32_t arg2, std::uint32_t arg3) {
    using Method = std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto* self = reinterpret_cast<void*>(object);
    return vtable_slot<Method>(self, 0x0c)(self, arg1, arg2, arg3);
}

// rts.dll 10005AD0, 15 bytes. Virtual dispatch to slot 0x1c.
std::uint32_t __cdecl rts_directory_raw_10005ad0(std::uint32_t object, std::uint32_t arg1) {
    using Method = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    auto* self = reinterpret_cast<void*>(object);
    return vtable_slot<Method>(self, 0x1c)(self, arg1);
}

// rts.dll 10005AE0, 15 bytes. Virtual dispatch to slot 0x18.
std::uint32_t __cdecl rts_directory_raw_10005ae0(std::uint32_t object, std::uint32_t arg1) {
    using Method = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    auto* self = reinterpret_cast<void*>(object);
    return vtable_slot<Method>(self, 0x18)(self, arg1);
}

// rts.dll 10005B30, 20 bytes. Virtual dispatch to slot 0x10 with two arguments.
std::uint32_t __cdecl rts_directory_raw_10005b30(
    std::uint32_t object, std::uint32_t arg1, std::uint32_t arg2) {
    using Method = std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t);
    auto* self = reinterpret_cast<void*>(object);
    return vtable_slot<Method>(self, 0x10)(self, arg1, arg2);
}

}

// === src/physics/rts_file_mutations.cpp ===
namespace nr::physics {

// rts.dll 10005670, 24 bytes. Retain the complete DWORD success result.
std::uint32_t __cdecl rts_directory_raw_10005670(std::uint32_t source, std::uint32_t destination) {
    return rts_rename_crt_1001706f(reinterpret_cast<const char*>(source), reinterpret_cast<const char*>(destination)) == 0;
}

// rts.dll 10005690, 19 bytes.
std::uint32_t __cdecl rts_directory_raw_10005690(std::uint32_t path) {
    return rts_delete_crt_1001709d(reinterpret_cast<const char*>(path)) == 0;
}

// rts.dll 100058A0, 19 bytes.
std::uint32_t __cdecl rts_directory_raw_100058a0(std::uint32_t path) {
    return rts_create_directory_crt_100170d2(reinterpret_cast<const char*>(path)) == 0;
}

}

// === src/physics/rts_file_mutations_crt.cpp ===
namespace nr::physics {

// rts.dll 1001706F, 46 bytes. A zero last-error value retains the native success path.
std::int32_t __cdecl rts_rename_crt_1001706f(const char* source, const char* destination) {
    const auto error = MoveFileA(source, destination) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 1001709D, 42 bytes.
std::int32_t __cdecl rts_delete_crt_1001709d(const char* path) {
    const auto error = DeleteFileA(path) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 100170D2, 44 bytes.
std::int32_t __cdecl rts_create_directory_crt_100170d2(const char* path) {
    const auto error = CreateDirectoryA(path, nullptr) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

}
