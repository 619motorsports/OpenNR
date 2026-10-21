#include "ogl_benchmark_draw.h"
#include <intrin.h>

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001B050..1001B06D. Both native thresholds compare unsigned DWORDs.
std::uint32_t __cdecl ogl_benchmark_attempts_1001b050(std::uint32_t pixels) {
    if (pixels < 0x96000u) return 4;
    return pixels < 0x226000u ? 3u : 2u;
}

// rend_ogl.dll 1001B070..1001B074.
std::uint32_t __cdecl ogl_benchmark_identity_1001b070(std::uint32_t value) {
    return value;
}

// rend_ogl.dll 1001C110..1001C376. The actual fifth public word also holds the warmup byte.
std::uint32_t __fastcall benchmark_ogl_texture_draw_1001c110(void* owner, void*,
    std::int32_t volatile texture_count_home, GLuint* volatile textures_home,
    std::uint32_t volatile iterations_home, std::uint32_t volatile threshold_home,
    std::uint32_t volatile attempts_home) {
    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_1007150c);
    auto passes = attempts_home + 1u;
    std::uint32_t best = 0xFFFFFFFFu;
    auto* warmup = reinterpret_cast<volatile std::uint8_t*>(&attempts_home);
    *warmup = 0;
    if (passes == 0) return best;
    auto begin = &glBegin;
    auto coordinate = &glTexCoord2f;
    auto vertex = &glVertex2i;
    do {
        auto iterations = iterations_home;
        --passes;
        const auto start = static_cast<std::uint32_t>(__rdtsc() >> 6);
        std::uint32_t index = 0;
        while (iterations != 0) {
            const auto count = texture_count_home;
            --iterations;
            ++index;
            if (static_cast<std::int32_t>(index) >= count) index = 0;
            auto* textures = textures_home;
            const auto name = ogl_frame_field<GLuint>(textures, index * 4u);
            glBindTexture(GL_TEXTURE_2D, name);
            if (consume_ogl_error_100143b3(ogl_benchmark_draw_text_10071520, 0x6FC, 1)) return 0;
            auto end = &glEnd;
            for (std::uint32_t polygon = 0; polygon != 100; ++polygon) {
                const auto extent = polygon < 98 ? 4 : polygon == 98 ? 64 : 256;
                const auto low = polygon == 99 ? 0.5f : 0.0f;
                const auto high = polygon == 99 ? 0.55f : 1.0f;
                begin(GL_POLYGON);
                coordinate(low, low); vertex(0, 0);
                coordinate(low, high); vertex(extent, 0);
                coordinate(high, high); vertex(extent, extent);
                coordinate(high, low); vertex(0, extent);
                end();
            }
            const auto elapsed = static_cast<std::uint32_t>(__rdtsc() >> 6) - start;
            if (elapsed > threshold_home) {
                if (*warmup != 0) break;
                if (static_cast<std::int32_t>(iterations) % 5 == 0)
                    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_10071564);
            }
        }
        glFinish();
        const auto elapsed = static_cast<std::uint32_t>(__rdtsc() >> 6) - start;
        const auto measured = *warmup;
        if (measured != 0 && elapsed < best) best = elapsed;
        draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_10071574);
        *warmup = 1;
    } while (passes != 0);
    return best;
}
}
