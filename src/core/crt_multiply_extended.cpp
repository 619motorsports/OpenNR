#include "crt_float_producer.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006D940A (__ld12mul): multiply two 12-byte extended floats in place.
void __cdecl crt_multiply_extended_006d940a(void *lhs_ptr,
                                            const void *rhs_ptr) {
  auto *const lhs = static_cast<std::uint8_t *>(lhs_ptr);
  const auto *const rhs = static_cast<const std::uint8_t *>(rhs_ptr);

  const std::uint16_t lhs_exp_raw =
      *reinterpret_cast<const std::uint16_t *>(lhs + 0x0a);
  const std::uint16_t rhs_exp_raw =
      *reinterpret_cast<const std::uint16_t *>(rhs + 0x0a);
  const std::uint16_t sign = (lhs_exp_raw ^ rhs_exp_raw) & 0x8000U;
  const std::uint16_t lhs_exp = lhs_exp_raw & 0x7fffU;
  const std::uint16_t rhs_exp = rhs_exp_raw & 0x7fffU;
  std::int32_t exp_sum = static_cast<std::int32_t>(lhs_exp) +
                         static_cast<std::int32_t>(rhs_exp);

  auto write_infinity = [&]() {
    *reinterpret_cast<std::uint32_t *>(lhs + 0x00) = 0U;
    *reinterpret_cast<std::uint32_t *>(lhs + 0x04) = 0U;
    *reinterpret_cast<std::uint32_t *>(lhs + 0x08) =
        (sign != 0U ? 0x80000000U : 0U) + 0x7fff8000U;
  };
  auto write_zero = [&]() {
    *reinterpret_cast<std::uint32_t *>(lhs + 0x00) = 0U;
    *reinterpret_cast<std::uint32_t *>(lhs + 0x04) = 0U;
    *reinterpret_cast<std::uint32_t *>(lhs + 0x08) = 0U;
  };

  if (lhs_exp >= 0x7fffU || rhs_exp >= 0x7fffU ||
      static_cast<std::uint16_t>(exp_sum) > 0xbffdU) {
    write_infinity();
    return;
  }
  if (static_cast<std::uint16_t>(exp_sum) <= 0x3fbfU) {
    write_zero();
    return;
  }

  if (lhs_exp == 0U) {
    ++exp_sum;
    if ((*reinterpret_cast<const std::uint32_t *>(lhs + 0x08) & 0x7fffffffU) ==
            0U &&
        *reinterpret_cast<const std::uint32_t *>(lhs + 0x04) == 0U &&
        *reinterpret_cast<const std::uint32_t *>(lhs + 0x00) == 0U) {
      *reinterpret_cast<std::uint16_t *>(lhs + 0x0a) = 0U;
      return;
    }
  }
  if (rhs_exp == 0U) {
    ++exp_sum;
    if ((*reinterpret_cast<const std::uint32_t *>(rhs + 0x08) & 0x7fffffffU) ==
            0U &&
        *reinterpret_cast<const std::uint32_t *>(rhs + 0x04) == 0U &&
        *reinterpret_cast<const std::uint32_t *>(rhs + 0x00) == 0U) {
      write_zero();
      return;
    }
  }

  alignas(4) std::uint8_t acc[12]{};
  for (std::int32_t i = 0; i < 5; ++i) {
    const std::int32_t count = 5 - i;
    const auto *a_word =
        reinterpret_cast<const std::uint16_t *>(lhs + i * 2);
    const auto *b_word = reinterpret_cast<const std::uint16_t *>(rhs + 8);
    auto *acc_u32 = reinterpret_cast<std::uint32_t *>(acc + i * 2);
    auto *carry_u16 = reinterpret_cast<std::uint16_t *>(acc + i * 2 + 4);
    for (std::int32_t j = 0; j < count; ++j) {
      const std::uint32_t prod =
          static_cast<std::uint32_t>(*a_word) *
          static_cast<std::uint32_t>(*b_word);
      if (crt_add_mantissa_word_006d8546(*acc_u32, prod, acc_u32) != 0) {
        ++(*carry_u16);
      }
      ++a_word;
      --b_word;
    }
  }

  exp_sum += 0xc002;
  std::int16_t exp16 = static_cast<std::int16_t>(exp_sum);
  while (exp16 > 0 && (acc[11] & 0x80U) == 0U) {
    crt_shift_extended_left_006d85c5(reinterpret_cast<std::uint32_t *>(acc));
    --exp16;
  }

  if (exp16 <= 0) {
    --exp16;
    if (exp16 < 0) {
      std::int32_t shift = -static_cast<std::int32_t>(exp16);
      exp16 = 0;
      std::int32_t sticky = 0;
      while (shift > 0) {
        if ((acc[0] & 1U) != 0U)
          ++sticky;
        crt_shift_extended_right_006d85f3(reinterpret_cast<std::uint32_t *>(acc));
        --shift;
      }
      if (sticky != 0)
        acc[0] |= 1U;
    }
  }

  const std::uint16_t guard = *reinterpret_cast<const std::uint16_t *>(acc);
  const std::uint32_t guard_and_lsb =
      *reinterpret_cast<const std::uint32_t *>(acc) & 0x1ffffU;
  if (guard > 0x8000U || guard_and_lsb == 0x18000U) {
    auto &lo = *reinterpret_cast<std::uint32_t *>(acc + 2);
    auto &hi = *reinterpret_cast<std::uint32_t *>(acc + 6);
    auto &top = *reinterpret_cast<std::uint16_t *>(acc + 10);
    if (lo != 0xffffffffU) {
      ++lo;
    } else {
      lo = 0U;
      if (hi != 0xffffffffU) {
        ++hi;
      } else {
        hi = 0U;
        if (top != 0xffffU) {
          ++top;
        } else {
          ++exp16;
          top = 0x8000U;
        }
      }
    }
  }

  const std::uint16_t final_exp = static_cast<std::uint16_t>(exp16);
  if (final_exp >= 0x7fffU) {
    write_infinity();
    return;
  }

  std::memcpy(lhs, acc + 2, 10);
  *reinterpret_cast<std::uint16_t *>(lhs + 0x0a) =
      static_cast<std::uint16_t>(final_exp | sign);
}

} // namespace nr2003::core
