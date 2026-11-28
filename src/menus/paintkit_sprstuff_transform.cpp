#include "paintkit_sprstuff_transform.h"

#include "../core/x87_trig.h"

#include <algorithm>
#include <cstring>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word direct = 1;
constexpr Word existingDirect = 0x10001;
constexpr Int stride = sizeof(Word);

Word load(const Byte* address) {
    Word value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}

void store(Byte* address, Word value) {
    std::memcpy(address, &value, sizeof(value));
}

const Byte* pixel(const PixelView& view, Int x, Int y) {
    return view.pixels + static_cast<Int>(view.pitch) * y + stride * x;
}

float spillFloat(long double value) {
    float stored;
    core::binding_store_float(&stored, value);
    return stored;
}

double spillDouble(long double value) {
    const volatile double stored = value;
    return stored;
}

bool invert(const float* m, float* inverse) {
    const auto det = static_cast<long double>(m[3]) * m[0] -
                     static_cast<long double>(m[2]) * m[1];
    if (det < 0.001 && det > -0.001) return false;
    inverse[0] = spillFloat(m[3] / det);
    inverse[1] = spillFloat(-(m[1] / det));
    inverse[2] = spillFloat(-(m[2] / det));
    inverse[3] = spillFloat(m[0] / det);
    return true;
}

struct AxisBounds {
    float size;
    float adjustedOrigin;
    float offset;
};

AxisBounds bounds(Int width, Int height, float a, float b, float x, float y, bool horizontal) {
    const auto base = -(static_cast<long double>(y) * b + static_cast<long double>(x) * a);
    const auto run = static_cast<long double>(width) * a;
    const auto rise = static_cast<long double>(height) * b;
    const long double along_x = spillFloat(run + base);
    const long double along_y = spillFloat(base + spillFloat(rise));
    const long double diagonal = spillFloat(((horizontal ? spillFloat(run) : run) + rise) + base);
    const auto least = [](long double left, long double right) { return !(left >= right) ? left : right; };
    const auto greatest = [](long double left, long double right) { return left > right ? left : right; };
    const auto minimum = least(least(base, along_x), least(diagonal, along_y));
    const auto maximum = greatest(greatest(base, along_x), greatest(diagonal, along_y));
    const auto extent = (horizontal ? spillFloat(maximum) : maximum) - minimum;
    return {spillFloat(extent + 1), spillFloat(minimum + (horizontal ? x : y)), spillFloat(base - minimum)};
}

// The native CRT rounds down under 0x173f and restores the caller's control word.
double floorCoordinate(double value) {
    constexpr unsigned short down = 0x173f;
    unsigned short previous;
    double rounded;
    __asm__ volatile("fnstcw %0; fldcw %2; fldl %3; frndint; fstpl %1; fldcw %0"
                     : "=&m"(previous), "=m"(rounded) : "m"(down), "m"(value) : "st");
    return rounded;
}

Int integerCoordinate(long double value, bool round_down) {
    unsigned short previous;
    __asm__ volatile("fnstcw %0" : "=m"(previous));
    const auto control = static_cast<unsigned short>(round_down ? 0x173f : previous | 0x0c00);
    std::int64_t converted;
    __asm__ volatile("fldcw %3; fistpll %0; fldcw %2"
                     : "=m"(converted) : "t"(value), "m"(previous), "m"(control) : "st");
    return static_cast<Int>(converted);
}

Word channel(Int topLeft, Int bottomLeft, Int topRight, Int bottomRight,
             double vertical, double left, double right) {
    const auto a = static_cast<long double>(bottomLeft - topLeft) * vertical + topLeft;
    const auto b = static_cast<long double>(bottomRight - topRight) * vertical + topRight;
    return static_cast<Word>(integerCoordinate(a * left + b * right, false));
}

void resample(const PixelView& dst, const PixelView& src, const float* matrix,
              const float (&inverse)[4]) {
    const Int srcWidth = static_cast<Int>(src.width);
    const Int srcHeight = static_cast<Int>(src.height);
    const Int dstHeight = static_cast<Int>(dst.height);
    Int row = integerCoordinate(static_cast<long double>(dstHeight - 1) - floorCoordinate(matrix[5] + 0.5), false);
    auto* out = dst.pixels;
    // The native affine loop advances one dword per pixel, including across rows.
    for (Word rows = dst.height; rows != 0; --rows, row = static_cast<Int>(static_cast<Word>(row) - 1)) {
        Int column = integerCoordinate(-floorCoordinate(matrix[4] + 0.5), false);
        if (!dst.width) continue;
        const float rowProduct = spillFloat(static_cast<long double>(row) * inverse[1]);
        const float rowAsFloat = static_cast<float>(row);
        for (Word cols = dst.width; cols != 0;
             --cols, column = static_cast<Int>(static_cast<Word>(column) + 1), out += stride) {
            const double x = spillDouble(static_cast<long double>(column) * inverse[0] + rowProduct);
            const Int ix = integerCoordinate(x, true);
            if (ix < -1 || ix > srcWidth) continue;
            const auto xy = static_cast<long double>(spillFloat(column)) * inverse[2];
            const auto yy = static_cast<long double>(rowAsFloat) * inverse[3];
            const double y = spillDouble(srcHeight - 1 - (xy + yy));
            const Int iy = integerCoordinate(y, true);
            if (iy < -1 || iy > srcHeight) continue;

            const Word background = load(out);
            const auto tap = [&](Int sx, Int sy) {
                return sx >= 0 && sx < srcWidth && sy >= 0 && sy < srcHeight
                    ? load(pixel(src, sx, sy)) : background;
            };
            const Word topLeft = tap(ix, iy);
            const Word bottomLeft = tap(ix, iy + 1);
            const Word topRight = tap(ix + 1, iy);
            const Word bottomRight = tap(ix + 1, iy + 1);
            if (topLeft == background && bottomLeft == background &&
                topRight == background && bottomRight == background) continue;
            const double left = static_cast<double>(ix + 1) - x;
            const double right = x - static_cast<double>(ix);
            const double vertical = y - static_cast<double>(iy);
            const auto blend = [&](int shift) {
                const auto component = [shift](Word color) { return static_cast<Int>((color >> shift) & 255); };
                return channel(component(topLeft), component(bottomLeft),
                    component(topRight), component(bottomRight), vertical, left, right);
            };
            const Word red = blend(16);
            const Word green = blend(8);
            const Word blue = blend(0);
            const Word alpha = blend(24);
            store(out, (((alpha << 8 | red) << 8 | green) << 8) | blue);
        }
    }
}

} // namespace

Int reflectTurn(Host* host, Word destination, Word source, bool reflectX, bool reflectY, Int turns) {
    if (!source) return 0;
    PixelLease input(host);
    if (!input.borrow(source, 0, direct)) return 0;
    PixelLease output(host);
    if (!output.borrow(destination, 0, existingDirect)) return 0;

    const auto turn = static_cast<Word>(turns) & 3;
    const auto& src = input.view;
    const auto& dst = output.view;
    const Int srcWidth = static_cast<Int>(src.width);
    const Int srcHeight = static_cast<Int>(src.height);
    const Int dstWidth = static_cast<Int>(dst.width);
    const Int dstHeight = static_cast<Int>(dst.height);
    const Int xDirection = reflectX ? -1 : 1;
    const Int yDirection = reflectY ? -1 : 1;
    const bool swapped = (turn & 1) != 0;
    const Int width = std::min(dstWidth, swapped ? srcHeight : srcWidth);
    const Int height = std::min(dstHeight, swapped ? srcWidth : srcHeight);
    const Int dx = turn == 1 || turn == 2 ? -xDirection : xDirection;
    const Int dy = turn >= 2 ? -yDirection : yDirection;
    const Int startX = dx < 0 ? srcWidth - 1 : 0;
    const Int startY = dy < 0 ? srcHeight - 1 : 0;
    const Int alongRow = swapped ? static_cast<Int>(src.pitch) * dy : stride * dx;
    const Int alongColumn = swapped ? stride * dx : static_cast<Int>(src.pitch) * dy;
    if (width > 0 && height > 0) {
        const auto* start = pixel(src, startX, startY);
        for (Int y = 0; y < height; ++y) {
            const auto* in = start + y * alongColumn;
            auto* out = dst.pixels + y * static_cast<Int>(dst.pitch);
            for (Int x = 0; x < width; ++x) store(out + x * stride, load(in + x * alongRow));
        }
    }
    return 1;
}

Int affineTransform(Host* host, Word destination, Word source, float* matrix) {
    if (!source) return 0;
    PixelLease input(host);
    if (!input.borrow(source, 0, direct)) return 0;
    float inverse[4];
    if (!invert(matrix, inverse)) return 0;
    if (destination) {
        PixelLease output(host);
        if (!output.borrow(destination, 0, existingDirect)) return 0;
        resample(output.view, input.view, matrix, inverse);
    } else {
        const Int width = static_cast<Int>(input.view.width) - 1;
        const Int height = static_cast<Int>(input.view.height) - 1;
        const auto x = bounds(width, height, matrix[0], matrix[1], matrix[4], matrix[5], true);
        const auto y = bounds(width, height, matrix[2], matrix[3], matrix[4], matrix[5], false);
        matrix[0] = x.size;
        matrix[2] = x.adjustedOrigin;
        matrix[1] = y.size;
        matrix[3] = y.adjustedOrigin;
        matrix[4] = x.offset;
        matrix[5] = y.offset;
    }
    return 1;
}

} // namespace nr2003::paintkit::sprstuff
