#include "rts_profile_file_open.h"

namespace nr::physics {
namespace {

template<class T> T volatile& field(void* value, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(value) + offset);
}

// These fragments retain the native bounded scan and DWORD/BYTE copy access widths.
std::uint32_t scan_bytes(const char* text) {
    std::uint32_t count;
    __asm {
        mov edi, text
        or ecx, -1
        xor eax, eax
        repne scasb
        not ecx
        mov count, ecx
    }
    return count;
}

void copy_bytes(char* output, const char* input, std::uint32_t bytes) {
    __asm {
        mov edi, output
        mov esi, input
        mov edx, bytes
        mov ecx, edx
        shr ecx, 2
        rep movsd
        mov ecx, edx
        and ecx, 3
        rep movsb
    }
}

void append_name(char* buffer, const char* name) {
    const auto bytes = scan_bytes(name);
    auto* end = buffer + scan_bytes(buffer) - 1u;
    copy_bytes(end, name, bytes);
}

void* method(void* object, std::uint32_t offset) {
    return field<void*>(field<void*>(object), offset);
}

}

// rts.dll 100073E0, 321 bytes. Preserve partial output state and exact-zero deletion.
std::uint32_t __cdecl rts_file_open_native_100073e0(void**, const char*) {
    char buffer[0x408];
    if (rts_file_get_directory_10006140(buffer) != 1) buffer[0] = 0;
    const char* name;
    // /GS can copy pointer parameters before the native directory callback.
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov name, eax
    }
    auto* end = buffer + scan_bytes(buffer) - 1u;
    field<std::uint16_t>(end) = field<std::uint16_t>(rts_file_path_separator_1002b30c);
    const auto prefix = scan_bytes(buffer) - 1u;
    append_name(buffer, name);
    void* memory;
    if (rts_memory_allocate_1000c530(&memory, 0x922) == 0 || field<void*>(&memory) == nullptr) return 0;
    auto* file = reinterpret_cast<RtsRawFileOpaque*>(field<void*>(&memory))->construct_10007350(buffer, prefix);
    if (file == nullptr) return 0;
    auto result = file->open_10006e80(name, 0, 0);
    if (result == 1) {
        field<std::uint8_t>(file, 0x110) = static_cast<std::uint8_t>(result);
        auto* storage = reinterpret_cast<std::uint8_t*>(file) + 0x11d;
        field<void*>(file, 0x115) = storage;
        field<void*>(file, 0x119) = storage;
        void** slot;
        __asm {
            mov eax, dword ptr [ebp + 0x08]
            mov slot, eax
        }
        field<std::uint32_t>(file, 0x111) = 0;
        field<std::uint8_t>(file, 0x921) = 0;
        field<void*>(slot) = file;
        if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_file_open_log_1002b310, name);
        result = file->prepare_100078a0(0);
    }
    if (result == 0) {
        using Delete = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Delete>(method(file, 0))(file, 1);
    }
    return result;
}

// rts.dll 10009430, 700 bytes. The original callback controls retry and directory restoration.
std::uint32_t __cdecl rts_profile_open_shared_10009430(void**, const char*) {
    std::uint32_t attempt = 0;
    volatile std::uint32_t callback_result = 0;
    volatile std::uint8_t first_callback = 1;
    RtsFailedLoadCallback volatile callback = nullptr;
    rts_file_get_failed_callback_100063d0(const_cast<RtsFailedLoadCallback*>(&callback));
    const char* name;
    // Read the original x86 argument only after the actual callback getter.
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov name, eax
    }
    volatile std::uint32_t saved_attempt = 0;
    std::uint32_t drive;
    void* memory;
    char buffer[0x408];
    for (;;) {
        if (rts_file_get_drive_100062c0(&drive) == 1) {
            if (rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_primary_drive_1003deec)) == 1) {
                void** slot;
                __asm {
                    mov eax, dword ptr [ebp + 0x08]
                    mov slot, eax
                }
                if (rts_file_open_raw_100064c0(slot, name) == 1) break;
            }
            if (field<std::uint8_t>(rts_file_alternate_enabled_1003def0) != 0 &&
                field<std::uint8_t>(rts_file_alternate_active_1003def8) != 0 &&
                rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_alternate_drive_1003def4)) == 1) {
                void** slot;
                __asm {
                    mov eax, dword ptr [ebp + 0x08]
                    mov slot, eax
                }
                if (rts_file_open_raw_100064c0(slot, name) == 1) break;
            }
            if (rts_file_get_directory_10006140(buffer) != 1) buffer[0] = 0;
            auto* end = buffer + scan_bytes(buffer) - 1u;
            field<std::uint16_t>(end) = field<std::uint16_t>(rts_archive_path_separator_1002b42e);
            const auto prefix = scan_bytes(buffer) - 1u;
            append_name(buffer, name);
            if (rts_memory_allocate_1000c530(&memory, 0x129) != 0 && field<void*>(&memory) != nullptr) {
                auto* file = reinterpret_cast<RtsArchiveFileOpaque*>(field<void*>(&memory))->construct_100085b0(buffer, prefix);
                if (file != nullptr) {
                    const auto primary = field<std::uint32_t>(rts_file_primary_drive_1003deec);
                    void** slot;
                    __asm {
                        mov eax, dword ptr [ebp + 0x08]
                        mov slot, eax
                    }
                    field<void*>(slot) = file;
                    bool opened = file->open_100092a0(primary, name) == 1;
                    if (!opened && field<std::uint8_t>(rts_file_alternate_enabled_1003def0) != 0 &&
                        field<std::uint8_t>(rts_file_alternate_active_1003def8) != 0 &&
                        file->open_100092a0(field<std::uint32_t>(rts_file_alternate_drive_1003def4), name) == 1) {
                        if (rts_file_get_directory_10006140(buffer) != 1) buffer[0] = 0;
                        end = buffer + scan_bytes(buffer) - 1u;
                        field<std::uint16_t>(end) = field<std::uint16_t>(rts_archive_alternate_separator_1002b430);
                        const auto alternate_prefix = scan_bytes(buffer) - 1u;
                        append_name(buffer, name);
                        using SetPath = void (__thiscall*)(void*, const char*, std::uint32_t);
                        reinterpret_cast<SetPath>(method(file, 0x2c))(file, buffer, alternate_prefix);
                        opened = true;
                    }
                    if (opened) {
                        if (field<std::uint32_t>(file, 0x110) != 0) file->allocate_buffer_10008660();
                        break;
                    }
                    using Delete = void (__thiscall*)(void*, std::uint32_t);
                    reinterpret_cast<Delete>(method(file, 0))(file, 1);
                }
            }
            void** slot;
            __asm {
                mov eax, dword ptr [ebp + 0x08]
                mov slot, eax
            }
            const auto restore_drive = field<std::uint32_t>(&drive);
            field<void*>(slot) = nullptr;
            rts_file_set_drive_10006980(restore_drive);
            attempt = saved_attempt;
        }
        if (callback != nullptr) {
            if (first_callback != 0) {
                first_callback = 0;
                rts_file_push_directory_10007f50();
            }
            do {
                const auto result = callback(attempt);
                ++attempt;
                callback_result = result;
            } while (callback_result == 1);
            saved_attempt = attempt;
        }
        if (callback_result == 0) {
            if (first_callback == 0) rts_file_pop_directory_10007fc0();
            return 0;
        }
    }
    if (first_callback == 0) rts_file_pop_directory_10007fc0();
    return 1;
}

}
