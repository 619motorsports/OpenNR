#include "rts_tree_lifecycle.h"
#include "rts_archive_file.h"
#include "rts_profile_file_open.h"
#include <cstring>
#include "rts_profile_selector.h"
#include <intrin.h>
#include "rts_profile_heap_backends.h"

// === src/physics/rts_profile_insertion.cpp ===
namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* parent_slot(void* node) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 4);
}

// The three native insertions use the same color and rotation rules.
void balance_rts_inserted_node(void* tree, void* inserted) {
    auto* working = inserted;
    auto* slot = parent_slot(inserted);
    auto* end = parent_slot(tree);
    auto* parent = field<void*>(slot, 0);
    while (parent != end) {
        parent = field<void*>(slot, 0);
        if (field<std::uint32_t>(parent, 0) != 1)
            break;
        auto* grandparent = field<void*>(parent, 4);
        if (parent == field<void*>(grandparent, 8)) {
            auto* uncle = field<void*>(grandparent, 12);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 12)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_left_10011f20();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_right_10011f60();
            }
        } else {
            auto* uncle = field<void*>(grandparent, 8);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 8)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_right_10011f60();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_left_10011f20();
            }
        }
        parent = field<void*>(working, 4);
        slot = parent_slot(working);
    }
}

template<bool nullable>
void** insert_profile_node(void* tree, void** output, void** query, void* pool) {
    auto* const sentinel = parent_slot(tree);
    auto* const allocator = reinterpret_cast<RtsProfileOpaque*>(static_cast<std::uint8_t*>(pool) + 0x14);
    auto* const inserted = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (inserted == nullptr) {
        field<void*>(output, 0) = sentinel;
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(inserted)->construct_tree_100027f0();
    auto* cursor = field<void*>(tree, 0xc);
    auto* const value = field<void*>(query, 0);
    field<void*>(inserted, 0x10) = value;
    auto* parent = sentinel;
    bool left = true;
    if (cursor != nullptr) {
        const auto* name = field<const char*>(value, 4);
        do {
            parent = cursor;
            auto* const resident = field<void*>(cursor, 0x10);
            if constexpr (nullable) {
                if (name == nullptr && field<const char*>(resident, 4) != nullptr)
                    left = true;
                else if (const auto* present_name = field<const char*>(resident, 4))
                    left = rts_compare_profile_names_100180e0(name, present_name) < 0;
                else
                    left = false;
            } else {
                left = rts_compare_profile_names_100180e0(name, field<const char*>(resident, 4)) < 0;
            }
            cursor = field<void*>(cursor, left ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(inserted, 4) = parent;
    field<void*>(parent, left ? 8 : 12) = inserted;
    field<std::uint32_t>(inserted, 0) = 1;
    balance_rts_inserted_node(tree, inserted);
    field<std::uint32_t>(field<void*>(tree, 0xc), 0) = 0;
    field<std::uint32_t>(tree, 0) += 1u;
    field<void*>(output, 0) = inserted;
    return output;
}
}

// RTS 10012010. Equal names follow the right branch.
void** __thiscall RtsProfileOpaque::insert_value_10012010(void** output, void** query) {
    return insert_profile_node<false>(this, output, query, rts_profile_section_pool_100126a0());
}

// RTS 10012260. A null name sorts before named sections.
void** __thiscall RtsProfileOpaque::insert_section_10012260(void** output, void** query) {
    return insert_profile_node<true>(this, output, query, rts_profile_file_pool_100126d0());
}

// RTS 10003F70. Equal keys follow the right branch.
void** __thiscall RtsArchiveCacheTreeOpaque::insert_10003f70(void** output, void** query) {
    auto* const end = parent_slot(this);
    auto* pool = rts_archive_cache_allocator_10004250();
    auto* const allocator = reinterpret_cast<RtsProfileOpaque*>(static_cast<std::uint8_t*>(pool) + 0x14);
    auto* const node = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        field<void*>(output, 0) = end;
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* const value = field<void*>(query, 0);
    auto* cursor = field<void*>(this, 0xc);
    field<void*>(node, 0x10) = value;
    auto* parent = end;
    bool left = true;
    if (cursor != nullptr) {
        const auto key = field<std::uint32_t>(value, 0);
        do {
            parent = cursor;
            left = key < field<std::uint32_t>(field<void*>(cursor, 0x10), 0);
            cursor = field<void*>(cursor, left ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(node, 4) = parent;
    field<void*>(parent, left ? 8 : 12) = node;
    field<std::uint32_t>(node, 0) = 1;
    balance_rts_inserted_node(this, node);
    const auto count = field<std::uint32_t>(this, 0);
    auto* const root = field<void*>(this, 0xc);
    field<std::uint32_t>(this, 0) = count + 1u;
    field<void*>(output, 0) = node;
    field<std::uint32_t>(root, 0) = 0;
    return output;
}

} // namespace nr::physics

// === src/physics/rts_profile_file_open.cpp ===
namespace nr::physics {
namespace {

template <typename Fn>
Fn vtable_slot(void* object, std::size_t byte_offset) {
    const auto* vtable = *reinterpret_cast<const std::uint8_t* const*>(object);
    return *reinterpret_cast<const Fn*>(vtable + byte_offset);
}

std::uint32_t build_directory_path(char* buffer, const std::uint8_t* separator, const char* filename) {
    if (rts_file_get_directory_10006140(buffer) != 1) {
        buffer[0] = '\0';
    }
    const std::size_t base_len = std::strlen(buffer);
    std::memcpy(buffer + base_len, separator, 2);
    const std::uint32_t dir_len = static_cast<std::uint32_t>(std::strlen(buffer));
    std::strcat(buffer, filename);
    return dir_len;
}

}

// RTS 100073E0, 321 bytes.
std::uint32_t __cdecl rts_file_open_native_100073e0(void** out_file, const char* filename) {
    char path[0x408]{};
    const std::uint32_t dir_len = build_directory_path(path, rts_file_path_separator_1002b30c, filename);

    void* raw_mem = nullptr;
    if (rts_memory_allocate_1000c530(&raw_mem, 0x922) == 0 || raw_mem == nullptr) {
        return 0;
    }

    RtsRawFileOpaque* file = static_cast<RtsRawFileOpaque*>(raw_mem)->construct_10007350(path, dir_len);
    if (file == nullptr) {
        return 0;
    }

    std::uint32_t result = file->open_10006e80(filename, 0, 0);
    if (result == 1) {
        auto* base = reinterpret_cast<std::uint8_t*>(file);
        base[0x110] = 1;
        *reinterpret_cast<void**>(base + 0x115) = base + 0x11d;
        *reinterpret_cast<void**>(base + 0x119) = base + 0x11d;
        *reinterpret_cast<std::uint32_t*>(base + 0x111) = 0;
        base[0x921] = 0;
        *out_file = file;
        if (rts_file_log_enabled_10007a70() != 0) {
            rts_file_log_10007a80(rts_file_open_log_1002b310, filename);
        }
        result = file->prepare_100078a0(0);
    }

    if (result == 0) {
        using DeleteFn = void (__thiscall*)(void*, std::uint32_t);
        vtable_slot<DeleteFn>(file, 0)(file, 1u);
    }
    return result;
}

// RTS 10009430, 700 bytes.
std::uint32_t __cdecl rts_profile_open_shared_10009430(void** out_file, const char* filename) {
    using DeleteFn = void (__thiscall*)(void*, std::uint32_t);
    using SetNameFn = void (__thiscall*)(void*, const char*, std::uint32_t);

    RtsFailedLoadCallback failed_callback = nullptr;
    bool need_push_dir = true;
    std::uint32_t retry_status = 0;
    std::uint32_t attempt = 0;
    std::uint32_t saved_drive = 0;
    char path[0x400]{};

    rts_file_get_failed_callback_100063d0(&failed_callback);

    do {
        if (rts_file_get_drive_100062c0(&saved_drive) == 1) {
            const std::uint32_t primary_drive =
                *reinterpret_cast<const std::uint32_t*>(rts_file_primary_drive_1003deec);
            if (rts_file_set_drive_10006980(primary_drive) == 1 &&
                rts_file_open_raw_100064c0(out_file, filename) == 1) {
                if (!need_push_dir) {
                    rts_file_pop_directory_10007fc0();
                }
                return 1;
            }

            if (rts_file_alternate_enabled_1003def0[0] != 0 &&
                rts_file_alternate_active_1003def8[0] != 0) {
                const std::uint32_t alt_drive =
                    *reinterpret_cast<const std::uint32_t*>(rts_file_alternate_drive_1003def4);
                if (rts_file_set_drive_10006980(alt_drive) == 1 &&
                    rts_file_open_raw_100064c0(out_file, filename) == 1) {
                    if (!need_push_dir) {
                        rts_file_pop_directory_10007fc0();
                    }
                    return 1;
                }
            }

            const std::uint32_t dir_len =
                build_directory_path(path, rts_archive_path_separator_1002b42e, filename);
            void* raw_mem = nullptr;
            if (rts_memory_allocate_1000c530(&raw_mem, 0x129) != 0 && raw_mem != nullptr) {
                RtsArchiveFileOpaque* archive =
                    static_cast<RtsArchiveFileOpaque*>(raw_mem)->construct_100085b0(path, dir_len);
                if (archive != nullptr) {
                    *out_file = archive;
                    const std::uint32_t p_drive =
                        *reinterpret_cast<const std::uint32_t*>(rts_file_primary_drive_1003deec);
                    bool opened = (archive->open_100092a0(p_drive, filename) == 1);
                    if (!opened &&
                        rts_file_alternate_enabled_1003def0[0] != 0 &&
                        rts_file_alternate_active_1003def8[0] != 0) {
                        const std::uint32_t alt_drive =
                            *reinterpret_cast<const std::uint32_t*>(rts_file_alternate_drive_1003def4);
                        if (archive->open_100092a0(alt_drive, filename) == 1) {
                            const std::uint32_t alt_dir_len = build_directory_path(
                                path, rts_archive_alternate_separator_1002b430, filename);
                            vtable_slot<SetNameFn>(archive, 0x2c)(archive, path, alt_dir_len);
                            opened = true;
                        }
                    }

                    if (opened) {
                        if (*reinterpret_cast<const std::uint32_t*>(
                                reinterpret_cast<const std::uint8_t*>(archive) + 0x110) != 0) {
                            archive->allocate_buffer_10008660();
                        }
                        if (!need_push_dir) {
                            rts_file_pop_directory_10007fc0();
                        }
                        return 1;
                    }

                    vtable_slot<DeleteFn>(archive, 0)(archive, 1u);
                }
            }

            *out_file = nullptr;
            rts_file_set_drive_10006980(saved_drive);
        }

        if (failed_callback != nullptr) {
            if (need_push_dir) {
                need_push_dir = false;
                rts_file_push_directory_10007f50();
            }
            do {
                retry_status = failed_callback(attempt);
                ++attempt;
            } while (retry_status == 1);
        }
    } while (retry_status != 0);

    if (!need_push_dir) {
        rts_file_pop_directory_10007fc0();
    }
    return 0;
}

}

// === src/physics/rts_profile_classify.cpp ===
namespace nr::physics {
namespace {
#pragma pack(push, 1)
struct ClassifierWord { volatile std::uint16_t value; };
#pragma pack(pop)
static_assert(sizeof(ClassifierWord) == 2 && alignof(ClassifierWord) == 1);
}
// RTS 10019E2B: classification output occupies the original input slot's high word.
std::int32_t __cdecl rts_isctype(std::int32_t, std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U input = home[0];
    if (input + 1u <= 256u) {
        const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
        const U flags = reinterpret_cast<ClassifierWord*>(table + input * 2u)->value;
        const U mask = home[1];
        return static_cast<std::int32_t>(flags & mask);
    }
    const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
    const U high = (input >> 8u) & 0xffu;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + high * 2u + 1u);
    // Initial scratch bytes are outside the counted input contract.
    char input_bytes[4]{};
    auto* const bytes = reinterpret_cast<volatile std::uint8_t*>(input_bytes);
    std::int32_t count;
    if ((flags & 0x80u) != 0) {
        bytes[2] = bytes[2] & 0u;
        bytes[0] = static_cast<std::uint8_t>(high);
        bytes[1] = static_cast<std::uint8_t>(input);
        count = 2;
    } else {
        bytes[1] = bytes[1] & 0u;
        bytes[0] = static_cast<std::uint8_t>(input);
        count = 1;
    }
    const U output_address = reinterpret_cast<U>(home) + 2u;
    const auto status = rts_crtGetStringTypeA(1, input_bytes, count,
        reinterpret_cast<std::uint16_t*>(output_address), 0, 0, 1);
    if (status == 0)
        return 0;
    const U classification = reinterpret_cast<ClassifierWord*>(output_address)->value;
    const U mask = home[1];
    return static_cast<std::int32_t>(classification & mask);
}
}

// === src/physics/rts_profile_create_small_region.cpp ===
namespace nr::physics {

// RTS 1001D501..1001D5B1, 177 bytes. Reload global count only after entry-array growth.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) void* __cdecl rts_profile_create_small_region_1001d501() {
    using Word = std::uint32_t;
    Word count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    const Word capacity = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_capacity_10059228);
    if (count == capacity) {
        const Word bytes = (capacity * 5u + 80u) * 4u;
        void* const entries = *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240);
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        void* const resized = HeapReAlloc(heap, 0, entries, bytes);
        if (resized == nullptr) return nullptr;
        *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_capacity_10059228) += 16u;
        *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240) = resized;
        count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    }
    const Word entries = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_entries_10059240);
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    const Word region = entries + count * 20u;
    void* const metadata = HeapAlloc(heap, 8, 0x41c4u);
    *reinterpret_cast<volatile Word*>(region + 16u) = reinterpret_cast<Word>(metadata);
    if (metadata == nullptr) return nullptr;
    void* const reserved = VirtualAlloc(nullptr, 0x100000u, 0x2000u, 4);
    *reinterpret_cast<volatile Word*>(region + 12u) = reinterpret_cast<Word>(reserved);
    if (reserved == nullptr) {
        void* const released = *reinterpret_cast<void* volatile*>(region + 16u);
        const HANDLE release_heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        HeapFree(release_heap, 0, released);
        return nullptr;
    }
    *reinterpret_cast<volatile Word*>(region + 8u) |= 0xffffffffu;
    *reinterpret_cast<volatile Word*>(region) = 0;
    *reinterpret_cast<volatile Word*>(region + 4u) = 0;
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_count_1005923c) += 1u;
    const Word final_metadata = *reinterpret_cast<const volatile Word*>(region + 16u);
    *reinterpret_cast<volatile Word*>(final_metadata) |= 0xffffffffu;
    return reinterpret_cast<void*>(region);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
