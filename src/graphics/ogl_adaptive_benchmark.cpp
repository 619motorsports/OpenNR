#include "ogl_adaptive_benchmark.h"
#include "ogl_benchmark_progress.h"
#include "ogl_configuration_construct.h"
#include "ogl_display_profile.h"
#include "ogl_first_context.h"
#include "ogl_frame_timing.h"
#include "ogl_texture_interface.h"

#pragma optimize("", off)
namespace nr::graphics {

volatile std::uint8_t ogl_adaptive_string_guard_1007a509[1]{};

namespace {
struct BenchmarkScratch {
    std::uint8_t private_prefix[0x10];
    std::uint32_t temporary10, temporary14;
    float lower_slope;
    std::uint32_t current_age, middle_flags;
    std::int32_t count;
    std::uint32_t limit, lower_bytes, upper_time, iterations;
    float upper_slope;
    std::uint32_t upper_flags, unit_bytes, lower_flags, lower_time, upper_age,
        upper_bytes, lower_age, allocated, baseline_time;
    std::int32_t other_count;
    std::uint32_t temporary64, temporary68, other_allocated;
    std::uint8_t private_x87[0xE8];
    GLuint textures[0x1000];
    std::uint32_t identity_workspace[0x400];
    GLuint other_textures[0x400];
    std::uint32_t other_sizes[0x400], sizes[0x1000];
};
static_assert(offsetof(BenchmarkScratch, count) == 0x24);
static_assert(offsetof(BenchmarkScratch, allocated) == 0x58);
static_assert(offsetof(BenchmarkScratch, other_allocated) == 0x6C);
static_assert(offsetof(BenchmarkScratch, textures) == 0x158);
static_assert(offsetof(BenchmarkScratch, identity_workspace) == 0x4158);
static_assert(offsetof(BenchmarkScratch, other_textures) == 0x5158);
static_assert(offsetof(BenchmarkScratch, other_sizes) == 0x6158);
static_assert(offsetof(BenchmarkScratch, sizes) == 0x7158);
static_assert(sizeof(BenchmarkScratch) == 0xB158);
struct Extended { std::uint8_t bytes[10]; };

volatile std::uint8_t& flag(volatile std::uint32_t& word) {
    return reinterpret_cast<volatile std::uint8_t*>(&word)[3];
}
std::uint32_t adjust(void* owner, volatile BenchmarkScratch& s, std::uint32_t target) {
    return adjust_ogl_benchmark_textures_1001c4c0(owner, nullptr,
        const_cast<std::uint32_t*>(&s.allocated), const_cast<std::int32_t*>(&s.count),
        const_cast<GLuint*>(s.textures), const_cast<std::uint32_t*>(s.sizes), 0x1000, target);
}
std::uint32_t measure(void* owner, volatile BenchmarkScratch& s, std::uint32_t bytes, std::uint32_t attempts) {
    const auto iterations = s.iterations;
    const auto count = bytes / s.unit_bytes + 1u;
    return benchmark_ogl_texture_draw_1001c110(owner, nullptr, static_cast<std::int32_t>(count),
        const_cast<GLuint*>(s.textures), iterations, 0xFFFFFFFFu, attempts);
}
std::uint32_t identity_count(volatile BenchmarkScratch& s) {
    auto* workspace = const_cast<std::uint32_t*>(s.identity_workspace);
    auto* textures = const_cast<GLuint*>(s.textures);
    const auto count = s.count;
    std::uint32_t result;
    // The native call supplies two additional, unused public pointer words.
    __asm {
        push workspace
        push textures
        push count
        call ogl_benchmark_identity_1001b070
        add esp, 12
        mov result, eax
    }
    return result;
}
std::uint16_t compare_float(const volatile float* value, const float* threshold) {
    std::uint16_t status;
    __asm {
        mov eax, value
        mov edx, threshold
        fld dword ptr [eax]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, ax
    }
    return status;
}
std::uint16_t compare_extended(const Extended* value, const float* threshold) {
    std::uint16_t status;
    __asm {
        mov eax, value
        mov edx, threshold
        fld tbyte ptr [eax]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, ax
    }
    return status;
}
bool greater(std::uint16_t status) { return (status & 0x4100) == 0; }
bool at_most(std::uint16_t status) { return (status & 0x4100) == 0x100 || (status & 0x4100) == 0x4000; }
bool less(std::uint16_t status) { return (status & 0x4500) == 0x100; }

void slope(std::uint32_t high_time, std::uint32_t low_time, std::uint32_t distance,
    std::uint32_t baseline, volatile float* output) {
    const std::uint64_t high_integer = high_time, distance_integer = distance;
    __asm {
        fild qword ptr high_integer
        fisub dword ptr low_time
        fmul dword ptr [ogl_adaptive_constant_1006619c]
        fild qword ptr distance_integer
        fimul dword ptr baseline
        fdivp st(1), st(0)
        mov eax, output
        fstp dword ptr [eax]
    }
}
std::uint32_t baseline_limit(std::uint32_t time, volatile std::uint32_t* rounded) {
    const std::uint64_t integer = time;
    std::uint32_t result;
    __asm {
        mov ecx, rounded
        fild qword ptr integer
        fst dword ptr [ecx]
        fmul dword ptr [ogl_adaptive_constant_10066194]
        call truncate_ogl_x87_10059614
        mov result, eax
    }
    return result;
}
void initial_slope(std::uint32_t time, const volatile std::uint32_t* rounded, volatile float* output) {
    const std::uint64_t integer = time;
    __asm {
        mov ecx, rounded
        fild qword ptr integer
        fsub dword ptr [ecx]
        fmul dword ptr [ogl_adaptive_constant_1006619c]
        fld dword ptr [ecx]
        fmul dword ptr [ogl_adaptive_constant_10066190]
        fdivp st(1), st(0)
        mov eax, output
        fstp dword ptr [eax]
    }
}
void paired_slopes(std::uint32_t first_time, std::uint32_t middle_time, std::uint32_t last_time,
    std::uint32_t first_distance, std::uint32_t last_distance, std::uint32_t baseline,
    Extended* first, volatile std::uint32_t* second) {
    const std::uint64_t a = first_time, b = middle_time, c = last_time,
        d1 = first_distance, d2 = last_distance, base = baseline;
    float rounded_middle, rounded_base;
    // The first result remains extended while the second result rounds to a float.
    __asm {
        fild qword ptr b
        fstp dword ptr rounded_middle
        fild qword ptr base
        fstp dword ptr rounded_base
        fild qword ptr a
        fsubr dword ptr rounded_middle
        fmul dword ptr [ogl_adaptive_constant_1006619c]
        fild qword ptr d1
        fmul dword ptr rounded_base
        fdivp st(1), st(0)
        fild qword ptr c
        fsub dword ptr rounded_middle
        fmul dword ptr [ogl_adaptive_constant_1006619c]
        fild qword ptr d2
        fmul dword ptr rounded_base
        fdivp st(1), st(0)
        mov eax, second
        fstp dword ptr [eax]
        mov eax, first
        fstp tbyte ptr [eax]
    }
}
void round_extended(const Extended* value, volatile float* output) {
    __asm {
        mov eax, value
        fld tbyte ptr [eax]
        mov eax, output
        fstp dword ptr [eax]
    }
}
void polygon_rate(void* owner, std::uint32_t iterations, std::uint32_t time) {
    const auto numerator = iterations * 100u;
    __asm {
        fild dword ptr numerator
        fmul dword ptr [ogl_adaptive_constant_10066188]
        fidiv dword ptr time
        mov eax, owner
        fstp dword ptr [eax+1Ch]
    }
}
}

// rend_ogl.dll 1001B0E0..1001C0FE. Recover the complete adaptive three-point texture search.
std::uint32_t __fastcall benchmark_ogl_display_1001b0e0(void* owner, void*, void* mode) {
    auto* provider = mode;
    using Query = std::uint32_t (__thiscall*)(void*);
    auto* mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    auto dimension = reinterpret_cast<Query>(mode_table[0])(provider);
    mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::uint32_t>(owner, 4) = dimension;
    dimension = reinterpret_cast<Query>(mode_table[1])(provider);
    ogl_frame_field<std::uint32_t>(owner, 8) = dimension;
    mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    dimension = reinterpret_cast<Query>(mode_table[2])(provider);
    std::uint32_t current = 0, current_time = 0;
    volatile BenchmarkScratch s;
    ogl_frame_field<std::uint32_t>(owner, 12) = dimension;
    s.count = 0; s.allocated = 0; s.baseline_time = 0;
    s.limit = 0; s.lower_bytes = 0; s.upper_bytes = 0;
    s.lower_time = 0; s.upper_time = 0; s.lower_age = 0;
    s.current_age = 0; s.upper_age = 0;
    s.lower_slope = 0; s.upper_slope = 0;
    setup_ogl_benchmark_state_1001cb40(owner);
    s.other_allocated = 0; s.other_count = 0;
    if (adjust_ogl_benchmark_textures_1001c4c0(owner, nullptr,
        const_cast<std::uint32_t*>(&s.other_allocated), const_cast<std::int32_t*>(&s.other_count),
        const_cast<GLuint*>(s.other_textures), const_cast<std::uint32_t*>(s.other_sizes), 0x400, 0x200000) == 0) {
        restore_ogl_benchmark_matrices_1001cc80();
        return 0;
    }
    s.unit_bytes = adjust(owner, s, 0x100000);
    if (s.unit_bytes == 0) {
        restore_ogl_benchmark_matrices_1001cc80();
        return 0;
    }
    if (ogl_adaptive_string_guard_1007a509[0] == 0) {
        ogl_adaptive_string_guard_1007a509[0] = 1;
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x68) = glGetString(GL_VENDOR);
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x58) = glGetString(GL_RENDERER);
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x5C) = glGetString(GL_VERSION);
    }
    const auto quotient = 0x10000000u / s.unit_bytes + 1u;
    s.iterations = quotient + static_cast<std::uint32_t>(static_cast<std::int32_t>(quotient) >> 2);
    if (static_cast<std::int32_t>(s.iterations) < 0x400) s.iterations = 0x400;
    ogl_frame_field<std::uint32_t>(owner, 0x44) = 0;
    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_adaptive_text_100714d4);
    Sleep(2000);
    for (;;) {
        ++s.lower_age; ++s.current_age; ++s.upper_age;
        auto low = s.lower_bytes;
        flag(s.lower_flags) = 0; flag(s.middle_flags) = 0; flag(s.upper_flags) = 0;
        if (low != 0 && ((less(compare_float(&s.lower_slope, &ogl_adaptive_constant_100661a0)) &&
            static_cast<std::int32_t>(s.lower_age) > 2) || static_cast<std::int32_t>(s.lower_age) > 4)) flag(s.lower_flags) = 1;
        if (current != 0 && ((less(compare_float(&s.lower_slope, &ogl_adaptive_constant_100661a0)) &&
            static_cast<std::int32_t>(s.current_age) > 2) || static_cast<std::int32_t>(s.current_age) > 4)) flag(s.middle_flags) = 1;
        auto high = s.upper_bytes;
        if (high != 0 && static_cast<std::int32_t>(s.upper_age) > 4) flag(s.upper_flags) = 1;
        if (flag(s.lower_flags) != 0) {
            std::uint32_t time;
            if (low > 0x10000000) time = s.limit * 2u;
            else {
                low = s.lower_bytes;
                const auto attempts = ogl_benchmark_attempts_1001b050(current - low);
                time = measure(owner, s, low, attempts);
                low = s.lower_bytes;
            }
            if (time == 0) goto finish;
            s.lower_time = time; s.lower_age = 0;
        }
        if (flag(s.middle_flags) != 0) {
            std::uint32_t time;
            if (current > 0x10000000) time = s.limit * 2u;
            else {
                auto span = current - low;
                const auto upper_span = high - current;
                if (span > upper_span) span = upper_span;
                time = measure(owner, s, current, ogl_benchmark_attempts_1001b050(span));
                low = s.lower_bytes;
            }
            if (time == 0) goto finish;
            current_time = time; s.current_age = 0;
        }
        if (flag(s.upper_flags) != 0) {
            std::uint32_t time;
            if (high > 0x10000000) time = s.limit * 2u;
            else {
                time = measure(owner, s, high, ogl_benchmark_attempts_1001b050(high - current));
                low = s.lower_bytes;
            }
            if (time == 0) goto finish;
            s.upper_time = time; s.upper_age = 0;
        }
        if (flag(s.lower_flags) != 0 || flag(s.middle_flags) != 0)
            slope(current_time, s.lower_time, current - low, s.baseline_time, &s.lower_slope);
        if (flag(s.middle_flags) != 0 || flag(s.upper_flags) != 0)
            slope(s.upper_time, current_time, high - current, s.baseline_time, &s.upper_slope);
        bool skip_lower = false;
        if (low != 0 && current != 0 && (current_time > s.limit ||
            greater(compare_float(&s.lower_slope, &ogl_adaptive_constant_10066198)))) {
            s.upper_time = current_time; s.upper_age = s.current_age;
            s.upper_bytes = current; high = current;
            current = low; ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
            current_time = s.lower_time; s.current_age = s.lower_age;
            skip_lower = true;
        } else if (current != 0 && high != 0 && s.upper_time <= s.limit &&
            at_most(compare_float(&s.upper_slope, &ogl_adaptive_constant_10066198))) {
            s.lower_slope = s.upper_slope; s.lower_age = s.current_age;
            low = current; s.lower_bytes = low; s.lower_time = current_time;
            current = high; ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
            current_time = s.upper_time; s.current_age = s.upper_age;
            high = 0; s.upper_bytes = 0; s.upper_time = 0; s.upper_slope = 0;
        }
        if ((low == 0 || skip_lower) && high == 0) {
            if (adjust(owner, s, 0xD00000) == 0) goto finish;
            const auto count = 0xD00000u / s.unit_bytes + 1u;
            s.temporary14 = count;
            benchmark_ogl_texture_draw_1001c110(owner, nullptr, static_cast<std::int32_t>(count),
                const_cast<GLuint*>(s.textures), s.iterations, 0xFFFFFFFFu, 3);
            if (adjust(owner, s, 0x100000) == 0) goto finish;
            const auto baseline = measure(owner, s, 0x100000, 3);
            s.baseline_time = baseline;
            if (baseline == 0) {
                restore_ogl_benchmark_matrices_1001cc80();
                return 0;
            }
            s.limit = baseline_limit(baseline, &s.temporary10);
            low = 0x100000; s.lower_bytes = low;
            ogl_frame_field<std::uint32_t>(owner, 0x44) = low;
            s.lower_time = baseline; s.lower_age = 0;
            if (adjust(owner, s, 0xD00000) == 0) goto finish;
            const auto count_limit = identity_count(s);
            if (static_cast<std::int32_t>(count_limit) < s.count) goto limited;
            const auto time = benchmark_ogl_texture_draw_1001c110(owner, nullptr, static_cast<std::int32_t>(s.temporary14),
                const_cast<GLuint*>(s.textures), s.iterations, 0xFFFFFFFFu, 3);
            if (time == 0) goto finish;
            current = 0xD00000; current_time = time;
            ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
            s.current_age = 0;
            initial_slope(time, &s.temporary10, &s.lower_slope);
            if (time > s.limit || greater(compare_float(&s.lower_slope, &ogl_adaptive_constant_10066198))) {
                high = current; s.upper_bytes = high; s.upper_time = time;
                s.upper_age = 0; s.upper_slope = s.lower_slope;
                current = 0x100000; current_time = baseline;
                ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                s.current_age = 0; s.lower_slope = 0;
            }
            continue;
limited:
            ogl_frame_field<std::uint32_t>(owner, 0x44) = count_limit * s.unit_bytes;
            current_time = benchmark_ogl_texture_draw_1001c110(owner, nullptr, static_cast<std::int32_t>(count_limit),
                const_cast<GLuint*>(s.textures), s.iterations, 0xFFFFFFFFu, 5);
            goto finish;
        }
        {
            std::uint32_t step, candidate;
            const bool growing = low != 0 && !skip_lower && high == 0;
            bool bracket = low != 0 && !skip_lower && high != 0;
            if (growing) {
                step = (current - low) * 2u;
                if (step < (current >> 8)) step = current >> 8;
                if (step > (current >> 2)) step = current >> 2;
                if (step > 0x1000000) step = 0x1000000;
                candidate = current + step;
            } else if (!bracket) {
                step = high - current;
                if (step < current) step *= 2u;
                else if (step > (current >> 1)) step >>= 1;
                if (step < (current >> 8)) step = current >> 8;
                if (step > (current >> 2)) step = current >> 2;
                if (step > 0x1000000) step = 0x1000000;
                if (step < s.unit_bytes) step = s.unit_bytes;
                candidate = current - step;
            } else {
                const auto left = current - low, right = high - current;
                const bool descend = static_cast<std::int32_t>(left) > static_cast<std::int32_t>(right);
                step = (descend ? left : right) >> 1;
                if (step <= s.unit_bytes || step <= (current >> 8)) {
                    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                    goto finish;
                }
                if (step > (current >> 2)) step = current >> 2;
                if (step > 0x1000000) step = 0x1000000;
                candidate = descend ? current - step : current + step;
            }
            if (bracket) s.temporary14 = step;
            else s.temporary10 = step;
            if (candidate > s.allocated && adjust(owner, s, candidate) == 0) goto finish;
            const auto count_limit = identity_count(s);
            if (static_cast<std::int32_t>(count_limit) < s.count) {
                ogl_frame_field<std::uint32_t>(owner, 0x44) = count_limit * s.unit_bytes;
                current_time = benchmark_ogl_texture_draw_1001c110(owner, nullptr, static_cast<std::int32_t>(count_limit),
                    const_cast<GLuint*>(s.textures), s.iterations, 0xFFFFFFFFu, 5);
                goto finish;
            }
            const auto time = candidate > 0x10000000 ? s.limit * 4u :
                measure(owner, s, candidate, ogl_benchmark_attempts_1001b050(bracket ? s.temporary14 : s.temporary10));
            if (time == 0) goto finish;
            if (!bracket) {
                if (growing) {
                    s.upper_age = 0; s.upper_bytes = candidate; s.upper_time = time;
                    slope(time, current_time, candidate - current, s.baseline_time, &s.upper_slope);
                    if (time <= s.limit && at_most(compare_float(&s.upper_slope, &ogl_adaptive_constant_10066198))) {
                        low = current; s.lower_bytes = low; s.lower_time = current_time;
                        s.lower_age = s.current_age; s.lower_slope = s.upper_slope;
                        current = candidate; current_time = time;
                        ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                        s.current_age = 0; s.upper_bytes = 0; s.upper_time = 0; s.upper_slope = 0;
                    }
                } else {
                    s.lower_age = 0; s.lower_bytes = candidate; s.lower_time = time;
                    slope(current_time, time, current - candidate, s.baseline_time, &s.lower_slope);
                    if (time > s.limit || greater(compare_float(&s.lower_slope, &ogl_adaptive_constant_10066198))) {
                        s.upper_age = s.current_age; s.upper_bytes = current;
                        s.upper_time = current_time; s.upper_slope = s.lower_slope;
                        current = candidate; current_time = time;
                        ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                        s.current_age = 0; s.lower_bytes = 0; s.lower_time = 0; s.lower_slope = 0;
                    }
                }
                continue;
            }
            Extended first;
            if (candidate < current) {
                paired_slopes(s.lower_time, time, current_time, candidate - s.lower_bytes,
                    current - candidate, s.baseline_time, &first, &s.temporary14);
                const auto* second = reinterpret_cast<const volatile float*>(&s.temporary14);
                if (current_time <= s.limit && !greater(compare_float(second, &ogl_adaptive_constant_10066198))) {
                    s.lower_time = time; s.lower_bytes = candidate; s.lower_age = 0;
                    s.lower_slope = *second;
                } else if (time <= s.limit && !greater(compare_extended(&first, &ogl_adaptive_constant_10066198))) {
                    s.upper_bytes = current; s.upper_time = current_time;
                    s.upper_age = s.current_age;
                    round_extended(&first, &s.lower_slope); s.upper_slope = *second;
                    current = candidate; current_time = time;
                    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                    s.current_age = 0;
                } else {
                    current = s.lower_bytes; current_time = s.lower_time;
                    s.upper_time = time; s.upper_bytes = candidate; s.upper_age = 0;
                    round_extended(&first, &s.upper_slope);
                    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                    s.current_age = s.lower_age; s.lower_bytes = 0; s.lower_time = 0; s.lower_slope = 0;
                    continue;
                }
            } else {
                paired_slopes(current_time, time, s.upper_time, candidate - current,
                    s.upper_bytes - candidate, s.baseline_time, &first, &s.temporary14);
                const auto* second = reinterpret_cast<const volatile float*>(&s.temporary14);
                if (time > s.limit || !at_most(compare_extended(&first, &ogl_adaptive_constant_10066198))) {
                    round_extended(&first, &s.upper_slope);
                    s.upper_bytes = candidate; s.upper_time = time; s.upper_age = 0;
                } else if (s.upper_time > s.limit || !at_most(compare_float(second, &ogl_adaptive_constant_10066198))) {
                    s.lower_time = current_time; s.lower_bytes = current;
                    s.lower_age = s.current_age; round_extended(&first, &s.lower_slope);
                    s.upper_slope = *second;
                    current = candidate; current_time = time;
                    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                    s.current_age = 0;
                } else {
                    const auto old_upper_time = s.upper_time;
                    current = s.upper_bytes;
                    s.lower_time = time; s.lower_bytes = candidate; s.lower_age = 0; s.lower_slope = *second;
                    current_time = old_upper_time;
                    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                    s.current_age = s.upper_age;
                    s.upper_bytes = 0; s.upper_time = 0; s.upper_slope = 0;
                }
            }
            if (less(compare_float(&s.lower_slope, &ogl_image_zero_10065820)) &&
                less(compare_float(&s.lower_slope, &ogl_adaptive_constant_1006618c))) {
                ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
                goto finish;
            }
        }
    }
finish:
    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_adaptive_text_100714f0);
    if (ogl_frame_field<std::uint32_t>(owner, 0x44) == 0) ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
    if (ogl_frame_field<std::uint32_t>(owner, 0x44) > 0xF00000)
        ogl_frame_field<std::uint32_t>(owner, 0x44) -= 0x400000;
    current = ogl_frame_field<std::uint32_t>(owner, 0x44) - 0x80000u;
    ogl_frame_field<std::uint32_t>(owner, 0x44) = current;
    if (current < 0x400000) ogl_frame_field<std::uint32_t>(owner, 0x44) = 0x400000;
    if (ogl_frame_field<std::uint32_t>(owner, 0x44) != 0) polygon_rate(owner, s.iterations, current_time);
    else ogl_frame_field<std::uint32_t>(owner, 0x1C) = 0;
    ogl_frame_field<std::uint32_t>(owner, 0x14) = 0x2703;
    restore_ogl_benchmark_matrices_1001cc80();
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(
        *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64)));
    auto remove = &glDeleteTextures;
    std::uint32_t index = 0;
    if (s.count > 0) do {
        remove(1, const_cast<GLuint*>(s.textures) + index);
        ++index;
    } while (static_cast<std::int32_t>(index) < s.count);
    index = 0;
    if (s.other_count > 0) do {
        remove(1, const_cast<GLuint*>(s.other_textures) + index);
        ++index;
    } while (static_cast<std::int32_t>(index) < s.other_count);
    write_ogl_display_profile_1001ae30(owner);
    create_ogl_benchmark_texture_1001c620(0, 0, nullptr);
    if (ogl_frame_field<std::uint32_t>(owner, 0x44) == 0) return 0;
    Sleep(1000);
    return 1;
}
}
#pragma optimize("", on)
