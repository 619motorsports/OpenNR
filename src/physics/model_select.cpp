#include "pit_lane_query.h"
#include "model_wear.h"

namespace nr::physics {

void* selected_model_00760b38{};
std::uint32_t default_model_enabled_00b8e59a{};
std::uint8_t default_model_ready_00b8f15c{};
std::uint32_t default_model_word_00b70db0{};

// NR2003.exe 0x00500800 through 0x0050081A.
std::int32_t __cdecl default_model_ready_00500800() {
    return default_model_ready_00b8f15c != 0 && default_model_word_00b70db0 != 0 ? 1 : 0;
}

// NR2003.exe 0x00502460 through 0x0050247A.
std::int32_t __cdecl check_default_model_00502460() {
    return default_model_ready_00500800() != 0 && default_model_enabled_00b8e59a != 0 ? 1 : 0;
}

// NR2003.exe 0x00401850. The final call is the original tail target.
void __cdecl select_active_model_00401850() {
    void* cursor = nullptr;
    while (next_enabled_model_004f5f70(&cursor)) {
        if (static_cast<std::uint8_t*>(cursor)[0x59B] != 0) {
            selected_model_00760b38 = cursor;
            break;
        }
    }
    if (selected_model_00760b38 == nullptr) {
        check_default_model_00502460();
    }
    initialize_pit_lane_indices_004fff30();
}

}
