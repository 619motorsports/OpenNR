#include "crt_process_startup.h"

namespace nr2003::core {

std::uint32_t crt_os_build_00f9f200{};
std::uint32_t crt_os_version_00f9f204{};
std::uint32_t crt_os_major_00f9f208{};
std::uint32_t crt_os_minor_00f9f20c{};
char* crt_command_line_00fafcb4{};
char* crt_environment_block_00f9f1f0{};
std::int32_t crt_multibyte_initialized_00fafca8{};
ExitFunction crt_optional_initializer_0075cb98 = crt_initialize_math_006c4e62;
const CrtSehScope crt_process_scope_006ffa78[1] = {
    {-1, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(crt_process_entry_006c6600) + 0xE9),
         reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(crt_process_entry_006c6600) + 0xFD)}
};

}
