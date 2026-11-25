#include "main_model_draw_dependencies.h"
#include "network/record_controller_finish.h"
#include "core/task_clock_math.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __cdecl begin_controller_event_00501380(std::uint16_t);
void* __cdecl reserve_controller_event_00501530(std::int32_t);
void __cdecl commit_controller_event_00501550();
namespace {
constexpr auto begin_event = begin_controller_event_00501380;
constexpr auto reserve_event = reserve_controller_event_00501530;
constexpr auto commit_event = commit_controller_event_00501550;
}
#define RECORD_DRAW_SAMPLES record_model_draw_samples_005ac880
#else
namespace nr2003::graphics {
namespace {
constexpr auto begin_event = network::begin_controller_event_00501870;
constexpr auto reserve_event = network::reserve_controller_event_00501a20;
constexpr auto commit_event = network::commit_controller_event_00501a40;
}
#define RECORD_DRAW_SAMPLES record_model_draw_samples_005acd70
#endif

namespace {
const float sample_scale = 255.0f; // Main 006EE4D0 / Server 006ED4D0.
}

// Main 005ACD70 / Server 005AC880 reserve an event before reading the model.
__declspec(noinline) void __cdecl RECORD_DRAW_SAMPLES(void*) {
    begin_event(8);
    auto* const output = static_cast<volatile std::uint8_t*>(reserve_event(4));
    if (output) {
        const auto* const home = static_cast<const void* const volatile*>(_AddressOfReturnAddress()) + 1;
        const auto* const source = static_cast<const volatile std::uint8_t*>(*home);
        output[0] = source[0x5b2];
        const auto* sample = source + 0x119a;
        for (unsigned i = 1; i != 4; ++i, sample += 4) {
            std::uint32_t converted;
            __asm {
                mov eax, sample
                fld dword ptr [eax]
                fmul dword ptr [sample_scale]
                call nr2003::core::ftol_006c5018
                mov converted, eax
            }
            output[i] = static_cast<std::uint8_t>(converted);
        }
    }
    commit_event();
}
}
