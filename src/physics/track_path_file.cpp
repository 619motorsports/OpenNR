#include "track_path_file.h"
#include <intrin.h>

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Main 0050C630, 511 bytes. Temporary allocation replaces the public filename word.
void* __cdecl load_track_path_file_0050c630(const char*, std::int32_t) {
    using U=std::uint32_t;
    using File=nr2003::core::PapyFile;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* volatile output=nullptr;
    File* volatile file;
    volatile U version,rows;
    U count=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0);
    if(mem_allocate_005cfce4(const_cast<void**>(&output),count*28u+64u)==0)return nullptr;
    if(file_open_read_005cfd0e(const_cast<File**>(&file),reinterpret_cast<const char*>(home[0]))==0) {
        const U mode=home[1];
        if(*reinterpret_cast<volatile U*>(reinterpret_cast<U>(track_path_options_0071e7f4)+mode*4u)==2)goto free_output;
        if(*reinterpret_cast<volatile std::uint8_t*>(track_path_loaded_00b8fa7c)) {
            const U table=*reinterpret_cast<volatile U*>(track_notify_rows_00749378);
            void* const target=output;
            const void* const source=*reinterpret_cast<void* volatile*>(table);
            copy_track_path_rows_0050c830(target,source);
        } else {
            seed_track_path_rows_0050c870(output);
        }
        reinterpret_cast<TrackPathGeometry*>(output)->derive_0050bfe0(static_cast<std::int32_t>(mode));
        return output;
    }
    version=0;
    if(file_read_int32_005cfd5c(file,const_cast<U*>(&version))==0||version!=0x10003u)goto close_file;
    rows=0;
    if(file_read_int32_005cfd5c(file,const_cast<U*>(&rows))==0)goto close_file;
    count=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0);
    if(rows!=count)goto close_file;
    if(memory_allocate_temp_005cfeee(reinterpret_cast<void**>(const_cast<U*>(home)),count*24u)==0)goto close_file;
    count=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0);
    {
        File* const current_file=file;
        void* const temporary=reinterpret_cast<void*>(home[0]);
        if(file_read_exact_005cfdb6(current_file,temporary,count*24u)==0)goto free_temporary;
    }
    count=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0);
    if(static_cast<std::int32_t>(count)>0) {
        U row=0,source_offset=0,destination_offset=8;
        do {
            U source=home[0];
            U destination=reinterpret_cast<U>(output);
            U value=*reinterpret_cast<volatile U*>(source+source_offset);
            *reinterpret_cast<volatile U*>(destination+destination_offset)=value;
            source=home[0];destination=reinterpret_cast<U>(output);
            value=*reinterpret_cast<volatile U*>(source+source_offset+4u);
            *reinterpret_cast<volatile U*>(destination+destination_offset+4u)=value;
            source=home[0];destination=reinterpret_cast<U>(output);
            value=*reinterpret_cast<volatile U*>(source+source_offset+8u);
            *reinterpret_cast<volatile U*>(destination+destination_offset+12u)=value;
            ++row;source_offset+=24u;destination_offset+=28u;
            count=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0);
        } while(static_cast<std::int32_t>(row)<static_cast<std::int32_t>(count));
    }
    {
        const U mode=home[1];
        reinterpret_cast<TrackPathGeometry*>(output)->derive_0050bfe0(static_cast<std::int32_t>(mode));
    }
    memory_free_temp_005cfee8(reinterpret_cast<void*>(home[0]));
    file_close_005cfd08(file);
    return output;

free_temporary:
    memory_free_temp_005cfee8(reinterpret_cast<void*>(home[0]));
close_file:
    file_close_005cfd08(file);
free_output:
    memory_free_005cfccc(output);
    return nullptr;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// Main 0050C830..0050C868; copy seven words forward, including overlapping rows.
void __cdecl copy_track_path_rows_0050c830(void* output, const void* source) {
    auto* dst = static_cast<volatile std::uint32_t*>(output) + 2;
    auto* src = static_cast<const volatile std::uint32_t*>(source) + 2;
    auto& count = *reinterpret_cast<volatile std::int32_t*>(track_frame_row_00b8faa0);
    for (std::int32_t row = 0; row < count; ++row) {
        for (unsigned word = 0; word < 7; ++word) dst[word] = src[word];
        dst += 7;
        src += 7;
    }
}

// Main 0050C870..0050C8A7.
void __cdecl seed_track_path_rows_0050c870(void* output) {
    auto* dst = static_cast<volatile std::uint32_t*>(output);
    auto& count = *reinterpret_cast<volatile std::int32_t*>(track_frame_row_00b8faa0);
    for (std::int32_t row = 0; row < count; ++row) {
        dst[2] = 0x41200000;
        dst[3] = 0;
        dst[5] = 0;
        dst += 7;
    }
}

// Main 0050C8B0..0050C8C1.
__declspec(naked) void __cdecl delete_track_path_0050c8b0(void*) {
    __asm {
        mov eax, [esp+4]
        test eax, eax
        jz done
        mov [esp+4], eax
        jmp memory_free_005cfccc
    done:
        ret
    }
}
}
