#include "comm_frame.h"
#include "tapi_fields.h"
#include "core/crt_memory.h"

namespace nr2003::network {

void __fastcall discard_comm_bytes_005cbf00(std::uint8_t* frame, void*, std::uint8_t* next) {
    const auto removed = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(next) -
                                                   reinterpret_cast<std::uintptr_t>(frame));
    const auto remaining = read_tapi_field<std::uint32_t>(frame, 0x400) - removed;
    write_tapi_field(frame, 0x411, read_tapi_field<std::uint32_t>(frame, 0x411) + removed);
    core::crt_move_006c5390(frame, next, remaining);
    write_tapi_field(frame, 0x400, remaining);
    std::memset(frame + remaining, 0xFF, removed);
}

void __fastcall select_comm_frame_005cc1a0(std::uint8_t* frame, void*,
                                         std::uint8_t* first, std::uint8_t* delimiter) {
    auto* end = frame + read_tapi_field<std::uint32_t>(frame, 0x400);
    write_tapi_field(frame, 0x404, first);
    write_tapi_field(frame, 0x408, delimiter - 1);
    if (first == end) return;
    while (*first == 0x7E) {
        if (++first == end) return;
    }
    while (first != end) {
        auto* found = static_cast<std::uint8_t*>(core::find_byte_006c7500(first, 0x7E,
            static_cast<std::uint32_t>(end - first)));
        if (!found) return;
        write_tapi_field(frame, 0x404, first);
        write_tapi_field(frame, 0x408, found - 1);
        first = found;
        if (first == end) return;
        while (*first == 0x7E) {
            if (++first == end) return;
        }
    }
}

void __fastcall advance_comm_frame_005cc0b0(std::uint8_t* frame, void*, std::uint32_t received) {
    const auto size = read_tapi_field<std::uint32_t>(frame, 0x400) + received;
    write_tapi_field(frame, 0x400, size);
    write_tapi_field(frame, 0x40D, read_tapi_field<std::uint32_t>(frame, 0x40D) + received);
    frame[0x40C] = 0;
    auto* end = frame + size;
    if (*frame != 0x7E) {
        auto* first = static_cast<std::uint8_t*>(core::find_byte_006c7500(frame, 0x7E, size));
        if (!first) {
            write_tapi_field(frame, 0x411, read_tapi_field<std::uint32_t>(frame, 0x411) +
                                          read_tapi_field<std::uint32_t>(frame, 0x400));
            write_tapi_field(frame, 0x400, std::uint32_t{0});
            frame[0x40C] = 0;
            std::memset(frame, 0xFF, 0x400);
            return;
        }
        discard_comm_bytes_005cbf00(frame, nullptr, first);
        end = frame + read_tapi_field<std::uint32_t>(frame, 0x400);
    }
    auto* first = frame;
    if (frame != end) {
        while (*first == 0x7E) {
            if (++first == end) break;
        }
        if (first != end) {
            auto* delimiter = static_cast<std::uint8_t*>(core::find_byte_006c7500(first, 0x7E,
                static_cast<std::uint32_t>(end - first)));
            if (delimiter) {
                frame[0x40C] = 1;
                select_comm_frame_005cc1a0(frame, nullptr, first, delimiter);
                return;
            }
            frame[0x40C] = 0;
            return;
        }
    }
    discard_comm_bytes_005cbf00(frame, nullptr, frame + read_tapi_field<std::uint32_t>(frame, 0x400) - 1);
    frame[0x40C] = 0;
}

std::int32_t __fastcall decode_comm_frame_005cbf50(std::uint8_t* frame, void*,
    std::uint32_t* size, std::uint8_t* output, std::uint32_t capacity) {
    std::memset(output, 0xFF, capacity);
    if (frame[0x40C] == 0) {
        *size = 0;
        return 0;
    }
    std::uint8_t decoded[0x400];
    std::memset(decoded, 0xFF, sizeof(decoded));
    auto* source = read_tapi_field<std::uint8_t*>(frame, 0x404);
    auto* end = read_tapi_field<std::uint8_t*>(frame, 0x408) + 1;
    std::uint32_t count = 0;
    while (source != end && count != sizeof(decoded)) {
        auto byte = *source;
        if (byte == 0x7D) {
            if (++source == end) break;
            byte = *source ^ 0x20;
        }
        decoded[count++] = byte;
        ++source;
    }
    std::int32_t result = 0;
    if (count != sizeof(decoded) && count >= 2 && crc16_005f7610(decoded, count, 0xFFFF) == 0xF0B8) {
        *size = count - 2;
        if (*size <= capacity) {
            std::memcpy(output, decoded, *size);
            result = 1;
        } else {
            *size = 0;
        }
    } else {
        *size = 0;
    }
    discard_comm_bytes_005cbf00(frame, nullptr, end);
    return result;
}

}
