#pragma once

#include "game_server_status_packets.h"

namespace nr2003::core::session_bank_detail {

using Byte = std::uint8_t;
using Word = std::uint32_t;

inline Byte* recycle(Byte* bank, Word offset, Byte* record) {
    auto* const pool = server_packet_field<Byte*>(bank, offset);
    server_packet_field<Word>(record, 0) = server_packet_field<Word>(pool, 0);
    server_packet_field<Byte*>(pool, 0) = record;
    return pool;
}

inline void release_payload(Byte* payload, Byte* bank) {
    auto* child = server_packet_field<Byte*>(payload, 8);
    while (child) {
        auto* const current = child;
        child = server_packet_field<Byte*>(current, 12);
        release_payload(current, bank);
        recycle(bank, 0x9980, current);
    }
    server_packet_field<Word>(payload, 8) = 0;
    server_packet_field<Word>(payload, 12) = 0;
}

inline void release_owner(Byte* link, Word offset, Byte* owner) {
    if (!owner) return;
    const auto count = server_packet_field<Word>(owner, 0x3c) - 1u;
    server_packet_field<Word>(owner, 0x3c) = count;
    if (static_cast<std::int32_t>(count) <= 0) {
        auto* const table = server_packet_field<Byte*>(owner, 0);
        using Destroy = void (__fastcall*)(void*, void*, Word);
        server_packet_field<Destroy>(table, 0)(owner, nullptr, 1);
    }
    server_packet_field<Word>(link, offset) = 0;
}

inline void release_link(Byte* link, Byte* bank) {
    if (auto* const payload = server_packet_field<Byte*>(link, 0x3a)) {
        release_payload(payload, bank);
        recycle(bank, 0x9980, payload);
    }
    auto* destination = server_packet_field<Byte*>(link, 0x46);
    auto* next = server_packet_field<Byte*>(link, 0x42);
    server_packet_field<Word>(link, 0x3a) = 0;
    server_packet_field<Byte*>(destination, 0) = next;
    next = server_packet_field<Byte*>(link, 0x42);
    if (next) {
        const auto first = server_packet_field<Word>(link, 0);
        if (first == server_packet_field<Word>(next, 0))
            server_packet_field<Byte*>(next, 0x46) = server_packet_field<Byte*>(link, 0x46);
        else if (first == server_packet_field<Word>(next, 4))
            server_packet_field<Byte*>(next, 0x4e) = server_packet_field<Byte*>(link, 0x46);
    }
    destination = server_packet_field<Byte*>(link, 0x4e);
    next = server_packet_field<Byte*>(link, 0x4a);
    server_packet_field<Word>(link, 0x46) = 0;
    server_packet_field<Byte*>(destination, 0) = next;
    next = server_packet_field<Byte*>(link, 0x4a);
    if (next) {
        const auto second = server_packet_field<Word>(link, 4);
        if (second == server_packet_field<Word>(next, 4))
            server_packet_field<Byte*>(next, 0x4e) = server_packet_field<Byte*>(link, 0x4e);
        else if (second == server_packet_field<Word>(next, 0))
            server_packet_field<Byte*>(next, 0x46) = server_packet_field<Byte*>(link, 0x4e);
    }
    auto* const first = server_packet_field<Byte*>(link, 0);
    server_packet_field<Word>(link, 0x4e) = 0;
    release_owner(link, 0, first);
    release_owner(link, 4, server_packet_field<Byte*>(link, 4));
}

inline Byte* session_group(Byte* bank) {
    const auto index = server_packet_field<Word>(bank, 0x6c14);
    return reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(bank) + index * 0x2c44u);
}

inline void end_session(Byte* receiver, Byte* bank) {
    auto& pending = server_packet_field<Word>(receiver, 0x6c18);
    if (pending) pending = 0;
    auto& flags = server_packet_field<Word>(receiver, 4);
    if (flags) flags = 0;

    auto* const group = session_group(receiver);
    const auto count = server_packet_field<Word>(group, 0x138c);
    auto cursor = reinterpret_cast<std::uintptr_t>(group) + 0x1390u;
    const auto end = cursor + count * 4u;
    for (; cursor != end; cursor += 4u) {
        if (auto* const link = *reinterpret_cast<Byte* volatile*>(cursor)) {
            release_link(link, bank);
            recycle(bank, 0x9974, link);
        }
    }
    auto& live_count = server_packet_field<Word>(session_group(receiver), 0x138c);
    if (live_count) live_count = 0;
    auto* node = server_packet_field<Byte*>(receiver, 0x9930);
    while (node) {
        auto* const destination = server_packet_field<Byte*>(node, 0x54);
        auto* const next = server_packet_field<Byte*>(node, 0x50);
        server_packet_field<Byte*>(destination, 0) = next;
        if (auto* const reloaded = server_packet_field<Byte*>(node, 0x50))
            server_packet_field<Byte*>(reloaded, 0x54) = server_packet_field<Byte*>(node, 0x54);
        server_packet_field<Word>(node, 0x50) = 0;
        server_packet_field<Word>(node, 0x54) = 0;
        node = next;
    }
}

} // namespace nr2003::core::session_bank_detail
