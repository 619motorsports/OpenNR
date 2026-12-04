#include "ogl_compiled_state.h"

#if defined(NR2003_OGL_BASE_THREE_WORD_LEAF)
#if !defined(__clang__) || !defined(_M_IX86)
#error The native leaf methods require the selected Clang i686 profile.
#endif

namespace nr::graphics {
// rend_ogl.dll 10005F30, ff4104c3.
void __fastcall retain_ogl_named_reference_10005f30(void* object) {
    ++*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
}

// rend_ogl.dll 10057A30, c3.
void __cdecl ogl_shared_exit_callback_10057a30() {}

// rend_ogl.dll 10005BF0, c20400. This is the complete original RET4 body.
void __stdcall ogl_empty_one_word_10005bf0(std::uint32_t) {}

// rend_ogl.dll 10005C80, c20800. This is the complete original RET8 body.
void __stdcall ogl_empty_two_words_10005c80(std::uint32_t, std::uint32_t) {}

// rend_ogl.dll 10005BD0, c20c00. This is the complete original RET12 body.
void __attribute__((thiscall)) ogl_empty_three_words_10005bd0(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) {}
} // namespace nr::graphics

#else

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


// Native10070F7C: exact initialized name bytes, including the terminator.
char ogl_value_name_10070f7c[] = "CompiledGroup";
// Native10070FA8: exact initialized name bytes, including the terminator.
char ogl_value_name_10070fa8[] = "CompiledMaterialRef";
// Native10070FE8: exact initialized name bytes, including the terminator.
char ogl_value_name_10070fe8[] = "CompiledPortal";
// Native100718B0: exact initialized name bytes, including the terminator.
char ogl_value_name_100718b0[] = "CompiledGfxObject";
// Native100718C4: exact initialized name bytes, including the terminator.
char ogl_value_name_100718c4[] = "CompiledTransform";
// Native100718D8: exact initialized name bytes, including the terminator.
char ogl_value_name_100718d8[] = "CompiledStaticObject";
// Native100718F0: exact initialized name bytes, including the terminator.
char ogl_value_name_100718f0[] = "CompiledTSO";
// Native100718FC: exact initialized name bytes, including the terminator.
char ogl_value_name_100718fc[] = "CompiledLODSwitch";
// Native10071910: exact initialized name bytes, including the terminator.
char ogl_value_name_10071910[] = "CompiledStateSwitch";
// Native10071924: exact initialized name bytes, including the terminator.
char ogl_value_name_10071924[] = "CompiledAnimatedTransform";
// Native10071940: exact initialized name bytes, including the terminator.
char ogl_value_name_10071940[] = "CompiledBillboard";
// Native10071954: exact initialized name bytes, including the terminator.
char ogl_value_name_10071954[] = "CompiledSelfLighting";
// Native10071984: exact initialized name bytes, including the terminator.
char ogl_value_name_10071984[] = "CompiledAppNode";
// Native10071E08: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e08[] = "CompiledShape";
// Native10071E18: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e18[] = "CompiledGeometry";
// Native10071E2C: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e2c[] = "CompiledAppearance";
// Native10071E40: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e40[] = "CompiledPlainVertexList";
// Native10071E58: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e58[] = "CompiledRegionMorphVertexList";
// Native10071E78: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e78[] = "CompiledSpanningVertexList";
// Native10071E94: exact initialized name bytes, including the terminator.
char ogl_value_name_10071e94[] = "NormalSpanningVertexList";
// Native10071EB0: exact initialized name bytes, including the terminator.
char ogl_value_name_10071eb0[] = "OptimizedSpanningVertexList";
// Native10071ECC: exact initialized name bytes, including the terminator.
char ogl_value_name_10071ecc[] = "CompiledLODMorphVertexList";
// Native10071EE8: exact initialized name bytes, including the terminator.
char ogl_value_name_10071ee8[] = "CompiledStateMorphVertexList";
// Native10071F08: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f08[] = "CompiledTriStrip";
// Native10071F1C: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f1c[] = "CompiledTriFan";
// Native10071F2C: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f2c[] = "CompiledTriList";
// Native10071F3C: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f3c[] = "CompiledProgressiveMesh";
// Native10071F54: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f54[] = "CompiledProgressiveMod";
// Native10071F6C: exact initialized name bytes, including the terminator.
char ogl_value_name_10071f6c[] = "CompiledEmptyNode";
// Native100723C8: exact initialized name bytes, including the terminator.
char ogl_value_name_100723c8[] = "CompiledTrack";
// Native100723D8: exact initialized name bytes, including the terminator.
char ogl_value_name_100723d8[] = "CompiledSegment";
// Native100723F4: exact initialized name bytes, including the terminator.
char ogl_value_name_100723f4[] = "CompiledTSD";

// rend_ogl.dll 10005BA0..10005BA4; 33c0c22000.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_10005ba0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0u; }

// rend_ogl.dll 10016D90..10016D95; b87c0f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10016d90() { return ogl_value_name_10070f7c; }

// rend_ogl.dll 10016EA0..10016EA5; b8a80f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10016ea0() { return ogl_value_name_10070fa8; }

// rend_ogl.dll 1001A1E0..1001A1E5; b8e80f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1001a1e0() { return ogl_value_name_10070fe8; }

// rend_ogl.dll 100212B0..100212B2; 32c0c3.
__declspec(noinline) std::uint8_t __cdecl ogl_constant_byte_100212b0() { return 0u; }

// rend_ogl.dll 10022850..10022854; b001c20400.
__declspec(noinline) std::uint8_t __stdcall ogl_constant_byte_10022850(std::uint32_t) { return 1u; }

// rend_ogl.dll 100229E0..100229E5; b8b0180710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_100229e0() { return ogl_value_name_100718b0; }

// rend_ogl.dll 10022B80..10022B85; b8c4180710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022b80() { return ogl_value_name_100718c4; }

// rend_ogl.dll 10022BC0..10022BC5; b8d8180710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022bc0() { return ogl_value_name_100718d8; }

// rend_ogl.dll 10022C50..10022C55; b8f0180710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022c50() { return ogl_value_name_100718f0; }

// rend_ogl.dll 10022C90..10022C95; b8fc180710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022c90() { return ogl_value_name_100718fc; }

// rend_ogl.dll 10022CD0..10022CD5; b810190710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022cd0() { return ogl_value_name_10071910; }

// rend_ogl.dll 10022DD0..10022DD5; b824190710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022dd0() { return ogl_value_name_10071924; }

// rend_ogl.dll 10022EA0..10022EA5; b840190710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022ea0() { return ogl_value_name_10071940; }

// rend_ogl.dll 10022F90..10022F95; b854190710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10022f90() { return ogl_value_name_10071954; }

// rend_ogl.dll 10023060..10023065; b884190710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10023060() { return ogl_value_name_10071984; }

// rend_ogl.dll 1002DC20..1002DC25; b8081e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002dc20() { return ogl_value_name_10071e08; }

// rend_ogl.dll 1002DC60..1002DC65; b8181e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002dc60() { return ogl_value_name_10071e18; }

// rend_ogl.dll 1002DD10..1002DD15; b82c1e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002dd10() { return ogl_value_name_10071e2c; }

// rend_ogl.dll 1002DF00..1002DF05; b8401e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002df00() { return ogl_value_name_10071e40; }

// rend_ogl.dll 1002DF40..1002DF45; b8581e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002df40() { return ogl_value_name_10071e58; }

// rend_ogl.dll 1002DFF0..1002DFF5; b8781e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002dff0() { return ogl_value_name_10071e78; }

// rend_ogl.dll 1002E000..1002E004; 33c0c20c00.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_1002e000(std::uint32_t, std::uint32_t, std::uint32_t) { return 0u; }

// rend_ogl.dll 1002E0B0..1002E0B5; b8941e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e0b0() { return ogl_value_name_10071e94; }

// rend_ogl.dll 1002E0F0..1002E0F5; b8b01e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e0f0() { return ogl_value_name_10071eb0; }

// rend_ogl.dll 1002E160..1002E165; b8cc1e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e160() { return ogl_value_name_10071ecc; }

// rend_ogl.dll 1002E1A0..1002E1A5; b8e81e0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e1a0() { return ogl_value_name_10071ee8; }

// rend_ogl.dll 1002E240..1002E245; b8081f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e240() { return ogl_value_name_10071f08; }

// rend_ogl.dll 1002E280..1002E285; b81c1f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e280() { return ogl_value_name_10071f1c; }

// rend_ogl.dll 1002E2C0..1002E2C5; b82c1f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e2c0() { return ogl_value_name_10071f2c; }

// rend_ogl.dll 1002E390..1002E395; b83c1f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e390() { return ogl_value_name_10071f3c; }

// rend_ogl.dll 1002E3D0..1002E3D5; b8541f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e3d0() { return ogl_value_name_10071f54; }

// rend_ogl.dll 1002E420..1002E425; b86c1f0710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_1002e420() { return ogl_value_name_10071f6c; }

// rend_ogl.dll 10042790..10042795; b8c8230710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10042790() { return ogl_value_name_100723c8; }

// rend_ogl.dll 100428D0..100428D5; b8d8230710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_100428d0() { return ogl_value_name_100723d8; }

// rend_ogl.dll 10042B40..10042B45; b8f4230710c3.
__declspec(noinline) const char* __cdecl ogl_compiled_name_10042b40() { return ogl_value_name_100723f4; }

// rend_ogl.dll 100547D0..100547D4; 33c0c20400.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_100547d0(std::uint32_t) { return 0u; }

// rend_ogl.dll 100547E0..100547E4; 33c0c20400.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_100547e0(std::uint32_t) { return 0u; }

// rend_ogl.dll 100547F0..100547F4; 33c0c20800.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_100547f0(std::uint32_t, std::uint32_t) { return 0u; }

// rend_ogl.dll 100549D0..100549D4; 33c0c20400.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_100549d0(std::uint32_t) { return 0u; }

// rend_ogl.dll 100549E0..100549E4; 33c0c20c00.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_100549e0(std::uint32_t, std::uint32_t, std::uint32_t) { return 0u; }

// rend_ogl.dll 10055320..10055327; b801000000c20400.
__declspec(noinline) std::uint32_t __stdcall ogl_constant_word_10055320(std::uint32_t) { return 1u; }

}

#endif
