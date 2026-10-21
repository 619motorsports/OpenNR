#include "main_image.h"
#include "core/car_resources.h"

namespace nr2003::menus {

// Main 005D3A80..005D3AC3, 68 bytes.
std::uint32_t __cdecl load_named_stp_005d3a80(const char* path, void** output) {
    auto* file = reinterpret_cast<core::PapyFile*>(output);
    auto& current_file = static_cast<core::PapyFile* volatile&>(file);
    *reinterpret_cast<void* volatile*>(output) = nullptr;
    if (core::file_open_read_005cfd0e(&file, path) != 1) return 0;
    const auto result = load_stp_005d3ad0(reinterpret_cast<PapyFile*>(current_file), output);
    core::file_close_005cfd08(current_file);
    return static_cast<std::uint32_t>(result);
}

}
