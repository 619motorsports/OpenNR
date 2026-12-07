#include "../platform/ptr32.h"
#include "session_result_native_construction.h"
#include <intrin.h>
namespace nr2003::network {
// Main 005C1F00, 21 bytes. Sequential accesses preserve overlapping records.
void* __thiscall SessionInterfaceCopy::pair_005c1f00(const void* source) {
    auto* input=static_cast<const volatile std::uint32_t*>(source);
    auto* output=reinterpret_cast<volatile std::uint32_t*>(this);
    output[1]=input[1];
    output[2]=input[2];
    return this;
}

// Main 005C14C0, 526 bytes. Sparse rows skip their third DWORD.
void* __thiscall SessionInterfaceCopy::simulation_005c14c0(const void* source) {
    auto* input=static_cast<const volatile std::uint8_t*>(source);
    auto* output=reinterpret_cast<volatile std::uint8_t*>(this);
    const auto copy_word=[input,output](std::uint32_t offset) {
        *reinterpret_cast<volatile std::uint32_t*>(output+offset)=
            *reinterpret_cast<const volatile std::uint32_t*>(input+offset);
    };
    for (std::uint32_t offset=4;offset<0x24;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x24;offset<0x224;++offset) output[offset]=input[offset];
    copy_word(0x224);
    for (std::uint32_t offset=0x228;offset<0x428;++offset) output[offset]=input[offset];
    copy_word(0x428);
    copy_word(0x42c);
    for (std::uint32_t row=0;row<48;++row) {
        const auto offset=0x434u+row*12;
        copy_word(offset);
        copy_word(offset+4);
    }
    for (std::uint32_t row=0;row<48;++row) {
        const auto offset=0x674u+row*12;
        copy_word(offset);
        copy_word(offset+4);
    }
    for (std::uint32_t offset=0x8b0;offset<0x910;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0x910;offset<0x9d0;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x9d0;offset<0xc10;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0xc10;offset<0x10c0;offset+=4) copy_word(offset);
    return this;
}

// Main 005C16D0, 738 bytes. Byte, WORD, and DWORD lanes retain their widths.
void* __thiscall SessionInterfaceCopy::race_005c16d0(const void* source) {
    auto* input=static_cast<const volatile std::uint8_t*>(source);
    auto* output=reinterpret_cast<volatile std::uint8_t*>(this);
    const auto copy_word=[input,output](std::uint32_t offset) {
        *reinterpret_cast<volatile std::uint32_t*>(output+offset)=
            *reinterpret_cast<const volatile std::uint32_t*>(input+offset);
    };
    for (std::uint32_t offset=4;offset<0x24;offset+=4) copy_word(offset);
    output[0x24]=input[0x24];
    for (std::uint32_t row=0;row<12;++row) {
        const auto offset=0x29u+row*12;
        copy_word(offset);
        copy_word(offset+4);
    }
    copy_word(0xb5);
    copy_word(0xb9);
    copy_word(0xc1);
    copy_word(0xc5);
    *reinterpret_cast<volatile std::uint16_t*>(output+0xc9)=
        *reinterpret_cast<const volatile std::uint16_t*>(input+0xc9);
    for (std::uint32_t offset=0xcb;offset<0x15c;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0x15c;offset<0x8dc;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x8dc;offset<0x90c;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0x90c;offset<0x1be0;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x1be0;offset<0x1c40;offset+=2)
        *reinterpret_cast<volatile std::uint16_t*>(output+offset)=
            *reinterpret_cast<const volatile std::uint16_t*>(input+offset);
    for (std::uint32_t offset=0x1c40;offset<0x2540;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0x2540;offset<0x3d40;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x3d40;offset<0x3d70;++offset) output[offset]=input[offset];
    for (std::uint32_t offset=0x3d70;offset<0x3ef0;offset+=4) copy_word(offset);
    for (std::uint32_t offset=0x3ef0;offset<0x3f50;++offset) output[offset]=input[offset];
    return this;
}

// Main 005C19C0, 209 bytes. Sparse records retain their skipped DWORDs.
void* __thiscall SessionInterfaceCopy::named_005c19c0(const void* source) {
    auto* input=static_cast<const volatile std::uint8_t*>(source);
    auto* output=reinterpret_cast<volatile std::uint8_t*>(this);
    const auto copy_word=[input,output](std::uint32_t offset) {
        *reinterpret_cast<volatile std::uint32_t*>(output+offset)=
            *reinterpret_cast<const volatile std::uint32_t*>(input+offset);
    };
    for (std::uint32_t offset=4;offset<0x2c;offset+=4) copy_word(offset);
    *reinterpret_cast<volatile std::uint16_t*>(output+0x2c)=
        *reinterpret_cast<const volatile std::uint16_t*>(input+0x2c);
    for (std::uint32_t row=0;row<5;++row) {
        const auto offset=0x2eu+row*12;
        copy_word(offset);
        copy_word(offset+4);
    }
    for (std::uint32_t offset=0x66;offset<0x1e6;offset+=4) copy_word(offset);
    output[0x1e6]=input[0x1e6];
    for (std::uint32_t offset=0x1e7;offset<0x247;offset+=2)
        *reinterpret_cast<volatile std::uint16_t*>(output+offset)=
            *reinterpret_cast<const volatile std::uint16_t*>(input+offset);
    return this;
}

// Main 005C1AA0, 281 bytes. The source argument home becomes the live chunk counter.
__declspec(noinline) void* __thiscall SessionInterfaceCopy::model_005c1aa0(const void*) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U source=home[0];
    const U target=nr::platform::ptr_to_u32(this);
    const auto copy_word=[source,target](U offset) {
        *reinterpret_cast<volatile U*>(target+offset)=
            *reinterpret_cast<const volatile U*>(source+offset);
    };
    const auto copy_byte=[source,target](U offset) {
        *reinterpret_cast<volatile std::uint8_t*>(target+offset)=
            *reinterpret_cast<const volatile std::uint8_t*>(source+offset);
    };
    const auto copy_chunks=[home,copy_word](U offset,U count) {
        home[0]=count;
        U remaining;
        do {
            const U current=offset;
            offset+=0x208;
            for (U within=0;within<0x208;within+=4) copy_word(current+within);
            remaining=home[0]-1u;
            home[0]=remaining;
        } while (remaining);
    };
    for (U offset=4;offset<0x2c;offset+=4) copy_word(offset);
    copy_chunks(0x2c,9);
    for (U offset=0x1274;offset<0x127d;++offset) copy_byte(offset);
    copy_byte(0x127d);
    copy_word(0x127e);
    copy_word(0x1282);
    copy_byte(0x1286);
    copy_chunks(0x1287,44);
    for (U offset=0x6be7;offset<0x10327;++offset) copy_byte(offset);
    copy_byte(0x10327);
    return this;
}

// Main 005C1BC0, 63 bytes. Each store precedes the next source read.
void* __thiscall SessionInterfaceCopy::session_005c1bc0(const void* source) {
    auto* input=static_cast<const volatile std::uint32_t*>(source);
    auto* output=reinterpret_cast<volatile std::uint32_t*>(this);
    output[1]=input[1];
    output[2]=input[2];
    output[3]=input[3];
    output[4]=input[4];
    output[5]=input[5];
    output[6]=input[6];
    output[7]=input[7];
    output[8]=input[8];
    output[9]=input[9];
    return this;
}

}
