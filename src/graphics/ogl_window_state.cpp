#include "ogl_window_state.h"
#include "ogl_white_resource.h"

namespace nr::graphics {

// rend_ogl.dll 10015770..10015787, slot 3C of table 100659F8.
void __fastcall set_ogl_window_callbacks_10015770(void* object, void*,
    void* volatile first, void* volatile second, void* volatile third) {
    const auto a = first;
    const auto b = second;
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(object) + 4) = a;
    const auto c = third;
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(object) + 8) = b;
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(object) + 12) = c;
}

// rend_ogl.dll 100157A0..100157A9, slot 100 of table 100659F8.
void __fastcall set_ogl_window_flag_100157a0(void* object, void*, std::uint32_t enabled) {
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x52) =
        static_cast<std::uint8_t>(enabled);
}

// rend_ogl.dll 100341B0..100341C3, slot EC of table 100659F8.
void __fastcall set_ogl_texture_priority_100341b0(void* object, void*,
    volatile std::uint32_t priority, volatile std::uint32_t enabled) {
    const auto flag = static_cast<std::uint8_t>(enabled);
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x4f) = flag;
    ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 8) = priority;
}

}
