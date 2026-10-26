#include "crt_process_startup.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {

// Main 006C7A92..006C7ABE. Capture the optional callback before either table.
__declspec(noinline) void __cdecl crt_run_initializers_006c7a92() {
    const auto optional = *static_cast<ExitFunction volatile*>(&crt_optional_initializer_0075cb98);
    if (optional) optional();
    crt_run_table_006c7bb6(crt_c_initializers_0071e7b4, crt_c_initializers_0071e7b4 + 6);
    auto* const end = reinterpret_cast<ExitFunction*>(
        reinterpret_cast<std::uintptr_t>(crt_cpp_initializers_0071b000) + 0x37b0u);
    crt_run_table_006c7bb6(crt_cpp_initializers_0071b000, end);
}

}
