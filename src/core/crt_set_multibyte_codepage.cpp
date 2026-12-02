#include "crt_multibyte.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006D5FD1 (_setmbcp).
std::int32_t __cdecl crt_set_multibyte_codepage_006d5fd1(std::int32_t cp) {
  crt_lock_006d0236(0x19);
  const std::int32_t resolved = crt_resolve_multibyte_codepage_006d617e(cp);
  std::int32_t result = 0;

  if (resolved == crt_multibyte_codepage_00fae910) {
    crt_unlock_006d0297(0x19);
    return 0;
  }

  if (resolved == 0) {
    crt_reset_multibyte_006d61fb();
    crt_build_multibyte_case_006d6224();
    crt_unlock_006d0297(0x19);
    return 0;
  }

  const auto *profiles =
      reinterpret_cast<const std::uint8_t *>(crt_multibyte_profiles_007602e8);
  std::int32_t match_idx = -1;
  for (std::int32_t i = 0; i < 5; ++i) {
    const auto entry_cp =
        *reinterpret_cast<const std::int32_t *>(profiles + i * 0x30);
    if (entry_cp == resolved) {
      match_idx = i;
      break;
    }
  }

  if (match_idx >= 0) {
    std::memset(crt_multibyte_type_00faea40, 0, 0x101);
    const std::uint8_t *const profile = profiles + match_idx * 0x30;
    for (std::int32_t band = 0; band < 4; ++band) {
      const std::uint8_t *range = profile + 16 + band * 8;
      const std::uint8_t flag = crt_multibyte_flags_007602e0[band];
      while (range[0] != 0 && range[1] != 0) {
        for (std::uint32_t b = range[0]; b <= range[1]; ++b) {
          crt_multibyte_type_00faea40[b + 1] |= flag;
        }
        range += 2;
      }
    }
    crt_multibyte_active_00fae92c = 1;
    crt_multibyte_codepage_00fae910 = resolved;
    crt_multibyte_lcid_00faeb44 = crt_multibyte_locale_006d61c8(resolved);
    std::memcpy(crt_multibyte_fullwidth_00fae920, profile + 4, 12);
    crt_build_multibyte_case_006d6224();
  } else {
    CPINFO info{};
    if (GetCPInfo(static_cast<UINT>(resolved), &info) == TRUE) {
      crt_multibyte_lcid_00faeb44 = 0;
      std::memset(crt_multibyte_type_00faea40, 0, 0x101);
      crt_multibyte_codepage_00fae910 = resolved;
      if (info.MaxCharSize > 1) {
        for (std::size_t i = 0; i + 1 < MAX_LEADBYTES; i += 2) {
          if (info.LeadByte[i] == 0 || info.LeadByte[i + 1] == 0)
            break;
          for (std::uint32_t b = info.LeadByte[i]; b <= info.LeadByte[i + 1];
               ++b) {
            crt_multibyte_type_00faea40[b + 1] |= 0x4U;
          }
        }
        for (std::uint32_t b = 1; b < 0xffU; ++b) {
          crt_multibyte_type_00faea40[b + 1] |= 0x8U;
        }
        crt_multibyte_lcid_00faeb44 = crt_multibyte_locale_006d61c8(resolved);
        crt_multibyte_active_00fae92c = 1;
      } else {
        crt_multibyte_active_00fae92c = 0;
      }
      std::memset(crt_multibyte_fullwidth_00fae920, 0, 12);
      crt_build_multibyte_case_006d6224();
    } else if (crt_multibyte_default_00f9f550 != 0) {
      crt_reset_multibyte_006d61fb();
      crt_build_multibyte_case_006d6224();
    } else {
      result = -1;
    }
  }

  crt_unlock_006d0297(0x19);
  return result;
}

} // namespace nr2003::core
