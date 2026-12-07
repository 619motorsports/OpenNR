#include "../platform/ptr32.h"
#include "recording_session_results.h"
#include "recording_playback_reset.h"
#include "core/session_result_gate.h"
#include "physics/model_wear.h"
namespace nr2003::network {
// Main 00539D60..00539D8E reloads the table after the mode query.
__declspec(noinline) void __thiscall SessionResults::enter_finalize_00539d60() {
    using Word = std::uint32_t;
    const Word object = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(object + 0x127Du) != 0) return;
    const Word table = *reinterpret_cast<const volatile Word*>(object);
    const Word query = *reinterpret_cast<const volatile Word*>(table + 0x40u);
    const auto mode = reinterpret_cast<std::int32_t(__thiscall*)(SessionResults*)>(query)(this);
    if (mode < 6) {
        const Word current_table = *reinterpret_cast<const volatile Word*>(object);
        const Word grid_query = *reinterpret_cast<const volatile Word*>(current_table + 0x30u);
        auto* grid = reinterpret_cast<RecordedGridView*(__thiscall*)(SessionResults*)>(grid_query)(this);
        grid->clear_00543410();
    }
    finalize_00539ed0();
}

}
