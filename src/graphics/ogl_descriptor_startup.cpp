#include "../platform/msvc_alias.h"
#include "ogl_heap_size.h"

namespace nr::graphics {
NR_ASSERT_LAYOUT_32((sizeof(STARTUPINFOA) == 68), "");
NR_ASSERT_LAYOUT_32((offsetof(STARTUPINFOA, cbReserved2) == 50), "");
NR_ASSERT_LAYOUT_32((offsetof(STARTUPINFOA, lpReserved2) == 52), "");

// rend_ogl.dll 1005C11D, 444 bytes.
void __cdecl initialize_ogl_descriptors_1005c11d() {
    auto fields = reinterpret_cast<std::uintptr_t>(allocate_ogl_crt_heap_1005aea9(0x480));
    if (!fields) ogl_amsg_exit_1005a5ba(27);
    ogl_descriptor_blocks_10194400[0] = reinterpret_cast<OglDescriptorEntry*>(fields);
    ogl_descriptor_limit_10194500 = 32;
    auto end = fields + 0x480;
    while (fields < end) {
        ogl_small_byte(fields, 4) &= 0;
        ogl_small_word(fields) |= 0xffffffffu;
        ogl_small_word(fields, 8) &= 0;
        ogl_small_byte(fields, 5) = 10;
        end = reinterpret_cast<std::uintptr_t>(ogl_descriptor_blocks_10194400[0]) + 0x480;
        fields += 36;
    }
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 && startup.lpReserved2) {
        const auto reserved = reinterpret_cast<std::uintptr_t>(startup.lpReserved2);
        const auto raw_count = ogl_small_word(reserved);
        auto flags = reserved + 4;
        auto handles = flags + raw_count;
        auto count = static_cast<std::int32_t>(raw_count);
        if (count >= 2048) count = 2048;
        if (static_cast<std::int32_t>(ogl_descriptor_limit_10194500) < count) {
            unsigned slot = 1;
            do {
                fields = reinterpret_cast<std::uintptr_t>(allocate_ogl_crt_heap_1005aea9(0x480));
                if (!fields) { count = static_cast<std::int32_t>(ogl_descriptor_limit_10194500); break; }
                ogl_descriptor_limit_10194500 += 32;
                ogl_descriptor_blocks_10194400[slot] = reinterpret_cast<OglDescriptorEntry*>(fields);
                end = fields + 0x480;
                while (fields < end) {
                    ogl_small_byte(fields, 4) &= 0;
                    ogl_small_word(fields) |= 0xffffffffu;
                    ogl_small_word(fields, 8) &= 0;
                    ogl_small_byte(fields, 5) = 10;
                    end = reinterpret_cast<std::uintptr_t>(ogl_descriptor_blocks_10194400[slot]) + 0x480;
                    fields += 36;
                }
                ++slot;
            } while (static_cast<std::int32_t>(ogl_descriptor_limit_10194500) < count);
        }
        for (std::int32_t index = 0; index < count; ++index) {
            const auto handle = ogl_small_word(handles);
            if (handle != 0xffffffffu) {
                const auto inherited = ogl_small_byte(flags);
                if ((inherited & 1) && ((inherited & 8) || GetFileType(reinterpret_cast<HANDLE>(handle)))) {
                    const auto entry = reinterpret_cast<std::uintptr_t>(ogl_descriptor_entry(static_cast<std::uint32_t>(index)));
                    ogl_small_word(entry) = ogl_small_word(handles);
                    ogl_small_byte(entry, 4) = ogl_small_byte(flags);
                }
            }
            handles += 4;
            ++flags;
        }
    }
    for (std::int32_t index = 0; index < 3; ++index) {
        const auto entry = reinterpret_cast<std::uintptr_t>(ogl_descriptor_blocks_10194400[0]) + static_cast<std::uint32_t>(index) * 36;
        if (ogl_small_word(entry) == 0xffffffffu) {
            ogl_small_byte(entry, 4) = 0x81;
            const auto selector = index == 0 ? STD_INPUT_HANDLE : index == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE;
            const auto handle = GetStdHandle(selector);
            DWORD type = 0;
            if (handle != INVALID_HANDLE_VALUE) type = GetFileType(handle);
            if (handle == INVALID_HANDLE_VALUE || !type) ogl_small_byte(entry, 4) |= 0x40;
            else {
                type &= 0xff;
                ogl_small_word(entry) = reinterpret_cast<std::uintptr_t>(handle);
                if (type == 2) ogl_small_byte(entry, 4) |= 0x40;
                else if (type == 3) ogl_small_byte(entry, 4) |= 8;
            }
        } else ogl_small_byte(entry, 4) |= 0x80;
    }
    SetHandleCount(ogl_descriptor_limit_10194500);
}

// rend_ogl.dll 1005C2D9, 84 bytes.
void __cdecl destroy_ogl_descriptors_1005c2d9() {
    for (unsigned slot = 0; slot < 64; ++slot) {
        auto fields = reinterpret_cast<std::uintptr_t>(ogl_descriptor_blocks_10194400[slot]);
        if (!fields) continue;
        auto end = fields + 0x480;
        auto lock = fields + 12;
        while (fields < end) {
            if (ogl_small_word(lock - 4)) DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(lock));
            end = reinterpret_cast<std::uintptr_t>(ogl_descriptor_blocks_10194400[slot]) + 0x480;
            fields += 36;
            lock += 36;
        }
        free_ogl_crt_heap_100618c5(ogl_descriptor_blocks_10194400[slot]);
        *reinterpret_cast<volatile std::uintptr_t*>(&ogl_descriptor_blocks_10194400[slot]) &= 0;
    }
}
}
