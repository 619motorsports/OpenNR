#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 10022FD0,10 bytes; the argument is an uninterpreted stack word.
void __fastcall set_compiled_word_10022fd0(void* object, void*, std::uint32_t value) { ogl_module_store(object, 4, value); }

// rend_ogl.dll 10022FE0,10 bytes.
void __fastcall set_compiled_word_10022fe0(void* object, void*, std::uint32_t value) { ogl_module_store(object, 8, value); }

// rend_ogl.dll 10022FF0,6 bytes.
const char* __fastcall compiled_state_name_10022ff0(void*) { return compiled_state_name_1007196c; }

// rend_ogl.dll 10016C40,3 bytes.
void* __fastcall compiled_state_identity_10016c40(void* object) { return object; }

// rend_ogl.dll 100060D0,4 bytes.
void __fastcall add_reference_ogl_object_100060d0(void* object) {
    ogl_module_store(object, 4, ogl_module_field<std::uint32_t>(object, 4) + 1);
}

// rend_ogl.dll 10023040,8 bytes.
void __fastcall add_reference_ogl_archive_10023040(void* archive) {
    add_reference_ogl_object_100060d0(static_cast<std::uint8_t*>(archive) - 8);
}

// rend_ogl.dll 10023050,13 bytes.
bool __fastcall release_ogl_archive_10023050(void* archive) {
    return release_ogl_object_100060a0(static_cast<std::uint8_t*>(archive) - 8);
}

// These default and empty methods have complete original bodies, not replacement behavior.
// rend_ogl.dll 10005B00,3 bytes.
bool __fastcall ogl_default_false_10005b00(void*) { return false; }

// rend_ogl.dll 10005A30,3 bytes.
bool __fastcall ogl_default_true_10005a30(void*) { return true; }

// rend_ogl.dll 10005BF0,3 bytes, original RET4.
void __fastcall ogl_empty_one_word_10005bf0(void*, void*, std::uint32_t) {}

// rend_ogl.dll 10005BD0,3 bytes, original RET12.
void __fastcall ogl_empty_three_words_10005bd0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {}

// rend_ogl.dll 10005C80,3 bytes, original RET8.
void __fastcall ogl_empty_two_words_10005c80(void*, void*, std::uint32_t, std::uint32_t) {}

// rend_ogl.dll 10057A30,1 byte, original RET.
void __cdecl ogl_empty_10057a30() {}

}
