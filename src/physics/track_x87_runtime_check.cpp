#include "track_initialization.h"
#include "core/crt_x87_error.h"
#include "network/crt_thread.h"

#include <cassert>

namespace nr::physics {

void check_track_x87_runtime() {
    auto* const error_slot = nr2003::core::thread_errno_006d0586();
    const auto saved_errno = *error_slot;
    const auto saved_selector = nr2003::core::crt_x87_matherr_selector_00760470;
    assert(nr2003::core::crt_x87_fast_mode_00f9f1cc == 0);

    alignas(4) std::uint32_t saved_state[27]{};
    static_assert(sizeof(saved_state) == 108);
    const std::uint16_t fixture_control = 0x027F;
    const std::uint64_t four_bits = 0x4010000000000000ULL;
    const std::uint64_t zero_bits = 0;
    const std::uint64_t negative_one_bits = 0xBFF0000000000000ULL;
    std::uint64_t result_bits{};
    __asm {
        FNSAVE saved_state
        FLDCW fixture_control
        FLD1
        FLD qword ptr four_bits
        CALL track_x87_006c6ea0
        FSTP qword ptr result_bits
    }
    assert(result_bits == 0x4000000000000000ULL);
    __asm {
        FLD qword ptr zero_bits
        CALL track_x87_006c6df0
        FSTP qword ptr result_bits
    }
    assert(result_bits == 0x3FF0000000000000ULL);
    __asm {
        FLD qword ptr zero_bits
        CALL track_x87_006c6d40
        FSTP qword ptr result_bits
    }
    assert(result_bits == 0);
    assert(*error_slot == saved_errno);

    // CW027F masks invalid. The original masked handler skips RaiseException.
    __asm {
        FLD qword ptr negative_one_bits
        CALL track_x87_006c6ea0
        FSTP qword ptr result_bits
    }
    assert(result_bits == 0xFFF8000000000000ULL);
    assert(*error_slot == 33);
    assert(nr2003::core::crt_x87_matherr_selector_00760470 == saved_selector);

    std::uint16_t control_after{};
    std::uint16_t status_after{};
    std::uint32_t live_bits{};
    __asm {
        FNSTCW control_after
        FNSTSW status_after
        FSTP dword ptr live_bits
        FRSTOR saved_state
    }
    *error_slot = saved_errno;
    assert(control_after == fixture_control);
    assert((status_after & 1U) != 0);
    assert(live_bits == 0x3F800000U);
}

}

