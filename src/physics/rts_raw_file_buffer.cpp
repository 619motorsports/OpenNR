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

// RTS 10007660..100077AF, 336 bytes. Keep the public offset and nested refill packet.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t RtsRawFileOpaque::read_buffered_exact_10007660(void* volatile output,
    std::uint32_t volatile bytes){
    __asm {
        push ecx
        push ebx
        mov ebx, ecx
        mov eax, dword ptr [ebx + 0x10c]
        test eax, eax
        je native_1000767c
        cmp eax, 0x1
        je native_1000767c
        cmp eax, 0x2
        jne native_1000779b
    native_1000767c:
        push ebp
        push esi
        push edi
        push 0x0
        mov ecx, ebx
        call RtsRawFileOpaque::prepare_100078a0
        cmp eax, 0x1
        mov dword ptr [esp + 0x10], eax
        jne native_1000778e
        mov cl, byte ptr [ebx + 0x921]
        test cl, cl
        jne native_1000778e
        mov edx, dword ptr [ebx + 0x111]
        mov ecx, dword ptr [ebx + 0x119]
        mov ebp, dword ptr [esp + 0x1c]
        sub ecx, edx
        sub ecx, ebx
        sub ecx, 0x11d
        cmp ecx, ebp
        jl native_100076ee
        mov edi, dword ptr [esp + 0x18]
        mov ecx, ebp
        mov eax, ecx
        lea esi, [edx + ebx + 0x11d]
        shr ecx, 0x2
        rep movsd
        mov ecx, eax
        mov eax, 0x1
        and ecx, 0x3
        add edx, ebp
        rep movsb
        mov dword ptr [ebx + 0x111], edx
        jmp native_1000778e
    native_100076ee:
        test ebp, ebp
        mov dword ptr [esp + 0x1c], 0x0
        jbe native_1000778e
    native_100076fe:
        mov eax, dword ptr [ebx + 0x111]
        mov edx, dword ptr [ebx + 0x119]
        sub edx, eax
        sub edx, ebx
        sub edx, 0x11d
        cmp edx, ebp
        jbe native_1000771a
        mov edx, ebp
    native_1000771a:
        mov edi, dword ptr [esp + 0x1c]
        lea esi, [eax + ebx + 0x11d]
        mov eax, dword ptr [esp + 0x18]
        mov ecx, edx
        add edi, eax
        mov eax, ecx
        shr ecx, 0x2
        rep movsd
        mov ecx, eax
        mov eax, dword ptr [ebx + 0x111]
        and ecx, 0x3
        add eax, edx
        rep movsb
        mov ecx, dword ptr [esp + 0x1c]
        mov dword ptr [ebx + 0x111], eax
        add ecx, edx
        sub ebp, edx
        mov dword ptr [esp + 0x1c], ecx
        je native_100077a2
        push 0x0
        mov ecx, ebx
        call RtsRawFileOpaque::prepare_100078a0
        test eax, eax
        mov dword ptr [esp + 0x10], eax
        je native_1000778e
        mov cl, byte ptr [ebx + 0x921]
        test cl, cl
        je native_100077a6
        mov ecx, dword ptr [ebx + 0x119]
        mov edi, dword ptr [ebx + 0x111]
        sub ecx, ebx
        sub ecx, edi
        sub ecx, 0x11d
        cmp ecx, ebp
        jge native_100077a6
        xor eax, eax
    native_1000778e:
        mov cl, byte ptr [ebx + 0x921]
        pop edi
        pop esi
        pop ebp
        test cl, cl
        je native_1000779d
    native_1000779b:
        xor eax, eax
    native_1000779d:
        pop ebx
        pop ecx
        ret 0x8
    native_100077a2:
        mov eax, dword ptr [esp + 0x10]
    native_100077a6:
        test ebp, ebp
        ja native_100076fe
        jmp native_1000778e
    }
}
#pragma runtime_checks("", restore)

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

// RTS 10005240, 11 bytes. Preserve the original public words and call packets.
__declspec(naked) void RtsRawFileOpaque::destroy_buffered_10005240() {
    __asm {
        mov dword ptr [ecx], offset rts_file_raw_table_10025250
        jmp RtsRawFileOpaque::destroy_10006d40
    }
}

// RTS 10007AF0, 34 bytes. Preserve the original public words and call packets.
__declspec(naked) RtsRawFileOpaque* RtsRawFileOpaque::delete_buffered_10007af0(std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call RtsRawFileOpaque::destroy_buffered_10005240
        test byte ptr [esp + 08h], 01h
        je L10007b0c
        test esi, esi
        je L10007b0c
        push esi
        call rts_memory_free_1000c5b0
        add esp, 04h
    L10007b0c:
        mov eax, esi
        pop esi
        ret 04h
    }
}


}
