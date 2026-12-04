#include "ogl_byte_store_10015890.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10015890..1001589C.
std::uint8_t __fastcall ogl_store_byte_6d1_10015890(
    void* object, void*, std::uint8_t volatile value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x6d1) = captured;
    return captured;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
