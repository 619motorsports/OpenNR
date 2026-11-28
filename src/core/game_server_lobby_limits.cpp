#include "game_server_lobby.h"
#include "game_server_configuration.h"
#include "game_server_session_control.h"

namespace nr2003::core {

alignas(4) std::uint8_t server_session_switch_limit_0074ee88[4]{4};
alignas(4) std::uint8_t server_duration_limit_0074ee90[4]{40};
alignas(4) std::uint8_t server_slot_limit_0074ee94[4]{50};
alignas(4) std::uint8_t server_selection_upper_0074ee98[4]{10};
alignas(4) std::uint8_t server_selection_threshold_0074ee9c[4]{1};
std::uint8_t server_ready_blocked_0074eea0[1]{1};

// NR2003.exe 0056E1D0..0056E1F6. Evidence ev_9af01997c0805f6fb7b7fcdd5abf00d08d08295b84c88b72d940d38cdee92eea.
// Negative values clamp to zero. NaNs pass through.
float __cdecl server_selection_value_0056e1d0() {
    volatile float& value=*reinterpret_cast<volatile float*>(server_selection_value_00c5f41c);
    const auto& zero=nr::physics::track_zero_006ea454;
    if (value<zero) {
        value=zero;
        return zero;
    }
    return value;
}

// Main 0056E200..0056E225, 38 bytes. A disabled bound replaces only AL with FF.
std::uint32_t __cdecl server_selection_lower_0056e200() {
    auto& lower=*reinterpret_cast<volatile std::int32_t*>(server_selection_lower_00c5f420);
    const auto value=lower;
    if (value<0 || *reinterpret_cast<volatile std::int32_t*>(server_selection_upper_0074ee98)<0)
        return static_cast<std::uint32_t>(value)|0xffu;
    if (value<=10) return static_cast<std::uint32_t>(value);
    lower=10;return 10;
}

// Main 0056E230..0056E255, 38 bytes. The upper bound is sampled before the lower bound.
std::uint32_t __cdecl server_selection_upper_0056e230() {
    auto& upper=*reinterpret_cast<volatile std::int32_t*>(server_selection_upper_0074ee98);
    const auto value=upper;
    if (value<0 || *reinterpret_cast<volatile std::int32_t*>(server_selection_lower_00c5f420)<0)
        return static_cast<std::uint32_t>(value)|0xffu;
    if (value<=10) return static_cast<std::uint32_t>(value);
    upper=10;return 10;
}

// Main 0056E260..0056E28F, 48 bytes. A nonpositive value clears only AL and leaves storage unchanged.
std::uint32_t __cdecl server_selection_threshold_0056e260() {
    auto& threshold=*reinterpret_cast<volatile std::int32_t*>(server_selection_threshold_0074ee9c);
    const auto value=threshold;
    if (value<=0) return static_cast<std::uint32_t>(value)&0xffffff00u;
    if (value<=255) return static_cast<std::uint32_t>(value);
    threshold=255;return 255;
}

// Main 0056E290..0056E295 reads one byte; the caller consumes only AL.
std::uint8_t __cdecl server_ready_blocked_0056e290() {
    return *reinterpret_cast<volatile std::uint8_t*>(server_ready_blocked_0074eea0);
}

// Main 004F8DC0..004F8DFC, 61 bytes. Repeat both bound queries for every output pair.
void __cdecl refresh_server_selection_limits_004f8dc0() {
    *reinterpret_cast<volatile std::uint8_t*>(game_server_session_00bebd38+0xc1)=0;
    *reinterpret_cast<volatile float*>(game_server_session_00bebd38+0x101)=server_selection_value_0056e1d0();
    for (std::uint32_t index=0;index<4;++index) {
        *reinterpret_cast<volatile std::uint8_t*>(game_server_session_00bebd38+0x105+index)=static_cast<std::uint8_t>(server_selection_lower_0056e200());
        *reinterpret_cast<volatile std::uint8_t*>(game_server_session_00bebd38+0x109+index)=static_cast<std::uint8_t>(server_selection_upper_0056e230());
    }
    *reinterpret_cast<volatile std::uint8_t*>(game_server_session_00bebd38+0x10d)=static_cast<std::uint8_t>(server_selection_threshold_0056e260());
}
}
