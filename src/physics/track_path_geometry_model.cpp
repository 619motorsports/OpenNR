#include "../platform/msvc_alias.h"
#include "track_path_geometry_dependencies.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
std::uint32_t __cdecl car_context_004233a0();
std::int32_t __cdecl first_nonzero_class_004233c0();
std::uint8_t* __cdecl race_configuration_00544700();
long double __cdecl crt_power_006c5750(long double, long double);
void* __cdecl selected_track_path_model_00432d10(std::int32_t);

float track_model_coefficients_007484d0[] = {
    __builtin_bit_cast(float, 0x3fab851fu), 1.0f,
    __builtin_bit_cast(float, 0xbe570a3du), __builtin_bit_cast(float, 0xbe570a3du),
    __builtin_bit_cast(float, 0xb90f493du), __builtin_bit_cast(float, 0xb94899bbu),
    0.5f, __builtin_bit_cast(float, 0x3e27904au), 1.0f,
};
#else
namespace nr::physics {
#endif
namespace {
using Word = std::uint32_t;

template<class T>
const volatile T& read(const void* owner, unsigned offset = 0) {
    return *reinterpret_cast<const volatile T*>(reinterpret_cast<std::uintptr_t>(owner) + offset);
}

long double scalar(const void* owner, unsigned offset = 0) {
    return read<float>(owner, offset);
}

void store(void* output, long double number) {
    *static_cast<volatile float*>(output) = static_cast<float>(number);
}

struct PathResponse {
    void* radius;
    void* mirror;
    void* slope;
    void* intercept;
};

struct PathModelOutput {
    void* mix;
    void* grip;
    PathResponse front;
    PathResponse rear;
    void* rear_bias;
    void* front_bias;
    void* blend;
    void* ratio;
    void* power;
    void* response;
};

#if defined(NR2003_SERVER_FOREGROUND)
template<unsigned Address>
constexpr auto bss = server_zero_state_00760000 + (Address - 0x00760000);

constexpr auto& banks = track_initial_banks_00733368;
constexpr auto& model_map = car_configuration_map_00724ab8;
constexpr auto& model_templates = car_template_head_00726280;
constexpr auto& coefficients = coefficient_records_00749ad8;
constexpr auto* weight_selection = bss<0x00bdad70>;
constexpr auto read_race_configuration = race_configuration_00544700;
constexpr auto path_power = crt_power_006c5750;

constexpr auto* fields = track_model_coefficients_007484d0;
constexpr PathModelOutput output{
    fields, fields + 1,
    {fields + 2, bss<0x00b8e2c4>, bss<0x00b8e990>, bss<0x00b8eac8>},
    {fields + 3, bss<0x00b8e3d8>, bss<0x00b8eafc>, bss<0x00b8e274>},
    fields + 4, fields + 5, fields + 6, fields + 7, bss<0x00b8e878>, fields + 8,
};

Word wheel_bank(const void* model, Word wheel) {
    const auto direction = read<std::int32_t>(bss<0x00bdce50>);
    if (direction < 0) wheel ^= 1;
    else if (direction == 0 && wheel == 0) wheel = 1;
    return read<Word>(model, 0x4c + 4u * wheel);
}
#else
using namespace nr2003::core;
constexpr auto& banks = track_initial_banks_00734368;
constexpr auto& model_map = car_configuration_map_00725ab8;
constexpr auto& model_templates = car_template_head_00727280;
constexpr auto& coefficients = coefficient_records_0074aa70;
constexpr auto* weight_selection = model_weight_selection_00bdbd00;
constexpr auto read_race_configuration = race_configuration_00544bf0;

constexpr PathModelOutput output{
    track_path_field_00749468, track_path_field_0074946c,
    {track_path_field_00749470, track_path_field_00b8f254, track_path_field_00b8f920, track_path_field_00b8fa58},
    {track_path_field_00749474, track_path_field_00b8f368, track_path_field_00b8fa8c, track_path_field_00b8f204},
    track_path_field_00749478, track_path_field_0074947c, track_path_field_00749480, track_path_field_00749484,
    track_path_field_00b8f808, track_path_field_00749488,
};

Word wheel_bank(void* model, Word wheel) {
    return static_cast<TrackInitialGeometry*>(model)->bank_0056ed60(wheel);
}

constexpr auto path_power = evaluate_track_path_power;
#endif

void write_response(const void* bank, const PathResponse& response) {
    const auto value = scalar(bank, 0x54);
    store(response.radius, value);
    store(response.mirror, value);
    const auto slope = path_power(0.75L, scalar(response.radius) - 1.0L);
    store(response.slope, slope * scalar(response.radius));
    const auto curve = path_power(0.75L, scalar(response.radius));
    store(response.intercept, curve - scalar(response.slope) * 0.75L);
}
}

// Main 0050CD80 / Server 0050C890.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl configure_track_path_model_0050c890() {
#else
void __cdecl configure_track_path_model_0050cd80() {
#endif
    auto* model = selected_track_path_model_00432d10(first_nonzero_class_004233c0());
    const auto front_index = wheel_bank(model, 0);
    const auto* front = banks.records[front_index];
    const auto rear_index = wheel_bank(model, 1);
    const auto* rear = banks.records[rear_index];
    volatile float denominator = static_cast<float>((scalar(model, 0x24) + scalar(model, 8)) + 90.0L);

    const auto grip = [](const void* bank, long double share) {
        const auto numerator = scalar(bank, 0x3c) * share;
        const auto divisor = scalar(bank, 0x40) * 0x1.19999ap+0f;
        return numerator / divisor;
    };
    const auto front_grip = grip(front, 0.25L);
    const auto rear_grip = grip(rear, 0.75L);
    store(output.grip, front_grip + rear_grip);
    const auto front_mix = scalar(front, 0x40) * 0x1.19999ap-2f;
    const auto rear_mix = scalar(rear, 0x40) * 0x1.a66668p-1f;
    store(output.mix, front_mix + rear_mix);

    const auto flags = read<std::uint8_t>(read_race_configuration(), 0x50);
    const auto* config = read_race_configuration();
    const auto setting = flags & 4 ? read<std::uint8_t>(config, 0x64) >> 1
                                  : read<std::uint8_t>(config, 0x5f);
    const long double level = setting < 50 ? 100 : setting;
    const auto weight = (level * 0x1.47ae14p-7f) - 1.0L;
    const auto scale = read<Word>(weight_selection) == 4
        ? 0.25L : static_cast<long double>(static_cast<volatile nr::physics::CoefficientRecord&>(coefficients[93]).value);
    const auto factor = (weight * scale + 1.0L) * scalar(output.mix);
    const auto coefficient = static_cast<volatile nr::physics::CoefficientRecord&>(coefficients[70]).value;
    store(output.mix, static_cast<long double>(coefficient) * factor);

    write_response(rear, output.rear);
    write_response(front, output.front);

    volatile float reciprocal = static_cast<float>(1.0L / denominator);
    const auto rear_travel = interpolate_track_path_rear_00410ae0(model, read<float>(model, 0xe8));
    const auto rear_angle = rear_travel + scalar(model, 0xc8) * 25.0L;
    const auto rear_bias = (rear_angle + scalar(model, 0xbc) * 0x1.99999ap-2f) + scalar(model, 0xac);
    store(output.rear_bias, ((rear_bias * scalar(model, 0xa0)) * reciprocal) * 0x1.333334p-1f);

    const auto front_travel = interpolate_track_path_front_00410a90(model, read<float>(model, 0xe4));
    const auto front_tilt = scalar(model, 0xc4) * 25.0L + scalar(model, 0xb8) * 0x1.99999ap-2f;
    const auto front_bias = (front_tilt - scalar(model, 0xa8)) + front_travel;
    store(output.front_bias, ((front_bias * scalar(model, 0xa0)) * reciprocal) * 0x1.333334p-1f);

    store(output.blend, 0.5L);
    const auto* templates = read<const void* const*>(model_templates);
    store(output.ratio, scalar(model, 0x5c) / scalar(model, 0x38));
    const auto* selected = templates[read<Word>(model)];
    const auto power = scalar(selected, 0x30) * 746.0L;
    const auto load = -(-0x1.39999ap+3f * static_cast<long double>(denominator));
    store(output.power, power / load);
    const auto response = (scalar(rear, 0x2c) / scalar(rear, 0x28)) * 0x1.ccccccp-1f;
    store(output.response, response + 0x1.99999ap-4f);
}

// Main and Server 00432D10. Six model pointers per class.
void* __cdecl selected_track_path_model_00432d10(std::int32_t model_class) {
#if !defined(NR2003_SERVER_FOREGROUND)
    using nr2003::core::car_context_004233a0;
#endif
    const auto index = car_context_004233a0() + 6u * static_cast<Word>(model_class);
    return reinterpret_cast<void*>(read<Word>(model_map, 4u * index));
}
}
