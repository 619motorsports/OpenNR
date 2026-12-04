#pragma once

#include "series_selection.h"
#include "task_scheduler.h"
#include "crt_startup.h"

namespace nr2003::core {

extern std::uint32_t locale_identifier_00f9f3a8;
extern volatile LONG locale_writers_00faec8c;
extern volatile LONG locale_readers_00faec90;
std::int32_t __cdecl locale_lower_006c62c3(std::int32_t);
const char* __cdecl find_character_006c6190(const char*, std::int32_t);
const char* __cdecl find_last_character_006c5b20(const char*, std::int32_t);
void* __cdecl find_byte_006c7500(const void*, std::int32_t, std::uint32_t);
std::int32_t __cdecl compare_n_006c4fe0(const char*, const char*, std::size_t);

namespace string_detail {
constexpr int fold_ascii(int byte) {
    return byte >= 'A' && byte <= 'Z' ? byte + 32 : byte;
}

inline int compare_ascii(const char* left, const char* right) {
    for (;;) {
        auto rhs = static_cast<unsigned char>(*right++);
        auto lhs = static_cast<unsigned char>(*left++);
        if (lhs != rhs) {
            lhs = static_cast<unsigned char>(fold_ascii(lhs));
            rhs = static_cast<unsigned char>(fold_ascii(rhs));
            if (lhs != rhs) return lhs < rhs ? -1 : 1;
        }
        if (!rhs) return 0;
    }
}

template<int (__cdecl* Lower)(int)>
int compare_locale(const char* left, const char* right) {
    int rhs = 0xff;
    int lhs = 0;
    while (rhs & 0xff) {
        // The native byte reads keep the high bytes from the last mapping.
        rhs = (rhs & ~0xff) | static_cast<unsigned char>(*right++);
        lhs = (lhs & ~0xff) | static_cast<unsigned char>(*left++);
        if (static_cast<unsigned char>(lhs) != static_cast<unsigned char>(rhs)) {
            lhs = Lower(lhs);
            rhs = Lower(rhs);
            const auto a = static_cast<unsigned char>(lhs);
            const auto b = static_cast<unsigned char>(rhs);
            if (a != b) return a < b ? -1 : 1;
        }
    }
    return rhs;
}
}

void check_crt_string_search();

}

namespace nr2003::server {
const char* __cdecl find_string_006c5420(const char*, const char*);
}
