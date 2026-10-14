#include "filter_startup.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_filter_pointer() {
    unsigned char storage[20], expected[20];
    void* end = storage + sizeof(storage);
    std::memset(storage, 0xA5, sizeof(storage));
    std::memcpy(expected, storage, sizeof(storage));
    fix_filter_pointers_004e34f0(nullptr, end);
    assert(std::memcmp(storage, expected, sizeof(storage)) == 0);
    std::memcpy(expected + 9, &end, sizeof(end));
    fix_filter_pointers_004e34f0(storage + 1, end);
    assert(std::memcmp(storage, expected, sizeof(storage)) == 0);
    end = nullptr;
    std::memcpy(expected + 9, &end, sizeof(end));
    fix_filter_pointers_004e34f0(storage + 1, end);
    assert(std::memcmp(storage, expected, sizeof(storage)) == 0);
}

}
