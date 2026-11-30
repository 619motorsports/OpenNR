#include "main_model_draw_banks.h"
#include "menus/sound_bank_playback_control.h"
#include "menus/sound_bank_pcm.h"
#include "menus/sound_curves.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/recorded_model_activation.h"
#endif

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::SoundBankParent;
using menus::SoundBankResource;
#define ACTIVATE_MODEL_BANK activate_model_sound_bank_004ea700
#define ATTACH_MODEL_BANK attach_model_sound_bank_004ea720
#define CREATE_MODEL_BANK_PARENT create_model_bank_parent_004efce0
#define APPEND_MODEL_BANK_CHILD append_model_bank_parent_child_004efd60
#define SELECT_SOUND_BANK_BUCKETS select_sound_bank_buckets_004eacb0
#define SOUND_BANK_TIME sound_bank_time_004ee700
#define TRANSITION_BANK_PARENT transition_sound_bank_parent_004efde0
#else
namespace nr2003::menus {
#define ACTIVATE_MODEL_BANK activate_model_sound_bank_004eabf0
#define ATTACH_MODEL_BANK attach_model_sound_bank_004eac10
#define CREATE_MODEL_BANK_PARENT create_model_bank_parent_004f01d0
#define APPEND_MODEL_BANK_CHILD append_model_bank_parent_child_004f0250
#define SELECT_SOUND_BANK_BUCKETS select_sound_bank_buckets_004eb1a0
#define SOUND_BANK_TIME sound_bank_time_004eebf0
#define TRANSITION_BANK_PARENT transition_sound_bank_parent_004f02d0
#endif

namespace model_bank_property_detail {
#if defined(NR2003_SERVER_FOREGROUND)
static const float bank_zero_006e9454 = 0.0f;
const float bank_negative_one_006e94a8 = -1.0f;
static const float bank_power_scale_006ec740 = -2.0f;
const double bank_delta_tolerance_006e9668 = 0.5;
static const double bank_mix_threshold_006ee6d8 = 0.0001;
#endif

static std::uintptr_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
static volatile std::uint32_t& word(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint32_t*>(p); }
static volatile std::uint8_t& byte(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint8_t*>(p); }
static inline long double read_float(std::uintptr_t p) {
    return core::binding_load_float(*reinterpret_cast<const volatile float*>(p));
}
static inline std::uint16_t compare_float(std::uintptr_t left, std::uintptr_t right) {
    std::uint16_t status;
    const auto value = read_float(left);
    const auto& bound = *reinterpret_cast<const volatile float*>(right);
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(bound) : "st");
    return status;
}
static inline std::uint16_t compare_double(long double value, const volatile double& bound) {
    std::uint16_t status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(bound) : "st");
    return status;
}
static std::uint16_t compare_delta(std::uintptr_t left, std::uintptr_t origin) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto& tolerance = bank_delta_tolerance_006e9668;
#else
    const auto& tolerance = *reinterpret_cast<const double*>(nr::physics::track_edge_constant_006ea668);
#endif
    const auto value = read_float(left);
    return compare_double(__builtin_fabsl(value - read_float(origin)), tolerance);
}
static bool greater(std::uint16_t s) { return (s & 0x4100u) == 0; }
static bool less(std::uint16_t s) { return (s & 0x0500u) == 0x0100u; }
static bool less_or_equal(std::uint16_t s) { const auto c = s & 0x4100u; return c == 0x0100u || c == 0x4000u; }
static void dispatch_parent(std::uintptr_t parent, std::uint32_t mode) {
    TRANSITION_BANK_PARENT(reinterpret_cast<void*>(parent), nullptr, mode, SOUND_BANK_TIME());
}
}
using namespace model_bank_property_detail;

// Main 004EABF0..004EAC07, Server 004EA700..004EA717.
// Mark the bank as owned even if parent allocation fails.
void __fastcall ACTIVATE_MODEL_BANK(SoundBankResource* resource, void*) {
    const std::uintptr_t volatile self = address(resource);
    auto* parent = CREATE_MODEL_BANK_PARENT(resource);
    word(self + 20u) = address(parent);
    byte(self + 0x7C0u) = 1;
}

// Main 004EAC10..004EAC2F, Server 004EA720..004EA73F.
// The incoming parent word becomes the child pointer.
__declspec(noinline) void __fastcall ATTACH_MODEL_BANK(SoundBankResource* resource, void*, SoundBankParent* parent) {
    const auto self = address(resource);
    word(self + 20u) = address(parent);
    byte(self + 0x7C0u) = 0;
    if (!parent) return;
    auto* const incoming = static_cast<volatile std::uint32_t*>(__builtin_frame_address(0)) + 2;
    incoming[0] = self;
    APPEND_MODEL_BANK_CHILD(parent, nullptr, resource);
}

// Main 004EAA60..004EAB19, Server 004EA570..004EA629.
// The search captures count. Attachment rereads the incoming count.
#if defined(NR2003_SERVER_FOREGROUND)
bool __cdecl select_model_sound_banks_004ea570(SoundBankResource**, std::int32_t, std::int32_t) {
#else
bool __cdecl select_model_sound_banks_004eaa60(SoundBankResource**, std::int32_t, std::int32_t) {
#endif
    auto* const incoming = static_cast<volatile std::uint32_t*>(__builtin_frame_address(0)) + 2;
    const auto count = static_cast<std::int32_t>(incoming[1]);
    const std::uintptr_t volatile list = incoming[0];
    std::int32_t selected = static_cast<std::int32_t>(incoming[2]);
    if (selected < 0) {
        selected = 0;
        for (; selected < count; ++selected) {
            const auto resource = word(list + static_cast<std::uint32_t>(selected) * 4u);
            if (resource == 0) continue;
            bool populated = false;
            for (unsigned bucket = 0; bucket != 2; ++bucket) {
                const auto cursor = resource + 0x3A0u + bucket * 0x44u;
                if (word(cursor - 0x110u) != 0 || word(cursor) != 0) { populated = true; break; }
            }
            if (populated) break;
        }
        if (selected >= count) {
            selected = 0;
            for (; selected < count; ++selected) {
                const auto resource = word(list + static_cast<std::uint32_t>(selected) * 4u);
                if (resource != 0 && word(resource + 16u) == 0) break;
            }
        }
    }
    if (selected < 0 || selected >= count) return false;
    const std::uintptr_t volatile primary = word(list + static_cast<std::uint32_t>(selected) * 4u);
    if (primary == 0 || word(primary + 16u) != 0) return false;
    ACTIVATE_MODEL_BANK(reinterpret_cast<SoundBankResource*>(primary), nullptr);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(incoming[1]) <= 0) return true;
    do {
        if (index != static_cast<std::uint32_t>(selected)) {
            const auto child = word(list + index * 4u);
            if (child != 0) {
                const auto parent = word(primary + 20u);
                ATTACH_MODEL_BANK(reinterpret_cast<SoundBankResource*>(child), nullptr,
                    reinterpret_cast<SoundBankParent*>(parent));
            }
        }
        const auto current_count = static_cast<std::int32_t>(incoming[1]);
        ++index;
        if (static_cast<std::int32_t>(index) >= current_count) break;
    } while (true);
    return true;
}

// Main 004EAC30..004EAE8F, Server 004EA740..004EA99F.
// Read the incoming words in order around the property stores.
#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall update_model_sound_bank_004ea740(SoundBankResource* resource, void*,
#else
void __fastcall update_model_sound_bank_004eac30(SoundBankResource* resource, void*,
#endif
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* const incoming = static_cast<volatile std::uint32_t*>(__builtin_frame_address(0)) + 2;
    const std::uintptr_t volatile self = address(resource);
    const auto first = incoming[0];
    const auto second = incoming[1];
    const auto third = incoming[2];
    word(self + 24u) = first;
    const auto flag = reinterpret_cast<volatile std::uint8_t*>(incoming)[12];
    byte(self + 0x7C1u) = flag;
    const auto owned = byte(self + 0x7C0u);
    word(self + 28u) = second;
    const auto last = incoming[4];
    word(self + 32u) = third;
    word(self + 36u) = last;
    if (owned == 0) return;
    SELECT_SOUND_BANK_BUCKETS(reinterpret_cast<SoundBankResource*>(self), nullptr);
    if (byte(self + 0x7C0u) == 0) return;
    const std::uintptr_t volatile parent = word(self + 20u);
    if (parent == 0) return;
    const auto bank = word(self + 40u);
#if defined(NR2003_SERVER_FOREGROUND)
    const auto zero = address(&bank_zero_006e9454);
    const auto mix_threshold = address(&bank_mix_threshold_006ee6d8);
    const auto power_scale = address(&bank_power_scale_006ec740);
    const auto negative_one = address(&bank_negative_one_006e94a8);
#else
    const auto zero = address(&nr::physics::track_zero_006ea454);
    const auto mix_threshold = address(sound_bank_mix_threshold_006ef6d8);
    const auto power_scale = address(core::track_child_update_power_scale_006ed740);
    const auto negative_one = address(&exponential_curve_negative_one_006ea4a8);
#endif
    const bool positive_first = greater(compare_float(bank + 0x1824u, zero));
    const bool positive_second = greater(compare_float(bank + 0x1828u, zero));
    if (!positive_first && !positive_second) {
        if (greater(compare_double(read_float(self + 28u), *reinterpret_cast<const volatile double*>(mix_threshold)))) {
            byte(self + 0x7C3u) = 0;
            dispatch_parent(parent, 2);
        } else dispatch_parent(parent, 3);
        return;
    }
    const auto mode = word(parent + 28u);
    if (mode > 3u) return;
    if (mode == 0 || mode == 2) {
        const auto first_eligible = positive_first && less_or_equal(compare_float(self + 24u, bank + 0x1824u));
        if (!first_eligible && !(positive_second && less_or_equal(compare_float(self + 28u, bank + 0x1828u)))) return;
        if (word(self + 0x7B4u) != 0 && greater(compare_delta(self + 36u, power_scale)))
            dispatch_parent(parent, 1);
        else dispatch_parent(parent, 3);
        return;
    }
    if (positive_first && !greater(compare_float(self + 24u, bank + 0x1824u))) return;
    if (positive_second && !greater(compare_float(self + 28u, bank + 0x1828u))) return;
    const auto first_special_count = word(self + 0x7A4u);
    byte(self + 0x7C3u) = 0;
    if (first_special_count == 0) { dispatch_parent(parent, 2); return; }
    if (mode == 1) { dispatch_parent(parent, 0); return; }
    if ((compare_float(self + 36u, zero) & 0x0100u) == 0 && less(compare_float(self + 24u, self + 36u))) {
        dispatch_parent(parent, 0);
        return;
    }
    if (less(compare_delta(self + 36u, negative_one)))
        dispatch_parent(parent, 0);
    else dispatch_parent(parent, 2);
}
}
