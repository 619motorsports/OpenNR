#include "damage_condition_input.h"
#include "model_damage_input.h"
#include "model_damage_totals.h"
#include "network/socket_startup.h"

#include <array>
#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>

namespace nr::physics {

template<class T> static void put(unsigned char* bytes, unsigned offset, T value) {
    std::memcpy(bytes + offset, &value, sizeof(value));
}

template<class T> static T get(const unsigned char* bytes, unsigned offset) {
    T value;
    std::memcpy(&value, bytes + offset, sizeof(value));
    return value;
}

static void prepare(unsigned char* record, unsigned char* model, float* first, float* second) {
    std::memset(record, 0, 0x2214);
    put(record, 0x5B2, std::uint32_t{47});
    put(record, 0x58A, model);
    put(model, 0x138, first);
    put(model, 0x13C, second);
    put(record, 0x1AF6, 1.0f);
    put(record, 0x1AD2, 1.0f);
    put(record, 0x1972, 1.0f);
}

void check_damage_condition_input() {
    auto* record = get_model_record_004f5970(47);
    auto* damage = get_model_damage_00567610(47);
    std::array<unsigned char, 0x2214> previous;
    std::memcpy(previous.data(), record, previous.size());
    unsigned char model[0x140]{};
    float first[22]{};
    float second[22]{};
    prepare(record, model, first, second);
    apply_damage_conditions_0052e270(record, nullptr, 0xFFFFFFFF, damage);
    assert(get<std::uint32_t>(record, 0x1D32) == 0);
    assert(get<std::uint32_t>(record, 0x1D2A) == 0);
    assert(get<float>(record, 0x1D36) == 1.0f);
    put(damage, 0, std::uint16_t{0x3900});
    put(damage, 2, std::uint16_t{0xE4});
    put(damage, 0x58, 0.25f);
    put(damage, 0x5C, 0.75f);
    put(damage, 0x54, 0.25f);
    put(damage, 0x50, 0.5f);
    put(damage, 0x3C, 0.25f);
    put(damage, 0x40, 0.5f);
    put(damage, 0x44, 0.75f);
    put(damage, 0x48, 0.5f);
    apply_damage_conditions_0052e270(record, nullptr, 0, damage);
    const std::uint32_t tire_states[] = {0, 2, 4, 4};
    const std::uint32_t suspension_states[] = {0, 2, 2, 4};
    const float tire_conditions[] = {1.0f, 0.95f, 0.87f, 0.7f};
    const float suspension_conditions[] = {1.0f, 0.98f, 0.93f, 0.85f};
    for (unsigned wheel = 0; wheel != 4; ++wheel) {
        assert(get<std::uint32_t>(record, 0x1CEA + wheel * 4) == tire_states[wheel]);
        assert(get<std::uint32_t>(record, 0x1D0A + wheel * 4) == suspension_states[wheel]);
        assert(get<float>(record, 0x1D62 + wheel * 4) == tire_conditions[wheel]);
        assert(get<float>(record, 0x1D72 + wheel * 4) == suspension_conditions[wheel]);
    }
    assert(get<std::uint32_t>(record, 0x1D32) == 2);
    assert(get<std::uint32_t>(record, 0x1D2A) == 12);
    assert(get<std::uint32_t>(record, 0x1D42) == 0);
    assert(get<std::uint32_t>(record, 0x1D46) == 12);
    assert(get<std::uint32_t>(record, 0x1D3A) == 4);
    assert(get<float>(record, 0x1D96) == 0.5f);
    assert(get<float>(record, 0x1D36) == 0.1875f);
    assert(get<float>(record, 0x1CFE) == 0.87f && get<float>(record, 0x1D1A) == 0.93f);
    put(damage, 0x5C, 0.25f);
    put(damage, 0xC, std::uint32_t{0x11000000});
    apply_damage_conditions_0052e270(record, nullptr, 0, damage);
    assert(record[0x1D9A] == 1 && get<std::uint32_t>(record, 0x1D2A) == 0x1C);
    assert(get<float>(record, 0x1D36) == 0.0f);
    put(damage, 0xC, std::uint32_t{0});
    put(damage, 0x58, std::uint32_t{0x80000000});
    apply_damage_conditions_0052e270(record, nullptr, 0, damage);
    assert(get<std::uint32_t>(record, 0x1D82) == 0x80000000);
    assert(get<std::uint32_t>(record, 0x1D32) == 0);
    const auto nan = std::numeric_limits<float>::quiet_NaN();
    put(damage, 0x58, nan);
    put(damage, 0x3C, nan);
    apply_damage_conditions_0052e270(record, nullptr, 0, damage);
    assert(get<std::uint32_t>(record, 0x1D32) == 4 && get<std::uint32_t>(record, 0x1D3A) == 4);
    assert(std::isnan(get<float>(record, 0x1D96)));
    put(damage, 0x58, 0.0f);
    put(damage, 0x3C, 16777216.0f);
    put(damage, 0x40, 1.0f);
    put(damage, 0x44, -16777216.0f);
    put(damage, 0x48, 4.0f);
    apply_damage_conditions_0052e270(record, nullptr, 0, damage);
    assert(get<float>(record, 0x1D96) == 1.0f);
    std::memcpy(record, previous.data(), previous.size());
}

void check_model_damage_input() {
    auto* record = get_model_record_004f5970(47);
    auto* damage = get_model_damage_00567610(47);
    std::array<unsigned char, 0x2214> previous;
    std::array<unsigned char, 0x68> previous_snapshot;
    std::memcpy(previous.data(), record, previous.size());
    std::memcpy(previous_snapshot.data(), model_damage_snapshots_00c53500[47], previous_snapshot.size());
    unsigned char model[0x140]{};
    float first[22]{};
    float second[22]{};
    prepare(record, model, first, second);
    unsigned char input[0x68]{};
    put(input, 4, std::uint32_t{47});
    put(input, 0x58, 0.25f);
    put(record, 0x1D82, 0.75f);
    receive_model_damage_005675c0(input);
    assert(get<float>(record, 0x1D82) == 0.75f);
    record[0x59B] = 1;
    std::memcpy(damage, input, 0x10);
    assert(damage_prefix_equal_00547f20(damage, input));
    receive_model_damage_005675c0(input);
    assert(get<float>(record, 0x1D82) == 0.75f);
    input[0] ^= 1;
    assert(!damage_prefix_equal_00547f20(damage, input));
    receive_model_damage_005675c0(input);
    assert(get<float>(record, 0x1D82) == 0.25f && get<float>(damage, 0x58) == 0.0f);
    for (unsigned index = 0; index != 0x68; ++index) damage[index] = static_cast<unsigned char>(index);
    auto* snapshot = snapshot_model_damage_00567630(47);
    assert(snapshot == model_damage_snapshots_00c53500[47]);
    assert(std::memcmp(damage, model_damage_snapshots_00c53500[47], 0x68) == 0);
    std::memset(damage, 0xA5, 0x68);
    const auto previous_interrupt = nr2003::core::task_signals_007559b8.interrupt_count;
    nr2003::core::task_signals_007559b8.interrupt_count = 77;
    auto* context = nr2003::network::primary_socket_context_00f0d698;
    put(record, 0x138F, context);
    restore_model_damage_00567660(47);
    assert(std::memcmp(damage, model_damage_snapshots_00c53500[47], 0x68) == 0);
    assert(get<std::uint32_t>(record, 0x1323) == 77);
    assert(get<std::uint32_t>(record, 0x131B) == 1 && get<std::uint32_t>(record, 0x131F) == 0);
    context = nr2003::network::socket_contexts_00f0e925[42];
    put(record, 0x138F, context);
    restore_model_damage_00567660(47);
    assert(get<std::uint32_t>(record, 0x131B) == 0 && get<std::uint32_t>(record, 0x131F) == 0x800);
    context = nr2003::network::primary_socket_context_00f0d698 + 1;
    put(record, 0x138F, context);
    restore_model_damage_00567660(47);
    assert(get<std::uint32_t>(record, 0x131B) == 0 && get<std::uint32_t>(record, 0x131F) == 0);
    nr2003::core::task_signals_007559b8.interrupt_count = previous_interrupt;
    std::memcpy(model_damage_snapshots_00c53500[47], previous_snapshot.data(), previous_snapshot.size());
    std::memcpy(record, previous.data(), previous.size());
}

}
