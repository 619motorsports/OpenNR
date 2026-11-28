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

#pragma pack(push, 1)
struct MainNamedResultRow {
    struct DoubleWords { std::uint32_t low, high; };
    struct Clock { ValueClockEntry const* table; DoubleWords value; };

    const std::uintptr_t* table;
    DoubleWords tick_interval, next_tick;
    DoubleWords send_interval, next_send;
    std::uint32_t result_id;
    std::uint32_t stage;
    std::uint16_t revision;
    float first_position, last_position;
    Clock clocks[4];
    DoubleWords model_deadline[48];
    std::uint8_t has_stage_candidates;
    std::uint16_t sent_revision[48];

    void __thiscall empty_0041b3e0();
    void __thiscall empty_0041b3f0();
    void __thiscall empty_index_0041b3a0(std::uint32_t);
    void __thiscall empty_index_0041b3d0(std::uint32_t);
    void __thiscall reset_timing_0053c5c0();
    void __thiscall reset_model_0053c620(std::uint32_t model);
    void __thiscall reset_model_slot_0053c640(std::uint32_t model);
    void __thiscall reset_model_slot_0053c650(std::uint32_t model);
    void __thiscall reset_0053c660();
    void __thiscall empty_0053c6c0();
    void __thiscall count_model_0053c6d0(std::uint32_t model);
    void __thiscall tick_0053c710();
    void __thiscall send_0053cde0();
    void __thiscall update_0053c770();
};
#pragma pack(pop)

// Method tables used by the snapshot constructor.
extern const std::uintptr_t session_interface_table_006f7780[];
extern const std::uintptr_t simulation_base_table_006f7750[];
extern const std::uintptr_t simulation_table_006f7710[];
extern const std::uintptr_t race_base_table_006f76e0[];
extern const std::uintptr_t race_table_006f76a0[];
extern const std::uintptr_t named_table_006ecd38[];
void initialize_named_result_rows(void* storage);
}
