#include "crt_seh.h"

#include <cassert>

namespace nr2003::core {

void check_crt_seh_data() {
    for (const auto value : crt_seh_notification_0075cf10) assert(value == 0);
    EXCEPTION_RECORD record{};
    std::uint32_t registration = 0x12345678;
    for (std::uint32_t flags = 0; flags != 16; ++flags) {
        record.ExceptionFlags = flags;
        void* dispatch = reinterpret_cast<void*>(0x87654321);
        const auto result = crt_seh_guard_006c8058(&record, &registration, nullptr, &dispatch);
        assert(result == ((flags & 6) ? 3 : 1));
        assert(dispatch == ((flags & 6) ? &registration : reinterpret_cast<void*>(0x87654321)));
        assert(registration == 0x12345678);
    }
}

}
