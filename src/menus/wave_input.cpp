#include "wave_input.h"
#include "runtime/rts.h"

#include <cstring>
#include <intrin.h>

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {
using menus::WaveBlock;
using menus::WaveBuffer;

WaveBuffer* __fastcall initialize_wave_buffer_004edcc0(WaveBuffer*, void*, WaveBlock*);
WaveBlock* __fastcall initialize_wave_block_004edce0(WaveBlock*, void*, std::int32_t, const std::uint8_t*);
bool __cdecl open_wave_memory_004ed950(const WaveBuffer*, HMMIO*);
void __cdecl close_wave_memory_004edc10(HMMIO*);

static constexpr auto& initialize_wave_buffer = initialize_wave_buffer_004edcc0;
static constexpr auto& initialize_wave_block = initialize_wave_block_004edce0;
static constexpr auto& open_wave_memory = open_wave_memory_004ed950;
static constexpr auto& close_wave_memory = close_wave_memory_004edc10;
#else
namespace nr2003::menus {
static constexpr auto& initialize_wave_buffer = initialize_wave_buffer_004ee1b0;
static constexpr auto& initialize_wave_block = initialize_wave_block_004ee1d0;
static constexpr auto& open_wave_memory = open_wave_memory_004ede40;
static constexpr auto& close_wave_memory = close_wave_memory_004ee100;
static constexpr auto& read_wave_header = read_wave_header_004edea0;
static constexpr auto& read_wave_data = read_wave_data_004edff0;
#endif

static std::uint8_t* payload(WaveBlock* block) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + 8);
}
static void release_block(WaveBlock* block) {
    if (block && _InterlockedDecrement(reinterpret_cast<volatile long*>(&block->references)) == 0)
        ::_memFree(block);
}
static WaveBlock* allocate_zero_block(std::uint32_t size) {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, size + 8)) == 0 || !allocation) return nullptr;
    auto* block = static_cast<WaveBlock*>(allocation);
    block->references = 0;
    block->size = static_cast<std::int32_t>(size);
    auto address = reinterpret_cast<std::uintptr_t>(block) + 8;
    for (std::int32_t i = 0; i < block->size; ++i, ++address)
        if (address) *reinterpret_cast<std::uint8_t*>(address) = 0;
    return block;
}
static void assign_buffer(WaveBuffer* output, WaveBlock* block) {
    if (block) _InterlockedIncrement(reinterpret_cast<volatile long*>(&block->references));
    release_block(output->block);
    output->block = block;
}

#if defined(NR2003_SERVER_AUDIO)
bool __cdecl read_wave_file_004ed790(::PapyFile* file, WaveBuffer* output, std::int32_t size) {
#else
bool __cdecl read_wave_file_004edc80(PapyFile* menu_file, WaveBuffer* output, std::int32_t size) {
    auto* file = reinterpret_cast<::PapyFile*>(menu_file);
#endif
    if (size <= 0) size = static_cast<std::int32_t>(::fileSize(file));
    if (size <= 0) return false;
    WaveBuffer temporary;
    initialize_wave_buffer(&temporary, nullptr, allocate_zero_block(static_cast<std::uint32_t>(size)));
    assign_buffer(output, temporary.block);
    release_block(temporary.block);
    return output->block && static_cast<int>(::_fileReadExact(file,
        payload(output->block), static_cast<unsigned long>(size))) != 0;
}

#if defined(NR2003_SERVER_AUDIO)
// Server 004ED9B0 matches Main's format chunk reader.
static bool read_wave_header(const HMMIO* handle, MMCKINFO* container, WAVEFORMATEX* output) {
#else
bool __cdecl read_wave_header_004edea0(const HMMIO* handle, MMCKINFO* container, WAVEFORMATEX* output) {
#endif
    container->fccType = 0x45564157;
    if (::mmioDescend(*handle, container, nullptr, 0x20) != 0) return false;
    MMCKINFO format;
    format.ckid = 0x20746D66;
    if (::mmioDescend(*handle, &format, container, 0x10) != 0) return false;
    const auto size = format.cksize < 18 ? 18u : format.cksize;
    WaveBuffer temporary;
    initialize_wave_buffer(&temporary, nullptr, allocate_zero_block(size));
    if (!temporary.block) return false;
    auto* input = payload(temporary.block);
    const bool success = static_cast<std::uint32_t>(::mmioRead(*handle, reinterpret_cast<char*>(input),
        static_cast<LONG>(format.cksize))) == format.cksize && ::mmioAscend(*handle, &format, 0) == 0;
    if (success) {
        auto* destination = reinterpret_cast<std::uint8_t*>(output);
        std::uint32_t first, second;
        std::memcpy(&first, input, 4); std::memcpy(&second, input + 4, 4);
        std::memcpy(destination, &first, 4); std::memcpy(&first, input + 8, 4);
        std::memcpy(destination + 4, &second, 4); std::memcpy(&second, input + 12, 4);
        std::memcpy(destination + 8, &first, 4);
        std::uint16_t last;
        std::memcpy(&last, input + 16, 2);
        std::memcpy(destination + 12, &second, 4); std::memcpy(destination + 16, &last, 2);
    }
    release_block(temporary.block);
    return success;
}

#if defined(NR2003_SERVER_AUDIO)
// Server 004EDB00 matches Main's sample data reader.
static bool read_wave_data(const HMMIO* handle, MMCKINFO* container, WaveBuffer* output) {
#else
bool __cdecl read_wave_data_004edff0(const HMMIO* handle, MMCKINFO* container, WaveBuffer* output) {
#endif
    MMCKINFO data;
    data.ckid = 0x61746164;
    if (::mmioDescend(*handle, &data, container, 0x10) != 0 || data.cksize == 0) return false;
    void* allocation;
    WaveBuffer temporary;
    const std::uint8_t zero = 0;
    if (static_cast<int>(::_memAlloc(&allocation, data.cksize + 8)) == 0 || !allocation)
        initialize_wave_buffer(&temporary, nullptr, nullptr);
    else {
        auto* block = initialize_wave_block(static_cast<WaveBlock*>(allocation), nullptr,
            static_cast<std::int32_t>(data.cksize), &zero);
        if (!block) return false;
        temporary.block = block;
        ++block->references;
    }
    if (!temporary.block) return false;
    const bool success = static_cast<std::uint32_t>(::mmioRead(*handle,
        reinterpret_cast<char*>(payload(temporary.block)), static_cast<LONG>(data.cksize))) == data.cksize;
    if (success) assign_buffer(output, temporary.block);
    release_block(temporary.block);
    return success;
}

#if defined(NR2003_SERVER_AUDIO)
bool __cdecl decode_wave_input_004ed8b0(const WaveBuffer* input, WaveBuffer* output,
#else
bool __cdecl decode_wave_input_004edda0(const WaveBuffer* input, WaveBuffer* output,
#endif
    std::uint16_t* tag, std::uint16_t* channels, std::uint32_t* rate, std::uint16_t* bits) {
    HMMIO handle = nullptr;
    bool success = false;
    if (open_wave_memory(input, &handle)) {
        MMCKINFO container;
        WAVEFORMATEX format;
        if (read_wave_header(&handle, &container, &format) && read_wave_data(&handle, &container, output)) {
            success = true;
            *tag = format.wFormatTag;
            *channels = format.nChannels;
            *rate = format.nSamplesPerSec;
            *bits = format.wBitsPerSample;
        }
    }
    close_wave_memory(&handle);
    return success;
}

}
