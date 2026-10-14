#include "ogl_exception_runtime.h"

#include <cassert>

namespace nr::graphics {

void check_ogl_unwind_guard() {
    assert(ogl_jump_record_10074f30.signature == 0x19930520);
    assert(ogl_jump_record_10074f30.target == nullptr);
    assert(ogl_jump_record_10074f30.code == 0);
    assert(ogl_jump_record_10074f30.frame == nullptr);
    EXCEPTION_RECORD record{};
    std::uint32_t payload = 17;
    unsigned char original = 0;
    for (std::uint32_t flags = 0; flags != 32; ++flags) {
        record.ExceptionFlags = flags;
        void* dispatch = &original;
        const auto result = guard_ogl_unwind_100619d0(&record, &payload, nullptr, &dispatch);
        assert(result == ((flags & 6) ? 3 : 1));
        assert(dispatch == ((flags & 6) ? static_cast<void*>(&payload) : &original));
        assert(payload == 17);
        assert(original == 0);
    }
}

}
