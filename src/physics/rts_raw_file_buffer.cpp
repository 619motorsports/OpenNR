#include "rts_concrete_file.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
std::uint32_t address(const void* object) { return reinterpret_cast<std::uint32_t>(object); }
void* pointer(std::uint32_t value) { return reinterpret_cast<void*>(value); }

void copy_forward(void* output, const void* input, std::uint32_t bytes) {
    __asm {
        mov edi,output
        mov esi,input
        mov edx,bytes
        mov ecx,edx
        shr ecx,2
        rep movsd
        mov ecx,edx
        and ecx,3
        rep movsb
    }
}
// Native exact-read samples the consumed word between its DWORD and BYTE copies.
std::uint32_t copy_and_sample(void* object, void* output, const void* input, std::uint32_t bytes) {
    std::uint32_t consumed;
    __asm {
        mov edi,output
        mov esi,input
        mov edx,bytes
        mov ecx,edx
        shr ecx,2
        rep movsd
        mov eax,object
        mov eax,[eax+111h]
        mov consumed,eax
        mov ecx,edx
        and ecx,3
        rep movsb
    }
    return consumed;
}
}

// RTS 10007390..100073D5, 70 bytes.
std::uint32_t RtsRawFileOpaque::buffered_position_10007390() {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    auto result=position_10006fc0();
    if (!field<std::uint8_t>(this,0x921)) {
        const auto begin=field<std::uint32_t>(this,0x115);
        const auto end=field<std::uint32_t>(this,0x119);
        const auto consumed=field<std::uint32_t>(this,0x111);
        result+=begin-end+consumed;
    }
    return result;
}

// RTS 10007530..10007657, 296 bytes. The request word changes after each refill.
std::uint32_t RtsRawFileOpaque::read_buffered_10007530(std::uint32_t* volatile output_count,
    void* volatile output, std::uint32_t volatile bytes) {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    *output_count=0;
    if (prepare_100078a0(0)!=1) return 1;
    const auto consumed=field<std::uint32_t>(this,0x111);
    const auto end=field<std::uint32_t>(this,0x119);
    auto remaining=bytes;
    if (static_cast<std::int32_t>(end-consumed-address(this)-0x11d)>=static_cast<std::int32_t>(remaining)) {
        copy_forward(output,pointer(address(this)+consumed+0x11d),remaining);
        field<std::uint32_t>(this,0x111)=consumed+remaining;
        *output_count=remaining;
        return 1;
    }
    std::uint32_t total=0;
    while (remaining && !field<std::uint8_t>(this,0x921)) {
        const auto before=field<std::uint32_t>(this,0x111);
        const auto limit=field<std::uint32_t>(this,0x119);
        auto count=limit-before-address(this)-0x11d;
        if (count>remaining) count=remaining;
        copy_forward(pointer(address(output)+total),pointer(address(this)+before+0x11d),count);
        total+=count;
        auto* count_slot=output_count;
        const auto requested=bytes;
        const auto previous=*reinterpret_cast<volatile std::uint32_t*>(count_slot);
        remaining=requested-count;
        *reinterpret_cast<volatile std::uint32_t*>(count_slot)=previous+count;
        field<std::uint32_t>(this,0x111)=before+count;
        bytes=remaining;
        if (!prepare_100078a0(0)) break;
    }
    return 1;
}

// RTS 10007660..100077AF, 336 bytes. The second public word becomes the output offset.
std::uint32_t RtsRawFileOpaque::read_buffered_exact_10007660(void* volatile output,
    std::uint32_t volatile bytes) {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    auto result=prepare_100078a0(0);
    if (result==1 && !field<std::uint8_t>(this,0x921)) {
        const auto consumed=field<std::uint32_t>(this,0x111);
        const auto end=field<std::uint32_t>(this,0x119);
        auto remaining=bytes;
        if (static_cast<std::int32_t>(end-consumed-address(this)-0x11d)>=static_cast<std::int32_t>(remaining)) {
            copy_forward(output,pointer(address(this)+consumed+0x11d),remaining);
            field<std::uint32_t>(this,0x111)=consumed+remaining;
            result=1;
        } else {
            bytes=0;
            while (remaining) {
                const auto before=field<std::uint32_t>(this,0x111);
                const auto limit=field<std::uint32_t>(this,0x119);
                auto count=limit-before-address(this)-0x11d;
                if (count>remaining) count=remaining;
                const auto total=bytes;
                const auto sampled=copy_and_sample(this,pointer(address(output)+total),pointer(address(this)+before+0x11d),count);
                const auto previous=bytes;
                field<std::uint32_t>(this,0x111)=sampled+count;
                bytes=previous+count;
                remaining-=count;
                if (!remaining) break;
                result=prepare_100078a0(0);
                if (!result) break;
                if (field<std::uint8_t>(this,0x921)) {
                    const auto next_end=field<std::uint32_t>(this,0x119);
                    const auto next_consumed=field<std::uint32_t>(this,0x111);
                    if (static_cast<std::int32_t>(next_end-address(this)-next_consumed-0x11d)<static_cast<std::int32_t>(remaining)) {
                        result=0;
                        break;
                    }
                }
            }
        }
    }
    return field<std::uint8_t>(this,0x921)?0:result;
}

// RTS 100077B0..1000780E, 95 bytes.
std::uint32_t RtsRawFileOpaque::seek_buffered_current_100077b0(std::uint32_t volatile distance) {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    using Position=std::uint32_t (__thiscall*)(void*);
    const auto table=field<const std::uintptr_t*>(this,0);
    reinterpret_cast<Position>(*reinterpret_cast<const volatile std::uintptr_t*>(table+8))(this);
    const auto end=field<std::uint32_t>(this,0x119);
    const auto begin=field<std::uint32_t>(this,0x115);
    const auto consumed=field<std::uint32_t>(this,0x111);
    const auto result=seek_current_100071d0(distance-(end-begin-consumed));
    if (result==1) prepare_100078a0(1);
    return result;
}
// RTS 10007810..1000784F, 64 bytes.
std::uint32_t RtsRawFileOpaque::seek_buffered_end_10007810(std::uint32_t volatile distance) {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    const auto result=seek_end_10007210(distance);
    if (result==1) prepare_100078a0(1);
    return result;
}
// RTS 10007850..1000788F, 64 bytes.
std::uint32_t RtsRawFileOpaque::seek_buffered_start_10007850(std::uint32_t volatile distance) {
    const auto kind=field<std::uint32_t>(this,0x10c);
    if (kind!=0 && kind!=1 && kind!=2) return 0;
    const auto result=seek_start_10007250(distance);
    if (result==1) prepare_100078a0(1);
    return result;
}
// RTS 10007890..10007894, 5 bytes.
std::uint32_t RtsRawFileOpaque::reject_buffered_write_10007890(const void*, std::uint32_t) { return 0; }

// RTS 10005240..1000524A, 11 bytes.
void RtsRawFileOpaque::destroy_buffered_10005240() {
    field<const std::uintptr_t*>(this,0)=rts_file_raw_table_10025250;
    destroy_10006d40();
}
// RTS 10007AF0..10007B11, 34 bytes.
RtsRawFileOpaque* RtsRawFileOpaque::delete_buffered_10007af0(std::uint32_t volatile flags) {
    destroy_buffered_10005240();
    const auto bits=*reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((bits&1) && this) rts_memory_free_1000c5b0(this);
    return this;
}
}
