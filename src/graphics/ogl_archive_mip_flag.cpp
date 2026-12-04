#include "ogl_archive_mip_flag.h"

// Keep the native leaf register and flag contracts in Debug builds.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr::graphics {
// rend_ogl.dll 10001230..10001233. Archive::isMustLoadMips.
std::uint8_t __fastcall read_ogl_archive_mip_flag_10001230(void* object) {
    return *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x0a);
}

// rend_ogl.dll 10001240..10001249. Archive::setMustLoadMips.
#pragma optimize("y", on)
std::uint8_t __fastcall set_ogl_archive_mip_flag_10001240(
    void* object, void*, std::uint8_t volatile value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x0a) = captured;
    return captured;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
