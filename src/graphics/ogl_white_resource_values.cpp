#include "ogl_white_resource.h"

namespace nr::graphics {
// rend_ogl.dll 10015940, 15 bytes. The native body always clears AL after release.
bool __fastcall release_ogl_white_reference_10015940(void* reference) {
    release_ogl_object_100060a0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 8u));
    return false;
}

// rend_ogl.dll 100159A0, 6 bytes.
const char* __fastcall name_ogl_white_100159a0(void*) { return ogl_white_name_10070f54; }

// rend_ogl.dll 10016CE0, 3 bytes.
void* __fastcall identity_ogl_white_10016ce0(void* object) { return object; }

// rend_ogl.dll 10015E00, 8 bytes.
void* __fastcall delete_ogl_white_view_10015e00(void* view, void*, std::uint8_t flags) {
    return delete_ogl_white_100159b0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(view) - 0x2Cu), nullptr, flags);
}

// rend_ogl.dll 10015E10, 8 bytes.
void __fastcall retain_ogl_white_view_10015e10(void* view) {
    add_reference_ogl_archive_10023040(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(view) - 0x2Cu));
}

// rend_ogl.dll 10015E20, 8 bytes.
bool __fastcall release_ogl_white_view_10015e20(void* view) {
    return release_ogl_white_reference_10015940(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(view) - 0x2Cu));
}

// rend_ogl.dll 10015950, 4 bytes.
std::uint32_t __fastcall read_ogl_white_word_10015950(void* view) { return ogl_frame_field<std::uint32_t>(view, 0x30); }

// rend_ogl.dll 10015960, 4 bytes.
std::uint32_t __fastcall read_ogl_white_word_10015960(void* view) { return ogl_frame_field<std::uint32_t>(view, 0x34); }

// rend_ogl.dll 10005C10, 3 bytes. This actual table method returns a full zero DWORD.
std::uint32_t __fastcall zero_ogl_white_10005c10(void*) { return 0; }

// rend_ogl.dll 10015970, 18 bytes. AL retains the captured flag.
std::uint8_t __fastcall clear_ogl_white_dirty_10015970(void* object) {
    const auto pinned = ogl_frame_field<std::uint8_t>(object, 0x87);
    if (!pinned) ogl_frame_field<std::uint8_t>(object, 0x86) = 0;
    return pinned;
}

// rend_ogl.dll 10015990, 8 bytes.
void __fastcall set_ogl_white_dirty_10015990(void* object) { ogl_frame_field<std::uint8_t>(object, 0x86) = 1; }

// rend_ogl.dll 10036650, 5 bytes, RET 1C. Arguments are uninterpreted stack words.
std::uint32_t __fastcall zero_ogl_white_10036650(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }

// rend_ogl.dll 10036660, 5 bytes, RET 1C.
std::uint32_t __fastcall zero_ogl_white_10036660(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }

// rend_ogl.dll 10036670, 5 bytes, RET 20.
std::uint32_t __fastcall zero_ogl_white_10036670(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }

// rend_ogl.dll 10036680, 5 bytes, RET 20.
std::uint32_t __fastcall zero_ogl_white_10036680(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }
}
