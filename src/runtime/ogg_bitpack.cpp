#include "ogg_native.h"

namespace {
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

inline i32 add32(i32 left, i32 right) {
    return static_cast<i32>(static_cast<u32>(left) + static_cast<u32>(right));
}

inline u32 shift_left(u32 value, u32 count) {
    return value << (count & 31u);
}

inline u32 shift_right(u32 value, u32 count) {
    return value >> (count & 31u);
}

inline u8* offset_pointer(u8* pointer, i32 bytes) {
    return reinterpret_cast<u8*>(
        reinterpret_cast<std::uintptr_t>(pointer) +
        static_cast<std::uintptr_t>(static_cast<std::ptrdiff_t>(bytes)));
}

inline volatile u8* byte_pointer(u8* pointer, i32 bytes = 0) {
    return offset_pointer(pointer, bytes);
}

inline u8 end_bit_byte(volatile OggPackBuffer* buffer) {
    return *reinterpret_cast<volatile u8*>(&buffer->end_bit);
}

inline u32 mask_word(i32 bits) {
    return static_cast<const volatile u32*>(ogg_native::bit_masks_10004010)[bits];
}
}

// Native 10001000-10001036: five DWORD clears precede the real malloc call.
extern "C" void NR_OGG_CDECL oggpack_writeinit(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    b->end_byte = 0;
    b->end_bit = 0;
    b->buffer = nullptr;
    b->pointer = nullptr;
    b->storage = 0;
    auto* allocation = static_cast<u8*>(ogg_native::malloc(256));
    b->buffer = allocation;
    b->pointer = allocation;
    *byte_pointer(allocation) = 0;
    b->storage = 256;
}

// Native 10001040-1000105A: the byte clear can alias the live header.
extern "C" void NR_OGG_CDECL oggpack_reset(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    u8* allocation = b->buffer;
    b->pointer = allocation;
    *byte_pointer(allocation) = 0;
    b->end_byte = 0;
    b->end_bit = 0;
}

// Native 10001060-10001083: free is unconditional, then five DWORD stores.
extern "C" void NR_OGG_CDECL oggpack_writeclear(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    ogg_native::free(b->buffer);
    b->end_byte = 0;
    b->end_bit = 0;
    b->buffer = nullptr;
    b->pointer = nullptr;
    b->storage = 0;
}

// Native 10001090-100010B7.
extern "C" void NR_OGG_CDECL oggpack_readinit(OggPackBuffer* buffer, u8* input, i32 bytes) {
    volatile OggPackBuffer* b = buffer;
    b->end_byte = 0;
    b->end_bit = 0;
    b->buffer = nullptr;
    b->pointer = nullptr;
    b->storage = 0;
    b->pointer = input;
    b->buffer = input;
    b->storage = bytes;
}

// Native 100010C0-100011B4: retain post-realloc header reads and each byte-store reread.
extern "C" void NR_OGG_CDECL oggpack_write(OggPackBuffer* buffer, u32 value, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    const i32 old_end_byte = b->end_byte;
    const i32 old_storage = b->storage;
    if (add32(old_end_byte, 4) >= old_storage) {
        u8* old_buffer = b->buffer;
        auto* allocation = static_cast<u8*>(ogg_native::realloc(old_buffer, static_cast<u32>(old_storage) + 256u));
        const i32 new_storage = b->storage;
        const i32 new_end_byte = b->end_byte;
        u8* new_pointer = offset_pointer(allocation, new_end_byte);
        b->buffer = allocation;
        b->storage = add32(new_storage, 256);
        b->pointer = new_pointer;
    }
    const i32 first_end_bit = b->end_bit;
    value &= mask_word(bits);
    u8* first_pointer = b->pointer;
    const i32 total = add32(bits, first_end_bit);
    const u8 first_value = static_cast<u8>(shift_left(value & 255u, static_cast<u32>(first_end_bit)));
    const u8 first_byte = *byte_pointer(first_pointer);
    *byte_pointer(first_pointer) = static_cast<u8>(first_byte | first_value);
    if (total >= 8) {
        i32 end_bit = b->end_bit;
        u32 next = shift_right(value, 8u - static_cast<u32>(end_bit));
        u8* pointer = b->pointer;
        *byte_pointer(pointer, 1) = static_cast<u8>(next);
        if (total >= 16) {
            end_bit = b->end_bit;
            next = shift_right(value, 16u - static_cast<u32>(end_bit));
            pointer = b->pointer;
            *byte_pointer(pointer, 2) = static_cast<u8>(next);
            if (total >= 24) {
                end_bit = b->end_bit;
                next = shift_right(value, 24u - static_cast<u32>(end_bit));
                pointer = b->pointer;
                *byte_pointer(pointer, 3) = static_cast<u8>(next);
                if (total >= 32) {
                    end_bit = b->end_bit;
                    if (end_bit != 0) {
                        pointer = b->pointer;
                        next = shift_right(value, 32u - static_cast<u32>(end_bit));
                        *byte_pointer(pointer, 4) = static_cast<u8>(next);
                    } else {
                        pointer = b->pointer;
                        *byte_pointer(pointer, 4) = 0;
                    }
                }
            }
        }
    }
    u8* pointer = b->pointer;
    const i32 advance = total / 8;
    const i32 end_byte = b->end_byte;
    const i32 new_end_byte = add32(end_byte, advance);
    pointer = offset_pointer(pointer, advance);
    b->end_bit = static_cast<i32>(static_cast<u32>(total) & 7u);
    b->end_byte = new_end_byte;
    b->pointer = pointer;
}

// Native 100011C0-10001278: signed EOF checks, BYTE first shift, DWORD saved end bit.
extern "C" i32 NR_OGG_CDECL oggpack_look(OggPackBuffer* buffer, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_byte = b->end_byte;
    const i32 storage = b->storage;
    const i32 end_bit = b->end_bit;
    const u32 mask = mask_word(bits);
    const i32 total = add32(bits, end_bit);
    if (add32(end_byte, 4) >= storage && add32(add32(total, -1) / 8, end_byte) >= storage) {
        return -1;
    }
    u8* pointer = b->pointer;
    const u8 first_shift = end_bit_byte(b);
    u32 result = *byte_pointer(pointer);
    result = shift_right(result, first_shift);
    if (total > 8) {
        result |= shift_left(*byte_pointer(pointer, 1), 8u - static_cast<u32>(end_bit));
        if (total > 16) {
            result |= shift_left(*byte_pointer(pointer, 2), 16u - static_cast<u32>(end_bit));
            if (total > 24) {
                result |= shift_left(*byte_pointer(pointer, 3), 24u - static_cast<u32>(end_bit));
                if (total > 32 && end_bit != 0) {
                    result |= shift_left(*byte_pointer(pointer, 4), 32u - static_cast<u32>(end_bit));
                }
            }
        }
    }
    return static_cast<i32>(result & mask);
}

// Native 10001280-100012A0.
extern "C" i32 NR_OGG_CDECL oggpack_look1(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_byte = b->end_byte;
    const i32 storage = b->storage;
    if (end_byte >= storage) {
        return -1;
    }
    u8* pointer = b->pointer;
    const u8 shift = end_bit_byte(b);
    const u32 value = *byte_pointer(pointer);
    return static_cast<i32>(shift_right(value, shift) & 1u);
}

// Native 100012B0-100012F0: no EOF test, at most two bytes, distinct BYTE/DWORD loads.
extern "C" u32 NR_OGG_CDECL oggpack_look_huff(OggPackBuffer* buffer, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    u8* pointer = b->pointer;
    const u8 first_shift = end_bit_byte(b);
    const i32 end_bit = b->end_bit;
    u32 result = *byte_pointer(pointer);
    result = shift_right(result, first_shift);
    const u32 mask = mask_word(bits);
    if (add32(end_bit, bits) > 8) {
        result |= shift_left(*byte_pointer(pointer, 1), 8u - static_cast<u32>(end_bit));
    }
    return result & mask;
}

// Native 10001300-1000132C: signed truncation toward zero, not a logical right shift.
extern "C" void NR_OGG_CDECL oggpack_adv(OggPackBuffer* buffer, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    const i32 total = add32(bits, b->end_bit);
    b->end_bit = static_cast<i32>(static_cast<u32>(total) & 7u);
    u8* pointer = b->pointer;
    const i32 advance = total / 8;
    b->pointer = offset_pointer(pointer, advance);
    const i32 end_byte = b->end_byte;
    b->end_byte = add32(end_byte, advance);
}

// Native 10001330-10001353.
extern "C" void NR_OGG_CDECL oggpack_adv1(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_bit = add32(b->end_bit, 1);
    b->end_bit = end_bit;
    if (end_bit > 7) {
        u8* pointer = b->pointer;
        b->end_bit = 0;
        b->pointer = offset_pointer(pointer, 1);
        const i32 end_byte = b->end_byte;
        b->end_byte = add32(end_byte, 1);
    }
}

// Native 10001360-100013AE: failed bounds check returns -1 without any stores.
extern "C" i32 NR_OGG_CDECL oggpack_adv_huff(OggPackBuffer* buffer, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_bit = b->end_bit;
    const i32 end_byte = b->end_byte;
    const i32 total = add32(bits, end_bit);
    const i32 last = add32(add32(total, -1) / 8, end_byte);
    const i32 storage = b->storage;
    if (last >= storage) {
        return -1;
    }
    b->end_bit = static_cast<i32>(static_cast<u32>(total) & 7u);
    u8* pointer = b->pointer;
    const i32 advance = total / 8;
    pointer = offset_pointer(pointer, advance);
    b->end_byte = add32(advance, end_byte);
    b->pointer = pointer;
    return 0;
}

// Native 100013B0-10001484: EOF still advances and does not apply the mask to -1.
extern "C" i32 NR_OGG_CDECL oggpack_read(OggPackBuffer* buffer, i32 bits) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_bit = b->end_bit;
    const i32 storage = b->storage;
    const u32 mask = mask_word(bits);
    const i32 total = add32(bits, end_bit);
    const i32 end_byte = b->end_byte;
    u32 result = 0xffffffffu;
    bool available = add32(end_byte, 4) < storage;
    if (!available) {
        const i32 current_end_byte = b->end_byte;
        available = add32(add32(total, -1) / 8, current_end_byte) < storage;
    }
    if (available) {
        u8* pointer = b->pointer;
        result = *byte_pointer(pointer);
        const u8 first_shift = end_bit_byte(b);
        result = shift_right(result, first_shift);
        if (total > 8) {
            result |= shift_left(*byte_pointer(pointer, 1), 8u - static_cast<u32>(end_bit));
            if (total > 16) {
                result |= shift_left(*byte_pointer(pointer, 2), 16u - static_cast<u32>(end_bit));
                if (total > 24) {
                    result |= shift_left(*byte_pointer(pointer, 3), 24u - static_cast<u32>(end_bit));
                    if (total > 32 && end_bit != 0) {
                        result |= shift_left(*byte_pointer(pointer, 4), 32u - static_cast<u32>(end_bit));
                    }
                }
            }
        }
        result &= mask;
    }
    u8* pointer = b->pointer;
    const i32 advance = total / 8;
    b->end_bit = static_cast<i32>(static_cast<u32>(total) & 7u);
    b->pointer = offset_pointer(pointer, advance);
    const i32 current_end_byte = b->end_byte;
    b->end_byte = add32(advance, current_end_byte);
    return static_cast<i32>(result);
}

// Native 10001490-100014D2: saved end_byte is used after the byte access.
extern "C" i32 NR_OGG_CDECL oggpack_read1(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_byte = b->end_byte;
    const i32 storage = b->storage;
    u32 result = 0xffffffffu;
    if (end_byte < storage) {
        u8* pointer = b->pointer;
        result = *byte_pointer(pointer);
        const u8 shift = end_bit_byte(b);
        result = shift_right(result, shift) & 1u;
    }
    const i32 end_bit = add32(b->end_bit, 1);
    b->end_bit = end_bit;
    if (end_bit > 7) {
        u8* pointer = b->pointer;
        b->end_bit = 0;
        b->pointer = offset_pointer(pointer, 1);
        b->end_byte = add32(end_byte, 1);
    }
    return static_cast<i32>(result);
}

// Native 100014E0-100014F7.
extern "C" i32 NR_OGG_CDECL oggpack_bytes(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    const i32 rounded = add32(b->end_bit, 7);
    const i32 end_byte = b->end_byte;
    return add32(rounded / 8, end_byte);
}

// Native 10001500-1000150C.
extern "C" i32 NR_OGG_CDECL oggpack_bits(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    const i32 end_byte = b->end_byte;
    const i32 end_bit = b->end_bit;
    return static_cast<i32>(static_cast<u32>(end_byte) * 8u + static_cast<u32>(end_bit));
}

// Native 10001510-10001517.
extern "C" u8* NR_OGG_CDECL oggpack_get_buffer(OggPackBuffer* buffer) {
    volatile OggPackBuffer* b = buffer;
    return b->buffer;
}
