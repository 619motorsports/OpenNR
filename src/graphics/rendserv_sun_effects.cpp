#include "../platform/msvc_alias.h"
#include "../core/x87_trig.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {
extern "C" {
extern std::int32_t rendserv_sun_samples_per_side_1003e910;
void* __cdecl rendserv_euler_matrix_10028370(void*, float, float, float);
}

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using nr2003::core::binding_sincos;
using nr2003::core::binding_store_float;

#pragma pack(push, 1)
struct SunFx {
    const void* const* volatile table;
    volatile float yaw, pitch;
    std::byte parameters_0c[12];
    volatile float radius;
    std::byte parameters_1c[8];
    volatile Byte enabled;
    float direction[3];
    volatile Byte glare_enabled, flare_enabled;
    float glare, flare;
    std::byte untouched_3b[4];
    Word word_3f;
    float sample_weight;
};
struct PackedWord { Word value; };
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SunFx) == 0x47 && offsetof(SunFx, radius) == 0x18 && offsetof(SunFx, enabled) == 0x24 &&
              offsetof(SunFx, direction) == 0x25 && offsetof(SunFx, glare_enabled) == 0x31 &&
              offsetof(SunFx, glare) == 0x33 && offsetof(SunFx, flare) == 0x37 &&
              offsetof(SunFx, word_3f) == 0x3f && offsetof(SunFx, sample_weight) == 0x43), "");

void copy_parameters(volatile void* destination, const volatile void* source) {
    auto* out = static_cast<volatile PackedWord*>(destination);
    const auto* in = static_cast<const volatile PackedWord*>(source);
    for (unsigned i = 0; i != 8; ++i) out[i].value = in[i].value;
    reinterpret_cast<volatile Byte*>(out)[32] = reinterpret_cast<const volatile Byte*>(in)[32];
}

void __fastcall set_parameters_10019a70(SunFx* fx, void*, const void* source) {
    if (source) copy_parameters(&fx->yaw, source);
}

void __fastcall get_parameters_10019a90(const SunFx* fx, void*, void* destination) {
    if (destination) copy_parameters(destination, &fx->yaw);
}

void __fastcall set_glare_10019ac0(SunFx* fx, void*, Word enabled) { fx->glare_enabled = static_cast<Byte>(enabled); }
void __fastcall set_flare_10019ab0(SunFx* fx, void*, Word enabled) { fx->flare_enabled = static_cast<Byte>(enabled); }

std::uint16_t compare(long double left, const float& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

void __fastcall update_intensity_10019d20(SunFx* fx, void*, const float* view) {
    long double scale = 0.0L;
    if (view) {
        const auto z = static_cast<long double>(fx->direction[2]) * view[2];
        const auto y = static_cast<long double>(fx->direction[1]) * view[1];
        const auto dot = (z + y) + static_cast<long double>(fx->direction[0]) * view[0];
        if ((compare(dot, 0.0f) & 0x0500u) != 0x0100u) scale = dot;
    }
    if (fx->glare_enabled) binding_store_float(&fx->glare, scale * scale);
    else fx->glare = 0.0f;
    if (fx->flare_enabled) binding_store_float(&fx->flare, scale * fx->glare);
    else fx->flare = 0.0f;
}

float __fastcall glare_10019d90(const SunFx* fx) { return fx->glare; }
float __fastcall flare_10019da0(const SunFx* fx) { return fx->flare; }
float __fastcall sample_weight_1001a1a0(const SunFx* fx) { return fx->sample_weight; }
Word __fastcall accept_sample_count_1001a060(SunFx*, void*, Word) { return 1; }
Word __fastcall zero_1001a080(SunFx*) { return 0; }
Word __fastcall finish_samples_1001a070(SunFx*) { return 1; }
void __fastcall skip_1001a0a0(SunFx*) {}
void __fastcall skip_sample_1001a090(SunFx*, void*, Word, const float*) {}

template<class Result, class... Args>
Result call(SunFx* fx, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(SunFx*, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(fx->table[slot]))(fx, args...);
}

// 10028170, with distinct source and destination.
void rotate(float* destination, const float* m, const float* v) {
    const auto y0 = static_cast<long double>(m[1]) * v[1];
    const auto z0 = static_cast<long double>(m[2]) * v[2];
    binding_store_float(destination, (y0 + z0) + static_cast<long double>(m[0]) * v[0]);
    for (unsigned row = 1; row != 3; ++row) {
        const auto* const axis = m + row * 3;
        const auto y = static_cast<long double>(axis[1]) * v[1];
        const auto x = static_cast<long double>(axis[0]) * v[0];
        binding_store_float(destination + row, (y + x) + static_cast<long double>(axis[2]) * v[2]);
    }
}

struct DiskPoint { float x, y; };

// 10019AD0. The renderer supplies the receiver's three sample callbacks.
void __fastcall generate_sun_samples_10019ad0(SunFx* fx) {
    constexpr float max_radius = 0x1.657184p-2f;
    if ((compare(fx->radius, max_radius) & 0x4100u) == 0) fx->radius = max_radius;
    const auto side = rendserv_sun_samples_per_side_1003e910;
    if (!fx->enabled || side <= 1 || side >= 32 || (compare(fx->radius, 0.0f) & 0x4100u) != 0) {
        fx->enabled = 0;
        return;
    }

    DiskPoint samples[32 * 32];
    float step;
    binding_store_float(&step, 1.0L / (side - 1));
    Word count = 0;
    for (std::int32_t row = 0; row != side; ++row) {
        const auto x = static_cast<long double>(row) * step - 0.5f;
        const auto x_squared = x * x;
        for (std::int32_t column = 0; column != side; ++column) {
            const auto y = static_cast<long double>(column) * step - 0.5f;
            if ((compare(y * y + x_squared, 0.5f) & 0x0500u) == 0x0100u) {
                binding_store_float(&samples[count].x, x);
                binding_store_float(&samples[count].y, y);
                ++count;
            }
        }
    }
    if (!call<Word>(fx, 10, count)) {
        fx->enabled = 0;
        return;
    }
    float matrix[9];
    rendserv_euler_matrix_10028370(matrix, fx->yaw, fx->pitch, 0.0f);
    const float forward[]{1.0f, 0.0f, 0.0f};
    rotate(fx->direction, matrix, forward);

    for (Word index = 0; index != count; ++index) {
        float angle, cosine, sine;
        binding_store_float(&angle, static_cast<long double>(samples[index].x) * fx->radius * -0.5f);
        binding_sincos(angle, cosine, sine);
        float point[3];
        binding_store_float(&point[0], static_cast<long double>(cosine) - static_cast<long double>(sine) * 0.0f);
        binding_store_float(&point[1], static_cast<long double>(sine) + static_cast<long double>(cosine) * 0.0f);
        binding_store_float(&angle, static_cast<long double>(samples[index].y) * fx->radius * 0.5f);
        binding_sincos(angle, cosine, sine);
        const auto x = point[0];
        binding_store_float(&point[2], static_cast<long double>(cosine) * 0.0f - static_cast<long double>(sine) * x);
        binding_store_float(&point[0], static_cast<long double>(sine) * 0.0f + static_cast<long double>(cosine) * x);
        float direction[3];
        rotate(direction, matrix, point);
        call<void>(fx, 11, index, static_cast<const float*>(direction));
    }
    call<Word>(fx, 18);
}

void __fastcall begin_sun_effects_10019d10(SunFx* fx) { call<void>(fx, 9); }

#define METHOD(function) reinterpret_cast<const void*>(function)
const void* const sun_fx_methods_10035458[]{
    METHOD(generate_sun_samples_10019ad0), METHOD(begin_sun_effects_10019d10),
    METHOD(set_parameters_10019a70), METHOD(get_parameters_10019a90),
    METHOD(update_intensity_10019d20), METHOD(glare_10019d90), METHOD(flare_10019da0),
    METHOD(set_flare_10019ab0), METHOD(set_glare_10019ac0), METHOD(skip_1001a0a0),
    METHOD(accept_sample_count_1001a060), METHOD(skip_sample_1001a090),
    METHOD(skip_1001a0a0), METHOD(skip_1001a0a0), METHOD(sample_weight_1001a1a0),
    METHOD(skip_1001a0a0), METHOD(skip_1001a0a0), METHOD(zero_1001a080), METHOD(finish_samples_1001a070),
};
#undef METHOD
NR_ASSERT_LAYOUT_32((sizeof sun_fx_methods_10035458 / sizeof(void*) == 19), "");

} // namespace

extern "C" {
SunFx rendserv_sun_fx_10042d70;

void __cdecl rendserv_sun_fx_init_10025140() {
    auto& fx = rendserv_sun_fx_10042d70;
    fx.glare = 0.0f;
    fx.glare_enabled = 1;
    fx.flare_enabled = 1;
    fx.flare = 0.0f;
    fx.word_3f = 0;
    fx.sample_weight = 0.0f;
    fx.table = sun_fx_methods_10035458;
}

void __fastcall rendserv_scene_set_glare_10026c10(void*, void*, Word enabled) {
    set_glare_10019ac0(&rendserv_sun_fx_10042d70, nullptr, enabled);
}

void __fastcall rendserv_scene_set_flare_10026c30(void*, void*, Word enabled) {
    set_flare_10019ab0(&rendserv_sun_fx_10042d70, nullptr, enabled);
}
}

} // namespace nr::graphics
