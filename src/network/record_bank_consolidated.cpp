#include "../platform/msvc_alias.h"
#include "record_bank_trim_callers.h"
#include "record_bank_priority_four.h"
#include "record_bank_queries.h"
#include "record_validation.h"
#include "record_bank_validation.h"
#include "record_bank_insertion.h"
#include "record_entry_operations.h"
#include "record_bank_startup.h"
#include "record_bank.h"
#include "record_controller.h"
#include "record_controller_finish.h"
#include "record_controller_phase.h"
#include "core/game_background.h"
#include "core/interface_startup.h"
#include "core/crt_startup.h"
#include "menus/session_result_base_empty.h"
#include "menus/session_result_empty_slot.h"
#include <cstddef>

// === src/network/record_bank_trim_bridge.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void __fastcall trim_outer_record_bank_00540bc0(
    std::uint8_t* outer, void* register_edx, std::int32_t priority) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx, priority);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_trim_dispatch.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void __fastcall clear_record_bank_priority_one_00540740(
    std::uint8_t* outer, void* register_edx) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx, 1);
    *reinterpret_cast<volatile std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x43eu) = 0;
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_priority_four.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void __fastcall trim_record_bank_priority_four_00540870(
    std::uint8_t* outer, void* register_edx) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx, 4);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_trim.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
// Main 00540E30..00540E68 and Server 00540940..00540978 are byte-identical.
// Keep the first count check, the per-iteration reload, and free space before count.
void __fastcall trim_record_bank_00540e30(
    RecordBankView* bank, void*, std::int32_t priority) {
    if (bank->count <= 0) return;
    const auto threshold = *reinterpret_cast<volatile std::int32_t*>(&priority);
    for (;;) {
        const auto count = bank->count;
        const auto address = reinterpret_cast<std::uintptr_t>(bank)
            + static_cast<std::uint32_t>(count) * sizeof(RecordEntryView) - 0x10u;
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        if (entry->priority < threshold) return;
        const auto size = entry->size;
        const auto free_bytes = bank->free_bytes;
        const auto next = static_cast<std::uint32_t>(count) - 1u;
        bank->free_bytes = free_bytes + size;
        bank->count = static_cast<std::int32_t>(next);
        if (static_cast<std::int32_t>(next) <= 0) return;
    }
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_query_validate.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
bool __fastcall query_outer_record_bank_00540ba0(
    std::uint8_t* outer, void* register_edx,
    std::uint32_t comparison_word, std::uint32_t unused_word) {
    return query_record_bank_00540da0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u),
        register_edx, comparison_word, unused_word);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_query_exists.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
bool __fastcall query_outer_record_bank_00540bb0(
    std::uint8_t* outer, void* register_edx,
    std::uint32_t comparison_word, std::uint32_t unused_word) {
    return query_record_bank_00540df0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u),
        register_edx, comparison_word, unused_word);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_query_methods.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
bool __fastcall query_record_bank_00540da0(
    RecordBankView* bank, void*, std::uint32_t comparison_word, std::uint32_t) {
    const auto count = bank->count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* record = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = record->nonce;
        const auto encoded_source = record->encoded_source;
        if ((encoded_source ^ nonce) == comparison_word) {
            return validate_record_00540f30(record,
                reinterpret_cast<void*>(address + 8u));
        }
    }
    return false;
}

bool __fastcall query_record_bank_00540df0(
    RecordBankView* bank, void*, std::uint32_t comparison_word, std::uint32_t) {
    const auto count = bank->count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* record = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = record->nonce;
        const auto encoded_source = record->encoded_source;
        if ((encoded_source ^ nonce) == comparison_word) return true;
    }
    return false;
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_validation.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr2003::network {
bool __fastcall validate_record_bank_00540d20(
    RecordBankView* bank, void*, std::int32_t byte_limit,
    const std::uint8_t* volatile* failure) {
    auto count = bank->count;
    const auto previous = static_cast<std::int32_t>(bank->field_04);
    if (previous >= count) bank->field_04 = 0;
    auto current = bank->field_04;
    const auto start = current;
    std::uint32_t consumed = 0;
    while (static_cast<std::int32_t>(current) < count) {
        const auto limit = *reinterpret_cast<volatile std::int32_t*>(&byte_limit);
        if (static_cast<std::int32_t>(consumed) >= limit) break;
        if (consumed != 0 && current == start) break;
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + current * sizeof(RecordEntryView);
        if (!validate_record_00540f30(reinterpret_cast<RecordEntryView*>(address), nullptr)) {
            // Main 00540D8E stores the address of the failure buffer.
            *failure = core::main_zero_state_00761000 + (0x00be0e68 - 0x00761000);
            return false;
        }
        const auto index = bank->field_04;
        const auto size_address = reinterpret_cast<std::uintptr_t>(bank) + 0xcu
            + index * sizeof(RecordEntryView);
        const auto size = *reinterpret_cast<const volatile std::uint32_t*>(size_address);
        count = bank->count;
        consumed += size;
        const auto next = index + 1u;
        bank->field_04 = next;
        if (static_cast<std::int32_t>(next) >= count) bank->field_04 = 0;
        current = bank->field_04;
    }
    return true;
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/record_bank_insertion.cpp ===
namespace nr2003::network {
#pragma pack(push, 1)
struct RecordBankCopyWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RecordBankCopyWord) == 4), "");
static_assert(alignof(RecordBankCopyWord) == 1);

void __fastcall insert_record_bank_00540bd0(
    RecordBankView* bank, void*, std::int32_t priority, const std::uint8_t* source,
    std::uint32_t bytes, std::uint32_t overwrite) {
    const auto count = bank->count;
    std::int32_t match = -1;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = entry->nonce;
        const auto encoded = entry->encoded_source;
        const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
        if ((encoded ^ nonce) == reinterpret_cast<std::uintptr_t>(current_source)) {
            match = index;
            break;
        }
    }
    std::uint32_t active_bytes;
    if (match >= 0 && *reinterpret_cast<volatile std::uint8_t*>(&overwrite) != 0) {
        active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
    } else {
        if (count >= 0x100) return;
        active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
        const auto free_bytes = bank->free_bytes;
        if (static_cast<std::int32_t>(free_bytes) < static_cast<std::int32_t>(active_bytes)) return;
    }
    if (match >= 0) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(match) * sizeof(RecordEntryView);
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
        auto* output = entry->destination;
        const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
        write_record_00540e70(entry, nullptr, current_priority, current_source, output, active_bytes);
        return;
    }
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    auto position = last;
    while (position >= 0) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
        const auto entry_priority = reinterpret_cast<RecordEntryView*>(address)->priority;
        const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
        if (entry_priority <= current_priority) break;
        --position;
    }
    if (position < last) {
        *static_cast<volatile std::uint32_t*>(&overwrite) =
            static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(position);
        auto target = reinterpret_cast<std::uintptr_t>(bank) + 0x20u
            + static_cast<std::uint32_t>(last) * sizeof(RecordEntryView);
        std::uint32_t remaining;
        do {
            const auto old_output = reinterpret_cast<RecordEntryView*>(target - 0x18u)->destination;
            auto input = target - 0x18u;
            auto output = target;
            for (unsigned word = 0; word != 6; ++word) {
                const auto value = reinterpret_cast<const RecordBankCopyWord*>(input)->value;
                reinterpret_cast<RecordBankCopyWord*>(output)->value = value;
                input += 4u;
                output += 4u;
            }
            active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
            move_record_00540f00(reinterpret_cast<RecordEntryView*>(target), nullptr,
                reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(old_output) + active_bytes));
            remaining = *static_cast<volatile std::uint32_t*>(&overwrite) - 1u;
            target -= 0x18u;
            *static_cast<volatile std::uint32_t*>(&overwrite) = remaining;
        } while (remaining != 0);
    }
    std::uintptr_t output;
    if (position < 0) {
        output = reinterpret_cast<std::uintptr_t>(bank) + 0x1808u;
    } else {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
        auto* previous = reinterpret_cast<RecordEntryView*>(address);
        const auto previous_size = previous->size;
        output = reinterpret_cast<std::uintptr_t>(previous->destination) + previous_size;
    }
    const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
    const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
    const auto address = reinterpret_cast<std::uintptr_t>(bank) + 0x20u
        + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
    write_record_00540e70(reinterpret_cast<RecordEntryView*>(address), nullptr,
        current_priority, current_source, reinterpret_cast<std::uint8_t*>(output), active_bytes);
    const auto free_bytes = bank->free_bytes;
    const auto final_count = bank->count;
    bank->free_bytes = free_bytes - active_bytes;
    bank->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(final_count) + 1u);
}

void __fastcall insert_outer_record_bank_00540b80(
    std::uint8_t* outer, void* register_edx, std::int32_t priority,
    const std::uint8_t* source, std::uint32_t bytes, std::uint32_t overwrite) {
    const auto saved_overwrite = *static_cast<volatile std::uint32_t*>(&overwrite);
    *static_cast<volatile std::uint32_t*>(&overwrite) = saved_overwrite;
    insert_record_bank_00540bd0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx,
        priority, source, bytes, overwrite);
}

// Server 005406E0 matches 00540BD0 after relocating branches and the entry helpers.
void __fastcall insert_record_bank_005406e0(
    RecordBankView* bank, void* register_edx, std::int32_t priority, const std::uint8_t* source,
    std::uint32_t bytes, std::uint32_t overwrite) {
    insert_record_bank_00540bd0(bank, register_edx, priority, source, bytes, overwrite);
}

// Server 00540690 advances ECX to the packed bank at outer + 0x9f1.
void __fastcall insert_outer_record_bank_00540690(
    std::uint8_t* outer, void* register_edx, std::int32_t priority,
    const std::uint8_t* source, std::uint32_t bytes, std::uint32_t overwrite) {
    const auto saved_overwrite = *static_cast<volatile std::uint32_t*>(&overwrite);
    *static_cast<volatile std::uint32_t*>(&overwrite) = saved_overwrite;
    insert_record_bank_005406e0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx,
        priority, source, bytes, overwrite);
}
}

// === src/network/record_bank_startup.cpp ===
namespace nr2003::network {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Action = void (__fastcall*)(Byte*, void*);

// Main 00540860.
void __fastcall clear_record_bank_priority_two_00540860(Byte* outer, void*) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(outer + 0x9f1), nullptr, 2);
}

// Main 005402A0.
void __fastcall set_record_controller_field_005402a0(Byte* outer, void*, Word value) {
    core::background_detail::background_field<Word>(outer, 0x224) = value;
}

struct RecordControllerMethods {
    Action queue_configuration;
    Action clear_priority_one;
    Action prepare;
    Action clear_priority_two;
    decltype(&menus::BaseResultSink::empty_0041b370) empty_index[4];
    Action update_track;
    Action update_phase;
    decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
    decltype(&set_record_controller_field_005402a0) set_field;
    Action finish_phase;
    Action request_phase_one;
    Action request_phase_two;
    Action request_phase_three;
    decltype(&request_record_controller_phase_four_005412c0) request_phase_four;
    Action clear_phase;
};
NR_ASSERT_LAYOUT_32((sizeof(RecordControllerMethods) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(RecordControllerMethods, clear_phase) == 0x44), "");

// Main 006ECE00–006ECE47. The environment table starts at 006ECE48.
constexpr RecordControllerMethods background_table_006ece00{
    queue_record_controller_configuration_005406e0,
    clear_record_bank_priority_one_00540740,
    prepare_record_controller_00540760,
    clear_record_bank_priority_two_00540860,
    {
        &menus::BaseResultSink::empty_0041b370,
        &menus::BaseResultSink::empty_0041b380,
        &menus::BaseResultSink::empty_0041b390,
        &menus::BaseResultSink::empty_0041b3a0,
    },
    update_record_controller_track_00540a80,
    update_record_controller_phase_00540890,
    &menus::DefaultResultSink::accept_0041b3d0,
    set_record_controller_field_005402a0,
    finish_record_controller_phase_00541120,
    request_record_controller_phase_one_005411d0,
    request_record_controller_phase_two_00541200,
    request_record_controller_phase_three_00541260,
    request_record_controller_phase_four_005412c0,
    clear_record_controller_phase_005411b0,
};
}

void __cdecl initialize_record_bank_00415050() {
    auto* outer = core::startup_background_0079c5b8;
    auto* bank = reinterpret_cast<RecordBankView*>(outer + 0x9f1);
    bank->free_bytes = 0x8000;
    bank->count = 0;
    bank->field_04 = 0;
    *reinterpret_cast<const RecordControllerMethods* volatile*>(outer) = &background_table_006ece00;
}

void __cdecl record_bank_exit_00415090() {}

std::int32_t __cdecl register_record_bank_exit_00415080() {
    return core::register_exit_006c4f40(record_bank_exit_00415090);
}

std::int32_t __cdecl start_record_bank_00415040() {
    initialize_record_bank_00415050();
    return register_record_bank_exit_00415080();
}
}
