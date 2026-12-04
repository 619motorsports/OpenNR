#include "record_entry_operations.h"
#include "core/crt_memory.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void* __fastcall move_record_00540f00(
    RecordEntryView* record, void*, std::uint8_t* output) {
    const auto saved_output = *static_cast<std::uint8_t* const volatile*>(&output);
    const auto size = record->size;
    const auto source = record->destination;
    auto* result = core::crt_move_006c5390(saved_output, source, size);
    record->destination = saved_output;
    return result;
}
}
