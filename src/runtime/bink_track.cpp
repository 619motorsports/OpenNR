#include "bink_state.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

namespace bink {

// 3001bc20. The transform and bitstream reader share this entry point.
std::uint32_t __cdecl decode_audio_payload_3001bc20(std::uint32_t samples, float scale,
    std::uint32_t* scratch, float* coefficients, std::int16_t* pcm,
    const std::uint8_t* input, std::uint32_t band_count, const std::uint32_t* band_edges);

namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;

struct AudioDecoder {
    Word block_samples;
    float scale;
    Word overlap_samples;
    void* auxiliary;
    std::int16_t* pcm;
    Word first_block;
    Word band_count;
    Word band_edges[26];
    Word scratch[256];
    float coefficients[2048];
    std::int16_t overlap[256];
    Word work_limit;
};

static_assert(sizeof(AudioDecoder) == 0x2688);
static_assert(offsetof(AudioDecoder, band_edges) == 0x1c);
static_assert(offsetof(AudioDecoder, scratch) == 0x84);
static_assert(offsetof(AudioDecoder, coefficients) == 0x484);
static_assert(offsetof(AudioDecoder, overlap) == 0x2484);
static_assert(offsetof(AudioDecoder, work_limit) == 0x2684);

struct Track {
    Word sample_rate;
    Word bits;
    Word channels;
    Word max_size;
    void* stream;
    void* decoder;
    Word index;
};

static_assert(sizeof(Track) == 0x1c);
static_assert(offsetof(Track, decoder) == 0x14);

constexpr Word band_frequencies[]{
    0, 100, 200, 300, 400, 510, 630, 770, 920, 1080, 1270, 1480, 1720,
    2000, 2320, 2700, 3150, 3700, 4400, 5300, 6400, 7700, 9500, 12000, 15500,
};

Word track_count(const void* stream) {
    return *reinterpret_cast<const Word*>(static_cast<const Byte*>(stream) + 0xf0);
}

Word packet_word(const Byte* packet) {
    Word value;
    std::memcpy(&value, packet, sizeof(value));
    return value;
}

alignas(4) Byte logo_bytes[]{
#include "bink_logo_bytes.inc"
};
static_assert(sizeof(logo_bytes) == 0x3a00);

} // namespace

// 3001ba10
void* __stdcall open_audio_decoder_3001ba10(Word rate, Word channels, Word mode) {
    const Word extra = (mode & 1) ? 0x2000 : 0x6000;
    auto* memory = allocate_30001020(sizeof(AudioDecoder) + extra);
    if (!memory) return nullptr;

    auto* decoder = ::new (memory) AudioDecoder{};
    auto* storage = reinterpret_cast<Byte*>(decoder + 1);
    decoder->pcm = reinterpret_cast<std::int16_t*>(storage);
    decoder->auxiliary = storage + 0x2000;
    decoder->work_limit = 0x3000;
    const Word base_samples = rate >= 44100 ? 2048 : rate >= 22050 ? 1024 : 512;
    const Word samples = base_samples * channels;
    decoder->block_samples = samples;
    decoder->overlap_samples = samples >> 4;

    const auto root = __builtin_sqrtl(static_cast<long double>(static_cast<std::int64_t>(samples)));
    decoder->scale = static_cast<float>(2.0L / root);

    const Word nyquist = (rate * channels + 1) >> 1;
    const Word half_samples = samples >> 1;
    Word bands = 0;
    for (const Word frequency : band_frequencies) {
        if (frequency >= nyquist) break;
        decoder->band_edges[bands++] = (frequency * half_samples) / nyquist;
    }
    decoder->band_count = bands;
    decoder->band_edges[bands] = half_samples;
    decoder->first_block = 1;
    return decoder;
}

// 3001c0f0
void __stdcall close_audio_decoder_3001c0f0(void* decoder) {
    free_300010a0(decoder);
}

// 3001bb30
void __stdcall decode_audio_block_3001bb30(void* handle, const std::int16_t** pcm,
    Word* bytes, const Byte* input, const Byte** next_input) {
    auto& decoder = *static_cast<AudioDecoder*>(handle);
    const Word input_delta = decode_audio_payload_3001bc20(decoder.block_samples,
        decoder.scale, decoder.scratch, decoder.coefficients, decoder.pcm, input,
        decoder.band_count, decoder.band_edges);

    const Word overlap = decoder.overlap_samples;
    if (decoder.first_block) {
        decoder.first_block = 0;
    } else {
        for (Word i = 0; i < overlap; ++i) {
            // Native DIV treats the wrapped sum as unsigned.
            const Word mixed = (overlap - i) * static_cast<Word>(decoder.overlap[i])
                + i * static_cast<Word>(decoder.pcm[i]);
            decoder.pcm[i] = static_cast<std::int16_t>(mixed / overlap);
        }
    }
    const Word output_samples = decoder.block_samples - overlap;
    if (overlap) {
        std::memcpy(decoder.overlap, decoder.pcm + output_samples,
            overlap * sizeof(std::int16_t));
    }
    if (bytes) *bytes = output_samples * sizeof(std::int16_t);
    if (pcm) *pcm = decoder.pcm;
    if (next_input) *next_input = input + input_delta;
}

void* __stdcall BinkOpenTrack(void* stream, Word index) {
    if (!stream || index >= track_count(stream)) return nullptr;
    const Word type = BinkGetTrackType(stream, index);
    if (!(type & 0x80000000u)) return nullptr;

    const auto channels = [](Word flags) { return ((flags >> 29) & 1) + 1; };
    void* decoder = open_audio_decoder_3001ba10(type & 0xffffu, channels(type), 1);
    if (!decoder) return nullptr;
    void* memory = allocate_30001020(sizeof(Track));
    if (!memory) {
        close_audio_decoder_3001c0f0(decoder);
        return nullptr;
    }

    // The allocator can call user code, so read the track type again.
    const Word current_type = BinkGetTrackType(stream, index);
    const Word bits = (current_type & 0x40000000u) ? 16 : 8;
    const Word aligned_size = (BinkGetTrackMaxSize(stream, index) + 3) & ~3u;
    return ::new (memory) Track{current_type & 0xffffu, bits, channels(current_type),
        bits == 8 ? aligned_size >> 1 : aligned_size, stream, decoder, index};
}

void __stdcall BinkCloseTrack(void* handle) {
    if (!handle) return;
    auto* track = static_cast<Track*>(handle);
    if (track->decoder) {
        close_audio_decoder_3001c0f0(track->decoder);
        track->decoder = nullptr;
    }
    free_300010a0(track);
}

Word __stdcall BinkGetTrackData(void* handle, void* destination) {
    if (!handle) return 0;
    const auto* track = static_cast<const Track*>(handle);
    const void* stream = track->stream;
    const auto* packet = *reinterpret_cast<Byte* const*>(static_cast<const Byte*>(stream) + 0x104);
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(track_count(stream)); ++index) {
        const Word packet_size = packet_word(packet);
        packet += sizeof(Word);
        if (static_cast<Word>(index) != track->index || !packet_size) {
            packet += packet_size;
            continue;
        }

        Word remaining = packet_word(packet);
        packet += sizeof(Word);
        auto* output = static_cast<Byte*>(destination);
        Word written = 0;
        while (remaining) {
            const std::int16_t* pcm;
            Word decoded;
            decode_audio_block_3001bb30(track->decoder, &pcm, &decoded, packet, &packet);
            decoded = (std::min)(decoded, remaining);
            remaining -= decoded;
            if (track->bits == 16) {
                if (decoded) std::memcpy(output, pcm, decoded);
            } else {
                decoded >>= 1;
                const auto* source = reinterpret_cast<const Byte*>(pcm);
                for (Word i = 0; i < decoded; ++i) output[i] = source[2 * i + 1] ^ 0x80u;
            }
            output += decoded;
            written += decoded;
        }
        return written;
    }
    return 0;
}

void* __stdcall BinkLogoAddress() {
    return logo_bytes;
}

} // namespace bink
