#include "crt_stream_open.h"
#include "crt_formatted_output.h"

namespace nr2003::core {
namespace {
CrtStream* volatile& slot(CrtStream** table, std::uint32_t index) {
    return *reinterpret_cast<CrtStream* volatile*>(reinterpret_cast<std::uintptr_t>(table)+index*4u);
}
std::uint8_t flags_byte(CrtStream* file) {
    return *reinterpret_cast<volatile std::uint8_t*>(&file->flags);
}
CRITICAL_SECTION* stream_lock(CrtStream* file) {
    return reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(file)+32u);
}
}

// Main 006D3CE4..006D3DAB, 200 bytes. Every lock/allocation edge can change the table.
CrtStream* __cdecl crt_find_free_stream_006d3ce4() {
    CrtStream* selected=nullptr;
    crt_lock_006d0236(2);
    std::uint32_t index=0;
    if (crt_stream_count_00fafca0>0) {
        do {
            auto* file=slot(crt_stream_table_00faec94,index);
            if (!file) {
                auto* allocated=static_cast<CrtStream*>(crt_allocate_006c683a(0x38));
                slot(crt_stream_table_00faec94,index)=allocated;
                file=slot(crt_stream_table_00faec94,index);
                if (file) {
                    InitializeCriticalSection(stream_lock(file));
                    EnterCriticalSection(stream_lock(slot(crt_stream_table_00faec94,index)));
                    selected=slot(crt_stream_table_00faec94,index);
                }
                break;
            }
            if ((flags_byte(file)&0x83u)==0) {
                crt_lock_stream_index_006c7cbb(static_cast<std::int32_t>(index),file);
                auto* table=crt_stream_table_00faec94;
                file=slot(table,index);
                if ((flags_byte(file)&0x83u)==0) {
                    selected=slot(table,index);
                    break;
                }
                crt_unlock_stream_index_006c7d0d(static_cast<std::int32_t>(index),file);
            }
            ++index;
        } while (static_cast<std::int32_t>(index)<crt_stream_count_00fafca0);
    }
    if (selected) {
        auto* words=reinterpret_cast<volatile std::uint32_t*>(selected);
        words[4]|=UINT32_MAX;
        words[1]=0;
        words[3]=0;
        words[2]=0;
        words[0]=0;
        words[7]=0;
    }
    crt_unlock_006d0297(2);
    return selected;
}

}
