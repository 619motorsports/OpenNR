#include "background_state_acquire.h"
#include "../menus/bff_tree.h"
#include "../network/rts_ring.h"
#include "../physics/rts_archive_hash_insert.h"
#include "../physics/rts_persistent_archive_lifecycle.h"
#include "../physics/rts_persistent_transfer.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
const std::uint8_t* __cdecl background_configuration_0055a190();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());

extern std::uint8_t rule_model_records_00acbaa0[];
void* __cdecl create_background_track_005bee30();
void* __cdecl create_background_session_005bef50();
void* __cdecl create_background_car_005bea70();

namespace {
template<class T> const volatile T& read_field(const void* base, std::size_t offset) {
    return *reinterpret_cast<const volatile T*>(static_cast<const std::uint8_t*>(base) + offset);
}
template<class T> volatile T& field(void* base, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(base) + offset);
}

std::uint8_t* server_cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}
std::uint8_t* background_context() {
    return read_field<std::uint8_t*>(server_cell(0x00c07204), 0);
}

#pragma pack(push, 1)
struct ArchiveTree {
    volatile std::uint32_t count;
    void* sentinel_parent;
    void* sentinel_left;
    void* volatile root;
    void* sentinel_extra;
};
struct PhaseArchive {
    void* pending;
    std::uint32_t stream;
    std::uint8_t direction;
    std::uint32_t state;
    std::uint8_t open;
    std::uint8_t owns_file;
    std::uint32_t next_key;
    std::uint32_t hash[0x1000];
    ArchiveTree first;
    ArchiveTree second;
};
#pragma pack(pop)
// Server 0059B340: after stack probing and saved registers, pending is ESP+C,
// archive ESP+10, hash ESP+1F, first tree ESP+401F and second tree ESP+4033.
static_assert(offsetof(PhaseArchive, stream) == 4 && offsetof(PhaseArchive, open) == 0xD);
static_assert(offsetof(PhaseArchive, hash) == 0x13 && offsetof(PhaseArchive, first) == 0x4013);
static_assert(offsetof(PhaseArchive, second) == 0x4027 && sizeof(PhaseArchive) == 0x403B);
static_assert(sizeof(ArchiveTree) == 0x14 && offsetof(ArchiveTree, root) == 0xC);

// 0059CE90 / 0059CF40.
void initialize_tree(ArchiveTree& tree) {
    tree.count = 0;
    tree.sentinel_parent = nullptr;
    tree.sentinel_left = &tree.sentinel_parent;
    tree.root = nullptr;
    tree.sentinel_extra = nullptr;
}

// Both native atexit targets contain only RET. Registration still updates the
// corresponding native guard and uses the dedicated CRT's exit stack.
void __cdecl archive_first_exit_00402c60() {}
void __cdecl archive_second_exit_00402c50() {}
using ExitCallback = void (__cdecl*)();

void destroy_archive_node(ArchiveTree& tree, void* node, std::uint32_t subtree_guard,
                          std::uint32_t node_guard, ExitCallback callback, bool detach_root) {
    if (auto* left = read_field<void*>(node, 8))
        destroy_archive_node(tree, left, subtree_guard, subtree_guard, callback, false);
    auto* right = read_field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (right)
        destroy_archive_node(tree, right, subtree_guard, subtree_guard, callback, false);
    field<void*>(node, 12) = nullptr;
    auto& guard = field<std::uint8_t>(server_cell(node_guard), 0);
    if ((guard & 1u) == 0) {
        guard = guard | 1u;
        register_exit_006c4a50(callback);
        if ((guard & 1u) == 0) {
            guard = guard | 1u;
            register_exit_006c4a50(callback);
        }
    }
    ::_memFree(node);
    const auto count = tree.count;
    if (detach_root) tree.root = nullptr;
    tree.count = count - 1u;
}

// 0056E320, 0056E3F0 and 0056E570. The two session words are integers;
// the trailing value is compared as a float, not by its serialized bits.
bool track_matches_0056e320(const std::uint8_t* actual, const std::uint8_t* expected) {
    if (std::strcmp(reinterpret_cast<const char*>(actual), reinterpret_cast<const char*>(expected)) != 0 ||
        std::strcmp(reinterpret_cast<const char*>(actual + 0x20), reinterpret_cast<const char*>(expected + 0x20)) != 0)
        return false;
    const auto same_word = [actual, expected](std::size_t offset, std::uint32_t mask) {
        return ((read_field<std::uint32_t>(actual, offset) ^ read_field<std::uint32_t>(expected, offset)) & mask) == 0;
    };
    if (!same_word(0x44, 0xffffffffu) || !same_word(0x48, 0x3fffffffU) ||
        !same_word(0x4c, 0x22ffffffu) || !same_word(0x54, 0xffffffffu) ||
        !same_word(0x58, 0xffffffffu)) return false;
    if (read_field<std::int32_t>(actual, 0x67) != read_field<std::int32_t>(expected, 0x67)) return false;
    for (std::int32_t i = 0; i < read_field<std::int32_t>(actual, 0x67); ++i) {
        const std::size_t offset = 0x6B + 8u * i;
        if (read_field<std::uint16_t>(actual, offset) != read_field<std::uint16_t>(expected, offset) ||
            read_field<std::uint16_t>(actual, offset + 2) != read_field<std::uint16_t>(expected, offset + 2) ||
            read_field<float>(actual, offset + 4) != read_field<float>(expected, offset + 4)) return false;
    }
    return true;
}

// Server 005C3300; this caller consumes only AL and has no payload filter.
bool has_background_request_005c3300(std::uint8_t* context, std::uint8_t identifier) {
    auto* queue = context + 0xB6;
    for (int i = 0; auto* record = ::ringbufPeekNFromTail(queue, i); ++i) {
        if (read_field<std::uint8_t>(record, 0x21) == identifier) return true;
    }
    return false;
}

// Server 005C3270 (external) and the zero-payload case of 005C33C0 (internal).
bool submit_empty_transfer(std::uint8_t* context, std::uint8_t identifier, bool internal) {
    auto* queue = context + 0xB6;
    auto* record = ::ringbufHead(queue);
    if (!record) return false;
    if (internal) field<void*>(record, 0x14) = nullptr;
    for (std::size_t offset = 0; offset != 0x14; offset += 4)
        field<std::uint32_t>(record, offset) = 0;
    if (!internal) field<void*>(record, 0x14) = nullptr;
    field<std::uint32_t>(record, 0x18) = 0;
    field<std::uint32_t>(record, 0x1C) = interrupt_count_005f77e0();
    field<std::uint8_t>(record, 0x20) = 0;
    field<std::uint8_t>(record, 0x21) = identifier;
    const auto tag = static_cast<std::uint8_t>(read_field<std::uint8_t>(context, 0x5DE) + 1u);
    field<std::uint8_t>(context, 0x5DE) = tag;
    field<std::uint8_t>(record, 0x22) = tag;
    const auto pending = read_field<std::int32_t>(context, 0x2A);
    field<std::uint8_t>(record, 0x23) = internal;
    if (pending <= 0) field<std::int32_t>(context, 0x2A) = 1;
    ::ringbufAdvanceHead(queue, 1);
    return true;
}

// The native callbacks at 0059CFC0 and 0059CFD0 consist of a single RET.
void __cdecl second_service_pool_exit_0059cfc0() {}
void __cdecl first_service_pool_exit_0059cfd0() {}

void touch_service_pool(std::uint32_t address, ExitCallback callback) {
    auto& guard = field<std::uint8_t>(server_cell(address), 0);
    if ((guard & 1u) == 0) {
        guard = guard | 1u;
        register_exit_006c4a50(callback);
    }
}

void clear_service_tree(core::BackgroundStateServicePrefix* service, std::size_t offset,
                        std::uint32_t guard, ExitCallback callback) {
    auto& count = field<std::int32_t>(service, offset);
    auto* sentinel = reinterpret_cast<menus::ResourceNodeBase*>(
        reinterpret_cast<std::uint8_t*>(service) + offset + 4);
    while (count > 0) {
        auto* root = read_field<menus::ResourceNodeBase*>(service, offset + 12);
        auto* node = root ? menus::bff_minimum_0045b2b0(root) : sentinel;
        nr::physics::release_persistent_10001ad0(read_field<void*>(node, 0x10));
        if (count == 0) break;
        menus::bff_successor_0045b280(node);
        count = static_cast<std::uint32_t>(count) - 1u;
        sentinel->remove_10012af0(node);
        field<void*>(node, 8) = nullptr;
        field<void*>(node, 12) = nullptr;
        field<void*>(node, 4) = nullptr;
        touch_service_pool(guard, callback);
        touch_service_pool(guard, callback);
        ::_memFree(node);
    }
}

struct SnapshotWriter {
    void __thiscall write_background_snapshots_0059b760(void* archive);
};

void __thiscall SnapshotWriter::write_background_snapshots_0059b760(void* archive) {
    // ECX carries the service; the archive is the single stack argument.
    auto write_snapshot = [this, archive](std::size_t offset, void* snapshot) {
        field<void*>(this, offset) = snapshot;
        if (!snapshot || nr::physics::rts_archive_transfer_persistent_10002000(archive, nullptr, &snapshot) != 0)
            return true;
        nr::physics::release_persistent_10001ad0(read_field<void*>(this, offset));
        field<void*>(this, offset) = nullptr;
        return false;
    };
    if (!write_snapshot(7, create_background_track_005bee30()) ||
        !write_snapshot(11, create_background_session_005bef50())) return;

    // 005BEBD0 copies the record and normalizes its reference at +4.
    for (unsigned lane = 0; lane != 48; ++lane) {
        const auto* record = rule_model_records_00acbaa0 + 0x2214u * lane;
        if (!read_field<std::uint8_t>(record, 0x59A) || !read_field<std::uint8_t>(record, 0x59B)) continue;
        auto* snapshot = static_cast<std::uint8_t*>(create_background_car_005bea70());
        if (!snapshot) return;
        std::memcpy(snapshot + 8, record, 0x2214);
        field<std::uint8_t>(snapshot, 0x221C) = read_field<std::uint32_t>(record, 4) != 0;
        void* pending = snapshot;
        if (nr::physics::rts_archive_transfer_persistent_10002000(archive, nullptr, &pending) == 0) {
            nr::physics::release_persistent_10001ad0(snapshot);
            return;
        }
    }
}
}

void __fastcall clear_background_state_0059b5f0(core::BackgroundStateServicePrefix* service) {
    const unsigned offsets[] = {7, 11, 0x37, 0x3B};
    for (const auto offset : offsets) {
        if (auto* snapshot = read_field<void*>(service, offset)) {
            nr::physics::release_persistent_10001ad0(snapshot);
            field<void*>(service, offset) = nullptr;
        }
    }
    clear_service_tree(service, 0xF, 0x00fa8c36, first_service_pool_exit_0059cfd0);
    clear_service_tree(service, 0x23, 0x00fa8c35, second_service_pool_exit_0059cfc0);
    if (auto* name = read_field<void*>(service, 3)) {
        ::_memFree(name);
        field<void*>(service, 3) = nullptr;
    }
    field<std::uint8_t>(service, 0) = 0;
    field<std::uint8_t>(service, 1) = 0;
    field<std::uint8_t>(service, 2) = 0;
    submit_empty_transfer(background_context(), 8, true);
}

// Dedicated 0059B340..0059B52A. Its caller already gates on background phase five.
void __fastcall update_background_state_phase_five_0059b340(core::BackgroundStateServicePrefix* service) {
    const bool writing = read_field<std::uint8_t>(service, 0) != 0;
    if (!writing && (read_field<std::uint8_t>(service, 1) == 0 ||
                     read_field<std::uint8_t>(service, 2) != 0)) return;
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0) return;

    PhaseArchive packet;
    packet.stream = 0;
    packet.direction = 0;
    packet.state = 0;
    packet.open = 0;
    packet.owns_file = 1;
    packet.next_key = 1;
    std::memset(packet.hash, 0, sizeof(packet.hash));
    initialize_tree(packet.first);
    initialize_tree(packet.second);
    auto* archive = reinterpret_cast<nr::physics::RtsArchiveLifecycle*>(&packet.stream);
    if (archive->open_name_10001b60(read_field<const char*>(service, 3), writing ? 1u : 0u) == 1) {
        bool clear = true;
        if (writing) {
            reinterpret_cast<SnapshotWriter*>(service)->write_background_snapshots_0059b760(archive);
            archive->close_10001cb0();
        } else {
            do {
                packet.pending = nullptr;
            } while (nr::physics::rts_archive_transfer_persistent_10002000(archive, nullptr, &packet.pending) == 1);
            field<std::uint8_t>(service, 2) = 1;
            archive->close_10001cb0();
            if (auto* track = read_field<const std::uint8_t*>(service, 7)) {
                if (track_matches_0056e320(track + 8, background_configuration_0055a190()) &&
                    !has_background_request_005c3300(background_context(), 0xD3)) {
                    clear = !submit_empty_transfer(background_context(), 0xD3, false);
                }
            }
        }
        if (clear) clear_background_state_0059b5f0(service);
    }
    if (read_field<std::uint8_t>(archive, 9) != 0) archive->close_10001cb0();
    reinterpret_cast<nr::physics::RtsArchiveHashView*>(packet.hash)->free_table_100022f0();
    if (auto* root = packet.second.root) {
        destroy_archive_node(packet.second, root, 0x00fa19b5, 0x00fa192b, archive_second_exit_00402c50, false);
        packet.second.root = nullptr;
    }
    packet.second.count = 0;
    packet.second.root = nullptr;
    if (auto* root = packet.first.root)
        destroy_archive_node(packet.first, root, 0x00fa19b6, 0x00fa192c, archive_first_exit_00402c60, true);
    packet.first.root = nullptr;
    packet.first.count = 0;
}
}
