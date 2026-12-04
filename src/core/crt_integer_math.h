#pragma once

#include <cstdint>

namespace nr2003::core {

std::uint64_t __stdcall multiply_unsigned64_006c69f0(std::uint64_t, std::uint64_t);
std::uint64_t __stdcall divide_unsigned64_006c6980(std::uint64_t, std::uint64_t);
std::uint64_t __stdcall remainder_unsigned64_006c82d0(std::uint64_t, std::uint64_t);
std::int64_t __stdcall divide_signed64_006c6b50(std::int64_t, std::int64_t);
void check_crt_unsigned_multiply();
void check_crt_unsigned_divide();
void check_crt_unsigned_remainder();
void check_crt_signed_divide();

}
