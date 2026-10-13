#include "damage_classification.h"
#include "model_damage_totals.h"

#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace nr::physics {

template<class T>
static void write(unsigned char* object, unsigned offset, T value) {
    std::memcpy(object + offset, &value, sizeof(value));
}

static std::int32_t classification(const unsigned char* car) {
    std::int32_t value;
    std::memcpy(&value, car + 0x1b33, sizeof(value));
    return value;
}

void check_damage_classification() {
    std::array<unsigned char, 0x2214> saved;
    auto damage = get_model_damage_00567610(0);
    auto record = get_model_record_004f5970(0);
    std::memcpy(saved.data(), record, saved.size());
    unsigned char car[0x1d9b]{};
    write(car, 0x1af6, 1.0f);
    write(car, 0x1ad2, 1.0f);
    write(car, 0x1972, 1.0f);
    write(car, 0x1d1a, 1.0f);
    write(car, 0x1d1e, 1.0f);
    write(car, 0x1cfe, 1.0f);
    write(car, 0x1d02, 1.0f);
    write(car, 0x1cfa, 1.0f);
    write(car, 0x1a86, 1.0f);

    const auto run = [&](std::int32_t expected) {
        classify_damage_0052fad0(car);
        assert(classification(car) == expected);
    };
    std::memset(record, 0, saved.size());
    run(0);
    write(damage, 0x58, 0.2f);
    run(1);
    write(damage, 0x58, 0.8f);
    run(2);
    write(damage, 0x58, std::numeric_limits<float>::quiet_NaN());
    run(0);
    write(damage, 0x58, 0.0f);

    write(damage, 0, std::uint16_t{1 << 6});
    run(1);
    write(damage, 0, std::uint16_t{3 << 6});
    run(2);
    write(damage, 0, std::uint16_t{0});
    write(damage, 2, std::uint16_t{1});
    run(1);
    write(damage, 2, std::uint16_t{3});
    run(2);
    write(damage, 2, std::uint16_t{0});
    write(damage, 0x3c, 0.4f);
    run(1);
    write(damage, 0x3c, 0.8f);
    run(2);
    write(damage, 0x3c, 0.0f);
    write(damage, 0x4c, 0.95f);
    run(2);
    write(damage, 0x4c, 0.0f);

    for (const auto bit : {28u, 29u, 30u}) {
        write(damage, 0x0c, std::uint32_t{1} << bit);
        assert(damage_flag_00548420(damage) == (bit == 28 ? 1u : 0u));
        run(1);
    }
    write(damage, 0x0c, std::uint32_t{0});
    write(car, 0x1d1a, 0.0f);
    assert(damage_slip_grip_0051f8d0(car) == 0.25f);
    run(2);
    write(car, 0x1d1a, 1.0f);
    assert(damage_slip_grip_0051f8d0(car) == 1.0f);

    const auto suspension_saved = suspension_problem_slip_angle_adj;
    const auto tire_saved = tire_problem_slip_angle_adj;
    suspension_problem_slip_angle_adj = 0.25f;
    tire_problem_slip_angle_adj = 0.125f;
    write(car, 0x197e, 0.25f);
    write(car, 0x1d1a, 0.5f);
    write(car, 0x1d1e, 0.75f);
    write(car, 0x1cfe, 0.5f);
    write(car, 0x1d02, 0.75f);
    write(car, 0x1cfa, 4.0f);
    const auto angle = static_cast<float>(0.25 * 1.2732395447359333);
    const auto first = static_cast<float>(0.5 + 0.25 * static_cast<double>(angle));
    const auto second = static_cast<float>((0.75 - 0.25 * static_cast<double>(angle)) * first);
    const auto third = static_cast<float>((0.5 + 0.125 * static_cast<double>(angle)) * second);
    const auto fourth = static_cast<float>((0.75 - 0.125 * static_cast<double>(angle)) * third);
    assert(damage_slip_grip_0051f8d0(car) == fourth * 4.0f);
    float grip;
    std::memcpy(&grip, car + 0x1d56, sizeof(grip));
    assert(grip == fourth);
    suspension_problem_slip_angle_adj = suspension_saved;
    tire_problem_slip_angle_adj = tire_saved;
    std::memcpy(record, saved.data(), saved.size());
}

}
