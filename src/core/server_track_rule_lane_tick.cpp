#include "network/rts_ring.h"
#include "network/server_context_lifecycle.h"

#include <cstdint>
#include <cstring>

namespace nr2003::server {

struct StartupFlagFields;
struct StartupSession;
struct StartupTrackRules;
extern StartupFlagFields* volatile model_reset_interface_00bdaa48;
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void* selected_model_0075fba8;

std::uint8_t* __cdecl get_track_model_rules_00413e20();
bool __cdecl is_socket_context_005c2800(const void*);
std::int32_t __cdecl race_mode_005094c0();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
StartupTrackRules* __cdecl race_interface_005385f0();
StartupSession* __cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession*, void*, std::uint32_t);
long double __cdecl track_pair_forward_wrap_005168ba(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl record_session_completion_00535100(std::uint32_t, std::uint32_t, std::int32_t);

namespace {
using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Index = std::int32_t;
constexpr Index lane_count = 48;

template<class T> T load(const void* base, Word offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(base) + offset, sizeof value);
    return value;
}

template<class T> void store(void* base, Word offset, T value) {
    std::memcpy(static_cast<Byte*>(base) + offset, &value, sizeof value);
}

template<class R, class... Args> R invoke(void* self, Word slot, Args... args) {
    using Method = R (__thiscall*)(void*, Args...);
    return load<Method>(load<void*>(self, 0), slot)(self, args...);
}

Byte* model(Index lane) {
    // 004F5480 also accepts a signed index and performs no bounds check.
    return reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                                   static_cast<Word>(lane) * 0x2214u);
}

Byte* context(Index lane) { return load<Byte*>(model(lane), 0x138f); }

// The stock callers use 005C3380 with the unfiltered 005C3300 queue lookup.
bool pending_transfer(Byte* queue, Byte kind) {
    for (int index = 0; const auto* record = ::ringbufPeekNFromTail(queue, index); ++index)
        if (load<Byte>(record, 0x21) == kind) return true;
    return false;
}

bool ready_to_submit(Index lane, Byte kind) {
    if (!is_socket_context_005c2800(context(lane))) return false;
    auto* const queue = context(lane) + 0xb6;
    return ::ringbufHead(queue) != nullptr && !pending_transfer(queue, kind);
}

// 00539060, for the zero fifth argument used by every lane-tick transfer.
bool submit_lane_update(Index lane, Byte kind, Word size, const void* data) {
    auto* const record = model(lane);
    if (!load<Byte>(record, 0x59a)) return true;
    auto* const recipient = context(lane);
    if (!recipient) {
        // 0052CE20 dispatches to the live local model controller, not a socket.
        invoke<void>(load<void*>(record, 0x13a3), 0x0c, record, Word{kind}, size, data, Word{0});
        return true;
    }
    if (pending_transfer(recipient + 0xb6, kind)) return false;
    const auto i = context_index_005c2920(context(lane));
    if (load<Index>(server_zero_state_00760000, 0x00be0213u - 0x00760000u +
                                              static_cast<Word>(i) * 0x3ecu) != 3) return false;
    return submit_context_transfer_005c33c0(context(lane), kind, size, data);
}

// 00415A80: the per-lane word in race mode 5, otherwise the common word.
void update_lane_word(StartupTrackRules* self, Index lane) {
    const Half word = load<Half>(self, race_mode_005094c0() == 5 ? 0x436f + 2 * lane : 0xc9);
    const Word sent = 0x1be0 + 2 * lane;
    if (load<Half>(self, sent) != word && ready_to_submit(lane, 0xc4) &&
        submit_lane_update(lane, 0xc4, sizeof word, &word)) store(self, sent, word);
}

#pragma pack(push, 1)
struct RuleTimeUpdate {
    Half row;
    double time;
};
struct CompletionUpdate {
    Word event;
    Byte identity;
};
#pragma pack(pop)
static_assert(sizeof(RuleTimeUpdate) == 10 && sizeof(CompletionUpdate) == 5);

// 00415B20: the x87 comparison skips equal values, but not unordered values.
void update_lane_times(StartupTrackRules* self, Index lane) {
    for (Index row = 11; row >= 0; --row) {
        const Word source = 0x29 + 12 * row;
        const Word sent = 0x9e0 + 8 * (lane + lane_count * row);
        if (load<double>(self, source) == load<double>(self, sent)) continue;
        if (!ready_to_submit(lane, 0xc2)) return;
        const RuleTimeUpdate packet{static_cast<Half>(row), load<double>(self, source)};
        if (submit_lane_update(lane, 0xc2, sizeof packet, &packet))
            store(self, sent, load<double>(self, source));
    }
}

void* flag_rule(StartupFlagFields* flags, Index index) {
    return load<void**>(flags, 4)[index]; // 00534A40
}

bool next_active_flag_rule(Index& index) {
    auto* const flags = model_reset_interface_00bdaa48;
    do {
        ++index;
    } while (index < load<Index>(flags, 8) && !load<Byte>(flag_rule(flags, index), 0xc4));
    return index < load<Index>(flags, 8);
}

Word completion_word(Index index, Index lane) {
    return load<Word>(flag_rule(model_reset_interface_00bdaa48, index), 4 + 4 * lane); // 00534EE0
}

// 00415BF0: test the flag slices in order, then apply the rule's pending-event
// callbacks. The snapshot and the local completion write both require success.
void update_lane_completions(StartupTrackRules* self, Index lane) {
    for (Index row = -1; next_active_flag_rule(row);) {
        const Word sent = 0x2540 + 4 * (lane_count * row + lane);
        if (((completion_word(row, lane) ^ load<Word>(self, sent)) & 0x000fu) == 0 &&
            ((completion_word(row, lane) ^ load<Word>(self, sent)) & 0xfff0u) == 0 &&
            !invoke<Byte>(flag_rule(model_reset_interface_00bdaa48, row), 0, lane)) continue;
        if (!ready_to_submit(lane, 0xc3)) return;
        CompletionUpdate packet{completion_word(row, lane), static_cast<Byte>(row)};
        const Byte pending = invoke<Byte>(flag_rule(model_reset_interface_00bdaa48, row), 0, lane);
        packet.event = (packet.event & ~0x10000u) | ((pending & 1u) << 16);
        if (packet.event & 0x10000u)
            invoke<void>(flag_rule(model_reset_interface_00bdaa48, row), 4, lane);
        if (submit_lane_update(lane, 0xc3, sizeof packet, &packet)) {
            store(self, sent, completion_word(row, lane));
            record_session_completion_00535100(packet.event, packet.identity, lane);
        }
    }
}

// 00415DF0: C5 uses a seven-bit lane index; the native stack byte's high bit is
// indeterminate at entry, and both 0053E390 and Main 0053E880 mask it out.
void update_lane_bytes(StartupTrackRules* self, Index lane) {
    for (Index row = 0; row != lane_count; ++row) {
        const Word sent = 0x1c40 + lane_count * row + lane;
        const Word source = 0xcb + row;
        if (load<Byte>(self, sent) == load<Byte>(self, source)) continue;
        if (!ready_to_submit(lane, 0xc5)) return;
        const Byte packet[]{static_cast<Byte>(row), load<Byte>(self, source)};
        if (submit_lane_update(lane, 0xc5, sizeof packet, packet))
            store(self, sent, load<Byte>(self, source));
    }
}

// 00415ED0: 0053B1B0 returns the lane status in AL, not full EAX.
void update_lane_session_status(StartupTrackRules* self, Index lane) {
    const auto query = [lane] {
        return static_cast<Byte>(query_session_lane_0053b1b0(server_session_interface_005385d0(), nullptr, lane));
    };
    const Word sent = 0x3d40 + lane;
    if (load<Byte>(self, sent) == query() || !ready_to_submit(lane, 0xc6)) return;
    const Byte packet = query();
    if (submit_lane_update(lane, 0xc6, sizeof packet, &packet)) store(self, sent, packet);
}

struct LanePacket {
    Half number;
    Byte reference;
    Byte flags;
};
static_assert(sizeof(LanePacket) == 4);

Byte replace_bits(Byte value, Byte mask, Word replacement) {
    return static_cast<Byte>((value & ~mask) | (replacement & mask));
}

// 00415950/004159C0 ignore and preserve the two high flag bits, respectively.
void publish_lane_packet(StartupTrackRules* self, Index lane, Byte kind,
                         Word sent, const LanePacket& packet) {
    const auto previous = load<LanePacket>(self, sent);
    if (previous.number == packet.number && previous.reference == packet.reference &&
        ((previous.flags ^ packet.flags) & 0x3f) == 0) return;
    if (submit_lane_update(lane, kind, sizeof packet, &packet)) {
        auto accepted = packet;
        accepted.flags = replace_bits(load<Byte>(self, sent + 3), 0x3f, packet.flags);
        store(self, sent, accepted);
    }
}

bool lane_has_order(Index lane) {
    const auto* rules = get_track_model_rules_00413e20();
    return lane != -1 && load<Index>(rules, 0x18c + 13u * lane) != -1 &&
                        load<Index>(rules, 0x188 + 13u * lane) != -1;
}

Index lane_order_value(Index lane, Word field) {
    const auto* rules = get_track_model_rules_00413e20();
    return lane >= 0 && lane < lane_count ? load<Index>(rules, field + 13u * lane) : -1;
}

bool has_lane_car(Index lane) {
    return model(lane) && load<void*>(model(lane), 0x5ae);
}

Index order_reference(Index rank, Index group) {
    return invoke<Index>(get_track_model_rules_00413e20(), 0x1c, rank, group);
}

bool models_match(Index first, Index second) {
    return invoke<Byte>(get_track_model_rules_00413e20(), 0x40, model(first), model(second), 0.0f) != 0;
}

void clear_lane_packet(LanePacket& packet) {
    packet.number = 0xfc19;
    packet.reference = 0x31;
    packet.flags &= 0xc0;
}

void identify_lane(StartupTrackRules* self, LanePacket& packet, Index lane) {
    packet.number = load<Half>(model(lane), 0x1222);
    packet.reference = replace_bits(packet.reference, 0xbf,
                                    (static_cast<Word>(lane) & 0x3f) | (load<Byte>(self, 0x4061 + lane) << 7));
}

bool lane_deadline_elapsed(const double* start) {
    static const double delay = 10.0;
    Half status;
    __asm {
        call race_clock_00509530
        mov edx, start
        fld qword ptr [edx]
        fadd qword ptr [delay]
        fcompp
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0500) == 0x0100;
}

bool lane_gap_below_limit(Word first, Word second) {
    static const float limit = 20.0f;
    Half status;
    __asm {
        push second
        push first
        call track_pair_forward_wrap_005168ba
        fcomp dword ptr [limit]
        add esp, 8
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0500) == 0x0100;
}

bool restrict_laps(StartupTrackRules* self, Index lane) {
    const Word row = load<Word>(load<void*>(model(lane), 0x21e8), 0);
    const Word mode = load<Word>(self, 0x4333 + 4 * row);
    return mode == 2 || (mode == 1 && load<Byte>(self, 0x433b + lane) != 0);
}

bool special_order_lane(StartupTrackRules* self, Index lane) {
    return lane == load<Index>(self, 0x43d7) ||
           (lane == load<Index>(self, 0x43d3) && game_server_model_mode_00509670(-1) == 3);
}

// 00415F70, 00415FF2–0041631F.
void update_primary_order(StartupTrackRules* self, Index lane) {
    const Word sent = 0x3d70 + 4 * lane;
    auto packet = load<LanePacket>(self, sent);
    if (!has_lane_car(lane)) return;
    const Index rank = lane_order_value(lane, 0x18c);
    const Index group = lane_order_value(lane, 0x188);
    Index reference = -1;
    if (lane_has_order(lane) && (rank != 0 || special_order_lane(self, lane))) {
        packet.flags &= ~0x20;
        const Index first = load<Index>(self, 0x43d7);
        if (!special_order_lane(self, lane)) {
            reference = order_reference(rank, group);
        } else {
            const auto start = load<double>(race_interface_005385f0(), 0xb5);
            if (lane_deadline_elapsed(&start)) {
                if (lane == first && (reference = load<Index>(self, 0x43d3)) != -1)
                    packet.flags |= 0x20;
                else
                    reference = load<Index>(selected_model_0075fba8, 0x5b2);
            }
        }
    }
    if (reference == -1) clear_lane_packet(packet);
    else if (has_lane_car(reference)) {
        identify_lane(self, packet, reference);
        packet.reference = replace_bits(packet.reference, 0x40, models_match(reference, lane) ? 0 : 0x40);
    }
    if (lane_has_order(lane)) {
        packet.flags |= 0x08;
        const Byte lane_flag = invoke<Byte>(get_track_model_rules_00413e20(), 0x28, lane);
        packet.flags = replace_bits(packet.flags, 0x12, (lane_flag << 4) | (static_cast<Word>(group) << 1));
    } else {
        packet.flags &= ~0x18;
    }
    packet.flags = replace_bits(packet.flags, 0x04,
                               load<Index>(get_track_model_rules_00413e20(), 0x3f4) < 2 ? 4 : 0);
    packet.flags = replace_bits(packet.flags, 1, restrict_laps(self, lane));
    publish_lane_packet(self, lane, 0xca, sent, packet);
}

Index last_group_rank(Index group) {
    const auto* rules = get_track_model_rules_00413e20();
    if (group >= load<Index>(rules, 0x3f4)) return -2;
    for (Index rank = lane_count - 1; rank >= 0; --rank)
        if (load<Index>(rules, 0x04 + 4 * group + 8 * rank) != -1) return rank;
    return -1;
}

Index next_group_lane(Index rank, Index group) {
    if (rank == last_group_rank(group)) return -1;
    const auto* rules = get_track_model_rules_00413e20();
    return group >= 0 && group < load<Index>(rules, 0x3f4)
        ? load<Index>(rules, 0x0c + 4 * group + 8 * rank) : -1;
}

Index special_secondary_reference(StartupTrackRules* self, Index lane, Index rank, Index group) {
    if (load<Index>(self, 0x3f54) >= 6) return -1;
    const auto* car_link = load<const Byte*>(model(lane), 4);
    if (!car_link || reinterpret_cast<std::uintptr_t>(car_link) == 4 || !load<Byte>(self, 0x4061 + lane))
        return -1;
    const Index other = load<Index>(car_link - 4, 0x5b2);
    if (other == load<Index>(selected_model_0075fba8, 0x5b2) || !models_match(other, lane)) return -1;
    if (!lane_gap_below_limit(load<Word>(load<void*>(model(lane), 0x5ae), 0x3c),
                              load<Word>(load<void*>(model(other), 0x5ae), 0x3c))) return -1;
    if (group != lane_order_value(other, 0x188) || rank >= lane_order_value(other, 0x18c)) return -1;
    return other;
}

// 00415F70, 0041635B–0041679E.
void update_secondary_order(StartupTrackRules* self, Index lane) {
    const Word sent = 0x3e30 + 4 * lane;
    auto packet = load<LanePacket>(self, sent);
    Index reference = -1;
    if (lane_has_order(lane)) {
        const Index rank = lane_order_value(lane, 0x18c);
        const Index group = lane_order_value(lane, 0x188);
        reference = next_group_lane(rank, group);
        const Index alternate = special_secondary_reference(self, lane, rank, group);
        if (alternate != -1) reference = alternate;
        const Index ahead = order_reference(rank, group);
        if (has_lane_car(lane) && reference != -1 && has_lane_car(reference) &&
            (alternate != -1 || ahead == -1 || (has_lane_car(ahead) && models_match(ahead, reference)))) {
            identify_lane(self, packet, reference);
            if (alternate != -1) packet.reference |= 0x40;
            else {
                const bool adjust = load<Index>(self, 0x3f54) <= 1 &&
                    reference == load<Index>(selected_model_0075fba8, 0x5b2);
                if (adjust) store(selected_model_0075fba8, 0x1a8a,
                                  load<Word>(selected_model_0075fba8, 0x1a8a) - 1u);
                packet.reference = replace_bits(packet.reference, 0x40, models_match(reference, lane) ? 0x40 : 0);
                if (adjust) store(selected_model_0075fba8, 0x1a8a,
                                  load<Word>(selected_model_0075fba8, 0x1a8a) + 1u);
            }
        }
    }
    if (reference == -1) clear_lane_packet(packet);
    packet.flags &= 0xc0;
    publish_lane_packet(self, lane, 0xcb, sent, packet);
}

void update_lane_order(StartupTrackRules* self, Index lane) {
    if (race_mode_005094c0() != 7 ||
        (load<Index>(self, 0x3f54) == 7 && lane != load<Index>(self, 0x43d7))) return;
    if (ready_to_submit(lane, 0xca)) update_primary_order(self, lane);
    if (ready_to_submit(lane, 0xcb)) update_secondary_order(self, lane);
}
} // namespace

// Server 004167B0–00416845, track-rule table 006EBCF8 + 0x24.
void __thiscall update_track_rule_lanes_004167b0(StartupTrackRules* self) {
    auto* const time = reinterpret_cast<Byte*>(self) + 0x14;
    __asm {
        call race_clock_00509530
        mov edx, time
        fadd qword ptr [edx]
        fstp qword ptr [edx + 8]
    }
    // 004167BD–004167F5 only computes and discards 0054AE50's damage score.
    // The damage accessor and score readers have no memory writes.
    for (Index lane = 0; lane != lane_count; ++lane) {
        if (!load<Byte>(model(lane), 0x59a)) continue;
        update_lane_word(self, lane);
        update_lane_times(self, lane);
        update_lane_completions(self, lane);
        update_lane_bytes(self, lane);
        update_lane_session_status(self, lane);
        update_lane_order(self, lane);
    }
}

} // namespace nr2003::server
