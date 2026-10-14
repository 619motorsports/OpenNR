#include "audio_backend_two.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_backend_two_pool() {
    const auto saved = backend_two_storage_00acc98c;
    auto& storage = backend_two_storage_00acc98c;
    std::memset(&storage, 0xA5, sizeof(storage));
    initialize_backend_two_pool_004f3c30();
    assert(storage.begin == reinterpret_cast<std::uint8_t*>(storage.entries));
    assert(storage.bytes == 8 && storage.stride == 4);
    assert(storage.first == &storage.entries[0] && storage.last == &storage.entries[1]);
    assert(storage.entries[0].table == reinterpret_cast<void**>(&storage.entries[1]));
    assert(storage.entries[1].table == nullptr);
    auto* first = allocate_backend_two_004f3d70(4);
    assert(first == &storage.entries[0]);
    assert(allocate_backend_two_004f3d70(4) == nullptr);
    free_backend_two_004f3d90(first, 4);
    assert(storage.last == first);
    assert(storage.entries[1].table == reinterpret_cast<void**>(first));
    assert(first->table == reinterpret_cast<void**>(&storage.entries[1]));
    assert(allocate_backend_two_004f3d70(4) == &storage.entries[1]);
    assert(allocate_backend_two_004f3d70(4) == nullptr);
    std::memcpy(&storage, &saved, sizeof(storage));
}

}
