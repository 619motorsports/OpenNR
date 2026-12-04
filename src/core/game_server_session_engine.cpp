#include "game_server_session_engine.h"
#include "game_main.h"
#include "game_server_session_advance.h"
#include "game_server_track_step.h"
#include "random.h"
#include "network/context_protocol.h"
#include "physics/track_fields.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {

// Main 006F6F64: engine mode scale factors (0.0f, 0.1f, 0.5f, 0.9f) plus
// surrounding read-only floats through index 11 (006F6F90).
alignas(4) extern const std::uint8_t session_engine_values_006f6f64[48]{
    0x00, 0x00, 0x00, 0x00, 0xcd, 0xcc, 0xcc, 0x3d,
    0x00, 0x00, 0x00, 0x3f, 0x66, 0x66, 0x66, 0x3f,
    0x30, 0x9f, 0xac, 0x3a, 0xd2, 0x53, 0x64, 0x3b,
    0x7b, 0xa8, 0x53, 0x45, 0xd0, 0x0f, 0x49, 0x3f,
    0x00, 0x00, 0xe0, 0x41, 0x00, 0x00, 0x00, 0xa0,
    0x99, 0x99, 0xd9, 0x3f, 0xf1, 0xf0, 0x70, 0x3d,
};

// Main 006F6F90, direct binary32 direction phase operand. The unbound
// indexed native view at 006F6F64 also reaches these bytes at index 11.
alignas(4) const std::uint8_t session_advance_phase_scale_006f6f90[4] = {
    0xf1, 0xf0, 0x70, 0x3d,
};

namespace {
template<class T = std::uint32_t> volatile T& field(void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}

void xor_float(void* receiver, void* output, const void* left, const void* right) {
    network::xor_bytes_00425e80(receiver, nullptr, output, left, right, 4);
}

void write_locked_float(std::uint8_t* record, float sample) {
    std::uint32_t value = 0;
    std::memcpy(&value, &sample, sizeof(value));
    auto* const lock_address = record + 0xc;
    network::lock_protected_005f5890(lock_address);
    std::uint32_t decoded = 0;
    xor_float(record, &decoded, field<void*>(record, 4), &network::protected_mask_00f72118);
    auto* const actual = field<void*>(record);
    if (decoded != field<std::uint32_t>(actual)) {
        std::uint32_t stamp;
        do {
            stamp = static_cast<std::uint32_t>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x3fu) == 0)
        network::refill_key_004f68c0(record, nullptr, field<void*>(record, 8), 4);
    xor_float(record, field<void*>(record), &value, field<void*>(record, 8));
    xor_float(record, field<void*>(record, 4), &network::protected_mask_00f72118, field<void*>(record));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x3ffu) == 0)
        field<void*>(record, 8) = network::relocate_protected_0051c5d0(record, nullptr, field<void*>(record, 8));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x1ffu) == 0)
        field<void*>(record) = network::relocate_protected_0051c5d0(record, nullptr, field<void*>(record));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x7ffu) == 0)
        field<void*>(record, 4) = network::relocate_protected_0051c5d0(record, nullptr, field<void*>(record, 4));
    network::unlock_protected_005f58a0(lock_address);
}

float read_locked_float(std::uint8_t* record) {
    auto* const lock_address = record + 0xc;
    network::lock_protected_005f5890(lock_address);
    std::uint32_t bits = 0;
    xor_float(record, &bits, field<void*>(record), field<void*>(record, 8));
    network::unlock_protected_005f58a0(lock_address);
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
} // namespace

// Main 005A4100, 1390 bytes.
void __thiscall ServerSessionEngine::begin_session_005a4100(
    std::uint32_t session, std::uint32_t sequence, void* track) {
    auto* const object = reinterpret_cast<std::uint8_t*>(this);
    const bool odd_session = (session & 1u) != 0;

    auto* const fixed_record = object + 0x128;
    std::uint32_t fixed_conditions = 0;
    network::lock_protected_005f5890(fixed_record + 0xc);
    session_xor_bytes_005a5820(fixed_record, nullptr, &fixed_conditions,
                               field<void*>(fixed_record), field<void*>(fixed_record, 8), 4);
    network::unlock_protected_005f58a0(fixed_record + 0xc);
    if (fixed_conditions == 1)
        return;

    seed_random_005f5650(static_cast<std::int32_t>((session & ~1u) + sequence),
                         field<std::uint32_t>(object, 0x2b8));

    const auto normal_value =
        reinterpret_cast<double(__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t)>(
            &session_normal_value_005a4670);
    const auto random_uniform =
        reinterpret_cast<double(__cdecl*)(std::uint32_t)>(&random_uniform_005f56b0);

    const float first_sample = static_cast<float>(
        normal_value(field(track, 0), field(track, 4), field(object, 0x2b8)));
    write_locked_float(object + 0x158, first_sample);
    const double first_temperature = read_locked_float(object + 0x158);

    const double second_offset = std::fabs(
        normal_value(0u, field(track, 4), field(object, 0x2b8)));
    write_locked_float(object + 0x184, static_cast<float>(first_temperature - second_offset));

    const float third_sample = static_cast<float>(std::fabs(
        normal_value(field(track, 0xc), field(track, 0x10), field(object, 0x2b8))));
    write_locked_float(object + 0x28c, third_sample);

    const float reference = read_locked_float(object + 0x260);
    const float track_angle =
        *reinterpret_cast<const volatile float*>(session_engine_track_value_00bdbcf8) - reference;
    network::store_protected_float_0051c3f0(object + 0x1b0, nullptr, &track_angle);

    const float wind_dir = static_cast<float>(
        random_uniform(field(object, 0x2b8)) *
        *reinterpret_cast<const double*>(session_engine_scale_006ee728));
    network::store_protected_float_0051c3f0(object + 0x1dc, nullptr, &wind_dir);

    const float wind_speed = static_cast<float>(
        random_uniform(field(object, 0x2b8)) *
        *reinterpret_cast<const double*>(session_engine_scale_006ef808));
    network::store_protected_float_0051c3f0(object + 0x208, nullptr, &wind_speed);

    const double wind_draw = random_uniform(field(object, 0x2b8));
    const double wind_scale =
        static_cast<double>(field<float>(track, 0xc)) *
            *reinterpret_cast<const volatile float*>(controller_step_constant_006ef640) +
        *reinterpret_cast<const float*>(&nr::physics::track_field_three_006ea62c);
    const float wind_var = static_cast<float>(wind_scale * wind_draw);
    network::store_protected_float_0051c3f0(object + 0x234, nullptr, &wind_var);

    auto* const integer = reinterpret_cast<SessionEngineInteger*>(object + 0xb0);
    const auto choose_mode = [&]() -> std::uint32_t {
        const double draw = random_uniform(field(object, 0x2b8));
        return field<float>(track, 0x18) < draw ? 2u : 0u;
    };
    const std::uint32_t initial_mode = choose_mode();
    integer->store_005a5620(&initial_mode);
    if (odd_session) {
        const double prob = *reinterpret_cast<const double*>(session_engine_probability_006f6f88);
        if (random_uniform(field(object, 0x2b8)) < prob) {
            const std::uint32_t alternate_mode = choose_mode();
            integer->store_005a5620(&alternate_mode);
        }
    }

    auto* const mode_record = object + 0xb0;
    std::uint32_t selected_mode = 0;
    network::lock_protected_005f5890(mode_record + 0xc);
    session_xor_bytes_005a5820(mode_record, nullptr, &selected_mode,
                               field<void*>(mode_record), field<void*>(mode_record, 8), 4);
    network::unlock_protected_005f58a0(mode_record + 0xc);
    const auto* const value = reinterpret_cast<const float*>(
        session_engine_values_006f6f64 + selected_mode * 4u);
    network::store_protected_float_0051c3f0(object + 0xdc, nullptr, value);
}
}
