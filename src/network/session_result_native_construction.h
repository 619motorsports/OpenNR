#pragma once
#include <cstdint>
class Archive;
namespace nr2003::network {
struct SessionResultSnapshot {
    void* __thiscall construct_005bf660();
    void* __thiscall capture_005bf760();
    std::uint32_t __thiscall transfer_005bfca0(Archive*);
    const char* __thiscall class_name_005c1490();
    void* __thiscall delete_005c14a0(std::uint32_t);
};
struct SessionResultSnapshotMethods {
    decltype(&SessionResultSnapshot::transfer_005bfca0) transfer;
    decltype(&SessionResultSnapshot::class_name_005c1490) class_name;
    decltype(&SessionResultSnapshot::delete_005c14a0) delete_object;
};
extern const SessionResultSnapshotMethods snapshot_table_006f7690;

struct SessionInterfaceCopy {
    void* __thiscall simulation_005c14c0(const void*);
    void* __thiscall race_005c16d0(const void*);
    void* __thiscall named_005c19c0(const void*);
    void* __thiscall model_005c1aa0(const void*);
    void* __thiscall session_005c1bc0(const void*);
    void* __thiscall pair_005c1f00(const void*);
};
struct SessionResultBaseMethods;
extern const SessionResultBaseMethods session_result_base_table_006ecc20;

// The native clock returns its extended value in ST(0).
using ValueClockEntry = void (__cdecl*)();
extern ValueClockEntry const value_table_006eccf0[1];

// These unrelated native tables retain genuine unresolved storage views.
extern const std::uintptr_t session_interface_table_006f7780[];
extern const std::uintptr_t simulation_base_table_006f7750[];
extern const std::uintptr_t simulation_table_006f7710[];
extern const std::uintptr_t race_base_table_006f76e0[];
extern const std::uintptr_t race_table_006f76a0[];
extern const std::uintptr_t named_table_006ecd38[];
void initialize_named_result_rows(void* storage);
}
