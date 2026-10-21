#include "rts_archive_hash_insert.h"
#include "rts_persistent_fields.h"
#include "rts_profile.h"

namespace nr::physics {
using namespace persistent_detail;
void __thiscall RtsArchiveHashView::free_table_100022f0() {
    for (std::uint32_t index = 0; index != 0x1000; ++index) {
        auto* node = pointer(word(this, index * 4u));
        while (node != nullptr) {
            auto* next = pointer(word(node, 8));
            rts_memory_free_1000c5b0(node);
            node = next;
        }
    }
    for (std::uint32_t index = 0; index != 0x1000; ++index) word(this, index * 4u) = 0;
}
}
