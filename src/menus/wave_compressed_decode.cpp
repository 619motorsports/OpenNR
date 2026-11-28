#include "wave_compressed.h"

#include "runtime/vorbisfile_native.h"

namespace nr2003::menus {
namespace {

const ::VorbisCallbacks callbacks{
    reinterpret_cast<decltype(::VorbisCallbacks::read)>(read_compressed_callback_004f0ba0),
    reinterpret_cast<decltype(::VorbisCallbacks::seek)>(seek_compressed_callback_004f0c90),
    reinterpret_cast<decltype(::VorbisCallbacks::close)>(close_compressed_callback_004f0d40),
    reinterpret_cast<decltype(::VorbisCallbacks::tell)>(tell_compressed_callback_004f0d50),
};

void drop_block(WaveBlock* block) {
    if (!block) return;
    auto& references = static_cast<volatile WaveBlock*>(block)->references;
    const auto remaining = references - 1;
    references = remaining;
    if (!remaining) mem_free_005cfccc(block);
}

} // namespace

// Main 004F0DC0 / Server 004F08D0 open the decoder with an owned memory source.
bool __fastcall decode_compressed_wave_004f0dc0(CompressedWaveState* state, void*, WaveBuffer copy,
    std::uint16_t* channels, std::uint32_t* rate) {
    auto* const block = copy.block;
    if (block) ++static_cast<volatile WaveBlock*>(block)->references;
    auto& fields = *static_cast<volatile CompressedWaveState*>(state);
    drop_block(fields.input.block);
    fields.input.block = block;

    auto* const decoder = reinterpret_cast<::VorbisFile*>(state->decoder);
    const bool failed = ::ov_open_callbacks(state, decoder, nullptr, 0, callbacks) != 0;
    if (!failed) {
        auto* const info = ::ov_info(decoder, -1);
        const auto count = *reinterpret_cast<const volatile std::uint16_t*>(&info->channels);
        fields.info = reinterpret_cast<VorbisInfo*>(info);
        const auto frequency = static_cast<const volatile ::VorbisInfo*>(info)->rate;
        *static_cast<volatile std::uint16_t*>(channels) = count;
        *static_cast<volatile std::uint32_t*>(rate) = static_cast<std::uint32_t>(frequency);
        fields.pcm_total_low = static_cast<std::uint32_t>(::ov_pcm_total(decoder, -1));
        fields.bitstream = 0;
        fields.valid = 1;
    }
    drop_block(block);
    return failed;
}

// Main 004F0EF0 / Server 004F0A00 clear validity after ov_clear.
void __fastcall close_compressed_wave_004f0ef0(CompressedWaveState* state) {
    ::ov_clear(reinterpret_cast<::VorbisFile*>(state->decoder));
    static_cast<volatile CompressedWaveState*>(state)->valid = 0;
}

} // namespace nr2003::menus

namespace nr2003::server {
using namespace menus;

CompressedWaveState* __fastcall initialize_compressed_state_004f0870(CompressedWaveState* state) {
    return initialize_compressed_state_004f0d60(state);
}

bool __fastcall decode_compressed_wave_004f08d0(CompressedWaveState* state, void*, WaveBuffer copy,
    std::uint16_t* channels, std::uint32_t* rate) {
    return decode_compressed_wave_004f0dc0(state, nullptr, copy, channels, rate);
}

void __fastcall close_compressed_wave_004f0a00(CompressedWaveState* state) {
    close_compressed_wave_004f0ef0(state);
}

}
