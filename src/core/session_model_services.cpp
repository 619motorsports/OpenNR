#include "session_model_lifecycle.h"

namespace nr2003::core {
// Main 00584DE0..00584DF9.
void __cdecl release_session_model_record_00584de0(SessionModelRecord* record) {
    void* const resource = record->resource;
    if (resource != nullptr) {
        auto* table = *reinterpret_cast<void** volatile*>(resource);
        auto target = reinterpret_cast<void* volatile*>(table)[1];
        reinterpret_cast<void (__thiscall*)(void*)>(target)(resource);
        record->resource = nullptr;
    }
}

// Main 005867A0..005867A5.
std::uint32_t __cdecl begin_session_model_service_005867a0() {
    return 1;
}

// Main 005867B0.
void __cdecl end_session_model_service_005867b0() {}
}
