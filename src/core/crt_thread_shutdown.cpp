#include "crt_thread_shutdown.h"
#include "network/crt_thread.h"

namespace nr2003::core {

// NR2003.exe 006CFAC8, 30 bytes. Preserve the native EAX result.
std::int32_t __cdecl cleanup_thread_tls_006cfac8() {
    delete_crt_locks_006d01ca();
    const DWORD index = crt_tls_index_0075d74c;
    if (index == TLS_OUT_OF_INDEXES) return -1;
    const BOOL result = TlsFree(index);
    crt_tls_index_0075d74c = TLS_OUT_OF_INDEXES;
    return result;
}

}
