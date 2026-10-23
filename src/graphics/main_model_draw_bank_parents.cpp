#include "main_model_draw_banks.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
namespace model_bank_detail {
static std::uintptr_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
static volatile std::uint32_t& word(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint32_t*>(p); }
}
using namespace model_bank_detail;

// Main004F04F0..004F0506. The size word is unused; the last record remains the sentinel.
SoundBankParent* __cdecl allocate_model_bank_parent_004f04f0(std::uint32_t) {
    const auto header = word(address(core::parent_record_pool_slot_00a6c260));
    const auto head = word(header);
    const auto tail = word(header + 4u);
    if (head == tail) return nullptr;
    word(header) = word(head);
    return reinterpret_cast<SoundBankParent*>(head);
}

// Main004F01D0..004F01ED. Read the actual owner word after allocation has changed the pool.
SoundBankParent* __cdecl create_model_bank_parent_004f01d0(SoundBankResource*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    auto* allocated = allocate_model_bank_parent_004f04f0(0x30);
    if (allocated == nullptr) return nullptr;
    return initialize_model_bank_parent_004f01f0(allocated, nullptr, reinterpret_cast<SoundBankResource*>(incoming[0]));
}

// Main004F01F0..004F021D. Children remain untouched until appended.
SoundBankParent* __fastcall initialize_model_bank_parent_004f01f0(SoundBankParent* parent, void*, SoundBankResource* owner) {
    const auto self = address(parent);
    word(self + 4u) = address(owner);
    word(self + 24u) = 0;
    word(self + 28u) = 3;
    word(self + 32u) = 0;
    word(self + 36u) = 0;
    word(self + 40u) = 0;
    word(self + 44u) = 0xC08F4000u;
    word(self) = address(model_bank_parent_table_006f3a28);
    return parent;
}

// Main004F0220..004F0241. Capture count before table installation and read each current child.
void __fastcall destroy_model_bank_parent_004f0220(SoundBankParent* parent, void*) {
    const auto self = address(parent);
    volatile std::uint32_t remaining = word(self + 24u);
    word(self) = address(model_bank_parent_table_006f3a28);
    if (static_cast<std::int32_t>(remaining) <= 0) return;
    auto cursor = self + 8u;
    do {
        const auto child = word(cursor);
        cursor += 4u;
        --remaining;
        word(child + 20u) = 0;
    } while (remaining != 0);
}

// Main004F0250..004F0269. Negative indices retain native modular address arithmetic.
void __fastcall append_model_bank_parent_child_004f0250(SoundBankParent* parent, void*, SoundBankResource* child) {
    const auto self = address(parent);
    const auto index = word(self + 24u);
    if (static_cast<std::int32_t>(index) >= 4) return;
    word(self + 8u + index * 4u) = address(child);
    word(self + 24u) = word(self + 24u) + 1u;
}

// Main004F0530..004F054F. Destruction precedes the actual public low-byte flag read.
SoundBankParent* __fastcall delete_model_bank_parent_004f0530(SoundBankParent* parent, void*, std::uint32_t) {
    const std::uintptr_t volatile captured = address(parent);
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    destroy_model_bank_parent_004f0220(parent, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) != 0)
        core::return_parent_record_004f0510(captured, 0x30);
    return reinterpret_cast<SoundBankParent*>(captured);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
