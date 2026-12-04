#pragma once
#include "track_model_region_morph.h"
#include "rts_persistent_fields.h"
#include "rts_memory_allocate_internal.h"

namespace nr::physics::region_morph_detail {
using U = std::uint32_t;
using namespace persistent_detail;
inline bool positive(U n) { return static_cast<std::int32_t>(n) > 0; }
inline volatile U* words(void* p) { return static_cast<volatile U*>(p); }
inline U allocate_at(volatile U* output, U bytes, void* packet) {
    word(packet, 4) = bytes;
    word(packet) = address(const_cast<U*>(output));
    const auto status = rts_memory_allocate_from_home(words(packet));
    const auto raw = output[0];
    return static_cast<int>(status) ? raw : 0;
}
inline U allocate_count_at(void* home, U count, U stride) {
    word(home) = count;
    return allocate_at(words(home), count * stride, add(home, -12));
}
inline void copy_words(U target, U source, U count) {
    while (count--) {
        word(pointer(target)) = word(pointer(source));
        target += 4;
        source += 4;
    }
}
U __cdecl copy_record_body(void*, volatile U*, void*);
U __cdecl remap_record_body(void*, volatile U*, void*);
}
