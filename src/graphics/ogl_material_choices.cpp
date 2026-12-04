#include "ogl_material_factory.h"
#include <cstring>

namespace nr::graphics {
namespace {
double unpack_double(std::uint32_t lo, std::uint32_t hi) {
    const std::uint64_t raw = static_cast<std::uint64_t>(lo) | (static_cast<std::uint64_t>(hi) << 32);
    double value = 0.0;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

double zero_budget() {
    double value = 0.0;
    std::memcpy(&value, &ogl_budget_zero_10065720, sizeof(value));
    return value;
}
} // namespace

// rend_ogl.dll 100290B0..10029275.
std::uint32_t __fastcall build_ogl_single_unit_material_100290b0(
    void* self, void*, std::uint32_t weight_lo, std::uint32_t weight_hi) {
    reset_ogl_material_state();

    const auto* base = static_cast<const std::uint8_t*>(self);
    const auto* desc = *reinterpret_cast<const std::uint8_t* const*>(base + 0x5C);
    const auto alpha_mode = *reinterpret_cast<const std::uint32_t*>(desc + 0xEC);

    const bool has_detail = unpack_double(weight_lo, weight_hi) > zero_budget();
    const bool has_secondary = *reinterpret_cast<const std::uint32_t*>(base + 0x54) != 0;
    const bool has_alpha_pass =
        (*reinterpret_cast<const std::uint32_t*>(base + 0x48) != 0) && (alpha_mode != 2);

    const bool has_base_texture = *reinterpret_cast<const std::uint32_t*>(base + 0x40) != 0;
    const bool has_detail_tex1 = *reinterpret_cast<const std::uint32_t*>(base + 0x4C) != 0;
    const bool has_detail_tex2 = *reinterpret_cast<const std::uint32_t*>(base + 0x50) != 0;

    const bool use_untextured =
        has_detail && !has_secondary && !has_alpha_pass && !has_base_texture && !has_detail_tex1 && (alpha_mode == 0);
    const bool use_modulated = !has_base_texture && has_alpha_pass && !has_secondary;
    const bool need_detail_pass = has_detail && !use_untextured;

    if (use_untextured) {
        return build_ogl_untextured_pass_1002a240(self, nullptr) == 1 ? 1u : 0u;
    }

    if (use_modulated) {
        if (build_ogl_modulated_pass_1002a3e0(self, nullptr) != 1) {
            return 0;
        }
    } else {
        const std::uint32_t alpha_arg = has_alpha_pass ? 1u : 0u;
        const std::uint32_t no_secondary_arg = has_secondary ? 0u : 1u;
        if (build_ogl_primary_pass_10029e30(self, nullptr, alpha_arg, no_secondary_arg) != 1) {
            return 0;
        }
        if (has_secondary && build_ogl_secondary_pass_1002a230(self, nullptr, alpha_arg, 1u) != 1) {
            return 0;
        }
        if (has_alpha_pass && build_ogl_alpha_pass_1002a570(self, nullptr) != 1) {
            return 0;
        }
    }

    if (need_detail_pass) {
        if (has_detail_tex2 && !has_detail_tex1) {
            if (build_ogl_masked_detail_pass_1002ac50(self, nullptr) != 1) {
                return 0;
            }
        } else {
            if (build_ogl_detail_pass_1002a6f0(self, nullptr) != 1) {
                return 0;
            }
        }
    }

    return 1;
}

// rend_ogl.dll 10029280..1002948D.
std::uint32_t __fastcall build_ogl_multi_unit_material_10029280(
    void* self, void*, std::uint32_t weight_lo, std::uint32_t weight_hi) {
    reset_ogl_material_state();

    const auto* base = static_cast<const std::uint8_t*>(self);
    const auto* desc = *reinterpret_cast<const std::uint8_t* const*>(base + 0x5C);
    const auto alpha_mode = *reinterpret_cast<const std::uint32_t*>(desc + 0xEC);

    const bool has_detail = unpack_double(weight_lo, weight_hi) > zero_budget();
    const bool has_secondary = *reinterpret_cast<const std::uint32_t*>(base + 0x54) != 0;
    const bool has_alpha_pass =
        (*reinterpret_cast<const std::uint32_t*>(base + 0x48) != 0) && (alpha_mode != 2);

    const bool has_base_texture = *reinterpret_cast<const std::uint32_t*>(base + 0x40) != 0;
    const bool has_detail_tex1 = *reinterpret_cast<const std::uint32_t*>(base + 0x4C) != 0;
    const bool has_detail_tex2 = *reinterpret_cast<const std::uint32_t*>(base + 0x50) != 0;

    const bool use_untextured = has_detail && !has_alpha_pass && !has_secondary && !has_base_texture &&
                                !has_detail_tex1 && !has_detail_tex2 && (alpha_mode == 0);
    const bool use_modulated = !has_base_texture && has_alpha_pass && !has_secondary;
    const bool need_detail_pass = has_detail && !use_untextured;

    if (use_untextured) {
        return build_ogl_untextured_pass_1002a240(self, nullptr) == 1 ? 1u : 0u;
    }

    if (use_modulated) {
        if (build_ogl_modulated_pass_1002a3e0(self, nullptr) != 1) {
            return 0;
        }
    } else if (has_secondary) {
        const std::uint32_t alpha_arg = has_alpha_pass ? 1u : 0u;
        if (build_ogl_primary_pass_10029e30(self, nullptr, alpha_arg, 0u) != 1) {
            return 0;
        }
        if (build_ogl_secondary_pass_1002a230(self, nullptr, alpha_arg, 1u) != 1) {
            return 0;
        }
        if (has_alpha_pass && build_ogl_alpha_pass_1002a570(self, nullptr) != 1) {
            return 0;
        }
    } else if (has_alpha_pass) {
        if (build_ogl_multi_texture_pass_1002add0(self, nullptr) != 1) {
            return 0;
        }
    } else {
        if (build_ogl_primary_pass_10029e30(self, nullptr, 0u, 1u) != 1) {
            return 0;
        }
    }

    if (need_detail_pass) {
        if (has_detail_tex1 && has_detail_tex2) {
            if (build_ogl_multi_detail_pass_1002b060(self, nullptr) != 1) {
                return 0;
            }
        } else if (!has_detail_tex1 && has_detail_tex2) {
            if (build_ogl_masked_detail_pass_1002ac50(self, nullptr) != 1) {
                return 0;
            }
        } else {
            if (build_ogl_detail_pass_1002a6f0(self, nullptr) != 1) {
                return 0;
            }
        }
    }

    return 1;
}
} // namespace nr::graphics
