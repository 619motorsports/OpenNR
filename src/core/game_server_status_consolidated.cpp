#include "../platform/msvc_alias.h"
#include "game_server_status_packets.h"
#include "../menus/audio_root.h"
#include "../network/context_status_ratio.h"
#include "../network/context_transfers.h"
#include "../network/discovery_configuration.h"
#include "../physics/model_wear.h"
#include "../physics/track_initialization.h"
#include <cstring>
#include "game_server_session_control.h"
#include "game_server_track_reactions.h"
#include "game_server_track_response.h"
#include "vehicle_state_startup.h"
#include "../network/communication.h"
#include "../network/socket_service.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_initialize.h"

// === src/core/game_server_status_packet_build.cpp ===
namespace nr2003::core {
using nr::physics::model_time_00509a20;

// NR2003.exe 00544EB0, 468 bytes. Only the original packet fields receive writes.
void __cdecl send_server_status_00544eb0(std::uint8_t* context) {
    const auto phase = game_server_phase_count_00544e90();
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    if (network::context_send_available_005c2e40(context) <= 0) return;
    std::uint8_t packet[16];
    network::set_packet_count_005c3670(packet, 5);
    void* model = nullptr;
    if (phase != 0) model = server_record_field<void*>(index, 0);
    if (model != nullptr) {
        const auto model_index = *reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(model) + 0x122E);
        const auto session = game_server_session_index_00509990();
        auto word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFFF00Fu) ^ ((session & 0xFFu) << 4));
        const auto mode = static_cast<std::uint32_t>(game_server_model_mode_00509b60(model_index));
        word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFu) ^ (mode << 12));
        const auto race_mode = static_cast<std::uint32_t>(nr::physics::race_mode_005099b0());
        const auto low = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) = static_cast<std::uint16_t>(((race_mode & 0xFFu) << 8) ^ low);
        const auto server_mode = game_server_mode_00544bb0();
        const auto nibble = (server_mode ^ server_packet_field<std::uint8_t>(packet, 2)) & 0xFu;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>(nibble);
        const auto bits = phase == 2 ? 1u : (phase == 3 ? 2u : 0u);
        const auto low_flags = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) ^= static_cast<std::uint16_t>(((bits << 6) ^ low_flags) & 0xC0u);
        auto read_model_time = []() {
            return reinterpret_cast<double (__cdecl*)()>(model_time_00509a20)();
        };
        server_packet_field<float>(packet, 4) = static_cast<float>(read_model_time());
        const double saved = read_model_time();
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<double>(output_index, -0x18F) = saved;
    } else {
        const auto flags = *reinterpret_cast<volatile std::uint32_t*>(game_server_session_00bebd38 + 0x4C);
        server_packet_field<std::uint16_t>(packet, 2) &= 0xF00F;
        if ((flags & 0x800u) != 0) {
            const auto selected = *reinterpret_cast<volatile std::uint16_t*>(game_server_session_00bebd38 + 0x116);
            const auto word = server_packet_field<std::uint32_t>(packet, 2);
            server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>(((selected << 4) ^ word) & 0xFF0u);
        }
        auto header = server_packet_field<std::uint16_t>(packet, 0);
        server_packet_field<std::uint8_t>(packet, 3) &= 0xF;
        header &= 0xFF;
        const auto server_mode = game_server_mode_00544bb0();
        const auto low = server_packet_field<std::uint8_t>(packet, 2);
        header &= 0xFF3F;
        server_packet_field<std::uint16_t>(packet, 0) = header;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((server_mode ^ low) & 0xFu);
        server_packet_field<std::uint32_t>(packet, 4) = 0;
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(output_index, -0x18F) = 0;
        server_record_field<std::uint32_t>(output_index, -0x18B) = 0;
    }
    server_packet_field<std::uint32_t>(packet, 8) = game_server_sequence_00544be0();
    network::enqueue_context_packets_005c2ec0(context, 1, packet);
}

// NR2003.exe 00545090, 350 bytes. The two time calls keep their separate FLOAT and DOUBLE stores.
void __cdecl prepare_server_phase_three_packet_00545090(std::uint8_t* context) {
    if (network::context_send_available_005c2e40(context) <= 0) return;
    std::uint8_t packet[16];
    network::set_packet_count_005c3670(packet, 5);
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* model = server_record_field<std::uint8_t*>(index, 0);
    if (model == nullptr) {
        server_packet_field<std::uint16_t>(packet, 2) &= 0xF;
        server_packet_field<std::uint8_t>(packet, 1) &= 0;
        const auto session_mode = game_server_session_mode_005099a0();
        const auto low = server_packet_field<std::uint8_t>(packet, 2);
        server_packet_field<std::uint8_t>(packet, 0) &= 0x3F;
        server_packet_field<std::uint32_t>(packet, 4) = 0;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((session_mode ^ low) & 0xFu);
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(output_index, -0x18F) = 0;
        server_record_field<std::uint32_t>(output_index, -0x18B) = 0;
    } else {
        const auto model_index = *reinterpret_cast<volatile std::int32_t*>(model + 0x122E);
        const auto session = game_server_session_index_00509990();
        auto word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFFF00Fu) ^ ((session & 0xFFu) << 4));
        const auto mode = static_cast<std::uint32_t>(game_server_model_mode_00509b60(model_index));
        word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFu) ^ (mode << 12));
        const auto race_mode = static_cast<std::uint32_t>(nr::physics::race_mode_005099b0());
        const auto low = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) = static_cast<std::uint16_t>(((race_mode & 0xFFu) << 8) ^ low);
        const auto session_mode = game_server_session_mode_005099a0();
        const auto nibble = server_packet_field<std::uint8_t>(packet, 2);
        server_packet_field<std::uint8_t>(packet, 0) &= 0x3F;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((session_mode ^ nibble) & 0xFu);
        auto read_model_time = []() {
            return reinterpret_cast<double (__cdecl*)()>(model_time_00509a20)();
        };
        server_packet_field<float>(packet, 4) = static_cast<float>(read_model_time());
        const double saved = read_model_time();
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<double>(output_index, -0x18F) = saved;
    }
    server_packet_field<std::uint32_t>(packet, 8) = game_server_sequence_00544be0();
    network::enqueue_context_packets_005c2ec0(context, 1, packet);
}

// NR2003.exe 00547750.
void __cdecl update_game_server_00547750() {
    std::uint8_t* context = nullptr;
    while (network::next_state_context_005c2db0(&context)) {
        if (network::context_state_005c2d40(context) != 2) {
            continue;
        }

        const std::int32_t index = network::context_index_005c2e10(context);
        auto* const record_base =
            game_server_records_00be11a7 + static_cast<std::ptrdiff_t>(index) * 1004 - 399;
        auto* const model = *reinterpret_cast<std::uint8_t* const*>(record_base + 0x18f);
        const std::int32_t interval_seconds =
            (model != nullptr && *reinterpret_cast<const std::int32_t*>(model + 4) != 0) ? 30 : 5;
        const std::int32_t last_sent = *reinterpret_cast<const std::int32_t*>(record_base + 0x25b);
        if (network::interrupt_count_005f7cd0() <=
            last_sent + network::task_rate_005f7c50() * interval_seconds) {
            continue;
        }
        if (static_cast<std::uint8_t>(network::context_has_transfers_005c3850(context)) != 0) {
            continue;
        }

        auto* const stats_time = reinterpret_cast<std::int32_t*>(game_server_statistics_00bef2ea);
        auto* const stats_count =
            reinterpret_cast<std::int32_t*>(game_server_statistics_00bef2ea + 4);
        auto* const stats_max_slot =
            reinterpret_cast<std::int32_t*>(game_server_statistics_00bef2ea + 8);
        auto* const stats_entries =
            reinterpret_cast<std::uint16_t*>(game_server_statistics_00bef2ea + 12);

        const std::int32_t refresh_at = *stats_time + network::task_rate_005f7c50() * 3;
        if (network::interrupt_count_005f7cd0() > refresh_at) {
            std::memset(stats_entries, 0, 48 * sizeof(std::uint16_t));
            std::int32_t max_slot = -1;
            std::uint8_t* peer = nullptr;
            while (network::next_state_context_005c2db0(&peer)) {
                const std::int32_t peer_index = network::context_index_005c2e10(peer);
                auto* const peer_record =
                    game_server_records_00be11a7 + static_cast<std::ptrdiff_t>(peer_index) * 1004 - 399;
                if (network::context_state_005c2d40(peer) != 2) {
                    continue;
                }
                auto* const peer_model =
                    *reinterpret_cast<std::uint8_t* const*>(peer_record + 0x18f);
                if (peer_model == nullptr) {
                    continue;
                }
                const std::int32_t slot =
                    *reinterpret_cast<const std::int32_t*>(peer_model + 0x5b2);
                if (slot < 0 || slot >= 48) {
                    continue;
                }

                stats_entries[slot] |= 1u;

                const float ratio_scale =
                    *reinterpret_cast<const float*>(&nr::physics::track_constant_006ed00c[0]);
                const float half =
                    *reinterpret_cast<const float*>(&menus::audio_percent_scale_006ea4a4);
                std::int32_t quality = static_cast<std::int32_t>(
                    network::context_status_ratio_005c3320(peer) * ratio_scale + half);
                if (quality < 0) {
                    quality = 0;
                } else if (quality > 0x7f) {
                    quality = 0x7f;
                }
                stats_entries[slot] = static_cast<std::uint16_t>(
                    (stats_entries[slot] & ~0x00feu) |
                    ((static_cast<std::uint32_t>(quality) << 1) & 0x00feu));

                const float latency = static_cast<float>(network::context_latency_005c32d0(peer));
                const std::int32_t rate = network::task_rate_005f7c50();
                std::int32_t latency_value = static_cast<std::int32_t>(
                    static_cast<float>(rate) * latency *
                        network::discovery_minimum_interval_006e9804 +
                    half);
                if (latency_value < 0) {
                    latency_value = 0;
                } else if (latency_value > 0x7f) {
                    latency_value = 0x7f;
                }
                stats_entries[slot] = static_cast<std::uint16_t>(
                    (stats_entries[slot] & ~0x7f00u) |
                    ((static_cast<std::uint32_t>(latency_value) << 8) & 0x7f00u));

                if (slot > max_slot) {
                    max_slot = slot;
                }
                ++(*stats_count);
            }
            *stats_max_slot = max_slot;
            *stats_time = network::interrupt_count_005f7cd0();
        }

        if (*stats_count > 0) {
            const auto payload_size = static_cast<std::uint32_t>(*stats_max_slot * 2 + 2);
            if (network::submit_context_transfer_005c38b0(context, 0x87u, payload_size, stats_entries) != 0) {
                *reinterpret_cast<std::int32_t*>(record_base + 0x25b) =
                    network::interrupt_count_005f7cd0();
            }
        }
    }
}
}

// === src/core/game_server_status_packet_contexts.cpp ===
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];

namespace {
std::uint8_t* race_cell(std::uint32_t address) {
    return main_zero_state_00761000 + (address - 0x00761000u);
}

std::int32_t wrap_track_delta_00516d7a(std::int32_t from, std::int32_t to) {
    std::int32_t d = to - from;
    const auto half_neg = static_cast<std::int32_t>(nr::physics::track_word_00bb3f54);
    const auto full = static_cast<std::int32_t>(nr::physics::track_word_00b9cbb4);
    const auto half_pos = static_cast<std::int32_t>(nr::physics::track_word_00b9cf58);
    if (d < half_neg)
        return d + full;
    if (d > half_pos)
        return d - full;
    return d;
}

std::int32_t wrap_track_pos_00516e3a(std::int32_t pos) {
    const auto full = static_cast<std::int32_t>(nr::physics::track_word_00b9cbb4);
    while (pos < 0)
        pos += full;
    while (pos >= full)
        pos -= full;
    return pos;
}

float track_pair_wrap_float_00516d3a(float a, float b) {
    std::uint32_t ab = 0, bb = 0;
    std::memcpy(&ab, &a, 4);
    std::memcpy(&bb, &b, 4);
    return reinterpret_cast<float (__cdecl*)(std::uint32_t, std::uint32_t)>(track_pair_wrap_00516d3a)(ab, bb);
}

struct PackedCarNode {
    PackedCarNode* next;
    std::uint8_t* model;
    std::int32_t pos;
    std::int32_t lat;
    std::int32_t tick_diff;
    std::uint32_t pad14;
    std::uint32_t pad18;
    std::int32_t heading;
};
NR_ASSERT_LAYOUT_32((sizeof(PackedCarNode) == 0x20), "");

struct PackedSubgroup {
    std::int32_t mode;
    std::int32_t count;
    std::int32_t min_lat;
    std::int32_t max_lat;
    PackedCarNode* head;
    PackedCarNode* tail;
    PackedCarNode nodes[16];
};
NR_ASSERT_LAYOUT_32((sizeof(PackedSubgroup) == 0x218), "");

struct PackedPacketGroup {
    std::int32_t subgroup_count;
    PackedSubgroup subgroups[16];
    std::int32_t byte_size;
};
NR_ASSERT_LAYOUT_32((sizeof(PackedPacketGroup) == 0x2188), "");

void reset_race_packet_groups_005b1e90() {
    server_packet_field<std::int32_t>(race_cell(0x00e7d7bcu), 0) = 0;
    server_packet_field<std::uint32_t>(race_cell(0x00e83c58u), 0) = 0;
    server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0) =
        network::count10_005cebb0(static_cast<std::uint32_t>(network::server_count_005f7cc0()));
}

bool race_model_should_skip_005b1770(std::uint8_t* model) {
    if ((reinterpret_cast<ServerSessionControlModel*>(model)->active_005a1980() & 0xffu) == 0)
        return true;
    if (server_packet_field<std::uint32_t>(model, 4) == 0)
        return true;
    auto* const phys = server_packet_field<std::uint8_t*>(model, 0x5ae);
    const auto bit = std::uint32_t{1} << server_packet_field<std::uint32_t>(phys, 0x50);
    if ((bit & server_packet_field<std::uint32_t>(race_cell(0x00e83c7cu), 0)) == 0)
        return true;
    const auto slot = server_packet_field<std::uint32_t>(model, 0x5b2);
    if (race_cell(0x00e7d778u)[slot] != 0)
        return true;
    const auto mode = server_packet_field<std::int32_t>(model, 0x5ba);
    if (mode != 2) {
        const auto cur_tick = server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0);
        const auto model_tick = reinterpret_cast<ServerSessionControlModel*>(model)->tick_005a19a0();
        const auto diff = network::difference10_005ceb90(model_tick, cur_tick);
        if (diff < -0x37 || diff > 8)
            return true;
    }
    const float lat = server_packet_field<float>(phys, 0x40);
    return !(lat > -300.0f && lat < 300.0f);
}

void init_packed_subgroup_005b1b10(PackedSubgroup* sg, std::uint8_t* model) {
    const auto mode = server_packet_field<std::int32_t>(model, 0x5ba);
    sg->mode = mode;
    sg->count = 1;
    PackedCarNode* node = &sg->nodes[0];
    sg->head = node;
    sg->tail = node;
    node->next = nullptr;
    node->model = model;
    node->pos = 0;
    node->lat = 0;
    node->heading = 0;
    if (mode == 0) {
        node->pos = server_packet_field<std::int32_t>(model, 0x613);
        node->lat = server_packet_field<std::int32_t>(model, 0x617);
    } else if (mode == 1) {
        node->pos = server_packet_field<std::int32_t>(model, 0x613);
        node->lat = server_packet_field<std::int32_t>(model, 0x617);
        node->heading = server_packet_field<std::int32_t>(model, 0x61b);
    }
    node->pos = wrap_track_pos_00516e3a(node->pos);
    sg->min_lat = node->lat;
    sg->max_lat = node->lat;
    const auto cur_tick = server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0);
    const auto model_tick = reinterpret_cast<ServerSessionControlModel*>(model)->tick_005a19a0();
    node->tick_diff = network::difference10_005ceb90(model_tick, cur_tick);
    race_cell(0x00e7d778u)[server_packet_field<std::uint32_t>(model, 0x5b2)] = 1;
}

bool try_add_to_subgroup_005b1bd0(PackedSubgroup* sg, std::uint8_t* model) {
    const auto mode = server_packet_field<std::int32_t>(model, 0x5ba);
    std::uint32_t tick = 0;
    std::int32_t pos = 0, lat = 0, heading = 0;
    if (mode == 0) {
        tick = server_packet_field<std::uint32_t>(model, 0x5bf);
        pos = server_packet_field<std::int32_t>(model, 0x613);
        lat = server_packet_field<std::int32_t>(model, 0x617);
    } else if (mode == 1) {
        tick = server_packet_field<std::uint32_t>(model, 0x5bf);
        pos = server_packet_field<std::int32_t>(model, 0x613);
        lat = server_packet_field<std::int32_t>(model, 0x617);
        heading = server_packet_field<std::int32_t>(model, 0x61b);
    }
    pos = wrap_track_pos_00516e3a(pos);
    const std::int32_t new_min = lat < sg->min_lat ? lat : sg->min_lat;
    const std::int32_t new_max = lat > sg->max_lat ? lat : sg->max_lat;
    if (mode != sg->mode || sg->count >= 16)
        return false;
    if (((new_max - new_min + 1) / 2) + 0x200 > 0x8000)
        return false;

    const auto cur_tick = server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0);
    const auto fill_node = [&](PackedCarNode* n) {
        n->model = model;
        n->pos = pos;
        n->lat = lat;
        n->tick_diff = network::difference10_005ceb90(tick, cur_tick);
        n->heading = heading;
        sg->min_lat = new_min;
        sg->max_lat = new_max;
        ++sg->count;
        race_cell(0x00e7d778u)[server_packet_field<std::uint32_t>(model, 0x5b2)] = 1;
    };

    const std::int32_t d_tail = wrap_track_delta_00516d7a(pos, sg->tail->pos);
    if (d_tail <= 0 && d_tail >= -0xffff) {
        PackedCarNode* n = &sg->nodes[sg->count];
        n->next = nullptr;
        sg->tail->next = n;
        sg->tail = n;
        fill_node(n);
        return true;
    }
    const std::int32_t d_head = wrap_track_delta_00516d7a(pos, sg->head->pos);
    if (d_head >= 0) {
        if (d_head > 0xffff)
            return false;
        PackedCarNode* n = &sg->nodes[sg->count];
        n->next = sg->head;
        sg->head = n;
        fill_node(n);
        return true;
    }
    if (d_tail <= 0)
        return false;
    PackedCarNode* prev = sg->head;
    PackedCarNode* cur = prev->next;
    while (cur != nullptr && wrap_track_delta_00516d7a(cur->pos, pos) > 0) {
        prev = cur;
        cur = cur->next;
    }
    PackedCarNode* n = &sg->nodes[sg->count];
    n->next = prev->next;
    prev->next = n;
    fill_node(n);
    return true;
}

std::int32_t try_pack_into_group_005b19e0(PackedPacketGroup* grp, std::uint8_t* model) {
    const auto mode = server_packet_field<std::int32_t>(model, 0x5ba);
    const std::int32_t entry_bytes = (mode != 0) ? 7 : 6;
    const auto avail = server_packet_field<std::uint32_t>(race_cell(0x00e7d7a8u), 0);
    const auto used = server_packet_field<std::uint32_t>(race_cell(0x00e83c58u), 0);
    const std::int32_t cur_aligned = (grp->byte_size + 15) & ~15;
    if (cur_aligned - grp->byte_size < entry_bytes) {
        if (avail - used < 16u || ((grp->byte_size + 15) >> 4) + 1 > 16)
            return 0;
    }
    for (std::int32_t i = grp->subgroup_count - 1; i >= 0; --i) {
        if (try_add_to_subgroup_005b1bd0(&grp->subgroups[i], model)) {
            grp->byte_size += entry_bytes;
            return entry_bytes;
        }
    }
    const std::int32_t needed = entry_bytes + 3;
    if (grp->subgroup_count >= 16)
        return 0;
    if (cur_aligned - grp->byte_size < needed) {
        if (avail - used < 16u || ((grp->byte_size + 15) >> 4) + 1 > 16)
            return 0;
    }
    init_packed_subgroup_005b1b10(&grp->subgroups[grp->subgroup_count], model);
    grp->byte_size += needed;
    ++grp->subgroup_count;
    return needed;
}

bool pack_grouped_model_005b18c0(std::uint8_t* model) {
    auto* const groups = reinterpret_cast<PackedPacketGroup*>(race_cell(0x00e7d7c0u));
    auto& grp_count = server_packet_field<std::int32_t>(race_cell(0x00e7d7bcu), 0);
    auto& used_bytes = server_packet_field<std::uint32_t>(race_cell(0x00e83c58u), 0);
    for (std::int32_t i = grp_count - 1; i >= 0; --i) {
        const auto prev_aligned = (groups[i].byte_size + 15) & ~15;
        if (try_pack_into_group_005b19e0(&groups[i], model) > 0) {
            const auto next_aligned = (groups[i].byte_size + 15) & ~15;
            used_bytes += static_cast<std::uint32_t>(next_aligned - prev_aligned);
            return true;
        }
    }
    if (grp_count >= 3)
        return false;
    const auto avail = server_packet_field<std::uint32_t>(race_cell(0x00e7d7a8u), 0);
    if (avail - used_bytes < 16u)
        return false;
    PackedPacketGroup* g = &groups[grp_count];
    g->subgroup_count = 0;
    g->byte_size = 4;
    if (try_pack_into_group_005b19e0(g, model) <= 0)
        return false;
    const auto aligned = static_cast<std::uint32_t>((g->byte_size + 15) & ~15);
    ++grp_count;
    used_bytes += aligned;
    return true;
}

bool queue_race_model_005b1820(std::uint8_t* context, std::uint8_t* model) {
    if (race_model_should_skip_005b1770(model))
        return false;
    const auto cur_tick = server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0);
    const auto model_tick = reinterpret_cast<ServerSessionControlModel*>(model)->tick_005a19a0();
    const auto diff = network::difference10_005ceb90(model_tick, cur_tick);
    const auto mode = server_packet_field<std::int32_t>(model, 0x5ba);
    if (mode != 2 && diff >= -0x37 && diff <= 8)
        return pack_grouped_model_005b18c0(model);
    auto& avail = server_packet_field<std::uint32_t>(race_cell(0x00e7d7a8u), 0);
    const auto used = server_packet_field<std::uint32_t>(race_cell(0x00e83c58u), 0);
    if (avail - used < 16u)
        return false;
    std::uint8_t* raw = (mode == 2) ? (model + 0x603) : nullptr;
    network::enqueue_context_packets_005c2ec0(context, 1, raw);
    race_cell(0x00e7d778u)[server_packet_field<std::uint32_t>(model, 0x5b2)] = 1;
    avail -= 16u;
    return true;
}

std::uint8_t* prev_active_model(std::uint8_t* m) {
    const auto link = server_packet_field<std::uintptr_t>(m, 8);
    return link ? reinterpret_cast<std::uint8_t*>(link - 4u) : nullptr;
}

std::uint8_t* next_active_model(std::uint8_t* m) {
    const auto link = server_packet_field<std::uintptr_t>(m, 4);
    return link ? reinterpret_cast<std::uint8_t*>(link - 4u) : nullptr;
}
std::uint32_t text_size(const char* text) {
    auto cursor = reinterpret_cast<std::uintptr_t>(text);
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<volatile const char*>(cursor++) == 0) break;
    }
    return ~remaining;
}
void send_view_error(std::uint8_t* context, char* text) {
    const auto code = server_error_code_0061cdf0(0x10);
    network::format_network_message_00619640(text, 80, code, nullptr);
    text[79] = 0;
    network::submit_context_transfer_005c38b0(context, 0x81, text_size(text), text);
    set_game_server_record_state_00544c20(context, 1);
}
}

// NR2003.exe 0061CDF0, ten bytes.
std::int32_t __cdecl server_error_code_0061cdf0(std::int32_t code) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(code) + 0x4B0u);
}

// NR2003.exe 00545470, 348 bytes. The transfer method writes only the native result byte.
void __cdecl update_server_view_transfer_00545470(std::uint8_t* context) {
    const auto index = network::context_index_005c2e10(context);
    const auto slot = static_cast<std::uint32_t>(index);
    if (!game_server_view_active_0061f420()) return;
    if (server_record_field<std::uint8_t>(slot, 0xD4) != 0) return;
    char text[80];
    if (server_view_transfer_pending_00625e40(index)) {
        void* data;
        std::int32_t bytes;
        std::uint8_t error;
        if (read_server_view_transfer_00625f70(&data, &bytes, &error, index) != 0) {
            if (error != 0) {
                send_view_error(context, text);
            } else if (bytes == 0 || (network::submit_context_transfer_005c38b0(context, 0x45,
                static_cast<std::uint32_t>(bytes), data) != 0 && finish_server_view_transfer_00625ff0(index))) {
                server_record_field<std::uint8_t>(slot, 0xD4) = 1;
            }
        }
    }
    if (server_view_transfer_pending_00625e40(index)) {
        const auto now = network::interrupt_count_005f7cd0();
        if (now > server_record_field<std::int32_t>(slot, 0xD0)) send_view_error(context, text);
    }
}

// NR2003.exe 005455D0, 317 bytes. Packet tails remain uninitialized.
void __cdecl update_server_phase_one_context_005455d0(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto state = game_server_record_state_00544d20(context);
    if (state == 0) {
        network::clear_context_received_005c2fb0(context);
        update_server_view_transfer_00545470(context);
    } else if (state == 1) {
        network::clear_context_received_005c2fb0(context);
        if (static_cast<std::uint8_t>(network::context_has_transfers_005c3850(context)) == 0)
            disconnect_game_server_model_00544d80(context);
    } else if (state == 2) {
        std::uint8_t received[16];
        while (network::context_receive_used_005c2ea0(context) > 0) {
            network::read_context_received_005c2f70(context, 1, received);
            if (network::packet_type_005c3650(received) == 4) {
                const auto sequence = game_server_sequence_00544be0();
                if (server_packet_field<std::uint32_t>(received, 4) != sequence)
                    server_record_field<std::uint8_t>(index, 5) = 1;
            }
        }
        if (server_record_field<std::uint8_t>(index, 5) != 0 &&
            static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x42, nullptr)) == 0 &&
            network::submit_context_transfer_005c38b0(context, 0x42, 0xAD, game_server_session_00bebd38) != 0)
            server_record_field<std::uint8_t>(index, 5) = 0;
        update_server_model_context_004fa490(context);
        if (network::context_send_available_005c2e40(context) > 0) {
            std::uint8_t packet[16];
            network::set_packet_count_005c3670(packet, 4);
            server_packet_field<std::uint32_t>(packet, 4) = game_server_sequence_00544be0();
            network::enqueue_context_packets_005c2ec0(context, 1, packet);
        }
    }
}

// NR2003.exe 00545D20, 320 bytes. The rate and counter retain DWORD wrapping before signed comparison.
void __cdecl update_server_phase_two_tail_00545d20(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto state = game_server_record_state_00544d20(context);
    if (state == 0) {
        update_server_view_transfer_00545470(context);
    } else if (state == 2) {
        if (server_record_field<std::uint8_t>(index, 5) != 0 &&
            static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x42, nullptr)) == 0 &&
            network::submit_context_transfer_005c38b0(context, 0x42, 0xAD, game_server_session_00bebd38) != 0)
            server_record_field<std::uint8_t>(index, 5) = 0;
        send_server_pending_packet_00545290(context);
        update_server_model_context_004fa490(context);
        send_server_status_00544eb0(context);
    } else if (state == 3) {
        update_server_model_context_004fa490(context);
        send_server_model_status_005451f0(context);
        if (server_record_field<std::uint8_t>(index, 6) != 0) {
            server_record_field<std::uint32_t>(index, 0x1C) += 1u;
            const auto rate = static_cast<std::uint32_t>(network::task_rate_005f7c50());
            const auto count = server_record_field<std::int32_t>(index, 0x1C);
            if (count > static_cast<std::int32_t>(rate + rate)) server_record_field<std::uint8_t>(index, 6) = 0;
        }
        const auto other_mode = nr::physics::race_mode_005099b0() != 5;
        if (!server_model_ready_004fa3c0(context)) {
            if (server_record_field<std::uint8_t>(index, -5) == 0 && report_server_model_004f9e70(context, 2, 0x866, nullptr) != 0)
                server_record_field<std::uint8_t>(index, -5) = 1;
        } else if (game_server_phase_count_00544e90() == 1 && other_mode) {
            update_server_model_race_005b1120(context);
        }
    }
}

// Main 005B1120..005B1764, 1,605 bytes: selects priority nearby cars, packs
// grouped telemetry packets (type 0x20) within the context send budget, and enqueues them.
void __cdecl update_server_model_race_005b1120(std::uint8_t* context) {
    const auto avail_bytes = static_cast<std::uint32_t>(network::context_send_available_005c2e40(context)) << 4u;
    server_packet_field<std::uint32_t>(race_cell(0x00e7d7a8u), 0) = avail_bytes;
    if (avail_bytes < 16u)
        return;

    auto active_count = server_packet_field<std::int32_t>(server_active_model_count_00acca28, 0);
    const auto client_idx = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* const client_row = race_cell(0x00be1018u) + client_idx * 0x3ecu;
    auto* const client_model = server_packet_field<std::uint8_t*>(client_row, 0x18f);
    if (client_model == nullptr)
        return;
    if (server_packet_field<std::uint32_t>(client_model, 4) != 0)
        --active_count;
    if (active_count == 0)
        return;

    reset_race_packet_groups_005b1e90();
    std::memset(race_cell(0x00e7d778u), 0, 48);
    server_packet_field<std::uint32_t>(race_cell(0x00e83c7cu), 0) = 0x3eu;
    race_cell(0x00e7d778u)[server_packet_field<std::uint32_t>(client_model, 0x5b2)] = 1;

    auto* const race_iface = nr::physics::race_interface_00538ae0();
    using RaceFlagFn = std::int32_t(__thiscall*)(void*);
    const auto race_flag = reinterpret_cast<RaceFlagFn>(
        (*reinterpret_cast<void** const*>(race_iface))[0x38 / 4])(race_iface);
    const bool send_pace_cars =
        (nr::physics::race_mode_005099b0() == 7 && game_server_model_mode_00509b60(-1) < 4) ||
        race_flag == 1 || race_flag == 3;
    if (send_pace_cars) {
        auto* const head = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
        auto* cur = head;
        if (cur != nullptr) {
            do {
                if (server_packet_field<std::uint32_t>(cur, 4) != 0 &&
                    server_packet_field<std::uint32_t>(cur, 0x121a) == 0)
                    queue_race_model_005b1820(context, cur);
                cur = prev_active_model(cur);
            } while (cur != head);
        }
    }

    const auto budget_cars = static_cast<std::int32_t>((avail_bytes >> 2u) & 0x3ffffffcu);
    if (server_packet_field<std::int32_t>(server_active_model_count_00acca28, 0) >= budget_cars &&
        server_packet_field<std::uint8_t>(client_row, 0x195) == 0 &&
        auxiliary_model_kind_five_00535440(client_model) == 0) {
        const auto mask = track_model_alternate_00535410(client_model) != 0 ? 0x34u : 0x2au;
        server_packet_field<std::uint32_t>(race_cell(0x00e83c7cu), 0) = mask;
    } else {
        server_packet_field<std::uint32_t>(race_cell(0x00e83c7cu), 0) = 0x3eu;
    }

    std::uint8_t* focus = nullptr;
    if (server_packet_field<std::uint8_t>(client_row, 0x195) != 0) {
        const auto bits = server_packet_field<std::uint16_t>(client_row, 0x1af);
        if ((bits & 0x1fc0u) != 0x1fc0u) {
            const auto slot = static_cast<std::int32_t>((bits >> 6u) & 0x7fu);
            auto* const target = static_cast<std::uint8_t*>(nr::physics::get_model_record_004f5970(slot));
            if (target != nullptr && server_packet_field<std::uint32_t>(target, 4) != 0)
                focus = target;
        }
        if (focus == nullptr)
            focus = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
    } else {
        focus = (server_packet_field<std::uint32_t>(client_model, 4) != 0)
                    ? client_model
                    : server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
    }

    auto* anchor = focus;
    while (auto* prev = prev_active_model(anchor)) {
        if (prev == focus)
            break;
        const float p_pos = server_packet_field<float>(server_packet_field<std::uint8_t*>(prev, 0x5ae), 0x3c);
        const float f_pos = server_packet_field<float>(server_packet_field<std::uint8_t*>(focus, 0x5ae), 0x3c);
        if (p_pos != f_pos)
            break;
        anchor = prev;
    }

    const float anchor_pos = server_packet_field<float>(server_packet_field<std::uint8_t*>(anchor, 0x5ae), 0x3c);
    bool first_fwd = true;
    auto* fwd = anchor;
    auto* bwd = prev_active_model(anchor);
    float fwd_dist = 0.0f;
    float bwd_dist = track_pair_wrap_float_00516d3a(
        anchor_pos, server_packet_field<float>(server_packet_field<std::uint8_t*>(bwd, 0x5ae), 0x3c));

    for (;;) {
        const bool fwd_ok = (fwd_dist >= 0.0f) && (fwd != anchor || first_fwd);
        const bool bwd_ok = (bwd_dist < 0.0f) && (bwd != anchor);
        if (!fwd_ok && !bwd_ok)
            break;
        std::uint8_t* pick = nullptr;
        if (fwd_ok && (!bwd_ok || (bwd_dist * -4.0f > fwd_dist))) {
            pick = fwd;
            fwd = next_active_model(fwd);
            fwd_dist = track_pair_wrap_float_00516d3a(
                anchor_pos, server_packet_field<float>(server_packet_field<std::uint8_t*>(fwd, 0x5ae), 0x3c));
        } else {
            pick = bwd;
            bwd = prev_active_model(bwd);
            bwd_dist = track_pair_wrap_float_00516d3a(
                anchor_pos, server_packet_field<float>(server_packet_field<std::uint8_t*>(bwd, 0x5ae), 0x3c));
        }
        first_fwd = false;
        if (!race_model_should_skip_005b1770(pick))
            queue_race_model_005b1820(context, pick);
    }

    const auto grp_count = server_packet_field<std::int32_t>(race_cell(0x00e7d7bcu), 0);
    auto* const groups = reinterpret_cast<PackedPacketGroup*>(race_cell(0x00e7d7c0u));
    auto* const pkt_buf = race_cell(0x00e83c90u);
    const auto cur_tick = server_packet_field<std::uint32_t>(race_cell(0x00e7d7b8u), 0);

    for (std::int32_t g = 0; g < grp_count; ++g) {
        PackedPacketGroup* grp = &groups[g];
        network::set_packet_count_005c3670(pkt_buf, 0x20u);
        const std::uint32_t slots_minus_1 = static_cast<std::uint32_t>(((grp->byte_size + 15) >> 4) - 1);
        auto w0 = server_packet_field<std::uint16_t>(pkt_buf, 0);
        w0 = static_cast<std::uint16_t>((w0 & ~0x3c0u) | ((slots_minus_1 << 6u) & 0x3c0u));
        w0 = static_cast<std::uint16_t>((w0 & 0x3ffu) | 0x400u);
        server_packet_field<std::uint16_t>(pkt_buf, 0) = w0;

        auto w2 = server_packet_field<std::uint16_t>(pkt_buf, 2);
        w2 = static_cast<std::uint16_t>((w2 & ~0x000fu) | (static_cast<std::uint32_t>(grp->subgroup_count - 1) & 0x0fu));
        w2 = static_cast<std::uint16_t>((w2 & ~0x3ff0u) | ((cur_tick << 4u) & 0x3ff0u));
        w2 = static_cast<std::uint16_t>(w2 & 0x3fffu);
        server_packet_field<std::uint16_t>(pkt_buf, 2) = w2;

        std::uint8_t* out = pkt_buf + 4;
        for (std::int32_t s = 0; s < grp->subgroup_count; ++s) {
            PackedSubgroup* sg = &grp->subgroups[s];
            const std::int32_t mid_lat = (sg->min_lat + sg->max_lat + 1) >> 10;
            std::uint16_t hdr = 0;
            hdr |= static_cast<std::uint16_t>(sg->mode & 1);
            hdr |= static_cast<std::uint16_t>(((sg->count - 1) << 1) & 0x1e);
            hdr |= static_cast<std::uint16_t>((mid_lat << 5) & 0xffe0);
            server_packet_field<std::uint16_t>(out, 0) = hdr;
            const std::uint8_t base_pos_hi = static_cast<std::uint8_t>((sg->head->pos >> 16) & 0xff);
            out[2] = base_pos_hi;
            out += 3;

            const std::int32_t base_lat = (static_cast<std::int16_t>(hdr & 0xffe0u)) << 4;
            std::int32_t cur_pos = static_cast<std::int32_t>(static_cast<std::uint32_t>(base_pos_hi) << 16u);
            for (PackedCarNode* n = sg->head; n != nullptr; n = n->next) {
                const auto car_slot = server_packet_field<std::uint32_t>(n->model, 0x5b2) & 0x7fu;
                const auto aux_flag = server_packet_field<std::uint32_t>(
                    nr::physics::model_aux_records_00b32e20[car_slot], 0x328) & 1u;
                std::uint16_t meta = static_cast<std::uint16_t>(car_slot);
                meta |= static_cast<std::uint16_t>(((n->tick_diff + 0x17) << 7) & 0x1f80);
                meta |= static_cast<std::uint16_t>(aux_flag << 13u);

                const std::int32_t dp = wrap_track_delta_00516d7a(cur_pos, n->pos);
                server_packet_field<std::uint16_t>(out, 0) = static_cast<std::uint16_t>(dp & 0xffff);
                server_packet_field<std::uint16_t>(out, 2) = static_cast<std::uint16_t>(n->lat - base_lat);
                if (sg->mode != 0) {
                    meta |= static_cast<std::uint16_t>(((n->heading >> 8) << 14) & 0xc000);
                    server_packet_field<std::uint16_t>(out, 4) = meta;
                    out[6] = static_cast<std::uint8_t>(n->heading & 0xff);
                    out += 7;
                } else {
                    server_packet_field<std::uint16_t>(out, 4) = meta;
                    out += 6;
                }
                cur_pos = wrap_track_pos_00516e3a(cur_pos + (dp & 0xffff));
            }
        }
        const auto packet_slots = ((server_packet_field<std::uint32_t>(pkt_buf, 0) >> 6u) & 0x0fu) + 1u;
        network::enqueue_context_packets_005c2ec0(context, static_cast<std::int32_t>(packet_slots), pkt_buf);
    }
}
}
