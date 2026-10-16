#include "rts_file_dispatch_closure.h"
#include "../network/rts_runtime_file_lifecycle.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 10006FF0, 139 bytes. Capture the name after allocation and reload the output after registry callbacks.
std::uint32_t __cdecl rts_file_open_mode_10006ff0(void** output, const char* name) {
    void* memory;
    if (rts_memory_allocate_1000c530(&memory, 0x111) == 0) return 0;
    auto* allocation = *reinterpret_cast<RtsRawFileOpaque* volatile*>(&memory);
    if (allocation == nullptr) return 0;
    const auto* filename = *reinterpret_cast<const char* volatile*>(&name);
    auto* file = allocation->construct_base_10006cf0(filename, 0);
    if (file == nullptr) return 0;
    if (file->open_10006e80(filename, 2, 0) != 1) {
        using Delete = RtsRawFileOpaque* (__thiscall*)(void*, std::uint32_t);
        auto* table = field<void**>(file, 0);
        reinterpret_cast<Delete>(*reinterpret_cast<void* volatile*>(table))(file, 1);
        return 0;
    }
    reinterpret_cast<nr2003::network::RtsOpenFilePool*>(nr2003::network::rts_file_pool_1003bd80)->add_10007940(file, filename);
    auto* slot = *reinterpret_cast<void** volatile*>(&output);
    field<std::uint8_t>(file, 0x110) = 1;
    *reinterpret_cast<void* volatile*>(slot) = file;
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_file_mode_log_1002b2f8, filename);
    return 1;
}

// rts.dll 10007080, 139 bytes. Capture the name after allocation and reload the output after registry callbacks.
std::uint32_t __cdecl rts_file_open_mode_10007080(void** output, const char* name) {
    void* memory;
    if (rts_memory_allocate_1000c530(&memory, 0x111) == 0) return 0;
    auto* allocation = *reinterpret_cast<RtsRawFileOpaque* volatile*>(&memory);
    if (allocation == nullptr) return 0;
    const auto* filename = *reinterpret_cast<const char* volatile*>(&name);
    auto* file = allocation->construct_base_10006cf0(filename, 0);
    if (file == nullptr) return 0;
    if (file->open_10006e80(filename, 8, 0) != 1) {
        using Delete = RtsRawFileOpaque* (__thiscall*)(void*, std::uint32_t);
        auto* table = field<void**>(file, 0);
        reinterpret_cast<Delete>(*reinterpret_cast<void* volatile*>(table))(file, 1);
        return 0;
    }
    reinterpret_cast<nr2003::network::RtsOpenFilePool*>(nr2003::network::rts_file_pool_1003bd80)->add_10007940(file, filename);
    auto* slot = *reinterpret_cast<void** volatile*>(&output);
    field<std::uint8_t>(file, 0x110) = 1;
    *reinterpret_cast<void* volatile*>(slot) = file;
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_file_mode_log_1002b300, filename);
    return 1;
}

// rts.dll 10005A60 and 10005A80, five bytes each. Preserve actual incoming words through the native tail jumps.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005a60(std::uint32_t, std::uint32_t) {
    __asm jmp rts_file_open_mode_10006ff0
}
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005a80(std::uint32_t, std::uint32_t) {
    __asm jmp rts_file_open_mode_10007080
}

// rts.dll 10005E50, 42 bytes. Retain all fclose result bits except the success BYTE.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005e50(std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        push ebx
        push offset rts_file_exists_mode_1002b2a0
        push eax
        xor bl, bl
        call rts_open_stream_100172b5
        add esp, 8
        test eax, eax
        jz missing
        push eax
        call rts_fclose
        add esp, 4
        mov al, 1
        pop ebx
        ret
    missing:
        mov al, bl
        pop ebx
        ret
    }
}

// rts.dll 10006330, 15 bytes. The canonical callback view remains unsized.
std::uint32_t __cdecl rts_directory_raw_10006330(std::uint32_t callback) {
    *reinterpret_cast<volatile std::uint32_t*>(rts_file_failed_load_callback_1003bdf0) = callback;
    return 1;
}

}
