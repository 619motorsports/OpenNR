#include "profile_layout.h"
#include "../core/filter_startup.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;
const char* __cdecl file_home_005cfd1a();
std::int32_t __cdecl file_chdir_005cfd14(const char*);
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile**, const char*);
std::int32_t __cdecl file_close_005cfd08(PapyFile*);

const char layout_directory_007564c8[] = "LAYOUT";

// NR2003.exe 0060DCF0..0060DE04.
__declspec(noinline) std::uint8_t __cdecl instantiate_layout_0060dcf0(void*, void* records, void*) {
    struct Capture { void* view; std::uint32_t base, child, limit; std::uint8_t failed; }; volatile Capture saved;
    volatile LayoutCursor cursor;
    saved.base = reinterpret_cast<std::uint32_t>(records);
    saved.failed = 0;
    cursor.current = saved.base;
    cursor.base = saved.base;
    cursor.count = 0;
    do {
        cursor.count = cursor.count + 1u;
        if (!field<std::uint8_t>(reinterpret_cast<void*>(cursor.current), 0x471)) break;
        cursor.current = cursor.current + 0x471u;
    } while (cursor.current);
    cursor.current = saved.base;
    auto scan = saved.base;
    do {
        auto next = field<std::uint8_t>(reinterpret_cast<void*>(scan), 0x471);
        if (!next) break;
        scan += 0x471u;
    } while (scan);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.view, eax
    }
    cursor.current = saved.base;
    saved.child = saved.base;
    if (field<std::uint8_t>(reinterpret_cast<void*>(saved.base), 0)) {
        do {
            if (create_layout_resource_0060d680(const_cast<LayoutCursor*>(&cursor))) {
                auto current = cursor.current;
                saved.limit = 0;
                if (field<std::uint8_t>(reinterpret_cast<void*>(current), 0)) {
                    auto next = field<std::uint8_t>(reinterpret_cast<void*>(current), 0x471);
                    current += 0x471u;
                    if (next) saved.limit = current;
                }
                if (saved.child != saved.limit) {
                    auto resource_record = saved.child;
                    do {
                        auto* resource = field<void*>(reinterpret_cast<void*>(resource_record), 0x46D);
                        invoke<void>(saved.view, 0x30, resource);
                        auto next = field<std::uint8_t>(reinterpret_cast<void*>(saved.child), 0x471);
                        if (next) {
                            saved.child += 0x471u;
                            resource_record = saved.child;
                        } else {
                            resource_record = 0;
                        }
                        if (resource_record == saved.limit) break;
                    } while (true);
                }
            } else {
                saved.failed = 1;
            }
            auto current = cursor.current;
            auto next = current + 0x471u;
            if (!field<std::uint8_t>(reinterpret_cast<void*>(current), 0x471)) break;
            cursor.current = next;
        } while (cursor.current);
    }
    void* bindings;
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov bindings, eax
    }
    bind_layout_events_0060e1c0(reinterpret_cast<void*>(saved.base), bindings);
    position_layout_0060d4d0(reinterpret_cast<void*>(saved.base), saved.view);
    return saved.failed == 0;
}

// NR2003.exe 0060DE10..0060DF54.
__declspec(noinline) std::uint8_t __cdecl load_view_layout_0060de10(void*, const char*, void*, void**) {
    struct Capture { const char* name; void* records; std::uint32_t payload; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.name, eax
    }
    if (!saved.name) return 0;
    if (!file_chdir_005cfd14(file_home_005cfd1a())) return 0;
    if (!file_chdir_005cfd14(layout_directory_007564c8)) return 0;
    PapyFile** incoming;
    __asm {
        lea eax, [ebp+0Ch]
        mov incoming, eax
    }
    if (file_open_read_005cfd0e(incoming, saved.name) != 1) return 0;
    PapyFile* file;
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov file, eax
    }
    auto size = core::file_size_005cfe22(reinterpret_cast<core::PapyFile*>(file));
    // Native short-file and open-failure paths do not close the file.
    if (size <= 16u) return 0;
    saved.payload = size;
    std::uint32_t header[4];
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov file, eax
    }
    if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile*>(file), header, 16)) {
        if (header[0] == 8u && header[1] == 0x471u) {
            saved.payload -= 16u;
            if (saved.payload % 0x471u == 0) {
                void* allocation;
                saved.records = mem_allocate_005cfce4(&allocation, (saved.payload / 0x471u) * 0x471u) && allocation ? allocation : nullptr;
                void** output;
                __asm {
                    mov eax, dword ptr [ebp+14h]
                    mov output, eax
                }
                *reinterpret_cast<void* volatile*>(output) = saved.records;
                if (saved.records) {
                    __asm {
                        mov eax, dword ptr [ebp+0Ch]
                        mov file, eax
                    }
                    if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile*>(file), saved.records, saved.payload)) {
                        __asm {
                            mov eax, dword ptr [ebp+0Ch]
                            mov file, eax
                        }
                        file_close_005cfd08(file);
                        void* view;
                        void* bindings;
                        __asm {
                            mov eax, dword ptr [ebp+10h]
                            mov bindings, eax
                            mov eax, dword ptr [ebp+8]
                            mov view, eax
                        }
                        return instantiate_layout_0060dcf0(view, saved.records, bindings);
                    }
                    // Native failure leaves the freed allocation in the caller's output.
                    mem_free_005cfccc(saved.records);
                }
            }
        }
    }
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov file, eax
    }
    file_close_005cfd08(file);
    return 0;
}

// NR2003.exe 0060DF60..0060DFB6.
__declspec(noinline) void __cdecl release_layout_resources_0060df60(void*, void* records) {
    struct Capture { std::uint32_t base, cursor; void* view; }; volatile Capture saved;
    saved.base = reinterpret_cast<std::uint32_t>(records);
    saved.cursor = saved.base;
    if (field<std::uint8_t>(records, 0)) {
        do {
            auto next = field<std::uint8_t>(reinterpret_cast<void*>(saved.cursor), 0x471);
            saved.cursor += 0x471u;
            if (!next) break;
        } while (true);
    }
    saved.cursor -= 0x471u;
    if (saved.cursor < saved.base) return;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.view, eax
    }
    do {
        auto* resource = field<void*>(reinterpret_cast<void*>(saved.cursor), 0x46D);
        if (resource) {
            invoke<void>(saved.view, 0x38, resource);
            field<std::uint32_t>(reinterpret_cast<void*>(saved.cursor), 0x46D) = 0;
        }
        saved.cursor -= 0x471u;
    } while (saved.cursor >= saved.base);
}

// NR2003.exe 0060DFC0..0060DFE1.
__declspec(noinline) void __cdecl free_view_layout_0060dfc0(void* view, void* records) {
    struct Capture { void* records; void* view; }; volatile Capture saved;
    saved.records = records;
    saved.view = view;
    release_layout_resources_0060df60(saved.view, saved.records);
    if (saved.records) mem_free_005cfccc(saved.records);
}
}
