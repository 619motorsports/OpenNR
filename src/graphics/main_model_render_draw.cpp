#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "main_model_draw_dependencies.h"
#include "main_model_render_update.h"
#include "main_model_render_attenuation.h"
#include "main_model_render_preparation.h"
#include "main_model_render_selection.h"
#include "core/game_main.h"
#include "core/game_server_session_step.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_prepare.h"
#include "core/game_server_phase_service.h"
#include "core/game_server_track_updates.h"
#include "core/platform_input.h"
#include "core/task_clock_math.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include "core/random.h"
#include "menus/audio_root_registry.h"
#include "menus/environment_volume.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/sound_bank_pcm.h"
#include "menus/sound_resource_startup.h"
#include "menus/sound_dispatch_voice.h"
#include "network/recording_ambient.h"
#include "network/recording_playback.h"
#include "network/session_transition.h"
#include "physics/track_coordinates.h"
#include "physics/track_links.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern menus::ModelSoundSettings model_sound_settings_0074d974;
std::uint32_t __cdecl mode_0056ddc0();
menus::AudioRoot** __fastcall create_audio_root_reference_006c44a0(menus::AudioRoot**, void*,
    const float*, std::uint32_t, std::uint32_t, float, float);
std::uint32_t __fastcall clear_replay_audio_holder_006c4490(void**);
void __fastcall release_replay_audio_holder_006c4510(void**);
void __fastcall set_replay_audio_holder_gain_006c4530(menus::AudioRoot**, void*, float);
void __fastcall set_replay_audio_holder_offset_006c4570(menus::AudioRoot**, void*, float);
extern void* sound_resources_00d8b3c8[41];
void __fastcall release_audio_reference_004c0d90(void*);
void** __fastcall construct_replay_voice_004ecbe0(void**, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t);
}
#else
namespace nr2003::menus {
void __fastcall set_replay_audio_holder_gain_006c4a20(AudioRoot** holder, void*, float gain) {
    if (auto* root = *static_cast<AudioRoot* volatile*>(holder))
        set_audio_root_gain_004f33f0(root, nullptr, gain);
}

void __fastcall set_replay_audio_holder_offset_006c4a60(AudioRoot** holder, void*, float offset) {
    if (auto* root = *static_cast<AudioRoot* volatile*>(holder))
        set_audio_root_offset_004f3440(root, nullptr, offset);
}
}
#endif

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::network {
#endif
namespace draw_detail {
using U = std::uint32_t;
using Byte = std::uint8_t;
using namespace nr2003::menus;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_truncate_integer;
using Attenuation = long double (__cdecl*)(U, U, U, U);

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto suppressed = model_draw_suppressed_00501f90;
constexpr auto is_selected = is_selected_model_0055a620;
constexpr auto active_transition = active_model_transition_0055a120;
constexpr auto replay_transition = replay_model_transition_00502f80;
constexpr auto camera_kind = model_camera_kind_thunk_0056b5a0;
constexpr auto draw_state = model_draw_state_0051bde0;
constexpr auto draw_feature = model_draw_feature_00548510;
constexpr auto record_samples = record_model_draw_samples_005ac880;
constexpr auto select_banks = select_model_sound_banks_004ea570;
constexpr auto snapshot_banks = snapshot_model_bank_group_004eff00;
constexpr auto restore_banks = restore_model_bank_group_004eff20;
constexpr auto update_bank = update_model_sound_bank_004ea740;
constexpr auto sample_resource = model_sample_resource_00556930;
constexpr auto listener_source = model_listener_source_005563c0;
constexpr auto voice_kind = model_voice_kind_00562dd0;
constexpr auto voice_complete = complete_model_voice_00564590;
constexpr auto voice_blend = set_replay_voice_blend_004f05b0;
constexpr auto create_holder = construct_replay_voice_004ecbe0;
constexpr auto spatial_voice = set_model_voice_spatial_004f0430;
constexpr auto reference_release = release_audio_reference_004c0d90;
constexpr auto gain_holder = set_replay_voice_holder_gain_004ecca0;
constexpr auto pitch_holder = set_replay_voice_holder_pitch_004ecce0;
constexpr auto& settings = model_sound_settings_0074d974;
constexpr auto& sound_resources = sound_resources_00d8b3c8;
constexpr auto* kind_modes = model_draw_kind_modes_0074baf0.data();
constexpr auto* spatial_kinds = model_draw_kind_spatial_0074bb94;
constexpr auto* listener_vector = model_draw_listener_vector_0074bbc0;
constexpr auto* listener_table = model_listener_sources_0074bdc0.data();
constexpr auto& pitch_scale = model_draw_pitch_scale_006f4e30;
constexpr auto& trigger_scale = model_draw_trigger_scale_006f4e34;
long double __cdecl sample_attenuation(void*, Attenuation)
    NR_MSVC_ALIAS("?sample_model_track_attenuation_0051609a@server@nr2003@@YANPAXP6ANIIII@Z@Z");
long double __cdecl attenuation(U, U, U, U)
    NR_MSVC_ALIAS("?model_track_attenuation_callback_005645e0@server@nr2003@@YANIIII@Z");
long double __cdecl mix_curves(volatile U*, volatile U*)
    NR_MSVC_ALIAS("?mix_model_sound_curves_in_frame@server@nr2003@@YAXPCI0@Z");
constexpr auto replay_audio_mode = mode_0056ddc0;
constexpr auto replay_audio_camera_kind = model_camera_kind_0056b580;
constexpr auto create_root = create_audio_root_reference_006c44a0;
constexpr auto clear_root = clear_replay_audio_holder_006c4490;
constexpr auto release_root = release_replay_audio_holder_006c4510;
constexpr auto root_gain = set_replay_audio_holder_gain_006c4530;
constexpr auto root_offset = set_replay_audio_holder_offset_006c4570;
long double __cdecl random_sample(U) NR_MSVC_ALIAS("?server_random_uniform_005f51c0@core@nr2003@@YANI@Z");
#else
using namespace nr2003::graphics;
constexpr auto suppressed = model_draw_suppressed_00502480;
constexpr auto is_selected = nr2003::core::server_model_selected_0055ab10;
constexpr auto active_transition = default_session_transition_0055a610;
constexpr auto replay_transition = recording_transition_00503470;
constexpr auto camera_kind = model_camera_kind_thunk_0056ba90;
constexpr auto draw_state = model_draw_state_0051c2d0;
constexpr auto draw_feature = model_draw_feature_00548a00;
constexpr auto record_samples = record_model_draw_samples_005acd70;
constexpr auto select_banks = select_model_sound_banks_004eaa60;
constexpr auto snapshot_banks = snapshot_model_bank_group_004f03f0;
constexpr auto restore_banks = restore_model_bank_group_004f0410;
constexpr auto update_bank = update_model_sound_bank_004eac30;
constexpr auto sample_resource = model_sample_resource_00556e20;
constexpr auto listener_source = model_listener_source_005568b0;
constexpr auto voice_kind = model_voice_kind_005632c0;
constexpr auto voice_complete = complete_model_voice_00564a80;
constexpr auto voice_blend = set_model_voice_blend_004f0aa0;
constexpr auto create_holder = create_menu_voice_holder_004ed0d0;
constexpr auto spatial_voice = set_model_voice_spatial_004f0920;
constexpr auto reference_release = release_audio_reference_004c0e30;
constexpr auto gain_holder = set_voice_holder_gain_004ed190;
constexpr auto pitch_holder = set_model_voice_holder_pitch_004ed1d0;
constexpr auto& settings = model_sound_settings_0074e90c;
constexpr auto& sound_resources = sound_resources_00d8c358;
constexpr auto* kind_modes = model_draw_kind_modes_0074ca88.data();
constexpr auto* spatial_kinds = model_draw_kind_spatial_0074cb2c;
constexpr auto* listener_vector = model_draw_listener_vector_0074cb58;
constexpr auto* listener_table = model_listener_sources_0074cd58.data();
constexpr float pitch_scale = 0x1.fdb974p-8f, trigger_scale = 0x1.069068p-2f;
long double __cdecl sample_attenuation(void*, Attenuation)
    NR_MSVC_ALIAS("?sample_model_track_attenuation_0051658a@graphics@nr2003@@YANPAXP6ANIIII@Z@Z");
long double __cdecl attenuation(U, U, U, U)
    NR_MSVC_ALIAS("?model_track_attenuation_callback_00564ad0@graphics@nr2003@@YANIIII@Z");
long double __cdecl mix_curves(volatile U*, volatile U*)
    NR_MSVC_ALIAS("?mix_model_sound_curves_in_frame@graphics@nr2003@@YAXPCI0@Z");
long double __cdecl random_sample(U) NR_MSVC_ALIAS("?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
constexpr auto replay_audio_mode = core::mode_0056e2b0;
constexpr auto replay_audio_camera_kind = model_camera_kind_0056ba70;
constexpr auto create_root = create_audio_root_reference_006c4990;
constexpr auto clear_root = clear_session_audio_holder_006c4980;
constexpr auto root_gain = set_replay_audio_holder_gain_006c4a20;
constexpr auto root_offset = set_replay_audio_holder_offset_006c4a60;
static void release_root(void** holder) { release_session_audio_holder_006c4a00(holder); }
#endif

constexpr float zero = 0.0f, one = 1.0f;
constexpr float input_decay = 0x1.99999ap-3f;
constexpr float scalar_gain = 0x1.99999ap-5f;
constexpr float transient_threshold = 0x1.a36e2ep-14f;
#if defined(NR2003_SERVER_FOREGROUND)
constexpr double server_mix_threshold = 0.0001;
constexpr const void* mix_threshold = &server_mix_threshold;
#else
constexpr const void* mix_threshold = menus::sound_bank_mix_threshold_006ef6d8;
#endif
constexpr float pitch_offset = 0x1.666666p-1f;
constexpr U effect_voice_flags[]{1, 0, 0, 0};

static volatile U& word(U p) { return *reinterpret_cast<volatile U*>(p); }
static volatile Byte& byte(U p) { return *reinterpret_cast<volatile Byte*>(p); }
template<class T> static U address(T* p) { return nr::platform::ptr_to_u32(p); }
static bool greater(std::uint16_t s) { return (s & 0x4100u) == 0; }
static bool less(std::uint16_t s) { return (s & 0x0500u) == 0x0100u; }
static bool equal(std::uint16_t s) {
    const auto flags = s & 0x4400u;
    return flags == 0x4000u || flags == 0x0400u;
}
static const volatile float& float_field(U p) { return *reinterpret_cast<const volatile float*>(p); }
static long double real(U p) { return binding_load_float(float_field(p)); }
static void store(U p, long double value) { binding_store_float(reinterpret_cast<void*>(p), value); }
static U float_word(long double value) {
    float single;
    binding_store_float(&single, value);
    return __builtin_bit_cast(U, single);
}
static std::uint16_t compare_value(long double value, const volatile float& bound) {
    const long double rhs = binding_load_float(bound);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}
static std::uint16_t compare(U left, U right) { return compare_value(real(left), float_field(right)); }
static void float_copy(U destination, U source) { store(destination, real(source)); }

static void release_holder(U slot) {
#if defined(NR2003_SERVER_FOREGROUND)
    release_replay_voice_holder_004ecc70(reinterpret_cast<void**>(slot));
#else
    release_session_object_holder_004ed160(reinterpret_cast<void**>(slot));
#endif
}
static U clear_holder(U slot) {
#if defined(NR2003_SERVER_FOREGROUND)
    return address(clear_replay_voice_holder_004ecbd0(reinterpret_cast<void**>(slot)));
#else
    return clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(slot));
#endif
}
static long double holder_gain(U slot) {
#if defined(NR2003_SERVER_FOREGROUND)
    return replay_voice_holder_gain_004eccc0(reinterpret_cast<void**>(slot));
#else
    return environment_volume_004ed1b0(reinterpret_cast<EnvironmentVolumeHolderView*>(slot), nullptr);
#endif
}
static void wheel_point(U model, U output, U wheel) {
#if defined(NR2003_SERVER_FOREGROUND)
    model_render_wheel_point_00562f70(reinterpret_cast<void*>(model), reinterpret_cast<void*>(output), wheel);
#else
    model_render_wheel_point_00563460(reinterpret_cast<void*>(model), reinterpret_cast<void*>(output), wheel);
#endif
}

template<class Method> static Method method(U object, unsigned slot) {
    return reinterpret_cast<Method>(word(word(object) + slot));
}
static U resource(U holder) {const U value=word(holder);return value?word(value+8):0;}
static void release_inline(U object) {
    if(object) {
        const U count=word(object+4)-1;word(object+4)=count;
        using Delete = void (__thiscall*)(void*, U);
        if (!count) method<Delete>(object, 0)(reinterpret_cast<void*>(object), 1);
    }
}
static void replace(U destination,U holder,bool reference_service) {
    const U old=word(destination);
    if(old!=word(holder)) {
        if(reference_service) {if(old) reference_release(reinterpret_cast<void*>(old));}
        else release_inline(old);
        const U next=word(holder);word(destination)=next;
        if(next) ++word(next+4);
    }
}
static void clear(U destination,U scratch,bool reference_service=false) {
    replace(destination, clear_holder(scratch), reference_service);
    release_holder(scratch);
}

static float replay_audio_attenuation(U snapshot) {
    if (!byte(snapshot + 0x15f)) return zero;

    // The native lower limit is the exact binary32 product
    // 0x1.1df472p-6f * 0.25f; the upper limit is also binary32.
    constexpr float lower = 0x1.1df472p-8f;
    constexpr float upper = 0x1.5c7b50p+0f;
    constexpr U angle = 0xa4;
    const auto lower_status = compare_value(real(snapshot + angle), lower);
    if (less(lower_status) || (lower_status & 0x4100u) == 0x4000u) return one;
    if (!less(compare_value(real(snapshot + angle), upper))) return zero;

    const long double scale = 1.0L / (binding_load_float(upper) - lower);
    const long double linear = 1.0L - (real(snapshot + angle) - lower) * scale;
    float attenuation;
    binding_store_float(&attenuation, (linear * linear) * linear);
    return attenuation;
}

static void apply_snapshot_audio(Byte* view, Byte* snapshot, float gain) {
    if (static_cast<Byte>(replay_audio_mode())) return;

    const U snapshot_address = address(snapshot);
    const float attenuation = replay_audio_attenuation(snapshot_address);
    const U root_slot = snapshot_address + 4;
    const U wave_slot = snapshot_address + 0x18e;
    const bool had_root = word(root_slot) != 0;
    const bool needs_root = byte(snapshot_address + 0x15e) != 0;
    if (!had_root) {
        if (!needs_root) return;

        const auto kind = static_cast<std::int32_t>(word(address(view) + 4));
        const U group = static_cast<Byte>(replay_audio_camera_kind(kind)) != 0;
        const U list = word(address(view) + 0x330);
        AudioRoot* temporary;
        auto** holder = create_root(&temporary, nullptr,
            reinterpret_cast<const float*>(snapshot + 0xc), list, group, gain, attenuation);
        replace(root_slot, address(holder), false);
        release_root(reinterpret_cast<void**>(&temporary));
    } else if (!needs_root) {
        void* temporary;
        replace(root_slot, clear_root(&temporary), false);
        release_root(&temporary);
        clear(wave_slot, address(&temporary));
    } else {
        auto** holder = reinterpret_cast<AudioRoot**>(root_slot);
        root_gain(holder, nullptr, gain);
        gain_holder(reinterpret_cast<void**>(wave_slot), nullptr, __builtin_bit_cast(U, gain));
        root_offset(holder, nullptr, attenuation);
    }
}
static U create(U scratch,U key,U position,U attribute,U kind,U gain,U mode,U a,U callback=0,U context=0,U final=0) {
    return nr::platform::ptr_to_u32(create_holder(reinterpret_cast<void**>(scratch), nullptr,
        key,position,attribute,kind,gain,mode,a,callback,context,final));
}
static void spatial(U voice,U first,U second,U flags=0) {
    spatial_voice(reinterpret_cast<void*>(voice), nullptr, reinterpret_cast<void*>(first), reinterpret_cast<void*>(second), flags);
}
static void gain(U holder, U value) { gain_holder(reinterpret_cast<void**>(holder), nullptr, value); }
static void pitch(U holder, U value) { pitch_holder(reinterpret_cast<void**>(holder), nullptr, value); }
static bool query(U model,U q) {
    const U flags=word(q+15),index=word(model+0x572),count=model+0x11B6,output=q+0x3C;
    word(q-20)=flags;word(q-24)=4;word(q-28)=count;word(q-32)=output;word(q-36)=index;
    word(count)=0;
    const U result=query_model_sound_banks_in_frame(reinterpret_cast<volatile U*>(q-36),reinterpret_cast<volatile U*>(q-48));
    return static_cast<std::uint8_t>(result)!=0;
}
static void populate_banks(U model,U q) {
    U slot=model+0x11A6,index=0;
    if(static_cast<std::int32_t>(word(model+0x11B6))>0) do {
        const U attribute=word(model+0x1182),position=word(model+0x5AE),key=word(q+0x3C+index*4);
        const U holder=create(q+8,key,position,attribute,0,0,1,1);
        replace(slot,holder,true);
        release_holder(q + 8);
        word(q+0x28+index*4)=resource(slot);
        const U limit=word(model+0x11B6);++index;slot+=4;
        if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(limit)) break;
    } while(true);
}
static void collect_banks(U model,U q,U count) {
    U slot=model+0x11A6,index=0;
    while(static_cast<std::int32_t>(index)<static_cast<std::int32_t>(count)) {
        word(q+0x28+index*4)=resource(slot);++index;slot+=4;
    }
}
static void banks(U model,U q) {
    auto** const list = reinterpret_cast<SoundBankResource**>(q + 0x28);
    if(!word(model+0x11A6)) {
        if(query(model,q)&&static_cast<std::int32_t>(word(model+0x11B6))>0) {
            populate_banks(model,q);
            select_banks(list, static_cast<std::int32_t>(word(model + 0x11b6)), -1);
            byte(model + 0x11ba) = byte(q + 15);
        }
        return;
    }
    const std::uint8_t previous=byte(model+0x11BA),current=byte(q+15);
    if(previous==current) collect_banks(model,q,word(model+0x11B6));
    else {
        const U count = word(model + 0x11b6);
        auto* const saved = reinterpret_cast<void*>(q + 0x8c);
        collect_banks(model,q,count);
        snapshot_banks(saved, list, static_cast<std::int32_t>(count));
        const U limit = word(model + 0x11b6);
        word(q+8)=0;
        if(static_cast<std::int32_t>(limit)>0) {
            U slot=model+0x11A6;
            do {
                clear(slot,q+4,true);
                const U index=word(q+8)+1,fresh_limit=word(model+0x11B6);
                slot+=4;word(q+8)=index;
                if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(fresh_limit)) break;
            } while(true);
        }
        if(query(model,q)&&static_cast<std::int32_t>(word(model+0x11B6))>0) {
            populate_banks(model,q);
            select_banks(list, static_cast<std::int32_t>(word(model + 0x11b6)), -1);
            restore_banks(saved, list, static_cast<std::int32_t>(word(model + 0x11b6)));
        } else word(model+0x11B6)=0;
    }
    byte(model+0x11BA)=byte(q+15);
}
static void bank_properties(U model,U q) {
    word(q+4)=byte(q+13)?0x44480000u:0xC0000000u;
    long double sample = zero;
    if (static_cast<const volatile ModelSoundSettings&>(settings).reverb_enabled)
        sample = sample_attenuation(reinterpret_cast<void*>(word(model + 0x5ae)), attenuation);
    const auto dry = 1.0L - sample;
    const U initial_count = word(model + 0x11b6);
    store(q + 0x1c, 1.0L - (dry * dry) * dry);
    U index=0,slot=model+0x11A6;
    if(static_cast<std::int32_t>(initial_count)<=0) return;
    do {
        U bank=word(q+0x28+index*4);
        if(bank) {
            byte(bank+0x7C2)=byte(q+3)&&byte(q+15);
            const U selected=word(model+0x14FC)&7,maximum=word(q+4),mode=word(q+0x14);
            const U second = word(model + 0x1510);
            const auto power = real(model + selected * 4 + 0x454) * real(model + 0x474);
            const U first = word(model + 0x1508);
            const U third = float_word(power);
            update_bank(reinterpret_cast<SoundBankResource*>(word(q + 0x28 + index * 4)), nullptr,
                        first, second, third, mode, maximum);
            U voice=word(slot);
            if(voice) word(voice+0x24)=byte(q+13)?1:2;
            const U next_second=word(model+0x1510),next_first=word(model+0x1508),next_bank=word(q+0x28+index*4);
            word(q-20)=next_second;word(q-24)=next_first;word(q-28)=next_bank;
            const auto mixed = mix_curves(reinterpret_cast<volatile U*>(q - 28),
                                           reinterpret_cast<volatile U*>(q - 56));
            const U scalar = word(model + 0x596);
            store(q + 8, mixed);
            if (!scalar) store(q + 8, real(q + 8) * scalar_gain);
            if(byte(q+15)) {
                voice=word(slot);
                if (voice) float_copy(voice + 0x34, address(&settings.focus_priority));
                const std::uint8_t camera=byte(q+3);
                voice=word(slot);
                bool applied=false;
                if(camera) {if(voice) {spatial(voice,0,0,1);applied=true;}}
                else if(byte(q+14)) {if(voice) {spatial(voice,address(listener_vector),0);applied=true;}}
                else if(voice) {spatial(voice,0,0);applied=true;}
                if(applied) {
                    voice=word(slot);
                    if (voice) voice_blend(reinterpret_cast<void*>(voice), nullptr, word(q + 0x1c));
                }
            } else {
                voice=word(slot);
                if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
            }
            bank=word(q+0x28+index*4);
            using BankPitch = long double (__thiscall*)(void*);
            pitch(slot, float_word(method<BankPitch>(bank, 0x2c)(reinterpret_cast<void*>(bank))));
            gain(slot,word(q+8));
        }
        const U limit=word(model+0x11B6);++index;slot+=4;
        if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(limit)) break;
    } while(true);
}

static void transient_voices(U model,U q) {
    U slot=model+0x11BB;
    word(q+8)=4;
    do {
        const auto threshold = compare(slot + 0x10, address(&transient_threshold));
        byte(q+0x13)=0;
        const U voice=word(slot);
        if(greater(threshold)) {
            bool needs_voice=voice==0;
            if(voice) {
                const U candidate=word(slot+0x50),previous=word(slot+0x40);
                needs_voice=candidate!=previous;
            }
            if(needs_voice) {
                const U sample = address(sample_resource(word(slot + 0x50)));
                if(sample) {
                    const U attribute=word(model+0x1182),old=word(slot),position=word(model+0x5AE);
                    const bool was_empty=old==0;
                    const U holder=create(q+0x1C,sample,position,attribute,0,0,4,1);
                    replace(slot,holder,false);
                    release_holder(q + 0x1c);
                    const U fresh=word(slot);
                    byte(q+0x13)=1;
                    word(q + 0x20) = fresh ? word(fresh + 8) : 0;
                    select_banks(reinterpret_cast<SoundBankResource**>(q + 0x20), 1, 0);
                    if(was_empty) word(slot+0x60)=0;
                }
            }
            const U intensity=word(slot+0x10);
            word(slot+0x70)=0x3E800000u;word(slot+0x80)=intensity;
            word(slot+0x40)=word(slot+0x50);
        } else {
            if(voice) {
                const U old=word(slot+0x80);
                word(slot+0x70)=0xBE800000u;word(slot+0x10)=old;
            }
            if (core::binding_compare_double(real(slot + 0x60), mix_threshold) == core::X87Order::less) {
                clear(slot,q+0x18);
                word(slot+0x40)=word(slot+0x50);
            }
        }
        const U bank=resource(slot);word(q+0x20)=bank;
        if(bank) {
            byte(bank+0x7C2)=byte(q+3);
            const U first=word(slot+0x30);
            update_bank(reinterpret_cast<SoundBankResource*>(word(q + 0x20)), nullptr, first,
                0x3F800000u,0x3F800000u,0,0xBF800000u);
            pitch(slot,word(slot+0x20));
            gain(slot, float_word(real(slot + 0x60) * real(slot + 0x10)));
            const std::uint8_t created=byte(q+0x13);
            word(slot+0x10)=0;
            if(created) {
                const auto sample = random_sample(0);
                store(q + 4, sample);
                if (less(compare_value(sample, zero))) store(q + 4, -real(q + 4));
                const U current_bank = word(q + 0x20), position = word(q + 4);
                using SetPosition = void (__thiscall*)(void*, U);
                method<SetPosition>(current_bank, 0x18)(reinterpret_cast<void*>(current_bank), position);
            }
        }
        const auto fade = real(slot + 0x70) + real(slot + 0x60);
        store(q + 0x14, fade);
        store(slot + 0x60, fade);
        if (greater(compare(q + 0x14, address(&one)))) word(slot + 0x60) = 0x3f800000u;
        else if (less(compare(q + 0x14, address(&zero)))) word(slot + 0x60) = 0;
        const U remaining=word(q+8)-1;slot+=4;word(q+8)=remaining;
        if(!remaining) break;
    } while(true);
}
static bool spatial_voices(U model,U q) {
    U slot=model+0x11BB;
    const bool current=byte(q+15)!=0;
    if(current) {
        for(U i=0;i<4;++i,slot+=4) {
            wheel_point(model, q + 0x3c, i);
            U voice=word(slot);
            if(voice) {
                const U position=word(model+0x5AE);
                spatial(voice,q+0x3C,position);
                voice=word(slot);
                if (voice) float_copy(voice + 0x34, address(&settings.focus_priority));
            }
        }
    } else {
        for(U remaining=4;remaining;--remaining,slot+=4) {
            U voice=word(slot);
            if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
        }
    }
    return current;
}
static void triggered_voice(U model,U q) {
    if (!greater(compare(model + 0x15b0, address(&settings.backfire_min_power)))) return;
    const auto scaled = real(model + 0x15b0) * binding_load_float(trigger_scale);
    store(q + 4, scaled);
    if (greater(compare_value(scaled, one))) word(q + 4) = 0x3f800000u;
    else if (less(compare(q + 4, address(&zero)))) word(q + 4) = 0;

    const U slot = model + 0x13af;
    if (word(slot)) {
        const auto current = holder_gain(slot);
        const auto preempt = current * binding_load_float(settings.backfire_preempt_ratio);
        if (less(compare_value(preempt, float_field(q + 4)))) clear(slot, q + 0x18);
        if (word(slot)) return;
    }
    const auto volume_status = compare(address(&settings.backfire_min_volume), address(&settings.backfire_max_volume));
    word(q + 0x14) = 0x3f000000u;
    if (less(volume_status) && less(compare(address(&settings.backfire_min_power), address(&one)))) {
        const auto start = real(q + 4) - binding_load_float(settings.backfire_min_power);
        const auto span = 1.0L - binding_load_float(settings.backfire_min_power);
        const auto volume_span = binding_load_float(settings.backfire_max_volume) -
                                 binding_load_float(settings.backfire_min_volume);
        store(q + 0x14, (start / span) * volume_span + binding_load_float(settings.backfire_min_volume));
    }
    auto sample = random_sample(0);
    if (less(compare_value(sample, zero))) sample = -sample;
    const Byte camera = byte(q + 3);
    const U integer = static_cast<U>(binding_truncate_integer(sample * -4.0L));
    U kind=(camera?0x20u:0x24u)-integer;
    if(static_cast<std::int32_t>(kind)>=static_cast<std::int32_t>(camera?0x23u:0x27u)) kind=camera?0x23u:0x27u;
    const std::uint8_t selected=byte(q+13);
    const U attribute=word(model+0x1182),position=word(model+0x5AE),mode=selected?1:2,start=word(q+0x14);
    const U key = word(address(sound_resources) + kind * 4);
    const U holder = create(q + 0x18, key, position, attribute, 0, start, mode, 1, address(voice_complete), model);
    replace(slot,holder,false);
    release_holder(q + 0x18);
    const U source = address(listener_source(kind));
    if(source) {
        const U voice=word(slot);
        if(voice) spatial(voice,source,word(model+0x5AE));
    }
}
static void effect_voices(U model,U q,volatile U* homes) {
    U slot=model+0x1186,index=0;
    word(q+4)=0;word(q+0x38)=slot;word(q+8)=model+0x124F;
    do {
        if (greater(compare(slot + 0x10, address(&zero)))) {
            const U kind = voice_kind(reinterpret_cast<void*>(model), static_cast<std::int32_t>(index));
            if(!word(slot)) {
                const std::uint8_t mode=byte(nr::platform::ptr_to_u32(homes)+4);
                const U current_index=word(q+4);
                U scratch;
                if(!mode&&(current_index==1||current_index==2)) {
                    const U position=word(model+0x5AE),target=word(q+8);
                    word(target+12)=word(position+12);
                    word(target+16)=word(position+16);
                    word(target+20)=word(position+20);
                    const U voice_mode = word(address(kind_modes) + kind * 4), amount = word(slot + 0x10);
                    const U index_word = word(q + 4), flags = word(address(effect_voice_flags) + index_word * 4);
                    const U attribute = word(model + 0x1182), key = word(address(sound_resources) + kind * 4);
                    const U holder = create(q + 0x18, key, target, attribute, flags, amount, voice_mode, 1);
                    replace(slot,holder,false);scratch=q+0x18;
                } else {
                    const U voice_mode = word(address(kind_modes) + kind * 4);
                    const U flags = word(address(effect_voice_flags) + current_index * 4), position = word(model + 0x5ae);
                    const U amount = word(slot + 0x10), attribute = word(model + 0x1182);
                    const U key = word(address(sound_resources) + kind * 4);
                    const U holder = create(q + 0x1c, key, position, attribute, flags, amount, voice_mode, 1);
                    replace(slot,holder,false);scratch=q+0x1C;
                }
                release_holder(scratch);
            }
            const std::uint8_t current=byte(q+15);
            U voice=word(slot);
            if(current) {
                const Byte use_source = byte(address(spatial_kinds) + kind);
                if(voice) {
                    if(use_source) {
                        const U position = word(model + 0x5ae), source = word(address(listener_table) + kind * 4);
                        spatial(voice,source,position);
                    } else spatial(voice,0,0);
                    voice = word(slot);
                    if (voice) float_copy(voice + 0x34, address(&settings.focus_priority));
                }
            } else if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
            gain(slot,word(slot+0x10));
            index=word(q+4);word(slot+0x10)=0;
        } else if(word(slot)) clear(slot,q+0x14);
        U position=word(q+8);++index;position+=0x58;slot+=4;
        word(q+4)=index;word(q+8)=position;
    } while(static_cast<std::int32_t>(index)<4);
    const auto base_pitch = real(model + 0x5aa) * binding_load_float(pitch_scale);
    const U first_slot = word(q + 0x38);
    pitch(first_slot, float_word(base_pitch + pitch_offset));
    U source=0;
    if (byte(q + 15) && (byte(q + 14) || byte(q + 3))) source = address(listener_vector);
    const U voice=word(first_slot);
    if(voice) spatial(voice,source,0);
}

static void __cdecl draw(volatile U* homes,volatile U* packet) {
    const U model=homes[0],q=nr::platform::ptr_to_u32(packet);
    byte(q+0x14)=0;
    const U index=word(model+0x5B2);
    byte(q + 13) = static_cast<Byte>(is_selected(index));
    const Byte mode = byte(nr::platform::ptr_to_u32(homes) + 4);
    U transition = address(mode ? replay_transition() : active_transition());
    byte(q+15)=word(transition+12)==model;
    transition = address(mode ? replay_transition() : active_transition());
    const U kind=word(transition+4);
    byte(q + 3) = static_cast<Byte>(camera_kind(static_cast<std::int32_t>(kind)));
    transition = address(mode ? replay_transition() : active_transition());
    const std::int32_t camera=static_cast<std::int32_t>(word(transition+4));
    byte(q+14)=(camera>=1&&camera<=3)||camera==10||(camera>=12&&camera<=13);
    word(q+0x24)=model+0x11DB;
    for(U i=0;i<4;++i) word(q+0x6C+i*4)=word(model+0x120B+i*4);
    for(U i=0;i<4;++i) word(q+0x5C+i*4)=word(model+0x11EB+i*4);
    for(U i=0;i<3;++i) word(q+0x7C+i*4)=word(model+0x11DB+i*4);
    const U first=word(model+0x11CB),last=word(model+0x11E7);
    word(q+0x4C)=first;word(q+0x88)=last;
    for(U i=1;i<4;++i) word(q+0x4C+i*4)=word(model+0x11CB+i*4);
    if(!byte(q+15)) {
        long double minimum = one;
        U high=0,cursor=model+0x11DF;
        word(q+8)=0;word(q+4)=0;
        for(U i=0;i<3;++i,cursor+=4) {
            if(greater(compare(cursor-16,q+4))) word(q+4)=word(cursor-16);
            if(greater(compare(cursor+16,q+8))) word(q+8)=word(cursor+16);
            if (greater(compare_value(minimum, float_field(cursor)))) minimum = real(cursor);
            const U candidate=word(cursor+0x30);
            if(static_cast<std::int32_t>(candidate)>static_cast<std::int32_t>(high)) high=candidate;
            word(cursor-16)=0;
        }
        const U a=word(q+4),destination=word(q+0x24);
        word(model+0x11CB)=a;
        const U b=word(q+8);
        store(destination, minimum);
        word(model+0x11EB)=b;word(model+0x120B)=high;
    }
    if(byte(q+13)) {
        const U state = address(draw_state());
        if (static_cast<Byte>(draw_feature(word(state + 12)))) byte(q + 0x14) = 1;
    }
    if(!byte(nr::platform::ptr_to_u32(homes)+4)) {
        U cursor=model+0x119A;
        for (U i = 1; i < 4; ++i, cursor += 4) {
            if (greater(compare(cursor, address(&zero)))) {
                record_samples(reinterpret_cast<void*>(model));
                break;
            }
        }
    }
    if (equal(compare(model + 0x119a, address(&zero))) && equal(compare(model + 0x119e, address(&zero)))) {
        const auto remaining = real(model + 0x124b) - input_decay;
        store(model + 0x124b, remaining);
        if (less(compare_value(remaining, zero))) word(model + 0x124b) = 0;
    }
    banks(model,q);bank_properties(model,q);transient_voices(model,q);
    const bool current_spatial=spatial_voices(model,q);
    if (current_spatial || !byte(address(&settings.backfire_focus_only))) triggered_voice(model, q);
    effect_voices(model,q,homes);
    if(!byte(nr::platform::ptr_to_u32(homes)+4)) {
        U cursor=word(q+0x24);
        for(U i=0;i<16;i+=4,cursor+=4) {
            word(cursor-16)=word(q+0x4C+i);
            word(cursor)=word(q+0x7C+i);
            word(cursor+16)=word(q+0x5C+i);
            word(cursor+0x30)=word(q+0x6C+i);
        }
    }
}
}

// Main 00563460 and Server 00562F70 read the model parameter directly so Clang IPA
// dead-argument elimination cannot drop the first argument at same-TU call sites.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl model_render_wheel_point_00562f70(void* model_ptr, void* output, std::uint32_t wheel) {
    auto* const points = server_zero_state_00760000 + 0x4f2438;
#else
__declspec(noinline) void __cdecl model_render_wheel_point_00563460(void* model_ptr, void* output, std::uint32_t wheel) {
    auto* const points = model_render_points_00c533c8;
#endif
    using namespace draw_detail;
    const U safe_wheel = (wheel < 4u) ? wheel : 0u;
    const U point = address(points) + safe_wheel * 12u;
    const U destination = address(output);
    word(destination) = word(point);
    word(destination + 4) = word(point + 4);
    auto z = real(point + 8);
    const U model = address(model_ptr);
    *reinterpret_cast<volatile float*>(destination + 8) = static_cast<float>(z);
    if (model != 0u) {
        z += real(model + 0x1558 + safe_wheel * 4u);
    }
    store(destination + 8, z);
}

// Main 00563BD0 / Server 005636E0. Check the gate before drawing.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl draw_model_render_frame_005636e0(void* model_ptr, std::uint32_t mode_val) {
#else
__declspec(noinline) void __cdecl draw_model_render_frame_00563bd0(void* model_ptr, std::uint32_t mode_val) {
#endif
    if (static_cast<std::uint8_t>(draw_detail::suppressed()) || model_ptr == nullptr) return;
    volatile std::uint32_t homes[2] = {
        nr::platform::ptr_to_u32(model_ptr),
        mode_val,
    };
    std::uint32_t words[16 + 42];
    draw_detail::draw(homes, words + 16);
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __thiscall apply_replay_view_snapshot_audio_00568d90(std::uint8_t* view,
    std::uint8_t* snapshot, float gain) {
    draw_detail::apply_snapshot_audio(view, snapshot, gain);
}
}
#else
namespace nr2003::core {
void __thiscall apply_replay_view_snapshot_audio_00569280(std::uint8_t* view,
    std::uint8_t* snapshot, float gain) {
    network::draw_detail::apply_snapshot_audio(view, snapshot, gain);
}
}
#endif
