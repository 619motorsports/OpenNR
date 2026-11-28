#include "ogl_window_state.h"
#include "ogl_white_resource.h"

namespace nr::graphics {
// Exact immutable PE words read by the native scalar interface methods.
const float ogl_renderer_constant_10065820 = 0.0f;
const float ogl_renderer_constant_10065e28 = 30.0f;
const float ogl_renderer_constant_10065e2c = 1000.0f;

// rend_ogl.dll 10015730..10015736. No receiver or stack arguments; ST0 result.
__declspec(noinline) float __cdecl read_ogl_renderer_float_10015730() {
    return *static_cast<const volatile float*>(&ogl_renderer_constant_10065820);
}

// rend_ogl.dll 10015740..10015746, concrete table slot204.
__declspec(noinline) float __cdecl read_ogl_renderer_float_10015740() {
    return *static_cast<const volatile float*>(&ogl_renderer_constant_10065e28);
}

// rend_ogl.dll 10015750..10015756. The base-table frontier also selects this body.
__declspec(noinline) float __cdecl read_ogl_renderer_float_10015750() {
    return *static_cast<const volatile float*>(&ogl_renderer_constant_10065e2c);
}

// rend_ogl.dll 100157B0..100157B3. AL is raw, not a normalized bool.
__declspec(noinline) std::uint8_t __fastcall read_ogl_window_flag_100157b0(const void* object) {
    return *(static_cast<const volatile std::uint8_t*>(object) + 0x52);
}

// rend_ogl.dll 100157C0..100157C3. The native atlas field is an unaligned DWORD.
__declspec(noinline) std::uint32_t __fastcall read_ogl_renderer_atlas_100157c0(const void* object) {
    return *reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(object) + 0x6f);
}

// rend_ogl.dll 10015820..10015826, concrete table slot188. Preserve raw AL.
__declspec(noinline) std::uint8_t __fastcall read_ogl_renderer_byte_10015820(const void* object) {
    return *(static_cast<const volatile std::uint8_t*>(object) + 0x6c0);
}

// rend_ogl.dll 10015830..10015839. Raw byte input/result; RET4.
__declspec(noinline) std::uint8_t __fastcall set_ogl_renderer_byte_10015830(void* object, void*, std::uint8_t value) {
    const auto captured = value;
    *(static_cast<volatile std::uint8_t*>(object) + 0x4e) = captured;
    return captured;
}

// rend_ogl.dll 10015840..10015849. Raw byte input/result; RET4.
__declspec(noinline) std::uint8_t __fastcall set_ogl_renderer_byte_10015840(void* object, void*, std::uint8_t value) {
    const auto captured = value;
    *(static_cast<volatile std::uint8_t*>(object) + 0x48) = captured;
    return captured;
}

// rend_ogl.dll 10015850..10015859. Raw byte input/result; RET4.
__declspec(noinline) std::uint8_t __fastcall set_ogl_renderer_byte_10015850(void* object, void*, std::uint8_t value) {
    const auto captured = value;
    *(static_cast<volatile std::uint8_t*>(object) + 0x49) = captured;
    return captured;
}

// rend_ogl.dll 10015860..10015869. Preserve the unaligned DWORD and full EAX.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_10015860(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x4a) = captured;
    return captured;
}

// rend_ogl.dll 10015870..1001587C. Raw DWORD input/result; RET4.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_10015870(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6c9) = captured;
    return captured;
}

// rend_ogl.dll 10015880..1001588C. Raw DWORD input/result; RET4.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_10015880(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6cd) = captured;
    return captured;
}

// rend_ogl.dll 100158A0..100158AC. Raw DWORD input/result; RET4.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_100158a0(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6d2) = captured;
    return captured;
}

// rend_ogl.dll 100158B0..100158BC. Raw DWORD input/result; RET4.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_100158b0(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6d6) = captured;
    return captured;
}

// rend_ogl.dll 100158C0..100158CC. Raw byte input/result; RET4.
__declspec(noinline) std::uint8_t __fastcall set_ogl_renderer_byte_100158c0(void* object, void*, std::uint8_t value) {
    const auto captured = value;
    *(static_cast<volatile std::uint8_t*>(object) + 0x6e6) = captured;
    return captured;
}

// rend_ogl.dll 100158D0..100158DC. Preserve float payload bits as the native DWORD.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_100158d0(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6e7) = captured;
    return captured;
}

// rend_ogl.dll 100158E0..100158EC. Preserve float payload bits as the native DWORD.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_100158e0(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6eb) = captured;
    return captured;
}

// rend_ogl.dll 100158F0..100158FC. Preserve float payload bits as the native DWORD.
__declspec(noinline) std::uint32_t __fastcall set_ogl_renderer_word_100158f0(void* object, void*, std::uint32_t value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x6ef) = captured;
    return captured;
}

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
