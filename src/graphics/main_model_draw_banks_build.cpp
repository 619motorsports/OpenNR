#include "main_model_draw_dependencies.h"
#include "menus/startup_audio.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
}
// Main 004EA9F0, 103 bytes. Output writes can change the live kind and capacity homes.
std::int32_t __cdecl collect_model_bank_keys_004ea9f0(void* bank,U volatile kind,U* output,std::int32_t volatile capacity) {
    const U base=reinterpret_cast<U>(bank);
    U used=0;
    if(!base) return 0;
    const std::int32_t count=static_cast<std::int32_t>(word(base+0x1820));
    const U destination=reinterpret_cast<U>(output);
    U cursor=base+0x17A0;
    for(std::int32_t i=0;i<count;++i,cursor+=4) {
        const U sample=word(cursor);
        if(word(sample+0xA8)!=kind) continue;
        U j=0;
        if(static_cast<std::int32_t>(used)>0) {
            const U key=word(sample+0xB0);
            while(static_cast<std::int32_t>(j)<static_cast<std::int32_t>(used)&&word(destination+j*4)!=key) ++j;
        }
        if(j==used&&static_cast<std::int32_t>(used)<capacity) {
            word(destination+used*4)=word(sample+0xB0);++used;
        }
    }
    return static_cast<std::int32_t>(used);
}
namespace {
static U __cdecl build(volatile U* homes,volatile U* packet) {
    const std::int32_t capacity=static_cast<std::int32_t>(homes[2]);
    if(capacity>8) return 0;
    const U bank=homes[0],first=reinterpret_cast<U>(packet),second=first+32;
    U count0,count1,remaining=static_cast<U>(capacity);
    __asm {push remaining
        push first
        push 0
        push bank
        call collect_model_bank_keys_004ea9f0
        mov count0,eax
        sub remaining,eax
        push remaining
        push second
        push 1
        push bank
        call collect_model_bank_keys_004ea9f0
        mov count1,eax
        add esp,32}
    homes[2]=count1;
    if(static_cast<std::int32_t>(count0)>0) {
        U destination=homes[1];
        const U difference=first-destination;
        homes[0]=count0;
        do {
            const U key=word(destination+difference);
            U result,left;
            __asm {push key
                push 0
                push bank
                call create_sound_bank_resource_004ea990
                mov result,eax}
            word(destination)=result;
            left=homes[0];
            __asm add esp,12
            destination+=4;homes[0]=--left;
        } while(homes[0]);
    }
    if(static_cast<std::int32_t>(homes[2])>0) {
        U destination=homes[1]+count0*4,index=0;
        do {
            const U key=word(second+index*4);
            const U result=reinterpret_cast<U>(create_sound_bank_resource_004ea990(reinterpret_cast<void*>(bank),1,key));
            word(destination)=result;
            const U limit=homes[2];
            ++index;destination+=4;
            if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(limit)) break;
        } while(true);
    }
    const U total=count0+homes[2],output=homes[1];
    select_model_sound_banks_004eaa60(reinterpret_cast<SoundBankResource**>(output),static_cast<std::int32_t>(total),-1);
    return total;
}
}
// Main 004EAB20, 198 bytes. Both eight-word key arrays retain their native entry-relative addresses.
__declspec(naked) std::int32_t __cdecl build_model_bank_resources_004eab20(void*,SoundBankResource**,std::int32_t) {
    __asm {sub esp,64
        mov eax,esp
        lea edx,[esp+68]
        push eax
        push edx
        call build
        add esp,8
        add esp,64
        ret}
}
}
#pragma optimize("", on)
