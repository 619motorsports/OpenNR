#include "lap_time_class_crt.h"

namespace nr2003::menus {

namespace {

using InterlockedFn = std::int32_t(__stdcall*)(volatile std::int32_t*);
using MultiByteToWideCharFn = int(__stdcall*)(std::uint32_t, std::uint32_t, const char*, int, std::uint16_t*, int);
using WideCharToMultiByteFn = int(__stdcall*)(std::uint32_t, std::uint32_t, const std::uint16_t*, int, char*, int, const char*, int*);
using GetLastErrorFn = std::uint32_t(__stdcall*)();
using CrtLockFn = void(__cdecl*)(int);
using CrtErrnoFn = int*(__cdecl*)();
using CrtStrlenFn = std::uint32_t(__cdecl*)(const char*);

inline InterlockedFn interlocked_increment() {
    return *reinterpret_cast<const volatile InterlockedFn*>(lap_crt_data_006e91f0);
}
inline InterlockedFn interlocked_decrement() {
    return *reinterpret_cast<const volatile InterlockedFn*>(lap_crt_data_006e91f4);
}
inline MultiByteToWideCharFn multibyte_to_wide() {
    return *reinterpret_cast<const volatile MultiByteToWideCharFn*>(lap_crt_data_006e9200);
}
inline WideCharToMultiByteFn wide_to_multibyte() {
    return *reinterpret_cast<const volatile WideCharToMultiByteFn*>(lap_crt_data_006e91dc);
}
inline GetLastErrorFn get_last_error() {
    return *reinterpret_cast<const volatile GetLastErrorFn*>(lap_crt_data_006e9278);
}
inline void crt_lock(int lock_id) {
    reinterpret_cast<CrtLockFn>(&lap_crt_provider_006d0236)(lock_id);
}
inline void crt_unlock(int lock_id) {
    reinterpret_cast<CrtLockFn>(&lap_crt_provider_006d0297)(lock_id);
}
inline int* crt_errno() {
    return reinterpret_cast<CrtErrnoFn>(&lap_crt_provider_006d0586)();
}
inline std::uint32_t crt_strlen(const char* s) {
    return reinterpret_cast<CrtStrlenFn>(&lap_crt_provider_006cbb00)(s);
}

inline std::uint32_t locale_id() {
    return *reinterpret_cast<const volatile std::uint32_t*>(lap_crt_data_00f9f3a8);
}
inline std::uint32_t locale_codepage() {
    return *reinterpret_cast<const volatile std::uint32_t*>(lap_crt_data_00f9f3b8);
}
inline std::int32_t multibyte_max_width() {
    return *reinterpret_cast<const volatile std::int32_t*>(lap_crt_data_0075d45c);
}

} // namespace

// Main 006C638E, 93 bytes.
std::uint32_t __cdecl lap_crt_bytes_to_wide_locked_006c638e(std::uint32_t dest, std::uint32_t src, std::uint32_t count) {
    auto* readers = reinterpret_cast<volatile std::int32_t*>(lap_crt_data_00faec90);
    interlocked_increment()(readers);
    auto dec = interlocked_decrement();
    bool use_crt_lock = false;
    if (*reinterpret_cast<const volatile std::int32_t*>(lap_crt_data_00faec8c) != 0) {
        dec(readers);
        crt_lock(0x13);
        use_crt_lock = true;
    }
    const std::uint32_t result = lap_crt_bytes_to_wide_006c63eb(dest, src, count);
    if (use_crt_lock) {
        crt_unlock(0x13);
    } else {
        dec(readers);
    }
    return result;
}

// Main 006C63EB, 256 bytes.
std::uint32_t __cdecl lap_crt_bytes_to_wide_006c63eb(std::uint32_t dest_addr, std::uint32_t src_addr, std::uint32_t count) {
    auto* dest = reinterpret_cast<std::uint16_t*>(dest_addr);
    const auto* src = reinterpret_cast<const char*>(src_addr);

    if (dest == nullptr) {
        if (locale_id() == 0) {
            return crt_strlen(src);
        }
        const int needed = multibyte_to_wide()(locale_codepage(), 9u, src, -1, nullptr, 0);
        if (needed == 0) {
            *crt_errno() = 42;
            return UINT32_MAX;
        }
        return static_cast<std::uint32_t>(needed - 1);
    }

    if (count == 0) return 0;

    if (locale_id() == 0) {
        std::uint32_t i = 0;
        while (i < count) {
            const auto byte = static_cast<std::uint8_t>(src[i]);
            dest[i] = byte;
            if (byte == 0) break;
            ++i;
        }
        return i;
    }

    auto convert = multibyte_to_wide();
    int written = convert(locale_codepage(), 9u, src, -1, dest, static_cast<int>(count));
    if (written != 0) {
        return static_cast<std::uint32_t>(written - 1);
    }
    if (get_last_error()() != 0x7Au) {
        *crt_errno() = 42;
        return UINT32_MAX;
    }

    const auto* ctype = *reinterpret_cast<const std::uint8_t* const volatile*>(lap_crt_data_0075d250);
    const char* cursor = src;
    std::uint32_t remaining = count;
    while (remaining > 0) {
        const auto byte = static_cast<std::uint8_t>(*cursor);
        if (byte == 0) break;
        if ((ctype[2u * byte + 1u] & 0x80u) != 0) {
            ++cursor;
        }
        ++cursor;
        --remaining;
    }

    const int byte_len = static_cast<int>(cursor - src);
    written = convert(locale_codepage(), 1u, src, byte_len, dest, static_cast<int>(count));
    if (written == 0) {
        *crt_errno() = 42;
        return UINT32_MAX;
    }
    return static_cast<std::uint32_t>(written);
}

// Main 006CF839, 93 bytes.
std::uint32_t __cdecl lap_crt_wide_to_bytes_locked_006cf839(std::uint32_t dest, std::uint32_t src, std::uint32_t count) {
    auto* readers = reinterpret_cast<volatile std::int32_t*>(lap_crt_data_00faec90);
    interlocked_increment()(readers);
    auto dec = interlocked_decrement();
    bool use_crt_lock = false;
    if (*reinterpret_cast<const volatile std::int32_t*>(lap_crt_data_00faec8c) != 0) {
        dec(readers);
        crt_lock(0x13);
        use_crt_lock = true;
    }
    const std::uint32_t result = lap_crt_wide_to_bytes_006cf896(dest, src, count);
    if (use_crt_lock) {
        crt_unlock(0x13);
    } else {
        dec(readers);
    }
    return result;
}

// Main 006CF896, 431 bytes.
std::uint32_t __cdecl lap_crt_wide_to_bytes_006cf896(std::uint32_t dest_addr, std::uint32_t src_addr, std::uint32_t count) {
    auto* dest = reinterpret_cast<char*>(dest_addr);
    const auto* src = reinterpret_cast<const std::uint16_t*>(src_addr);
    int used_default = 0;

    if (dest == nullptr) {
        if (locale_id() == 0) {
            return lap_crt_wide_length_006c5c1a(src_addr);
        }
        const int needed = wide_to_multibyte()(locale_codepage(), 0x220u, src, -1, nullptr, 0, nullptr, &used_default);
        if (needed == 0 || used_default != 0) {
            *crt_errno() = 42;
            return UINT32_MAX;
        }
        return static_cast<std::uint32_t>(needed - 1);
    }

    if (count == 0) return 0;

    if (locale_id() == 0) {
        std::uint32_t i = 0;
        while (i < count) {
            if (src[i] > 0xFFu) {
                *crt_errno() = 42;
                return UINT32_MAX;
            }
            dest[i] = static_cast<char>(src[i] & 0xFFu);
            if (src[i] == 0) break;
            ++i;
        }
        return i;
    }

    auto convert = wide_to_multibyte();
    if (multibyte_max_width() == 1) {
        if (count > 0) {
            count = lap_crt_bounded_wide_length_006cfa45(src_addr, count);
        }
        const int written = convert(locale_codepage(), 0x220u, src, static_cast<int>(count),
            dest, static_cast<int>(count), nullptr, &used_default);
        if (written == 0 || used_default != 0) {
            *crt_errno() = 42;
            return UINT32_MAX;
        }
        if (dest[written - 1] == '\0') {
            return static_cast<std::uint32_t>(written - 1);
        }
        return static_cast<std::uint32_t>(written);
    }

    const int written = convert(locale_codepage(), 0x220u, src, -1, dest, static_cast<int>(count), nullptr, &used_default);
    if (written != 0) {
        if (used_default != 0) {
            *crt_errno() = 42;
            return UINT32_MAX;
        }
        return static_cast<std::uint32_t>(written - 1);
    }
    if (used_default != 0 || get_last_error()() != 0x7Au) {
        *crt_errno() = 42;
        return UINT32_MAX;
    }

    std::uint32_t total = 0;
    const std::uint16_t* cursor = src;
    char temp[2]{};
    while (total < count) {
        const int step = convert(locale_codepage(), 0u, cursor, 1, temp, multibyte_max_width(), nullptr, &used_default);
        if (step == 0 || used_default != 0) {
            *crt_errno() = 42;
            return UINT32_MAX;
        }
        if (total + static_cast<std::uint32_t>(step) > count) break;
        for (int j = 0; j < step; ++j) {
            dest[total] = temp[j];
            if (temp[j] == '\0') return total;
            ++total;
        }
        ++cursor;
    }
    return total;
}

// Main 006CFA45, 47 bytes.
std::uint32_t __cdecl lap_crt_bounded_wide_length_006cfa45(std::uint32_t src_addr, std::uint32_t max_count) {
    const auto* start = reinterpret_cast<const std::uint16_t*>(src_addr);
    const std::uint16_t* cursor = start;
    std::uint32_t remaining = max_count;
    while (remaining != 0) {
        if (*cursor == 0) {
            return static_cast<std::uint32_t>(cursor - start) + 1u;
        }
        ++cursor;
        --remaining;
    }
    return max_count;
}

} // namespace nr2003::menus
