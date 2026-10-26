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
// rend_ogl.dll 10005D10, 8 bytes. A true adjustment tail preserves the six public homes.
__declspec(naked) std::uint32_t __fastcall set_ogl_secondary_view_parameters_10005d10(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        sub ecx, 4
        jmp set_ogl_resource_view_parameters_10005950
    }
}
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 10005760, 420 bytes. Aligned native viewport/projection scratch is published across actual callbacks.
// rend_ogl.dll 1004B670, 290 bytes. Eight genuine DATA targets share packed x87 status branches and return paths.
// END SELECTED NATIVE FRAMES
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
    return consume_ogl_error_100143b3(reinterpret_cast<const char*>(ogl_depth_atlas_view_1006a3f0),0x5d4,1) ? 0u : 1u;
}
}

#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
using BoundsWord=std::uint32_t;

// Keep the chosen multiply/add order and compare -distance with the live dot sum.
__declspec(noinline) BoundsWord plane_status(const BoundsWord* a,const BoundsWord* na,
    const BoundsWord* b,const BoundsWord* nb,const BoundsWord* c,const BoundsWord* nc,
    const BoundsWord* distance) {
    BoundsWord status;
    __asm {
        mov eax,a
        mov ecx,na
        fld dword ptr [eax]
        fmul dword ptr [ecx]
        mov eax,b
        mov ecx,nb
        fld dword ptr [eax]
        fmul dword ptr [ecx]
        faddp st(1),st(0)
        mov eax,c
        mov ecx,nc
        fld dword ptr [eax]
        fmul dword ptr [ecx]
        faddp st(1),st(0)
        mov eax,distance
        fld dword ptr [eax]
        fchs
        fcompp
        fnstsw ax
        movzx eax,ax
        mov status,eax
    }
    return status;
}

// Full native EAX is retained for the two published forwarding methods.
__declspec(noinline) BoundsWord __fastcall bounds_worker(void* manager,void*,const void* bounds,BoundsWord incoming) {
    auto* bytes=static_cast<const volatile unsigned char*>(bounds);
    if(!bytes[0x18])return (incoming&0xffffff00u)|1u;
    if(*(static_cast<const volatile unsigned char*>(manager)+0x186A))return (incoming&0xffffff00u)|1u;
    auto* frame=*reinterpret_cast<const BoundsWord* const volatile*>(static_cast<const char*>(manager)+0x1804);
    const auto* plane=frame+0x60/4;
    const auto* box=static_cast<const BoundsWord*>(bounds);
    BoundsWord result=incoming;
    for(unsigned i=0;i!=6;++i,plane+=4) {
        // The native masks/shifts select precisely these three sign bits.
        const BoundsWord y=*reinterpret_cast<const volatile BoundsWord*>(plane+1);
        const BoundsWord z=*reinterpret_cast<const volatile BoundsWord*>(plane+2);
        const BoundsWord x=*reinterpret_cast<const volatile BoundsWord*>(plane);
        const unsigned selector=((x>>31)<<2)|((y>>31)<<1)|(z>>31);
        result=selector;
        switch(selector) {
        case 0:result=plane_status(box+2,plane+2,box+1,plane+1,box,plane,plane+3);break;
        case 1:result=plane_status(box+5,plane+2,box+1,plane+1,box,plane,plane+3);break;
        case 2:result=plane_status(box+4,plane+1,box+2,plane+2,box,plane,plane+3);break;
        case 3:result=plane_status(box+5,plane+2,box+4,plane+1,box,plane,plane+3);break;
        case 4:result=plane_status(box+3,plane,box+2,plane+2,box+1,plane+1,plane+3);break;
        case 5:result=plane_status(box+3,plane,box+5,plane+2,box+1,plane+1,plane+3);break;
        case 6:result=plane_status(box+3,plane,box+4,plane+1,box+2,plane+2,plane+3);break;
        case 7:result=plane_status(box+3,plane,box+5,plane+2,box+4,plane+1,plane+3);break;
        default:continue;
        }
        const unsigned condition=(result>>8)&5u;
        if(condition==1||condition==4)return result&0xffffff00u;
    }
    return (result&0xffffff00u)|1u;
}
}

// 1004B670..1004B792, 290 native bytes. Only incoming EAX and RET4 need this bridge.
__declspec(naked) bool __fastcall test_ogl_atlas_bounds_1004b670(void*,void*,const void*) {
    __asm {
        push eax
        push dword ptr [esp+8]
        call bounds_worker
        ret 4
    }
}
}
