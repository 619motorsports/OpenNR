#include "main_model_draw_banks.h"
#include "menus/sound_bank_playback_control.h"
#include "menus/sound_bank_pcm.h"
#include "menus/sound_curves.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
namespace model_bank_property_detail {
static std::uintptr_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
static volatile std::uint32_t& word(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint32_t*>(p); }
static volatile std::uint8_t& byte(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint8_t*>(p); }
static std::uint16_t compare_float(std::uintptr_t left, std::uintptr_t right) {
    std::uint16_t status;
    __asm {mov eax, left
        mov ecx, right
        fld dword ptr [eax]
        fcomp dword ptr [ecx]
        fnstsw ax
        mov status, ax}
    return status;
}
static std::uint16_t compare_double(std::uintptr_t left, std::uintptr_t right) {
    std::uint16_t status;
    __asm {mov eax, left
        mov ecx, right
        fld dword ptr [eax]
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status, ax}
    return status;
}
static std::uint16_t compare_delta(std::uintptr_t left, std::uintptr_t origin) {
    std::uint16_t status;
    __asm {mov eax, left
        mov ecx, origin
        fld dword ptr [eax]
        fsub dword ptr [ecx]
        fabs
        fcomp qword ptr [nr::physics::track_edge_constant_006ea668]
        fnstsw ax
        mov status, ax}
    return status;
}
static bool greater(std::uint16_t s) { return (s & 0x4100u) == 0; }
static bool less(std::uint16_t s) { return (s & 0x0500u) == 0x0100u; }
static bool less_or_equal(std::uint16_t s) { const auto c = s & 0x4100u; return c == 0x0100u || c == 0x4000u; }
static void dispatch_parent(std::uintptr_t parent, std::uint32_t mode) {
    __asm {
        call sound_bank_time_004eebf0
        sub esp, 8
        mov ecx, parent
        fstp qword ptr [esp]
        push mode
        call transition_sound_bank_parent_004f02d0
    }
}
}
using namespace model_bank_property_detail;

// Main004EABF0..004EAC07. Allocation failure still publishes ownership of a null parent.
void __fastcall activate_model_sound_bank_004eabf0(SoundBankResource* resource, void*) {
    const std::uintptr_t volatile self = address(resource);
    auto* parent = create_model_bank_parent_004f01d0(resource);
    word(self + 20u) = address(parent);
    byte(self + 0x7C0u) = 1;
}

// Main004EAC10..004EAC2F. The original parent argument word becomes the child pointer.
void __fastcall attach_model_sound_bank_004eac10(SoundBankResource* resource, void*, SoundBankParent*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    const auto self = address(resource);
    const auto parent = incoming[0];
    word(self + 20u) = parent;
    byte(self + 0x7C0u) = 0;
    if (parent == 0) return;
    incoming[0] = self;
    append_model_bank_parent_child_004f0250(reinterpret_cast<SoundBankParent*>(parent), nullptr,
        reinterpret_cast<SoundBankResource*>(incoming[0]));
}

// Main004EAA60..004EAB19. Search captures count; attachment rereads the actual count home.
bool __cdecl select_model_sound_banks_004eaa60(SoundBankResource**, std::int32_t, std::int32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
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
    activate_model_sound_bank_004eabf0(reinterpret_cast<SoundBankResource*>(primary), nullptr);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(incoming[1]) <= 0) return true;
    do {
        if (index != static_cast<std::uint32_t>(selected)) {
            const auto child = word(list + index * 4u);
            if (child != 0) {
                const auto parent = word(primary + 20u);
                attach_model_sound_bank_004eac10(reinterpret_cast<SoundBankResource*>(child), nullptr,
                    reinterpret_cast<SoundBankParent*>(parent));
            }
        }
        const auto current_count = static_cast<std::int32_t>(incoming[1]);
        ++index;
        if (static_cast<std::int32_t>(index) >= current_count) break;
    } while (true);
    return true;
}

// Main004EAC30..004EAE8F. Keep actual argument sampling around the ordered property stores.
void __fastcall update_model_sound_bank_004eac30(SoundBankResource* resource, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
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
    select_sound_bank_buckets_004eb1a0(reinterpret_cast<SoundBankResource*>(self), nullptr);
    if (byte(self + 0x7C0u) == 0) return;
    const std::uintptr_t volatile parent = word(self + 20u);
    if (parent == 0) return;
    const auto bank = word(self + 40u);
    const auto zero = address(&nr::physics::track_zero_006ea454);
    const bool positive_first = greater(compare_float(bank + 0x1824u, zero));
    const bool positive_second = greater(compare_float(bank + 0x1828u, zero));
    if (!positive_first && !positive_second) {
        if (greater(compare_double(self + 28u, address(sound_bank_mix_threshold_006ef6d8)))) {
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
        if (word(self + 0x7B4u) != 0 && greater(compare_delta(self + 36u, address(core::track_child_update_power_scale_006ed740))))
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
    if (less(compare_delta(self + 36u, address(&exponential_curve_negative_one_006ea4a8))))
        dispatch_parent(parent, 0);
    else dispatch_parent(parent, 2);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
