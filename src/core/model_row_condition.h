#pragma once
#include <cstdint>

namespace nr2003::core {
struct ModelRowCondition {
    void __thiscall update_damage_0054e9f0(std::uint32_t, std::uint32_t);
    void __thiscall update_force_0054f260(std::uint32_t, std::uint32_t);
};
struct ModelDamageState {
    // FLOAT arguments retain their native DWORD stack packets.
    void __thiscall set_indexed_value_0054b6c0(std::uint32_t, std::uint32_t);
    void __thiscall set_value_0054b800(std::uint32_t);
    void __thiscall set_value_0054b840(std::uint32_t);
    void __thiscall set_value_0054b880(std::uint32_t);
    void __thiscall set_value_0054b8c0(std::uint32_t);
    void __thiscall set_value_0054b900(std::uint32_t);
    void __thiscall set_indexed_value_0054b9f0(std::uint32_t, std::uint32_t);
    void __thiscall set_surface_state_0054b970(std::uint32_t, std::uint32_t);
};
float __cdecl model_row_heat_00510090();
// Numeric scalars have read-only backing. Other allocation extents remain unresolved.
extern std::uint8_t model_row_view_006ea48c[];
extern std::uint8_t model_row_view_006ea680[];
extern std::uint8_t model_row_view_006ed67c[];
extern std::uint8_t model_row_view_006ef740[];
extern std::uint8_t model_row_view_006f4a50[];
extern std::uint8_t model_row_view_006f588c[];
extern std::uint8_t model_row_view_006f5894[];
extern std::uint8_t model_row_view_006f58c8[];
extern std::uint8_t model_row_view_006f58cc[];
extern std::uint8_t model_row_view_006f58d0[];
extern std::uint8_t model_row_view_006f58d4[];
extern std::uint8_t model_row_view_006f58d8[];
extern std::uint8_t model_row_view_006f58dc[];
extern std::uint8_t model_row_view_006f58e4[];
extern std::uint8_t model_row_view_006f5908[];
extern std::uint8_t model_row_view_006f5910[];
extern std::uint8_t model_row_view_006f5914[];
extern std::uint8_t model_row_view_006f5918[];
extern std::uint8_t model_row_view_006f591c[];
extern std::uint8_t model_row_view_006f5920[];
extern std::uint8_t model_row_view_006f5924[];
extern std::uint8_t model_row_view_006f5928[];
extern std::uint8_t model_row_view_006f592c[];
extern std::uint8_t model_row_view_006f5930[];
extern std::uint8_t model_row_view_006f5934[];
extern std::uint8_t model_row_view_006f5938[];
extern std::uint8_t model_row_view_006f593c[];
extern std::uint8_t model_row_view_006f5940[];
extern std::uint8_t model_row_view_006f5948[];
extern std::uint8_t model_row_view_006f6508[];
extern std::uint8_t model_row_view_0074c954[];
extern std::uint8_t model_row_view_00c086ac[];
extern std::uint8_t model_row_view_00e0b830[];
}

namespace nr2003::server {
struct ModelRowCondition {
    // Raw Float32 words. The native function reuses both stack argument slots.
    void __thiscall update_force_0054ed70(std::uint32_t time, std::uint32_t magnitude);
    void __thiscall update_damage_0054e500(std::uint32_t time, std::uint32_t magnitude);
};

struct ModelDamageState {
    void __thiscall set_surface_state_0054b480(std::uint32_t index, std::uint32_t value);
};

float __cdecl tire_wear_grip_0054ea20(std::uint32_t wear);

// The Server row refresh writes this initialized .data word.
extern volatile float model_row_threshold_0074b9bc;
}
