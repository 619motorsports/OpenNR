#include "rts_message_format.h"
#include "physics/rts_native_scan.h"

namespace nr2003::network {
using namespace nr::physics;

// rts.dll 10018341, 280 bytes. The native stream argument slot also holds the write result.
std::int32_t __cdecl rts_flush_character_10018341(std::int32_t character, RtsFile* stream) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    auto flags = file->flags;
    const auto descriptor = file->descriptor;
    if ((flags & 0x82) == 0 || (flags & 0x40) != 0) {
        file->flags = flags | 0x20;
        return -1;
    }
    if ((flags & 1) != 0) {
        file->count &= 0;
        if ((flags & 0x10) == 0) {
            file->flags = flags | 0x20;
            return -1;
        }
        const auto base = file->base;
        flags &= 0xfffffffeu;
        file->cursor = base;
        file->flags = flags;
    }
    flags = file->flags;
    file->count &= 0;
    auto& result_slot = *reinterpret_cast<volatile std::uintptr_t*>(&stream);
    result_slot &= 0;
    flags = (flags & 0xffffffefu) | 2;
    file->flags = flags;
    if ((flags & 0x10c) == 0) {
        if ((file != rts_iob_1002c860 + 1 && file != rts_iob_1002c860 + 2) ||
            rts_descriptor_terminal_1001cc9f(descriptor) == 0)
            rts_getbuf_1001cc5b(file);
    }
    std::int32_t expected;
    const auto buffer_flags = *reinterpret_cast<volatile std::uint16_t*>(&file->flags);
    if ((buffer_flags & 0x108) != 0) {
        auto* base = file->base;
        const auto cursor = file->cursor;
        expected = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(cursor) -
            reinterpret_cast<std::uintptr_t>(base));
        file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + 1u);
        const auto size = file->buffer_size;
        file->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(size) - 1u);
        if (expected > 0) {
            result_slot = static_cast<std::uint32_t>(rts_write_1001a567(
                descriptor, base, static_cast<std::uint32_t>(expected)));
        } else {
            const auto lowio_flags = descriptor == UINT32_MAX
                ? *reinterpret_cast<volatile std::uint8_t*>(rts_bad_lowio_1002cd08 + 4)
                : rts_lowio_entry(descriptor)->flags;
            if ((lowio_flags & 0x20) != 0)
                rts_seek_descriptor_1001aff2(descriptor, 0, 2);
        }
        auto* target = file->base;
        const auto value = *reinterpret_cast<volatile std::uint8_t*>(&character);
        *reinterpret_cast<volatile std::uint8_t*>(target) = value;
    } else {
        expected = 1;
        result_slot = static_cast<std::uint32_t>(rts_write_1001a567(descriptor, &character, 1));
    }
    if (result_slot != static_cast<std::uint32_t>(expected)) {
        file->flags |= 0x20;
        return -1;
    }
    volatile std::uint32_t returned = *reinterpret_cast<volatile std::uint32_t*>(&character);
    return returned & 0xff;
}

}
