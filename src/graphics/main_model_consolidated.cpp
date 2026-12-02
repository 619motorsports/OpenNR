#include "main_model_render_preparation.h"
#include "main_model_draw_banks.h"
#include "menus/sound_resource_startup.h"

// === src/graphics/main_model_render_preparation_helpers.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 00583A20..00583A3E. The third public word is unused.
std::uint32_t __cdecl emit_model_render_sparks_00583a20(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return emit_model_render_particles_005835b0(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 2);
}

// NR2003.exe 00583590..005835AE. The third public word is unused.
std::uint32_t __cdecl emit_model_render_dust_00583590(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return emit_model_render_particles_005835b0(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 1);
}
}

namespace nr2003::core {
// NR2003.exe 0056ED60..0056EDB3. The row index uses modular 32-bit address arithmetic.
std::uint32_t __thiscall TrackInitialGeometry::bank_0056ed60(std::uint32_t index) {
    const auto direction = *reinterpret_cast<volatile std::int32_t*>(model_prepare_direction_00bddde0);
    if (direction < 0) {
        if (index <= 3u) index ^= 1u;
    } else if (direction == 0 && (index == 0 || index == 2)) {
        ++index;
    }
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x4Cu + index * 4u);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/graphics/main_model_draw_bank_parents.cpp ===
namespace nr2003 {
namespace {
using menus::SoundBankParent;
using menus::SoundBankResource;
using Word = std::uint32_t;

std::uintptr_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
volatile Word& word(std::uintptr_t p) { return *reinterpret_cast<volatile Word*>(p); }

SoundBankParent* take_parent_record(const void* slot) {
    const auto header = word(address(slot));
    const auto head = word(header);
    if (head == word(header + 4)) return nullptr;
    word(header) = word(head);
    return reinterpret_cast<SoundBankParent*>(head);
}

SoundBankParent* initialize_parent(SoundBankParent* parent, SoundBankResource* owner, const void* table) {
    const auto self = address(parent);
    word(self + 4) = address(owner);
    word(self + 24) = 0;
    word(self + 28) = 3;
    word(self + 32) = 0;
    word(self + 36) = 0;
    word(self + 40) = 0;
    word(self + 44) = 0xc08f4000u;
    word(self) = address(table);
    return parent;
}

void destroy_parent(SoundBankParent* parent, const void* table) {
    const auto self = address(parent);
    const auto count = static_cast<std::int32_t>(word(self + 24));
    word(self) = address(table);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto child = word(self + 8 + static_cast<Word>(i) * 4);
        word(child + 20) = 0;
    }
}

// The child store can overlap the live count word on an invalid index.
void append_child(SoundBankParent* parent, SoundBankResource* child) {
    const auto self = address(parent);
    const auto index = word(self + 24);
    if (static_cast<std::int32_t>(index) >= 4) return;
    word(self + 8 + index * 4) = address(child);
    word(self + 24) = word(self + 24) + 1;
}
}

namespace menus {
// Main 004F04F0, 004F01D0, 004F01F0, 004F0220, 004F0250, 004F0530.
__declspec(noinline) SoundBankParent* __cdecl allocate_model_bank_parent_004f04f0(Word) {
    return take_parent_record(core::parent_record_pool_slot_00a6c260);
}

SoundBankParent* __cdecl create_model_bank_parent_004f01d0(SoundBankResource* owner) {
    auto* const parent = allocate_model_bank_parent_004f04f0(0x30);
    return parent ? initialize_model_bank_parent_004f01f0(parent, nullptr,
        static_cast<SoundBankResource* volatile&>(owner)) : nullptr;
}

SoundBankParent* __fastcall initialize_model_bank_parent_004f01f0(SoundBankParent* parent, void*, SoundBankResource* owner) {
    return initialize_parent(parent, owner, model_bank_parent_table_006f3a28);
}

__declspec(noinline) void __fastcall destroy_model_bank_parent_004f0220(SoundBankParent* parent, void*) {
    destroy_parent(parent, model_bank_parent_table_006f3a28);
}

void __fastcall append_model_bank_parent_child_004f0250(SoundBankParent* parent, void*, SoundBankResource* child) {
    append_child(parent, child);
}

SoundBankParent* __fastcall delete_model_bank_parent_004f0530(SoundBankParent* parent, void*, Word flags) {
    destroy_model_bank_parent_004f0220(parent, nullptr);
    if (static_cast<volatile Word&>(flags) & 1)
        core::return_parent_record_004f0510(address(parent), 0x30);
    return parent;
}
}

namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void* const model_bank_parent_table_006f2a28[1];

namespace {
auto* const parent_pool_slot = server_zero_state_00760000 + (0x00a6b2d0 - 0x00760000);
}

// Server 004F0000 and 004F0020 keep one free record as the sentinel.
__declspec(noinline) SoundBankParent* __cdecl allocate_model_bank_parent_004f0000(Word) {
    return take_parent_record(parent_pool_slot);
}

void __cdecl return_parent_record_004f0020(std::uintptr_t record, Word) {
    const auto header = word(address(parent_pool_slot));
    const auto tail = word(header + 4);
    word(header + 4) = record;
    word(tail) = record;
}

// Server 004EFD00, 004EFCE0, 004EFD30, 004EFD60, 004F0040.
SoundBankParent* __fastcall initialize_model_bank_parent_004efd00(SoundBankParent* parent, void*, SoundBankResource* owner) {
    return initialize_parent(parent, owner, model_bank_parent_table_006f2a28);
}

SoundBankParent* __cdecl create_model_bank_parent_004efce0(SoundBankResource* owner) {
    auto* const parent = allocate_model_bank_parent_004f0000(0x30);
    return parent ? initialize_model_bank_parent_004efd00(parent, nullptr,
        static_cast<SoundBankResource* volatile&>(owner)) : nullptr;
}

__declspec(noinline) void __fastcall destroy_model_bank_parent_004efd30(SoundBankParent* parent, void*) {
    destroy_parent(parent, model_bank_parent_table_006f2a28);
}

void __fastcall append_model_bank_parent_child_004efd60(SoundBankParent* parent, void*, SoundBankResource* child) {
    append_child(parent, child);
}

SoundBankParent* __fastcall delete_model_bank_parent_004f0040(SoundBankParent* parent, void*, Word flags) {
    destroy_model_bank_parent_004efd30(parent, nullptr);
    if (static_cast<volatile Word&>(flags) & 1)
        return_parent_record_004f0020(address(parent), 0x30);
    return parent;
}

void* const model_bank_parent_table_006f2a28[]{
    reinterpret_cast<void*>(delete_model_bank_parent_004f0040),
};
}
}

// === src/graphics/main_model_draw_bank_data.cpp ===
namespace nr2003::menus {
ModelSoundSettings model_sound_settings_0074e90c;

// The next physical word is the separately owned -1.0F at006F3A2C.
void* const model_bank_parent_table_006f3a28[1] = {
    reinterpret_cast<void*>(delete_model_bank_parent_004f0530)
};
}
