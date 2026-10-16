#include "ogl_screenshot.h"
#include "ogl_framebuffer.h"
#include "../runtime/rts.h"
#include <GL/gl.h>

__declspec(dllimport) success __cdecl fileCreate(PapyFile**, const char*);
__declspec(dllimport) success __cdecl fileWriteUint8(PapyFile*, unsigned char);
__declspec(dllimport) success __cdecl fileWriteUint16(PapyFile*, unsigned short);

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {
void __cdecl probe_ogl_stack_10059d80();

namespace {
// Native import thunks read the IAT again on each call.
__declspec(noinline) success write_header_byte(PapyFile* file, unsigned char value) {
    return fileWriteUint8(file, value);
}

__declspec(noinline) success write_header_word(PapyFile* file, unsigned short value) {
    return fileWriteUint16(file, value);
}

__declspec(noinline) void read_pixel_row(std::int32_t row, std::int32_t width, void* pixels) {
    glReadPixels(0, row, width, 1, GL_RGB, GL_UNSIGNED_BYTE, pixels);
}

__declspec(noinline) success write_pixel_row(PapyFile* file, const void* pixels, unsigned long bytes) {
    return fileWrite(file, pixels, bytes);
}

#pragma pack(push, 1)
struct TgaHeader {
    std::uint8_t id_length, color_map_type, image_type;
    std::uint16_t color_map_start, color_map_length;
    std::uint8_t color_map_depth;
    std::uint16_t x_origin, y_origin, width, height;
    std::uint8_t pixel_depth, descriptor;
};
#pragma pack(pop)

struct ScreenshotFrame {
    void* renderer;
    std::uint8_t unused[3];
    std::uint8_t blue;
    std::int32_t column, height, row;
    std::uint8_t pixels[0x3000];
    void* rectangle;
    std::int32_t width;
    TgaHeader header;
    std::uint8_t padding[2];
    PapyFile* file;
};
static_assert(sizeof(TgaHeader) == 18 && sizeof(ScreenshotFrame) == 0x3034);
static_assert(offsetof(ScreenshotFrame, blue) == 7 && offsetof(ScreenshotFrame, column) == 8);
static_assert(offsetof(ScreenshotFrame, height) == 0xC && offsetof(ScreenshotFrame, row) == 0x10);
static_assert(offsetof(ScreenshotFrame, pixels) == 0x14 && offsetof(ScreenshotFrame, rectangle) == 0x3014);
static_assert(offsetof(ScreenshotFrame, width) == 0x3018 && offsetof(ScreenshotFrame, header) == 0x301C);
static_assert(offsetof(ScreenshotFrame, file) == 0x3030);

std::int32_t absolute_difference(std::uint32_t end, std::uint32_t start) {
    const auto difference = end - start;
    const auto sign = 0u - (difference >> 31);
    return static_cast<std::int32_t>((difference ^ sign) - sign);
}

std::uint32_t __fastcall save_screenshot_frame(volatile ScreenshotFrame* frame) {
    const auto base = reinterpret_cast<std::uintptr_t>(frame);
    const auto path = *reinterpret_cast<const char* volatile*>(base + 0x303C);
    if (!fileCreate(reinterpret_cast<PapyFile**>(base + offsetof(ScreenshotFrame, file)), path)) return 0;

    refresh_ogl_client_rectangle_10015af0(ogl_frame_field<void*>(frame->renderer, 0xAA));
    frame->rectangle = get_ogl_client_rectangle_1000a750(ogl_frame_field<void*>(frame->renderer, 0xAA));
    glReadBuffer(GL_BACK);
    const auto horizontal_end = frame->rectangle;
    const auto horizontal_start = frame->rectangle;
    const auto right = ogl_frame_field<std::uint32_t>(horizontal_end, 8);
    const auto left = ogl_frame_field<std::uint32_t>(horizontal_start, 0);
    frame->width = absolute_difference(right, left);
    const auto vertical_end = frame->rectangle;
    const auto vertical_start = frame->rectangle;
    const auto bottom = ogl_frame_field<std::uint32_t>(vertical_end, 12);
    const auto top = ogl_frame_field<std::uint32_t>(vertical_start, 4);
    frame->height = absolute_difference(bottom, top);

    frame->header.id_length = 0;
    frame->header.color_map_type = 0;
    frame->header.image_type = 2;
    frame->header.color_map_start = 0;
    frame->header.color_map_length = 0;
    frame->header.color_map_depth = 0;
    frame->header.x_origin = 0;
    frame->header.y_origin = 0;
    frame->header.width = static_cast<std::uint16_t>(frame->width);
    frame->header.height = static_cast<std::uint16_t>(frame->height);
    frame->header.descriptor = 0x20;
    frame->header.pixel_depth = 24;
    write_header_byte(frame->file, frame->header.id_length);
    write_header_byte(frame->file, frame->header.color_map_type);
    write_header_byte(frame->file, frame->header.image_type);
    write_header_word(frame->file, frame->header.color_map_start);
    write_header_word(frame->file, frame->header.color_map_length);
    write_header_byte(frame->file, frame->header.color_map_depth);
    write_header_word(frame->file, frame->header.x_origin);
    write_header_word(frame->file, frame->header.y_origin);
    write_header_word(frame->file, frame->header.width);
    write_header_word(frame->file, frame->header.height);
    write_header_byte(frame->file, frame->header.pixel_depth);
    write_header_byte(frame->file, frame->header.descriptor);

    frame->row = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame->height) - 1u);
    while (frame->row >= 0) {
        const auto width = frame->width;
        const auto row = frame->row;
        read_pixel_row(row, width, reinterpret_cast<void*>(base + offsetof(ScreenshotFrame, pixels)));
        frame->column = 0;
        while (frame->column < frame->width) {
            const auto first = base + offsetof(ScreenshotFrame, pixels)
                + static_cast<std::uint32_t>(frame->column) * 3u;
            frame->blue = *reinterpret_cast<volatile std::uint8_t*>(first);
            const auto target = base + offsetof(ScreenshotFrame, pixels)
                + static_cast<std::uint32_t>(frame->column) * 3u;
            const auto third = base + offsetof(ScreenshotFrame, pixels)
                + static_cast<std::uint32_t>(frame->column) * 3u + 2u;
            *reinterpret_cast<volatile std::uint8_t*>(target) = *reinterpret_cast<volatile std::uint8_t*>(third);
            const auto last = base + offsetof(ScreenshotFrame, pixels)
                + static_cast<std::uint32_t>(frame->column) * 3u + 2u;
            *reinterpret_cast<volatile std::uint8_t*>(last) = frame->blue;
            frame->column = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame->column) + 1u);
        }
        if (!write_pixel_row(frame->file, reinterpret_cast<void*>(base + offsetof(ScreenshotFrame, pixels)),
            static_cast<std::uint32_t>(frame->width) * 3u)) break;
        frame->row = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame->row) - 1u);
    }
    fileClose(frame->file);
    return frame->row < 0 ? 1u : 0u;
}
}

// rend_ogl.dll 1001443A. The shell retains the probe and native scratch aliases.
__declspec(naked) std::uint32_t __fastcall save_ogl_screenshot_1001443a(void*, void*, const char*) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 03034h
        call probe_ogl_stack_10059d80
        mov dword ptr [ebp - 03034h], ecx
        lea ecx, [ebp - 03034h]
        call save_screenshot_frame
        mov esp, ebp
        pop ebp
        ret 4
    }
}

// rend_ogl.dll 10015AF0, 48 bytes.
void __fastcall refresh_ogl_client_rectangle_10015af0(void* drawable) {
    const auto rectangle = reinterpret_cast<RECT*>(reinterpret_cast<std::uintptr_t>(drawable) + 0x14);
    GetClientRect(ogl_frame_field<HWND>(drawable, 8), rectangle);
    const auto left = ogl_frame_field<std::uint32_t>(rectangle, 0);
    if (left == ogl_frame_field<std::uint32_t>(drawable, 0x1C))
        ogl_frame_field<std::uint32_t>(drawable, 0x1C) = left + 1u;
    const auto top = ogl_frame_field<std::uint32_t>(drawable, 0x18);
    if (top == ogl_frame_field<std::uint32_t>(drawable, 0x20))
        ogl_frame_field<std::uint32_t>(drawable, 0x20) = top + 1u;
}

// rend_ogl.dll 1000A750, 4 bytes.
void* __fastcall get_ogl_client_rectangle_1000a750(void* drawable) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(drawable) + 0x14);
}
}
