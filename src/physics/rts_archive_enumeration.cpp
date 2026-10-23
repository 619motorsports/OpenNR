#include "rts_archive_manager.h"
#include "rts_directory_find.h"

namespace nr::physics {
using namespace archive_detail;
namespace {
char* node_text(void* node) {
    auto* buffer = field<void*>(node, 20);
    if (buffer == nullptr) return nullptr;
    field<std::uint8_t>(buffer, field<std::uint32_t>(node, 16) + 8u) = 0;
    return static_cast<char*>(add(buffer, 8));
}
struct FindScratch {
    void* file;
    std::uint32_t drive;
    void* iterator;
    char archive[256];
    char directory[1028];
};
static_assert(sizeof(FindScratch) == 1296);
static_assert(offsetof(FindScratch, archive) == 12);
static_assert(offsetof(FindScratch, directory) == 268);
}

// rts.dll 10008360, 38 bytes. The native success byte does not replace the full returned EAX.
std::uint32_t __cdecl rts_directory_raw_10008360(std::uint32_t output, std::uint32_t pattern) {
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = 1;
    const auto result = rts_archive_enumerate_10008390(output, pattern);
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = result == 1 ? 1 : 0;
    return result;
}

// rts.dll 10008420, 16 bytes, and 10008430, 25 bytes.
std::uint32_t __cdecl rts_directory_raw_10008420(std::uint32_t output) { return rts_archive_enumerate_10008390(output, 0); }
std::uint32_t __cdecl rts_directory_raw_10008430() {
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = 0;
    rts_archive_enumerate_10008390(0, 0);
    return 1;
}

// rts.dll 10008390, 129 bytes. Preserve the native archive-to-directory fallback and its late mode store.
std::uint32_t __cdecl rts_archive_enumerate_10008390(std::uint32_t output, std::uint32_t pattern) {
    const auto mode = field<std::uint8_t>(rts_archive_directory_mode_1002b3c8);
    const auto destination = *reinterpret_cast<volatile std::uint32_t*>(&output);
    if (destination == 0) {
        if (mode == 0) {
            field<std::uint8_t>(rts_archive_directory_mode_1002b3c8) = 1;
            rts_directory_find_done_10005e30();
        }
        return 1;
    }
    if (mode == 0) return rts_directory_raw_10005830(destination);
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&pattern);
    std::uint32_t result;
    if (requested != 0) {
        copy_text(rts_archive_pattern_1003c400, reinterpret_cast<void*>(requested));
        result = rts_archive_find_first_10008740(destination, requested);
    } else result = rts_archive_find_next_100089d0(destination);
    if (result == 0) {
        result = rts_directory_raw_100056b0(destination, reinterpret_cast<std::uintptr_t>(rts_archive_pattern_1003c400));
        field<std::uint8_t>(rts_archive_directory_mode_1002b3c8) = 0;
    }
    return result;
}

// RTS 10009330, 246 bytes. Preserve the original buffers and pending words.
__declspec(naked) std::uint32_t __cdecl rts_archive_name_10009330(char*, std::uint32_t) {
    __asm {
        sub esp, 0404h
        push esi
        mov esi, dword ptr [esp + 0410h]
        push edi
        push esi
        xor edi, edi
        call rts_file_set_drive_10006980
        add esp, 04h
        cmp eax, 01h
        jne L1000941b
        lea eax, [esp + 08h]
        push eax
        call rts_file_get_directory_10006140
        add esp, 04h
        cmp eax, 01h
        jne L1000941b
        cmp esi, dword ptr [rts_file_primary_drive_1003deec]
        jne L10009387
        lea ecx, [esp + 08h]
        push offset rts_start_directory_1003c608+2
        push ecx
        call rts_compare_profile_names_100180e0
        add esp, 08h
        test eax, eax
        je L100093a5
    L10009387:
        cmp esi, dword ptr [rts_file_alternate_drive_1003def4]
        jne L100093cb
        lea edx, [esp + 08h]
        push offset rts_directory_alternate_root_1003bdf8+2
        push edx
        call rts_compare_profile_names_100180e0
        add esp, 08h
        test eax, eax
        jne L100093cb
    L100093a5:
        mov edx, dword ptr [esp + 0410h]
        mov eax, offset rts_archive_main_name_1002b41c
        sub edx, eax
    L100093b3:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne L100093b3
        pop edi
        mov eax, 01h
        pop esi
        add esp, 0404h
        ret
    L100093cb:
        lea eax, [esp + 08h]
        push 05ch
        push eax
        call nr2003::network::rts_file_find_last_character_100171e0
        add esp, 08h
        test eax, eax
        je L1000941b
        mov edi, dword ptr [esp + 0410h]
        inc eax
        mov edx, edi
        sub edx, eax
    L100093ea:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne L100093ea
        or ecx, -01h
        xor eax, eax
        repne scasb
        mov ecx, dword ptr [rts_archive_name_suffix_1002b428]
        mov dl, byte ptr [rts_archive_name_suffix_1002b428+4]
        dec edi
        mov eax, 01h
        mov dword ptr [edi], ecx
        mov byte ptr [edi + 04h], dl
        pop edi
        pop esi
        add esp, 0404h
        ret
    L1000941b:
        mov eax, edi
        pop edi
        pop esi
        add esp, 0404h
        ret
    }
}

// rts.dll 10008740, 643 bytes. A successful archive result retains the selected drive and current iterator.
__declspec(noinline) std::uint32_t __cdecl rts_archive_find_first_10008740(std::uint32_t, std::uint32_t) {
    std::uint8_t* incoming;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov incoming, eax
    }
    auto* pattern = field<char*>(incoming, 4);
    FindScratch scratch;
    auto* extension = rts_strchr(pattern, '.');
    if (extension == nullptr) return 0;
    copy_text(rts_archive_extension_1003c200, extension);
    if (rts_file_get_drive_100062c0(&scratch.drive) == 1 && rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_primary_drive_1003deec)) == 1) {
        if (rts_file_get_directory_10006140(scratch.directory) == 1 && rts_archive_name_10009330(scratch.archive, field<std::uint32_t>(rts_file_primary_drive_1003deec)) == 1) {
            auto* selected = manager()->find_name_10009dc0(field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive);
            field<void*>(rts_archive_current_1003dee4) = selected;
            if (selected == nullptr) {
                if (rts_file_open_raw_100064c0(&scratch.file, scratch.archive) == 1 &&
                    manager()->register_file_10009950(field<void*>(&scratch), field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive) == 1)
                    field<void*>(rts_archive_current_1003dee4) = manager()->find_file_10009d80(field<void*>(&scratch));
            } else manager()->register_file_10009950(field<void*>(selected, 12), field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive);
            if (field<void*>(rts_archive_current_1003dee4) != nullptr) {
                auto* old = field<void*>(rts_archive_iterator_1003dee0);
                if (old != nullptr) rts_memory_free_1000c5b0(old);
                void* iterator = nullptr;
                if (rts_memory_allocate_1000c530(&scratch.iterator, 4) != 0 && field<void*>(&scratch, 8) != nullptr) {
                    iterator = field<void*>(&scratch, 8);
                    auto* current = field<void*>(rts_archive_current_1003dee4);
                    auto* root = field<void*>(current, 52);
                    if (root != nullptr) {
                        auto* first = rts_profile_leftmost_node_100024a0(root);
                        field<void*>(&scratch) = first;
                        field<void*>(iterator) = first;
                    } else {
                        key(add(current, 40))->tree_end_1000a5b0(&scratch.file);
                        field<void*>(iterator) = field<void*>(&scratch);
                    }
                }
                auto* end = add(field<void*>(rts_archive_current_1003dee4), 44);
                auto* node = field<void*>(iterator);
                field<void*>(rts_archive_iterator_1003dee0) = iterator;
                while (node != end) {
                    if (rts_strstr(node_text(node), rts_archive_extension_1003c200) != nullptr) { iterator = field<void*>(rts_archive_iterator_1003dee0); break; }
                    auto* captured = field<void*>(rts_archive_iterator_1003dee0);
                    auto* next = rts_profile_next_node_100024c0(field<void*>(captured));
                    end = add(field<void*>(rts_archive_current_1003dee4), 44);
                    field<void*>(captured) = next;
                    iterator = field<void*>(rts_archive_iterator_1003dee0);
                    node = field<void*>(iterator);
                }
                end = add(field<void*>(rts_archive_current_1003dee4), 44);
                node = field<void*>(iterator);
                if (node != end) {
                    auto* text = node_text(node);
                    copy_text(field<void*>(incoming), text);
                    return 1;
                }
            }
        }
        rts_file_set_drive_10006980(field<std::uint32_t>(&scratch, 4));
    }
    auto* current = field<void*>(rts_archive_current_1003dee4);
    if (current != nullptr) manager()->release_file_10009c60(field<void*>(current, 12));
    field<void*>(rts_archive_current_1003dee4) = nullptr;
    return 0;
}

// rts.dll 100089D0, 245 bytes. Copy the current match before the native inline successor walk.
std::uint32_t __cdecl rts_archive_find_next_100089d0(std::uint32_t output) {
    auto* current = field<void*>(rts_archive_current_1003dee4);
    if (current != nullptr) {
        auto* iterator = field<void*>(rts_archive_iterator_1003dee0);
        auto* end = add(current, 44);
        auto* node = field<void*>(iterator);
        while (node != end) {
            auto* found = rts_strstr(node_text(node), rts_archive_extension_1003c200);
            iterator = field<void*>(rts_archive_iterator_1003dee0);
            if (found != nullptr) { current = field<void*>(rts_archive_current_1003dee4); break; }
            auto* next = rts_profile_next_node_100024c0(field<void*>(iterator));
            current = field<void*>(rts_archive_current_1003dee4);
            field<void*>(iterator) = next;
            end = add(current, 44);
            node = next;
        }
        node = field<void*>(iterator);
        if (node != add(current, 44)) {
            auto* text = node_text(node);
            copy_text(reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&output)), text);
            node = field<void*>(iterator);
            auto* next = field<void*>(node, 12);
            if (next != nullptr) {
                auto* child = field<void*>(next, 8);
                while (child != nullptr) { next = child; child = field<void*>(next, 8); }
            } else {
                next = field<void*>(node, 4);
                if (node == field<void*>(next, 12)) do { auto* previous = next; next = field<void*>(next, 4); if (previous != field<void*>(next, 12)) break; } while (true);
            }
            field<void*>(iterator) = next;
            return 1;
        }
        if (current != nullptr) manager()->release_file_10009c60(field<void*>(current, 12));
    }
    field<void*>(rts_archive_current_1003dee4) = nullptr;
    return 0;
}
}
