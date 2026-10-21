#include "../menus/sound_bank_pcm.h"
#include "session_voice_interfaces.h"
#include <mmintrin.h>
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
#pragma optimize("y", off)
namespace nr2003::core {
namespace {
struct ReadScratch {
    void *output;
    std::uint32_t groups;
    std::uint32_t next_end;
    volatile std::uint16_t *previous;
    std::uint32_t remainder;
    std::uint32_t mmx_subtract;
    std::uint32_t cursor;
    std::uint32_t remaining;
    std::uint32_t returned;
};
static_assert(sizeof(ReadScratch) == 36 && offsetof(ReadScratch, returned) == 32);
std::int32_t sample8(std::uint32_t address) {
    return static_cast<std::int16_t>(
        static_cast<std::uint16_t>(*reinterpret_cast<volatile std::uint8_t *>(address) ^ 0x80u) << 8);
}
void store_sample(std::uint32_t address, std::int32_t sample) {
    *reinterpret_cast<volatile std::uint16_t *>(address) = static_cast<std::uint16_t>(sample);
}
__declspec(noinline) void expand_mmx(std::uint32_t count, std::uint32_t end, std::uint32_t source,
                                     std::int16_t previous, volatile std::uint32_t *next_end) {
    auto last = static_cast<std::int16_t>((previous >> 8) + 0x7f);
    const auto multiplier = _mm_set_pi16(0x60, 0x40, 0x20, 0);
    const auto subtract = _mm_set1_pi16(0x7f00);
    do {
        end -= 8u;
        const auto next = static_cast<std::int16_t>(
            static_cast<std::int8_t>(*reinterpret_cast<volatile std::uint8_t *>(source) ^ 0x80u) + 0x7f);
        const auto difference = _mm_set1_pi16(static_cast<std::int16_t>(last - next));
        auto value = _mm_mullo_pi16(difference, multiplier);
        value = _mm_srli_pi16(value, 7);
        value = _mm_adds_pi16(value, _mm_set1_pi16(next));
        value = _mm_slli_pi16(value, 8);
        value = _mm_sub_pi16(value, subtract);
        *reinterpret_cast<__m64 *>(end) = value;
        last = next;
        --source;
        --count;
    } while (static_cast<std::int32_t>(count) > 0);
    *next_end = end;
    _mm_empty();
}

struct ReadArguments {
    void *volatile output;
    std::uint32_t volatile samples;
    std::uint32_t volatile ignored;
};
__declspec(noinline) std::uint32_t __cdecl read_5512_body(SessionSourceVoice *voice, ReadArguments &arguments,
                                                          ReadScratch volatile &scratch) {
    auto &output = arguments.output;
    auto &samples = arguments.samples;
    auto *current = static_cast<volatile SessionSourceVoice *>(voice);
    auto *provider = reinterpret_cast<void *>(current->unknown_1c);
    if (!provider)
        return 0;
    const auto requested = samples;
    if (!requested)
        return 0;
    scratch.output = output;
    const auto initial_phase = current->unknown_28;
    auto *phase = reinterpret_cast<volatile std::uint8_t *>(&samples);
    *phase = initial_phase;
    const auto remainder = static_cast<std::uint32_t>((4 - static_cast<int>(initial_phase)) % 4);
    scratch.returned = 0;
    scratch.remainder = remainder;
    std::int32_t weights[4] = {0, 0x1fff, 0x3fff, 0x5fff};
    std::uint32_t source_count = 0;
    if (requested > remainder) {
        const auto difference = requested - remainder;
        source_count = (difference >> 2) + ((difference & 3) != 0);
    }
    if (source_count > requested * 2u)
        source_count = requested * 2u;
    if (source_count) {
        auto *table = *reinterpret_cast<void **volatile *>(provider);
        auto *receiver = reinterpret_cast<void *>(current->unknown_1c);
        reinterpret_cast<void(__thiscall *)(void *, void **, std::uint32_t, std::uint32_t, std::uint32_t *)>(
            table[5])(receiver, const_cast<void **>(&scratch.output), source_count, 1,
                      const_cast<std::uint32_t *>(&scratch.returned));
    }
    auto remaining = remainder + scratch.returned * 4u;
    scratch.remaining = remaining;
    if (remaining > requested) {
        scratch.remaining = requested;
        remaining = requested;
    }
    const auto old_previous = static_cast<std::int16_t>(current->unknown_29);
    auto saved_previous = old_previous;
    const auto public_phase = *phase;
    const auto old_current = static_cast<std::int16_t>(current->unknown_2b);
    auto saved_current = old_current;
    const auto output_count = remaining;
    *phase = (public_phase + remaining - 1u) & 3;
    auto *previous = reinterpret_cast<volatile std::uint16_t *>(reinterpret_cast<std::uint8_t *>(voice) + 0x29);
    auto *latest = reinterpret_cast<volatile std::uint16_t *>(reinterpret_cast<std::uint8_t *>(voice) + 0x2b);
    scratch.previous = previous;
    auto destination = reinterpret_cast<std::uint32_t>(output) + remaining * 2u - 2u;
    std::uint32_t index = *phase;
    if (scratch.returned > 1) {
        auto cursor = reinterpret_cast<std::uint32_t>(output) + scratch.returned - 2u;
        saved_previous = static_cast<std::int16_t>(sample8(cursor));
        saved_current =
            static_cast<std::int16_t>(sample8(reinterpret_cast<std::uint32_t>(output) + scratch.returned - 1u));
        if (*phase == 3)
            *scratch.previous = static_cast<std::uint16_t>(saved_current);
        else
            *latest = static_cast<std::uint16_t>(saved_current);
        scratch.cursor = cursor;
        if (*phase < 3 && remaining > scratch.remainder + 4u) {
            index = *phase;
            do {
                *latest = *latest;
                const auto last = static_cast<std::int16_t>(*latest);
                const auto value = sample8(scratch.cursor);
                *scratch.previous = static_cast<std::uint16_t>(value);
                const auto sample = ((last - value) * weights[index] >> 15) + value;
                const auto source_before_store = scratch.cursor;
                const auto next = 3u - ((0u - *phase) & 3u);
                store_sample(destination, sample);
                destination -= 2u;
                *phase = static_cast<std::uint8_t>(next);
                index = static_cast<std::uint8_t>(samples);
                cursor = source_before_store - ((index + 1u) >> 2);
                --remaining;
                scratch.cursor = cursor;
            } while (*phase != 3 && remaining > scratch.remainder + 4u);
            scratch.remaining = remaining;
        } else
            index = static_cast<std::uint8_t>(samples);
        if (remaining > scratch.remainder + 4u && *phase == 3) {
            const auto groups = (remaining - scratch.remainder - 4u) >> 2;
            if (groups) {
                scratch.groups = groups;
                auto previous_sample = static_cast<std::int16_t>(*scratch.previous);
                auto bulk_cursor = scratch.cursor;
                auto end = destination;
                if (static_cast<std::int32_t>(groups) > 0) {
                    scratch.next_end = destination + 2u;
                    if (menus::sound_mmx_available_005cfea6()) {
                        scratch.mmx_subtract = 0x7f007f00;
                        scratch.cursor = 0x7f007f00;
                        const auto count = scratch.groups;
                        const auto end_address = scratch.next_end;
                        expand_mmx(count, end_address, bulk_cursor, previous_sample, &scratch.next_end);
                        end = scratch.next_end;
                        remaining = scratch.remaining;
                        index = static_cast<std::uint8_t>(samples);
                    } else {
                        end = scratch.next_end;
                        const auto start = scratch.cursor - groups;
                        do {
                            end -= 8u;
                            const auto value = sample8(start + scratch.groups);
                            const auto difference = previous_sample - value;
                            store_sample(end, value);
                            store_sample(end + 2u, ((difference * 0x1fff) >> 15) + value);
                            store_sample(end + 4u, ((difference * 0x3fff) >> 15) + value);
                            previous_sample = static_cast<std::int16_t>(value);
                            const auto count = scratch.groups - 1u;
                            store_sample(end + 6u, ((difference * 0x5fff) >> 15) + value);
                            scratch.groups = count;
                        } while (scratch.groups);
                    }
                }
                destination = end - 2u;
                remaining -= groups * 4u;
                scratch.remaining = remaining;
            }
        }
    } else if (scratch.returned == 1) {
        saved_previous = old_current;
        saved_current = static_cast<std::int16_t>(sample8(reinterpret_cast<std::uint32_t>(output)));
    }
    if (scratch.returned && remaining > scratch.remainder) {
        const auto first = sample8(reinterpret_cast<std::uint32_t>(output));
        *latest = static_cast<std::uint16_t>(first);
        *scratch.previous = static_cast<std::uint16_t>(old_current);
        output = reinterpret_cast<void *>(first);
        do {
            const auto difference = reinterpret_cast<std::int32_t>(output) - old_current;
            const auto value = ((weights[index] * difference) >> 15) + old_current;
            const auto next = 3u - ((0u - *phase) & 3u);
            store_sample(destination, value);
            destination -= 2u;
            --remaining;
            *phase = static_cast<std::uint8_t>(next);
            index = static_cast<std::uint8_t>(samples);
        } while (remaining > scratch.remainder);
    }
    if (remaining) {
        const auto difference = old_current - old_previous;
        do {
            const auto next = 3u - ((0u - *phase) & 3u);
            store_sample(destination, ((weights[index] * difference) >> 15) + old_previous);
            destination -= 2u;
            *phase = static_cast<std::uint8_t>(next);
            --remaining;
            index = static_cast<std::uint8_t>(samples);
        } while (remaining);
    }
    current->unknown_28 = (current->unknown_28 + output_count) & 3u;
    *scratch.previous = static_cast<std::uint16_t>(saved_previous);
    *latest = static_cast<std::uint16_t>(saved_current);
    return output_count;
}
}
// Main 004F28A0..004F2D1C. Reserve the native exposed locals beside the actual public argument words.
__declspec(naked) std::uint32_t __fastcall read_source_5512_004f28a0(SessionSourceVoice *, void *, void *,
                                                                     std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,6ch
        push ebx
        push esi
        push edi
        lea eax,[ebp-24h]
        lea edx,[ebp+8]
        push eax
        push edx
        push ecx
        call read_5512_body
        add esp,12
        pop edi
        pop esi
        pop ebx
        mov esp,ebp
        pop ebp
        ret 12
    }
}
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
