#include "context_protected.h"

#include <cassert>

namespace nr2003::network {

void check_context_protected_data() {
    assert(protected_pool_00f6eafc.cell_width == 0);
    assert(protected_pool_00f6eafc.bucket_count == 0);
    assert(protected_pool_00f6eafc.buckets == nullptr);
    assert(protected_pool_ready_00f7212a == 0);
    assert(reinterpret_cast<std::uintptr_t>(protected_pool_storage_00f70918) % 4 == 0);
    for (auto byte : protected_pool_storage_00f70918) assert(byte == 0);
}

}
