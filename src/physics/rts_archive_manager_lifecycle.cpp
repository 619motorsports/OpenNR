#include "rts_archive_manager.h"

namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009FF0, 29 bytes. The first manager word is cleared on every native iteration.
void RtsArchiveManagerOpaque::reset_10009ff0() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        field<std::uint8_t>(slot, 64) = 0;
        field<std::uint32_t>(slot, 8) = 0;
        field<std::uint32_t>(this) = 0;
        field<std::uint32_t>(slot, 20) = 0;
    }
}

// rts.dll 10009870, 63 bytes.
void* RtsArchiveManagerOpaque::initialize_10009870() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        for (std::uint32_t offset = 28; offset <= 60; offset += 4) field<std::uint32_t>(slot, offset) = 0;
        field<void*>(slot, 52) = add(slot, 48);
    }
    reset_10009ff0();
    return this;
}

// rts.dll 1000A010, 27 bytes.
std::uint32_t RtsArchiveManagerOpaque::released_1000a010() {
    std::uint32_t result = 1;
    for (std::uint32_t index = 0; index < 20; ++index) if (field<std::uint8_t>(this, 64u + index * 61u) != 0) result = 0;
    return result;
}

// rts.dll 100098B0, 42 bytes. The scanned active bytes belong to the actual global manager, not the receiver.
void RtsArchiveManagerOpaque::release_all_100098b0() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* active = add(rts_archive_manager_1003ca10, 64u + index * 61u);
        if (field<std::uint8_t>(active) != 0) release_file_10009c60(field<void*>(active, 0xffffffd0u));
        field<std::uint8_t>(active) = 0;
    }
}

// rts.dll 100098E0, 107 bytes. Reload each buffer after recursive and free callbacks.
void RtsArchiveManagerOpaque::destroy_100098e0() {
    for (std::uint32_t remaining = 20; remaining != 0; --remaining) {
        auto* root = add(this, (remaining - 1u) * 61u + 56u);
        auto* node = field<void*>(root);
        if (node != nullptr) {
            key(add(root, 0xfffffff4u))->clear_subtree_1000a8f0(node);
            field<void*>(root) = nullptr;
        }
        field<void*>(root) = nullptr;
        field<std::uint32_t>(root, 0xfffffff4u) = 0;
        field<std::uint32_t>(root, 0xffffffecu) = 0;
        auto* buffer = field<void*>(root, 0xfffffff0u);
        if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) rts_memory_free_1000c5b0(buffer);
        field<void*>(root, 0xfffffff0u) = nullptr;
        field<std::uint32_t>(root, 0xffffffe4u) = 0;
        buffer = field<void*>(root, 0xffffffe8u);
        if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) rts_memory_free_1000c5b0(buffer);
        field<void*>(root, 0xffffffe8u) = nullptr;
    }
}
}
