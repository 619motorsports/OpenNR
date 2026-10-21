#include "rts_file_create.h"
#include "../network/rts_runtime_file_lifecycle.h"

namespace nr::physics {
char rts_file_close_log_1002b2cc[6] = "close";
char rts_file_create_log_1002b2d4[7] = "create";

namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
nr2003::network::RtsOpenFilePool* pool() {
    return reinterpret_cast<nr2003::network::RtsOpenFilePool*>(nr2003::network::rts_file_pool_1003bd80);
}
}

// rts.dll 10005660, 5 bytes. The native entry tail-jumps to the complete creator.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005660(std::uint32_t, std::uint32_t) {
    __asm jmp rts_file_create_10006df0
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

// rts.dll 10006D60, 136 bytes. A failed fclose clears the stream but retains active state.
std::uint32_t RtsRawFileOpaque::close_10006d60() {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    if (field<std::uint8_t>(this, 0x110) == 0) return 1;
    auto* stream = field<RtsFile*>(this, 0x108);
    if (stream != nullptr) {
        const auto result = rts_fclose(stream);
        field<RtsFile*>(this, 0x108) = nullptr;
        if (result != 0) return 0;
    }
    if (rts_file_log_enabled_10007a70() != 0) {
        using Name = const char* (__thiscall*)(void*);
        auto* table = field<void**>(this, 0);
        auto* name = reinterpret_cast<Name>(*reinterpret_cast<void* volatile*>(table + 10))(this);
        rts_file_log_10007a80(rts_file_close_log_1002b2cc, name);
    }
    pool()->remove_100079d0(this);
    field<std::uint8_t>(this, 0x110) = 0;
    return 1;
}

// rts.dll 10006D40, 32 bytes. Capture active state before the first table transition.
void RtsRawFileOpaque::destroy_10006d40() {
    const auto active = field<std::uint8_t>(this, 0x110);
    field<const std::uintptr_t*>(this, 0) = rts_file_stream_table_10025284;
    if (active != 0) close_10006d60();
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
}

// rts.dll 10007B20, 32 bytes. Read the native flags BYTE before the table store.
RtsRawFileOpaque* RtsRawFileOpaque::delete_base_10007b20(std::uint32_t flags) {
    const auto bits = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    if ((bits & 1u) != 0) rts_memory_free_1000c5b0(this);
    return this;
}

// rts.dll 10007B40, 34 bytes. Read the actual flags BYTE after the destructor callback.
RtsRawFileOpaque* RtsRawFileOpaque::delete_stream_10007b40(std::uint32_t flags) {
    destroy_10006d40();
    const auto bits = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((bits & 1u) != 0 && this != nullptr) rts_memory_free_1000c5b0(this);
    return this;
}

}
