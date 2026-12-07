#include "../platform/msvc_alias.h"
#include "core/x87_trig.h"
#include "menus/sound_bank_playback_control.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_MODEL_SOUND_MIX)
#define MIX_NAMESPACE nr2003::server
#define MIX_ENTRY mix_model_sound_curves_005572e0
#define MIX_SYMBOL "?mix_model_sound_curves_005572e0@server@nr2003@@YANPAXII@Z"
#define MIX_FRAME_SYMBOL "?mix_model_sound_curves_in_frame@server@nr2003@@YAXPCI0@Z"
#else
#define MIX_NAMESPACE nr2003::graphics
#define MIX_ENTRY mix_model_sound_curves_005577d0
#define MIX_SYMBOL "?mix_model_sound_curves_005577d0@graphics@nr2003@@YANPAXII@Z"
#define MIX_FRAME_SYMBOL "?mix_model_sound_curves_in_frame@graphics@nr2003@@YAXPCI0@Z"
#endif

#if !defined(NR2003_SERVER_MODEL_SOUND_MIX)
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
#endif

namespace MIX_NAMESPACE {
#if defined(NR2003_SERVER_MODEL_SOUND_MIX)
extern std::uint8_t server_zero_state_00760000[0x84f000];
#endif

namespace {
using Word = std::uint32_t;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::menus::SoundBuffer;
using nr2003::menus::SoundCurvePoint;
using nr2003::menus::SoundSample;

struct CurvePacket {
    SoundCurvePoint second;
    SoundCurvePoint first;
    Word untouched;
    float product;
};
NR_ASSERT_LAYOUT_32((sizeof(CurvePacket) == 24), "");

template<class T>
volatile T& field(const void* object, unsigned offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

#if defined(NR2003_SERVER_MODEL_SOUND_MIX)
constexpr auto evaluate_curve = nr2003::server::evaluate_sound_buffer_curve_004e97f0;
auto* const buffers = server_zero_state_00760000 + (0x00bf7a78 - 0x00760000);
#else
constexpr auto evaluate_curve = nr2003::menus::evaluate_sound_buffer_curve_004e9ce0;
auto* const buffers = nr2003::core::main_zero_state_00761000 + (0x00bf8a08 - 0x00761000);
#endif
const auto* const override_mode = buffers + 0x80;
const auto* const minimum = buffers + 0xcc;
const auto* const maximum = buffers + 0xd0;

bool special_curve(Word kind) {
    return kind == 3 || kind == 4;
}

unsigned compare(long double value, const float& limit) {
    const long double rhs = binding_load_float(limit);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

long double mix(volatile Word* homes, CurvePacket& packet) {
    if (!field<Word>(override_mode)) {
        auto* const object = reinterpret_cast<void*>(homes[0]);
        using Evaluate = long double (__thiscall*)(void*);
        return (*static_cast<Evaluate**>(object))[12](object);
    }

    const auto second = homes[2];
    const auto first = homes[1];
    homes[0] = 0;
    auto& total = *reinterpret_cast<volatile float*>(homes);
    for (unsigned i = 0; i != 32; ++i) {
        auto* const sample = field<SoundSample*>(buffers, i * sizeof(void*));
        auto& curves = sample->buffer_pairs[0].buffers;
        const auto* const live = static_cast<const volatile SoundBuffer*>(curves);
        if ((special_curve(live[0].decoder_kind) && special_curve(live[1].decoder_kind)) ||
            static_cast<const volatile SoundSample*>(sample)->value_a8) continue;
        evaluate_curve(&curves[0], nullptr, &packet.first, first, 0);
        evaluate_curve(&curves[1], nullptr, &packet.second, second, 0);
        const auto product = binding_load_float(packet.second.output) * binding_load_float(packet.first.output);
        binding_store_float(&packet.product, product);
        total = static_cast<float>(product + binding_load_float(total));
    }

    static const float zero = 0.0f, one = 1.0f;
    if ((compare(binding_load_float(total), one) & 0x4100) == 0) total = one;
    else if ((compare(binding_load_float(total), zero) & 0x0500) == 0x0100) total = zero;

    const auto span = binding_load_float(field<float>(maximum)) - binding_load_float(field<float>(minimum));
    return span * binding_load_float(total) + binding_load_float(field<float>(minimum));
}
}

long double __cdecl MIX_ENTRY(void*, Word, Word) NR_MSVC_ALIAS(MIX_SYMBOL);

// Main 005577D0 / Server 005572E0 store a float total in the first argument home.
__declspec(noinline) long double __cdecl MIX_ENTRY(void*, Word, Word) {
    auto* const homes = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    CurvePacket packet;
    return mix(homes, packet);
}

long double __cdecl mix_model_sound_curves_in_frame(volatile Word*, volatile Word*)
    NR_MSVC_ALIAS(MIX_FRAME_SYMBOL);

long double __cdecl mix_model_sound_curves_in_frame(volatile Word* homes, volatile Word* packet) {
    return mix(homes, *reinterpret_cast<CurvePacket*>(const_cast<Word*>(packet)));
}
}
