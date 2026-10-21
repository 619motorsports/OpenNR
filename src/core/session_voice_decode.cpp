#include "session_voice_decode.h"
#include "../runtime/rts.h"
#include "../menus/view_object_initialize.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 004ED770..004ED9B3. Successful streaming keeps the native open MMIO handle.
void* __cdecl decode_session_voice_004ed770(::PapyFile* volatile file, std::uint32_t volatile scale,
    std::uint32_t volatile repeat, void* volatile source, std::uint32_t volatile clone,
    std::uint32_t streaming, std::uint32_t* volatile rate, std::uint16_t* volatile bits,
    std::uint16_t* volatile channels) {
    WAVEFORMATEX format;
    if (static_cast<std::uint8_t>(streaming) == 0) {
        format.wFormatTag = 1;
        format.nChannels = *reinterpret_cast<const volatile std::uint16_t*>(channels);
        format.nSamplesPerSec = *reinterpret_cast<const volatile std::uint32_t*>(rate);
        format.wBitsPerSample = *reinterpret_cast<const volatile std::uint16_t*>(bits);
        return create_session_voice_004ed9c0(source, clone, &format, repeat, scale, rate, bits, channels);
    }
    auto* captured_file = file;
    const auto size = static_cast<std::int32_t>(::fileSize(captured_file));
    auto length = size < 0x800 ? size : 0x800;
    const auto open = &::mmioOpenA;
    char* buffer = nullptr;
    std::int32_t attempt = 0;
    while (attempt < 5 && length <= size) {
        if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
        void* volatile allocation;
        const auto allocated = static_cast<std::uint32_t>(menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), std::uint32_t(length)));
        const auto returned = reinterpret_cast<std::uintptr_t>(allocation);
        buffer = reinterpret_cast<char*>((0u - std::uint32_t(allocated != 0)) & returned);
        ::fileSeekFromStart(captured_file, 0);
        if (static_cast<std::uint32_t>(::_fileReadExact(captured_file, buffer, std::uint32_t(length))) != 0) {
            MMIOINFO info;
            auto* words = reinterpret_cast<volatile std::uint32_t*>(&info);
            for (unsigned i = 0; i != 18; ++i) words[i] = 0;
            HMMIO handle = nullptr;
            info.pchBuffer = buffer;
            info.cchBuffer = length;
            info.fccIOProc = 0x204d454d;
            handle = open(nullptr, &info, 0);
            if (handle != nullptr) {
                MMCKINFO container;
                if (menus::read_wave_header_004edea0(&handle, &container, &format)) {
                    MMCKINFO data;
                    data.ckid = 0x61746164;
                    if (::mmioDescend(handle, &data, &container, 0x10) == 0) {
                        auto* const captured_source = source;
                        auto* table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, ::PapyFile*)>(table[8])(captured_source, file);
                        const auto offset = *static_cast<volatile DWORD*>(&data.dwDataOffset);
                        table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(table[9])(captured_source, offset);
                        const auto bytes = *static_cast<volatile DWORD*>(&data.cksize);
                        table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(table[10])(captured_source, bytes);
                        if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
                        return create_session_voice_004ed9c0(captured_source, clone, &format, repeat, scale, rate, bits, channels);
                    }
                }
                ::mmioClose(handle, 0);
            }
        }
        captured_file = file;
        length = static_cast<std::int32_t>(std::uint32_t(length) + 0x400u);
        ++attempt;
    }
    if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
    return nullptr;
}

// Main 004ED9C0..004EDB01. All three optional outputs receive DWORD stores.
void* __cdecl create_session_voice_004ed9c0(void* volatile source, std::uint32_t volatile clone,
    const WAVEFORMATEX* input, std::uint32_t volatile repeat, std::uint32_t volatile scale,
    std::uint32_t* volatile rate, std::uint16_t* volatile bits, std::uint16_t* volatile channels) {
    auto& format = *static_cast<const volatile WAVEFORMATEX*>(input);
    auto* destination = rate;
    if (destination != nullptr) *static_cast<volatile std::uint32_t*>(destination) = format.nSamplesPerSec;
    auto* bits_destination = bits;
    if (bits_destination != nullptr) *reinterpret_cast<volatile std::uint32_t*>(bits_destination) = format.wBitsPerSample;
    auto* channels_destination = channels;
    if (channels_destination != nullptr) *reinterpret_cast<volatile std::uint32_t*>(channels_destination) = format.nChannels;
    if (format.wFormatTag != 1) return nullptr;
    const auto mono = format.nChannels == 1;
    const auto sample_rate = format.nSamplesPerSec;
    int kind;
    if (mono && sample_rate == 0x1588 && format.wBitsPerSample == 8) kind = 0;
    else if (sample_rate == 0x5622 && format.wBitsPerSample == 16) kind = mono ? 1 : 2;
    else return nullptr;
    auto* captured_source = source;
    void* provider;
    auto* table = *reinterpret_cast<void** volatile*>(captured_source);
    if (static_cast<std::uint8_t>(clone) != 0)
        provider = reinterpret_cast<void* (__thiscall*)(void*)>(table[0])(captured_source);
    else {
        provider = captured_source;
        reinterpret_cast<void (__thiscall*)(void*)>(table[1])(captured_source);
    }
    menus::WaveVoice* voice;
    if (kind == 0) voice = allocate_session_voice_004f2860(0x2e);
    else if (kind == 1) voice = allocate_session_voice_004f2f50(0x2e);
    else voice = allocate_session_voice_004f25d0(0x2e);
    if (!voice) return nullptr;
    if (kind == 0) return initialize_session_voice_004f2720(voice, nullptr, scale, repeat, provider);
    if (kind == 1) return initialize_session_voice_004f2e10(voice, nullptr, scale, repeat, provider);
    return initialize_session_voice_004f2490(voice, nullptr, scale, repeat, provider);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
