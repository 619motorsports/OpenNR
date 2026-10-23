#include "main_model_draw_dependencies.h"
#include "network/session_transition.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
static volatile std::uint8_t& byte(U p) {return *reinterpret_cast<volatile std::uint8_t*>(p);}
}

// Main 004F03F0, 32 bytes.
void __cdecl snapshot_model_bank_group_004f03f0(void* output,SoundBankResource** list,std::int32_t count) {
    if(count) {
        const U parent=word(reinterpret_cast<U>(*list)+0x14);
        if(parent) snapshot_model_bank_parent_004f0430(reinterpret_cast<SoundBankParent*>(parent),nullptr,output);
    }
}
// Main 004F0410, 32 bytes.
void __cdecl restore_model_bank_group_004f0410(void* input,SoundBankResource** list,std::int32_t count) {
    if(count) {
        const U parent=word(reinterpret_cast<U>(*list)+0x14);
        if(parent) restore_model_bank_parent_004f0490(reinterpret_cast<SoundBankParent*>(parent),nullptr,input);
    }
}
// Main 004F0430, 96 bytes. The first callback precedes the output-home read.
void __fastcall snapshot_model_bank_parent_004f0430(SoundBankParent* self,void*,void* volatile output) {
    const U parent=reinterpret_cast<U>(self);
    const U primary=word(parent+4);
    U destination;
    if(primary) {
        __asm {mov ecx,primary
            mov eax,[ecx]
            call dword ptr [eax+1Ch]}
        destination=reinterpret_cast<U>(output);
        __asm {mov eax,destination
            fstp dword ptr [eax]}
    } else {destination=reinterpret_cast<U>(output);word(destination)=0;}
    if(word(parent+0x18)) {
        const U child=word(parent+8);
        __asm {mov ecx,child
            mov edx,[ecx]
            call dword ptr [edx+1Ch]
            mov eax,destination
            fstp dword ptr [eax+4]}
    } else word(destination+4)=0;
    const U a=word(parent+0x1C),b=word(parent+0x20),c=word(parent+0x24);
    word(destination+8)=a;
    const U d=word(parent+0x28);
    word(destination+12)=b;
    const U e=word(parent+0x2C);
    word(destination+16)=c;word(destination+20)=d;word(destination+24)=e;
}
// Main 004F0490, 89 bytes.
void __fastcall restore_model_bank_parent_004f0490(SoundBankParent* self,void*,const void* input) {
    const U in=reinterpret_cast<U>(input),parent=reinterpret_cast<U>(self);
    const U a=word(in+8),primary=word(parent+4);
    word(parent+0x1C)=a;
    if(primary) {
        const U value=word(in);
        __asm {mov ecx,primary
            mov edx,[ecx]
            push value
            call dword ptr [edx+18h]}
    }
    const std::int32_t count=static_cast<std::int32_t>(word(parent+0x18));
    U cursor=parent+8;
    for(std::int32_t i=0;i<count;++i,cursor+=4) {
        const U child=word(cursor),value=word(in+4);
        __asm {mov ecx,child
            push value
            mov edx,[ecx]
            call dword ptr [edx+18h]}
    }
    const U b=word(in+12),c=word(in+16),d=word(in+20);
    word(parent+0x20)=b;
    const U e=word(in+24);
    word(parent+0x24)=c;word(parent+0x28)=d;word(parent+0x2C)=e;
}
// Main 004F07E0, 37 bytes. Ordered nonpositive values select one; NaNs retain their raw word.
void __fastcall set_model_voice_pitch_004f07e0(void* self,void*,U volatile value) {
    std::uint16_t status;
    __asm {fld dword ptr value
        fcomp dword ptr [nr::physics::track_zero_006ea454]
        fnstsw ax
        mov status,ax}
    const U bits=status&0x4100u;
    word(reinterpret_cast<U>(self)+0x28)=(bits==0x0100u||bits==0x4000u)?0x3F800000u:value;
}
// Main 004ED1D0, 22 bytes. Keep the original stack argument through the tail call.
__declspec(naked) void __fastcall set_model_voice_holder_pitch_004ed1d0(void**,void*,U) {
    __asm {mov ecx,[ecx]
        test ecx,ecx
        jz empty
        mov eax,[esp+4]
        mov [esp+4],eax
        jmp set_model_voice_pitch_004f07e0
    empty: ret 4}
}
// Main 004F0920, 81 bytes. The two vector tail loads precede either tail store.
void __fastcall set_model_voice_spatial_004f0920(void* self,void*,const void* first,const void* second,U flags) {
    const std::uint8_t low=static_cast<std::uint8_t>(flags);
    const U source2=reinterpret_cast<U>(second),source1=reinterpret_cast<U>(first),target=reinterpret_cast<U>(self);
    byte(target+0x152)=low;byte(target+0x50)=source1!=0;byte(target+0x51)=source2!=0;
    if(source1) {
        const U x=word(source1);word(target+0x52)=x;
        const U y=word(source1+4),z=word(source1+8);
        word(target+0x56)=y;word(target+0x5A)=z;
    }
    if(source2) for(U i=0;i<38;++i) word(target+0x5E+i*4)=word(source2+i*4);
}
// Main 004F0AA0, 13 bytes.
void __fastcall set_model_voice_blend_004f0aa0(void* self,void*,U value) {word(reinterpret_cast<U>(self)+0x157)=value;}
}

namespace nr2003::graphics {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
static void __cdecl complete(volatile U* home) {
    const U model=*home;
    if(!model) return;
    const U holder=nr2003::network::clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(reinterpret_cast<U>(home)));
    const U old=word(model+0x13AF);
    if(old!=word(holder)) {
        if(old) {
            const U count=word(old+4)-1;word(old+4)=count;
            if(!count) __asm {mov ecx,old
                mov eax,[ecx]
                push 1
                call dword ptr [eax]}
        }
        const U next=word(holder);word(model+0x13AF)=next;
        if(next) ++word(next+4);
    }
    nr2003::network::release_session_object_holder_004ed160(reinterpret_cast<void**>(reinterpret_cast<U>(home)));
}
}
// Main 00564A80, 78 bytes. The holder occupies the original model argument home.
__declspec(naked) void __cdecl complete_model_voice_00564a80(void*) {
    __asm {lea eax,[esp+4]
        push eax
        call complete
        add esp,4
        ret}
}
}
#pragma optimize("", on)
