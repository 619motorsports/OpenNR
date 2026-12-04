#pragma once

#include "paintkit_play50_unicode_composite.h"

#include <cstddef>

namespace nr2003::paintkit::play50 {

struct UnicodeTextBounds {
    std::int32_t left, top, right, bottom;
};

struct UnicodeTextLayoutOutputs {
    std::int32_t* lastWidth = nullptr;    // A7
    std::int32_t* maxWidth = nullptr;     // A8
    std::int32_t hitX = 0;                // A9
    std::int32_t hitY = 0;               // A10
    std::int32_t* hitIndex = nullptr;     // A11
    Word caretIndex = 0;                 // A12
    std::int32_t* caretLeft = nullptr;    // A13
    std::int32_t* caretTop = nullptr;     // A14
    std::int32_t* caretRight = nullptr;   // A15
    std::int32_t* caretBottom = nullptr;  // A16
};

enum class UnicodeTextLayoutExit {
    finished,       // Native normal epilogue (including vertical limit).
    zeroWidth,      // Overflow with no width left; skips the normal epilogue.
    hit,
    caret,
    outsideText,    // A markup/endpoint read would need unavailable memory.
};

struct UnicodeTextLayoutResult {
    std::int32_t result; // Native EAX, unless exit is outsideText.
    UnicodeTextLayoutExit exit;
    UnicodeGlyphDrawStatus firstDrawFailure = UnicodeGlyphDrawStatus::composited;
    std::int32_t maxWidth = 0;
};

struct UnicodeLayoutStyle {
    const UnicodeFont* font;
    UnicodeTextState::Style style;
};

void initializeUnicodeLayoutOutputs(const UnicodeTextLayoutOutputs& outputs);

// Runs the scan and replay on a caller-owned UTF-16 scratch copy of a native
// signed count. D/d may reverse units in place. Bounds are already normalized
// to the local surface; a null surface measures without drawing.
UnicodeTextLayoutResult layoutUnicodeText(const UnicodeTextState& state, UnicodeLayoutStyle& style,
                                          char16_t* units, std::size_t length, UnicodeTextBounds bounds,
                                          const UnicodeTextLayoutOutputs& outputs,
                                          const UnicodeGlyphSurface* surface = nullptr);

} // namespace nr2003::paintkit::play50
