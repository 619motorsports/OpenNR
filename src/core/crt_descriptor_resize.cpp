#include "crt_stream_open.h"
#include "crt_heap.h"
#include "crt_heap_startup.h"

namespace nr2003::core {

// NR2003.exe 006D9BED, 97 bytes. This locked entry reads the descriptor before mode validation.
std::int32_t __cdecl crt_set_descriptor_mode_locked_006d9bed(std::int32_t descriptor, std::int32_t mode) {
    auto* const page = crt_descriptor_blocks_00faeb80[descriptor >> 5];
    auto* const flags = reinterpret_cast<volatile std::uint8_t*>(&page[descriptor & 31].flags);
    const auto old = *flags;
    std::uint8_t updated;
    if (mode == 0x8000) updated = old & 0x7f;
    else if (mode == 0x4000) updated = old | 0x80;
    else { *thread_errno_006d0586() = 22; return -1; }
    *flags = updated;
    return old & 0x80 ? 0x4000 : 0x8000;
}

namespace {

std::int32_t __cdecl change_length_body(std::int32_t descriptor, std::int32_t length, void* zeros) {
    const auto saved = crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_CURRENT);
    if (saved == 0xffffffffu) return -1;
    const auto end = crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_END);
    if (end == 0xffffffffu) return -1;
    auto difference = static_cast<std::uint32_t>(length) - end;
    std::int32_t result = 0;
    if (static_cast<std::int32_t>(difference) > 0) {
        crt_fill_006d5d40(zeros, 0, 0x1000);
        const auto old_mode = crt_set_descriptor_mode_locked_006d9bed(descriptor, 0x8000);
        do {
            const auto requested = static_cast<std::int32_t>(difference) < 0x1000 ? difference : 0x1000u;
            const auto written = crt_write_descriptor_locked_006d3e11(descriptor, zeros, requested);
            if (written == -1) {
                if (*thread_dos_errno_006d058f() == ERROR_ACCESS_DENIED) *thread_errno_006d0586() = 13;
                result = -1;
                break;
            }
            difference -= static_cast<std::uint32_t>(written);
        } while (static_cast<std::int32_t>(difference) > 0);
        crt_set_descriptor_mode_locked_006d9bed(descriptor, old_mode);
    } else if (static_cast<std::int32_t>(difference) < 0) {
        crt_seek_descriptor_locked_006d475f(descriptor, length, FILE_BEGIN);
        result = SetEndOfFile(crt_descriptor_handle_006d7c3f(descriptor)) ? 0 : -1;
        if (result == -1) {
            *thread_errno_006d0586() = 13;
            const auto error = GetLastError();
            *thread_dos_errno_006d058f() = error;
        }
    }
    crt_seek_descriptor_locked_006d475f(descriptor, static_cast<LONG>(saved), FILE_BEGIN);
    return result;
}

}

// NR2003.exe 006D90B4, 293 bytes. Retain the actual 4-KiB stack probe and use readable control code.
__declspec(naked) std::int32_t __cdecl crt_change_descriptor_length_locked_006d90b4(std::int32_t, std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 1004h
        call crt_stack_probe_006c5af0
        lea eax, [ebp - 1004h]
        push eax
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 8]
        call change_length_body
        add esp, 0ch
        leave
        ret
    }
}

}
