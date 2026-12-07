#include "../platform/msvc_alias.h"
#include "tapi_service.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(OVERLAPPED, Internal) == 0), "");
NR_ASSERT_LAYOUT_32((sizeof(OVERLAPPED) == 20), "");

void __cdecl poll_comm_completion_005cb510(std::uint8_t* record) {
    if (record[7] == 1) {
        if (read_tapi_field<std::uint32_t>(record, 8) == 0x103) return;
        DWORD transferred = 0;
        if (!GetOverlappedResult(read_tapi_field<HANDLE>(record, 2),
                reinterpret_cast<OVERLAPPED*>(record + 8), &transferred, FALSE)) {
            GetLastError();
            return;
        }
        record[7] = 0;
    }
    record[6] = 1;
}

}
