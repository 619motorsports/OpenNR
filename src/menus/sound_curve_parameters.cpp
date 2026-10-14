#include "sound_curves.h"
#include "../core/filter_startup.h"

#include <cstring>

namespace nr2003::menus {
namespace {

void copy_words(void* destination, const void* source, std::size_t count) {
    auto* output = static_cast<std::uint8_t*>(destination);
    const auto* input = static_cast<const std::uint8_t*>(source);
    for (std::size_t index = 0; index != count; ++index) {
        std::uint32_t word;
        std::memcpy(&word, input + index * 4, 4);
        std::memcpy(output + index * 4, &word, 4);
    }
}

void initialize_curve(void* curve, const void* const* table) {
    using Initialize = void (__thiscall*)(void*);
    reinterpret_cast<Initialize>(table[0])(curve);
}

void update_bezier_range(BezierSoundCurve* curve) {
    curve->range.reciprocal = curve->range.maximum != curve->range.minimum
        ? static_cast<float>(1.0 / (static_cast<double>(curve->range.maximum) - curve->range.minimum)) : 1.0f;
    initialize_curve(curve, curve->table);
}

}

void __fastcall read_linear_curve_004e9c50(LinearSoundCurve* curve, void*, ::PapyFile* file, std::int32_t) {
    nr2003::core::file_read_exact_005cfdb6(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->first, 0x14);
    initialize_curve(curve, curve->table);
}
void __fastcall write_linear_curve_004e9c70(LinearSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->first, 0x14);
}
void __fastcall copy_parameters_linear_curve_004ea630(LinearSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, &curve->first, 5);
    const std::uint32_t kind = 0;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_linear_curve_004ea650(LinearSoundCurve* curve, void*, void* record) {
    const auto* table = curve->table;
    copy_words(&curve->first, static_cast<std::uint8_t*>(record) + 4, 5);
    initialize_curve(curve, table);
}
void __fastcall bounds_linear_curve_004ea670(LinearSoundCurve* curve, void*, float* bounds) {
    if (curve->first.input < curve->last.input) {
        bounds[0] = curve->first.input;
        bounds[1] = curve->last.input;
    } else {
        bounds[0] = curve->last.input;
        bounds[1] = curve->first.input;
    }
}
float __fastcall scale_linear_curve_004ea6a0(LinearSoundCurve* curve, void*) { return curve->scale; }

void __fastcall read_bezier_curve_004e9480(BezierSoundCurve* curve, void*, ::PapyFile* file, std::int32_t) {
    auto* native_file = reinterpret_cast<nr2003::core::PapyFile*>(file);
    nr2003::core::file_read_exact_005cfdb6(native_file, curve->controls, 0x30);
    nr2003::core::file_read_exact_005cfdb6(native_file, curve->controls, 0x30);
    update_bezier_range(curve);
}
void __fastcall write_bezier_curve_004e94e0(BezierSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), curve->controls, 0x30);
}
void __fastcall copy_parameters_bezier_curve_004ea4b0(BezierSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, curve->controls, 12);
    const std::uint32_t kind = 2;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_bezier_curve_004ea4d0(BezierSoundCurve* curve, void*, void* record) {
    copy_words(curve->controls, static_cast<std::uint8_t*>(record) + 4, 12);
    update_bezier_range(curve);
}
void __fastcall bounds_bezier_curve_004ea520(BezierSoundCurve* curve, void*, float* bounds) {
    copy_words(bounds, &curve->range, 3);
}
float __fastcall scale_bezier_curve_004ea540(BezierSoundCurve* curve, void*) { return curve->scale; }
bool __fastcall flag_bezier_curve_004ea550(BezierSoundCurve*, void*) { return false; }
bool __fastcall set_flag_bezier_curve_004ea560(BezierSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_bezier_curve_004ea570(BezierSoundCurve*, void*, void*, std::uint32_t) {}

void __fastcall read_exponential_curve_004e9b60(
    ExponentialSoundCurve* curve, void*, ::PapyFile* file, std::int32_t version) {
    if (version < 3) {
        nr2003::core::file_read_exact_005cfdb6(
            reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x18);
        curve->plateau_width = 0;
    } else {
        nr2003::core::file_read_exact_005cfdb6(
            reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x1C);
    }
    initialize_curve(curve, curve->table);
}
void __fastcall write_exponential_curve_004e9bb0(ExponentialSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x1C);
}
void __fastcall copy_parameters_exponential_curve_004ea580(ExponentialSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, &curve->center, 7);
    const std::uint32_t kind = 1;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_exponential_curve_004ea5a0(ExponentialSoundCurve* curve, void*, void* record) {
    const auto* table = curve->table;
    copy_words(&curve->center, static_cast<std::uint8_t*>(record) + 4, 7);
    initialize_curve(curve, table);
}
void __fastcall bounds_exponential_curve_004ea5c0(ExponentialSoundCurve* curve, void*, float* bounds) {
    const double half_width = static_cast<double>(curve->plateau_width) * 0.5;
    bounds[0] = static_cast<float>(curve->first_range.minimum + static_cast<double>(curve->center) - half_width);
    bounds[1] = static_cast<float>(curve->last_range.maximum + static_cast<double>(curve->center) + half_width);
}
float __fastcall scale_exponential_curve_004ea5f0(ExponentialSoundCurve* curve, void*) { return curve->center_output; }
bool __fastcall flag_exponential_curve_004ea600(ExponentialSoundCurve*, void*) { return false; }
bool __fastcall set_flag_exponential_curve_004ea610(ExponentialSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_exponential_curve_004ea620(ExponentialSoundCurve*, void*, void*, std::uint32_t) {}

void __fastcall initialize_neutral_curve_004ea6b0(void*, void*) {}
bool __fastcall evaluate_neutral_curve_004ea6c0(void*, void*, SoundCurvePoint* point, float, std::uint8_t) {
    point->output = 1;
    return false;
}
void __fastcall read_neutral_curve_004ea6d0(void*, void*, ::PapyFile*, std::int32_t) {}
void __fastcall write_neutral_curve_004ea6e0(void*, void*, ::PapyFile*) {}
void __fastcall copy_parameters_neutral_curve_004ea6f0(void*, void*, void* record) {
    const std::uint32_t kind = 3;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_neutral_curve_004ea700(void*, void*, void*) {}
void __fastcall bounds_neutral_curve_004ea710(void*, void*, float* bounds) {
    bounds[0] = 0;
    bounds[1] = 0;
}
float __fastcall scale_neutral_curve_004ea730(void*, void*) { return 1; }
bool __fastcall flag_neutral_curve_004ea740(void*, void*) { return false; }
bool __fastcall set_flag_neutral_curve_004ea750(void*, void*, std::uint32_t) { return false; }
void __fastcall extra_neutral_curve_004ea760(void*, void*, void*, std::uint32_t) {}

}
