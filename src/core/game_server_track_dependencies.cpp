#include "game_server_track_dependencies.h"
#include "game_main.h"
#include "vehicle_state_startup.h"
#include "graphics/main_model_render_selection.h"
#include "network/session_protected_double.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003 {
namespace {
using Word = std::uint32_t;

template<class T>
volatile T& word_at(const void* base, unsigned offset = 0) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    return reinterpret_cast<volatile Cell*>(static_cast<std::uint8_t*>(const_cast<void*>(base)) + offset)->value;
}

template<auto Cycle, auto Lock, auto Unlock, auto Relocate = nullptr>
void write_protected_double(void* record, const void* input, network::ProtectedPool* pool,
                            void* storage, volatile Word* mask, volatile std::uint8_t& ready,
                            volatile Word& fault, bool mask_first) {
    auto* const lock = static_cast<std::uint8_t*>(record) + 0xc;
    Lock(lock);
    auto* coded = word_at<Word*>(record, 4);
    const auto decode = [&](unsigned index) {
        if (mask_first) {
            const auto salt = mask[index];
            return salt ^ word_at<Word>(coded, 4 * index);
        } else {
            const auto code = word_at<Word>(coded, 4 * index);
            return code ^ mask[index];
        }
    };
    const auto first = decode(0);
    const auto second = decode(1);
    auto* data = word_at<Word*>(record);
    if (first != word_at<Word>(data) || second != word_at<Word>(data, 4)) {
        Word sample;
        do {
            sample = static_cast<Word>(Cycle());
            fault = sample;
        } while (!sample);
    }
    if ((Cycle() & 0x3f) == 0) {
        auto* const key = word_at<Word*>(record, 8);
        word_at<Word>(key) = static_cast<Word>(Cycle());
        word_at<Word>(key, 4) = static_cast<Word>(Cycle());
    }
    auto* const key = word_at<Word*>(record, 8);
    if constexpr (Relocate != nullptr) data = word_at<Word*>(record);
    for (unsigned offset = 0; offset != 8; offset += 4) {
        const auto bits = word_at<Word>(input, offset);
        word_at<Word>(data, offset) = bits ^ word_at<Word>(key, offset);
    }
    if constexpr (Relocate != nullptr) data = word_at<Word*>(record);
    coded = word_at<Word*>(record, 4);
    for (unsigned offset = 0; offset != 8; offset += 4) {
        const auto salt = mask[offset / 4];
        word_at<Word>(coded, offset) = salt ^ word_at<Word>(data, offset);
    }

    const auto relocate = [&](unsigned offset, Word* previous) {
        if constexpr (Relocate != nullptr) {
            word_at<Word*>(record, offset) = static_cast<Word*>(Relocate(record, nullptr, previous));
        } else {
            if (!ready) {
                core::initialize_background_double_pool_0040c1f0(pool, nullptr, storage, 0x1800, 5);
                ready = 1;
                mask[0] = static_cast<Word>(Cycle());
                mask[1] = static_cast<Word>(Cycle());
            }
            const auto low = word_at<Word>(previous);
            const auto high = word_at<Word>(previous, 4);
            auto* const next = core::allocate_background_double_cell_0040c090(pool);
            core::return_background_double_cell_0040c120(pool, nullptr, previous);
            word_at<Word>(next) = low;
            word_at<Word>(next, 4) = high;
            word_at<Word*>(record, offset) = next;
        }
    };
    if ((Cycle() & 0x3ff) == 0)
        relocate(8, Relocate != nullptr ? word_at<Word*>(record, 8) : key);
    if ((Cycle() & 0x1ff) == 0) relocate(0, word_at<Word*>(record));
    if ((Cycle() & 0x7ff) == 0) relocate(4, word_at<Word*>(record, 4));
    Unlock(lock);
}

template<auto Selected, auto Mode, auto Controller, auto Write>
std::uint8_t* initialize_selected_double(const void* configuration) {
    const auto* source = word_at<const void*>(Selected(), 0x58a);
    const bool use_setup = static_cast<std::uint16_t>(Mode()) == 2;
    const auto bits = use_setup ? word_at<Word>(configuration, 0x31 * 4) : word_at<Word>(source, 0x24);
    auto* const controller = Controller();
    const volatile double value = __builtin_bit_cast(float, bits);
    Write(controller + 0x50c, const_cast<const double*>(&value), !use_setup);
    word_at<Word>(controller, 0x538) = 0;
    word_at<Word>(controller, 0x53c) = 0xbff00000;
    return controller;
}

// Main 00521160 / Server 00520C70 use the same three weight chains.
long double auxiliary_total(const void* fields, Word mode, const volatile float& reference) {
    volatile long double lower_weight = 0.5L;
    volatile long double upper_weight = 0.5L;
    float first_weight = 0.3f;
    switch (mode) {
    case 0: lower_weight = 0.45f; first_weight = 0.05f; break;
    case 1: lower_weight = 0.4f; upper_weight = 0.45f; first_weight = 0.15f; break;
    case 2: lower_weight = 0.45f; upper_weight = 0.4f; first_weight = 0.35f; break;
    case 3: lower_weight = 0.55f; upper_weight = 0.4f; first_weight = 0.45f; break;
    case 4: lower_weight = 0.75f; upper_weight = 0.4f; first_weight = 0.65f; break;
    }
    volatile long double baseline = upper_weight + lower_weight;
    baseline = baseline + first_weight;
    const auto sample = [&](unsigned index) -> long double {
        return word_at<float>(fields, 4 * index);
    };
    const auto clamp = [&](unsigned index) -> long double {
        const auto value = sample(index);
        return value > 1.0L ? 1.0L : value;
    };
    const auto divisor = [](long double value, float coefficient) -> long double {
        volatile long double product = value * coefficient;
        return 1.0L - product;
    };
    volatile long double first = first_weight / divisor(clamp(0), 0.1f);
    for (unsigned index = 1; index < 4; ++index)
        first = first / divisor(clamp(index), index == 1 ? 0.1f : 0.07f);

    auto fourth = sample(4);
    if (fourth > 1.001f) fourth = 1.0L;
    else if (fourth >= 0.5L) {
        fourth = fourth * 4.0L;
        volatile long double adjustment = 1.0L / divisor(fourth, 0.1f);
        lower_weight = lower_weight * adjustment;
        upper_weight = upper_weight * adjustment;
    }
    first = first / divisor(fourth, 0.1f);
    for (unsigned index = 5; index < 10; ++index) {
        const auto coefficient = index == 5 ? 0.1f : index == 6 ? 0.03f : 0.07f;
        first = first / divisor(clamp(index), coefficient);
    }
    const auto last_first = clamp(10);
    volatile long double upper = upper_weight;
    for (unsigned index = 17; index < 27; ++index)
        upper = upper / divisor(sample(index), index < 23 ? 0.3f : 0.5f);
    volatile long double lower = lower_weight;
    for (unsigned index = 11; index < 17; ++index) {
        const auto coefficient = index == 11 ? 0.75f : index < 14 ? 0.4f : 0.8f;
        lower = lower / divisor(sample(index), coefficient);
    }
    volatile long double combined = upper + lower;
    const volatile long double adjusted_first = first / divisor(last_first, 0.07f);
    combined = combined + adjusted_first;
    combined = combined - baseline;
    return combined * reference;
}

// Main 00520910 / Server 00520420. Read the index after the virtual lookup.
float switch_sample(const void* switches, const volatile Word* args) {
    auto* const owner = word_at<void*>(switches);
    if (!owner) return 0.0f;
    auto* descriptor = reinterpret_cast<const void*>(args[1]);
    if (!descriptor) {
        using CurrentDescriptor = const void* (__thiscall*)(void*);
        const auto* const methods = word_at<const void*>(owner);
        descriptor = word_at<CurrentDescriptor>(methods, 4)(owner);
        if (!descriptor) return 0.0f;
    }
    const auto index = args[0];
    constexpr std::uint8_t offsets[] = {
        0x18, 0x1c, 0x20, 0x24, 0x28, 0x14, 0x10, 0x34, 0x30,
        0x2c, 0x38, 0x58, 0x60, 0x5c, 0x54, 0x4c, 0x50
    };
    if (index < 17) return word_at<float>(descriptor, offsets[index]);
    if (index < 19) return (word_at<Word>(descriptor, 0xc) >> (index + 12)) & 1u ? 1.0f : 0.0f;
    if (index < 23) return word_at<float>(descriptor, 4 * index - 0x10);
    if (index >= 27) return 0.0f;
    constexpr float levels[]{0.0f, 0.33f, 0.67f, 1.0f};
    const auto flags = word_at<std::uint16_t>(descriptor);
    return levels[(flags >> (6 + 2 * (index - 23))) & 3u];
}

// Main 00520330 / Server 0051FE40.
template<class Sample, class Active>
void activate_auxiliary_switches(void* switches, const volatile std::uint8_t* requested,
                                 Sample sample, Active active) {
    auto* control = word_at<void*>(switches, 5);
    if (!word_at<std::uint8_t>(control, 0x10d) || !word_at<std::uint8_t>(control, 0x111)) {
        word_at<std::uint8_t>(switches, 0xa) = 0;
        return;
    }
    for (Word i = 0; i < 27; ++i)
        word_at<float>(switches, 0xf + 4 * i) = sample(i);
    if (active()) {
        word_at<std::uint8_t>(switches, 0xa) = 1;
        return;
    }
    const auto enabled = word_at<std::uint8_t>(switches, 9);
    const auto value = *requested;
    const auto previous = word_at<std::uint8_t>(switches, 0xa);
    word_at<std::uint8_t>(switches, 0xa) = value;
    if (enabled && ((previous != 0) != (value != 0))) {
        control = word_at<void*>(switches, 5);
        const auto count = word_at<std::uint8_t>(control, 0xb3f);
        word_at<std::uint8_t>(control, 0xb3f) = static_cast<std::uint8_t>(count + (value ? 1 : -1));
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
constexpr auto auxiliary_weight_mode = 0x00bdad70 - 0x00760000;
constexpr auto auxiliary_reference = 0x00b8eacc - 0x00760000;
}

__declspec(noinline) long double __stdcall auxiliary_value_total_00520c70(const void* fields) {
    const auto mode = word_at<Word>(server_zero_state_00760000, auxiliary_weight_mode);
    return auxiliary_total(fields, mode, word_at<float>(server_zero_state_00760000, auxiliary_reference));
}

// Server 00520C60 selects the saved values.
__declspec(noinline) static long double __fastcall activity_total_00520c60(const void* switches) {
    return auxiliary_value_total_00520c70(static_cast<const std::uint8_t*>(switches) + 0xe7);
}

// Server 00520A90. Read the live reference again after computing the total.
std::uint8_t __fastcall relative_switch_activity_00520a90(void* switches) {
    const auto* const model = word_at<const void*>(switches);
    if (!model || !word_at<std::uint8_t>(model, 0x59b)) return 0;
    const auto total = activity_total_00520c60(switches);
    const long double reference = word_at<float>(server_zero_state_00760000, auxiliary_reference);
    return total / reference > 0.1f;
}

std::uint8_t __fastcall any_switch_activity_00520960(void*);

__declspec(noinline) float __fastcall sample_switch_00520420(
    const void* switches, void*, Word, const void*) {
    const auto* frame = static_cast<const std::uint8_t*>(__builtin_frame_address(0));
    return switch_sample(switches, reinterpret_cast<const volatile Word*>(frame + 8));
}

void __fastcall activate_switches_0051fe40(void* switches, void*, std::uint8_t) {
    volatile auto sample = &sample_switch_00520420;
    const auto* frame = static_cast<const std::uint8_t*>(__builtin_frame_address(0));
    activate_auxiliary_switches(switches, frame + 8,
        [&](Word index) { return sample(switches, nullptr, index, nullptr); },
        [&] { return any_switch_activity_00520960(switches); });
}

void* __fastcall relocate_double_cell_0051c360(void*, void*, void*);

template<bool Selected>
static void write_server_protected_double(void* record, const double* input, bool mask_first) {
    auto* const pool = reinterpret_cast<network::ProtectedPool*>(server_zero_state_00760000 + 0x80e178);
    auto* const mask = reinterpret_cast<volatile Word*>(server_zero_state_00760000 + 0x811190);
    constexpr auto relocate = Selected ? &relocate_double_cell_0051c360 : nullptr;
    write_protected_double<rdtsc_005cf80c, lock_protected_005f53a0, unlock_protected_005f53b0, relocate>(
        record, input, pool, server_zero_state_00760000 + 0x80e188, mask,
        word_at<std::uint8_t>(server_zero_state_00760000, 0x81119b),
        word_at<Word>(server_zero_state_00760000, 0x81119c), mask_first);
}

// 0040BDE0 reloads the input after unlocking.
double __thiscall update_stage_protected_double_0040bde0(void* record, const double* input) {
    write_server_protected_double<false>(record, input, false);
    return word_at<double>(input);
}

static void* selected_double_model() {
    return model_render_record_00562a80(selected_model_index_0055a610());
}

// Server 00519B10 reselects the model before the lock.
static std::uint8_t* selected_double_controller_00519b10() {
    return static_cast<std::uint8_t*>(selected_double_model()) + 0xc;
}

// Server 0055A1A0 reads the mode word without the null check used by other getters.
static std::uint16_t selected_double_mode_0055a1a0() {
    const auto index = word_at<Word>(server_zero_state_00760000, 0x00c05848 - 0x00760000);
    const auto address = reinterpret_cast<std::uintptr_t>(server_zero_state_00760000) +
                         (0x00c05a05 - 0x00760000) + 8u * index;
    return word_at<std::uint16_t>(reinterpret_cast<const void*>(address));
}

// Server 00550770. The mode selects which single is stored as a protected double.
std::uint8_t* __cdecl initialize_selected_double_00550770() {
    return initialize_selected_double<selected_double_model, selected_double_mode_0055a1a0,
        selected_double_controller_00519b10, write_server_protected_double<true>>(
        server_zero_state_00760000 + (0x00c04630 - 0x00760000));
}
}
#else
namespace core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

alignas(4) extern const std::uint8_t controller_smoothing_old_006ea670[4] = {0x1f, 0x85, 0x2b, 0x3f};
alignas(4) extern const std::uint8_t controller_smoothing_new_006ea674[4] = {0xc3, 0xf5, 0xa8, 0x3e};

__declspec(noinline) long double __stdcall auxiliary_value_total_00521160(const void* fields) {
    const auto mode = word_at<Word>(main_zero_state_00761000, 0x00bdbd00 - 0x00761000);
    return auxiliary_total(fields, mode, word_at<float>(main_zero_state_00761000, 0x00b8fa5c - 0x00761000));
}

__declspec(noinline) float __thiscall VehicleAuxiliarySwitches::sample_00520910(Word, const void*) {
    const auto* frame = static_cast<const std::uint8_t*>(__builtin_frame_address(0));
    return switch_sample(this, reinterpret_cast<const volatile Word*>(frame + 8));
}

static void activate_main_switches(VehicleAuxiliarySwitches* switches, const volatile std::uint8_t* requested) {
    // Sample reads its original stack words.
    volatile auto sample = &VehicleAuxiliarySwitches::sample_00520910;
    activate_auxiliary_switches(switches, requested,
        [&](Word index) { return (switches->*sample)(index, nullptr); },
        [&] { return switches->any_active_00520e50(); });
}

__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::activate_00520330(std::uint8_t) {
    const auto* frame = static_cast<const std::uint8_t*>(__builtin_frame_address(0));
    activate_main_switches(this, frame + 8);
}

// Main 005237B0 keeps the existing argument home for the switch callback.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::activate_005237b0(std::uint8_t) {
    auto* const requested = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const auto value = *requested;
    *requested = value;
    auto* switches = reinterpret_cast<VehicleAuxiliarySwitches*>(reinterpret_cast<std::uint8_t*>(this) + 0x114);
    activate_main_switches(switches, reinterpret_cast<const volatile std::uint8_t*>(requested));
}

template<bool Selected>
static void write_main_protected_double(void* record, const void* input, bool mask_first) {
    constexpr auto relocate = Selected ? &network::relocate_double_cell_0051c850 : nullptr;
    write_protected_double<rdtsc_005cfcfc, network::lock_protected_005f5890,
        network::unlock_protected_005f58a0, relocate>(record, input, &network::protected_double_pool_00f6f108,
        network::protected_double_storage_00f6f118, network::protected_double_mask_00f72120,
        network::protected_double_ready_00f7212b, network::protected_fault_00f7212c, mask_first);
}

double __thiscall TrackStepProtected::replace_0040bde0(const void* input) {
    write_main_protected_double<false>(this, input, false);
    return word_at<double>(input);
}

static std::uint8_t* selected_double_model() {
    return server_model_interface_00562f70(selected_server_model_0055ab00());
}

// Main 00551E10. Re-read the selected model for each field.
void __cdecl write_selected_controller_feedback_00551e10(Word bits, Word flags) {
    auto value = static_cast<long double>(__builtin_bit_cast(float, bits));
    if (value < 0.0L) value = 0.0L;
    else {
        constexpr float maximum = 1130000.0f; // 006F59D4.
        if (value > maximum) value = maximum;
    }
    const auto output = static_cast<float>(value * word_at<float>(track_reset_channel_scale_006f51f0));
    word_at<float>(server_model_interface_00562f70(selected_server_model_0055ab00()), 0x1510) = output;
    word_at<Word>(server_model_interface_00562f70(selected_server_model_0055ab00()), 0x1508) = flags;
}
}

namespace network {
// Main 00550C60 shares the Server store and keeps the Main pool.
std::uint8_t* __cdecl initialize_selected_double_00550c60() {
    return initialize_selected_double<core::selected_double_model, selected_double_mode_0055a690,
        selected_double_controller_0051a000, core::write_main_protected_double<true>>(
        protected_double_configuration_00c055c0);
}
}
#endif
}
