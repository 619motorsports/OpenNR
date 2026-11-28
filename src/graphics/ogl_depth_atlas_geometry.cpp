#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 10005B30, 4 bytes.
float __fastcall read_ogl_bound_x_10005b30(void* object) {
    return ogl_frame_field<float>(object, 0xC);
}
// rend_ogl.dll 10005B40, 4 bytes.
float __fastcall read_ogl_bound_y_10005b40(void* object) {
    return ogl_frame_field<float>(object, 0x10);
}
// rend_ogl.dll 10005C30, 4 bytes. The secondary receiver is already adjusted.
void* __fastcall read_ogl_view_matrix_10005c30(void* object) {
    return static_cast<std::uint8_t*>(object) + 0x38;
}
// rend_ogl.dll 10005C60, 4 bytes.
void* __fastcall read_ogl_view_direction_10005c60(void* object) {
    return static_cast<std::uint8_t*>(object) + 0x5C;
}
// rend_ogl.dll 10005C40, 7 bytes.
float __fastcall read_ogl_view_near_10005c40(void*) {
    return *reinterpret_cast<const volatile float*>(ogl_depth_atlas_view_100656bc);
}
// rend_ogl.dll 10005C70, 7 bytes.
float __fastcall read_ogl_view_far_10005c70(void*) {
    return *reinterpret_cast<const volatile float*>(ogl_depth_atlas_view_10065624);
}
// rend_ogl.dll 10005BB0, 24 bytes. Read the third public word after the first store.
__declspec(noinline) std::uint32_t __fastcall set_ogl_view_position_10005bb0(
    void* object, void*, volatile std::uint32_t first,
    volatile std::uint32_t second, volatile std::uint32_t third) {
    const auto a = first;
    const auto b = second;
    ogl_frame_field<std::uint32_t>(object, 0x30) = a;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x34) = b;
    ogl_frame_field<std::uint32_t>(object, 0x38) = c;
    return c;
}
// rend_ogl.dll 10005930, 25 bytes. Copy forward, including overlapping input.
__declspec(noinline) void __fastcall copy_ogl_view_matrix_10005930(void* object, void*, const void* source) {
    if (!source) return;
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (std::size_t i = 0; i != 9; ++i)
        ogl_frame_field<std::uint32_t>(object, 0x3C + 4 * i) = input[i];
}
// rend_ogl.dll 10005980, 43 bytes. The fourth public word can alias the receiver.
__declspec(noinline) std::uint32_t __fastcall set_ogl_view_rectangle_10005980(
    void* object, void*, volatile std::uint32_t first, volatile std::uint32_t second,
    volatile std::uint32_t third, volatile std::uint32_t fourth) {
    const auto a = first;
    const auto b = second;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x78) = a;
    ogl_frame_field<std::uint32_t>(object, 0x80) = a + c;
    const auto d = fourth;
    ogl_frame_field<std::uint32_t>(object, 0x7C) = b;
    ogl_frame_field<std::uint32_t>(object, 0x84) = b + d;
    return d;
}
// rend_ogl.dll 10005910, 26 bytes.
std::uint32_t __fastcall publish_ogl_view_frustum_10005910(void* object) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    return initialize_ogl_frustum_planes_1004bd80(ogl_frustum_plane_manager_1017a914, nullptr, bytes + 0x2C, bytes + 0x38, bytes + 0x5C, 0);
}
}

#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
using ViewWord = std::uint32_t;
using MatrixMode = void (__stdcall*)(ViewWord);
using LoadIdentity = void (__stdcall*)();
using MultiplyMatrix = void (__stdcall*)(const float*);

ViewWord view_word(void* view, unsigned offset) {
    return *reinterpret_cast<const volatile ViewWord*>(static_cast<const char*>(view)+offset);
}

// 100057AB..100057E1: six native x87 conversions directly into GL's call packet.
__declspec(noinline) void apply_view_orthographic(void* view) {
    __asm {
        mov ecx, view
        fld dword ptr [ecx+60h]
        sub esp, 30h
        fstp qword ptr [esp+28h]
        fld dword ptr [ecx+5Ch]
        fstp qword ptr [esp+20h]
        fld dword ptr [ecx+6Ch]
        fchs
        fstp qword ptr [esp+18h]
        fld dword ptr [ecx+70h]
        fchs
        fstp qword ptr [esp+10h]
        fld dword ptr [ecx+68h]
        fstp qword ptr [esp+8]
        fld dword ptr [ecx+64h]
        fstp qword ptr [esp]
        call glOrtho
    }
}

// 100058C0..100058E3: retain sign changes, single stores and argument order.
__declspec(noinline) void apply_view_translation(void* view) {
    __asm {
        mov ecx, view
        fld dword ptr [ecx+34h]
        sub esp, 0Ch
        fchs
        fstp dword ptr [esp+8]
        fld dword ptr [ecx+30h]
        fchs
        fstp dword ptr [esp+4]
        fld dword ptr [ecx+2Ch]
        fchs
        fstp dword ptr [esp]
        call glTranslatef
    }
}
struct alignas(8) ViewScratch {
    ViewWord source[16];
    ViewWord published[16];
};
}

// 10005760..10005904, 420 native bytes. Return the native full-EAX Boolean word.
__declspec(noinline) std::uint32_t __fastcall configure_ogl_atlas_view_10005760(void* view, void*) {
    const ViewWord bottom = view_word(view,0x80);
    const ViewWord top = view_word(view,0x78);
    const ViewWord right = view_word(view,0x7c);
    const ViewWord left = view_word(view,0x74);
    const ViewWord height = bottom-top+1u;
    const ViewWord width = right-left+1u;
    const ViewWord viewport_x = view_word(view,0x74);
    reinterpret_cast<void (__stdcall*)(ViewWord,ViewWord,ViewWord,ViewWord)>(&glViewport)(viewport_x,top,width,height);

    MatrixMode mode;
    __asm { mov eax,glMatrixMode }
    __asm { mov mode,eax }
    mode(0x1701);
    LoadIdentity identity;
    __asm { mov eax,glLoadIdentity }
    __asm { mov identity,eax }
    identity();
    apply_view_orthographic(view);
    mode(0x1700);
    identity();

    ViewScratch scratch;
    MultiplyMatrix multiply;
    __asm { mov eax,glMultMatrixf }
    __asm { mov multiply,eax }
    for (unsigned i=0; i!=16; ++i) scratch.source[i]=0;
    scratch.source[4]=0xbf800000;
    scratch.source[9]=0x3f800000;
    scratch.source[2]=0xbf800000;
    scratch.source[15]=0x3f800000;
    for (unsigned i=0; i!=16; ++i) scratch.published[i]=scratch.source[i];
    multiply(reinterpret_cast<const float*>(scratch.published));

    // Read the view again after the callback, in the original source order.
    const ViewWord m0=view_word(view,0x38), m4=view_word(view,0x44), m8=view_word(view,0x50);
    scratch.source[0]=m0;
    const ViewWord m1=view_word(view,0x3c);
    scratch.source[4]=m4;
    const ViewWord m5=view_word(view,0x48);
    scratch.source[8]=m8;
    const ViewWord m9=view_word(view,0x54);
    scratch.source[1]=m1;
    const ViewWord m2=view_word(view,0x40);
    scratch.source[5]=m5;
    const ViewWord m6=view_word(view,0x4c);
    scratch.source[9]=m9;
    const ViewWord m10=view_word(view,0x58);
    scratch.source[12]=0; scratch.source[13]=0;
    scratch.source[2]=m2; scratch.source[6]=m6; scratch.source[10]=m10;
    scratch.source[14]=0; scratch.source[3]=0; scratch.source[7]=0; scratch.source[11]=0;
    scratch.source[15]=0x3f800000;
    for (unsigned i=0; i!=16; ++i) scratch.published[i]=scratch.source[i];
    multiply(reinterpret_cast<const float*>(scratch.published));
    apply_view_translation(view);
    // Native diagnostic source path at 1006A3F0.
    return consume_ogl_error_100143b3(
        R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\camera.cpp)", 0x5d4, 1) ? 0u : 1u;
}
}

#include "ogl_depth_atlas.h"

namespace nr::graphics {
std::uint32_t __fastcall atlas_bounds_worker(void*, void*, const void*, std::uint32_t);
std::uint32_t __fastcall tracked_atlas_bounds_worker(void*, void*, const void*, std::uint8_t*, std::uint32_t);

// 1004B670. Preserve the incoming EAX above the boolean result.
__declspec(naked) bool __fastcall test_ogl_atlas_bounds_1004b670(void*, void*, const void*) {
    __asm {
        push eax
        push dword ptr [esp+8]
        call atlas_bounds_worker
        ret 4
    }
}

// 1004B7C0 uses the same return register and writes the old inside flag.
__declspec(naked) bool __fastcall track_ogl_atlas_bounds_1004b7c0(void*, void*, const void*, std::uint8_t*) {
    __asm {
        push eax
        push dword ptr [esp+12]
        push dword ptr [esp+12]
        call tracked_atlas_bounds_worker
        ret 8
    }
}

// These bounds methods forward the full native result register.
__declspec(naked) bool __fastcall test_ogl_progressive_bounds_10028080(void*) {
    __asm {
        add ecx, 10h
        push ecx
        mov ecx, dword ptr [ogl_frustum_plane_manager_1017a914]
        call test_ogl_atlas_bounds_1004b670
        ret
    }
}

__declspec(naked) bool __fastcall test_ogl_progressive_bounds_10028090(void*) {
    __asm {
        add ecx, 10h
        push ecx
        mov ecx, dword ptr [ogl_frustum_plane_manager_1017a914]
        call test_ogl_atlas_bounds_1004b670
        ret
    }
}
}
