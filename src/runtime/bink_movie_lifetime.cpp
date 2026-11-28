#include "bink_movie_timing.h"
#include "bink_state.h"

#include <windows.h>
#include <intrin.h>

#include <algorithm>
#include <cstring>
#include <initializer_list>

namespace bink {

void* __stdcall open_audio_decoder_3001ba10(std::uint32_t, std::uint32_t, std::uint32_t);
void __stdcall close_audio_decoder_3001c0f0(void*);
void __stdcall BinkClose(void* stream);

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
static_assert(sizeof(void*) == sizeof(Word));
constexpr Word unset = UINT32_MAX;
constexpr Word in_memory = 0x04000000;
constexpr Word no_io_thread = 0x08000000;
constexpr unsigned movie_bytes = 0x3a4;
constexpr unsigned io_offset = 0x110;
constexpr unsigned sound_offset = 0x2a8;
constexpr unsigned worker_status = 0x254;

using OpenIO = Word (__stdcall*)(void*, const char*, Word);
using ReadHeader = Word (__stdcall*)(void*, Word, void*, Word);
using ReadFrame = Word (__stdcall*)(void*, Word, Word, void*, Word);
using GetBufferSize = Word (__stdcall*)(void*, Word);
using SetBuffer = void (__stdcall*)(void*, void*, Word, Word, Word);
using Idle = Word (__stdcall*)(void*);
using Close = void (__stdcall*)(void*);

struct SourceCallbacks {
    ReadHeader header;
    ReadFrame frame;
    GetBufferSize size;
    SetBuffer setup;
    Idle idle;
    Close close;
};
static_assert(sizeof(SourceCallbacks) == 0x18);

struct Header {
    Word signature, size, frames, largest_frame, offset_count;
    Word width, height, rate, divisor, flags, tracks;
};
static_assert(sizeof(Header) == 0x2c);

template<class T = Word>
T& field(void* block, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<Byte*>(block) + offset);
}

Word scaled(Word value, Word multiplier, Word divisor) {
    Word remainder;
    return _udiv64(__emulu(value, multiplier), divisor, &remainder);
}

Word address(const void* pointer) { return reinterpret_cast<Word>(pointer); }
Byte* bytes(Word pointer) { return reinterpret_cast<Byte*>(pointer); }

// 300038A0 / 30003900 / 30004620: queue interior blocks, then allocate once.
struct InteriorBlock { Word span; void* slot; };
InteriorBlock interior_blocks[128];
Word interior_size;
Word interior_count;

void queue_block(void* slot, Word size) {
    const Word rounded = size + 15;
    const Word span = (rounded & ~15u) + (((interior_size >> 5) - (rounded >> 5) + 1) & 31u) * 32;
    interior_size += span;
    interior_blocks[interior_count++] = {span, slot};
}

void* allocate_batch(Word base) {
    const Word aligned = (base + 15) & ~15u;
    auto* allocation = static_cast<Byte*>(allocate_30001020(aligned + interior_size));
    interior_size = 0;
    if (allocation) {
        Byte* next = allocation + aligned;
        for (Word i = 0; i < interior_count; ++i) {
            const auto& block = interior_blocks[i];
            std::memcpy(block.slot, &next, sizeof(next));
            next += block.span;
        }
    }
    interior_count = 0;
    return allocation;
}

void* allocate_movie_block(void* movie, Word base) {
    field(movie, 0x238) += interior_size + base;
    return allocate_batch(base);
}

// 30008830 / 300088F0: decoder bundle queues, in their packed order.
void bundle_sizes(Word (&sizes)[9], Word width) {
    constexpr Word bits[]{8, 8, 8, 8, 8, 8, 16, 16, 8};
    constexpr Word multipliers[]{1, 1, 64, 8, 1, 1, 1, 1, 48};
    for (unsigned i = 0; i < 9; ++i) {
        const Word columns = (i == 1 ? width >> 1 : width) >> 3;
        sizes[i] = ((columns * bits[i] * multipliers[i] >> 3) + 3 + (0x200 * bits[i] >> 3)) & ~3u;
    }
}

// 30004A50: raw offsets (including keyframe bits) are used for the size estimate.
Word estimate_buffer(Word frames, const Word* offsets, Word window, Word& peak_frame, bool& all_keys) {
    Word peak = 0;
    peak_frame = 0;
    const auto end = static_cast<std::int32_t>(frames - window);
    for (std::int32_t i = 0; i < end; ++i) {
        const Word span = offsets[i + window] - offsets[i];
        if (span > peak) {
            peak = span;
            peak_frame = static_cast<Word>(i);
        }
    }
    if (!peak) peak = scaled(offsets[frames] - offsets[0], window, frames);
    all_keys = true;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(frames); ++i) {
        if (!(offsets[i] & 1)) {
            all_keys = false;
            break;
        }
    }
    return peak;
}

void change_counter(void* io, unsigned offset, char delta) {
    _InterlockedExchangeAdd8(&field<volatile char>(io, offset), delta);
}

void enter_io(void* io) {
    change_counter(io, 0x60, 1);
    while (field<volatile Word>(io, 0x64)) {
        Sleep(0);
        BinkService(field<void*>(io, 0x18));
    }
}

void leave_io(void* io) { change_counter(io, 0x60, -1); }

void seek_file(void* io, Word offset) {
    SetFilePointer(field<HANDLE>(io, 0x4c), static_cast<LONG>(field(io, 0x78) + offset), nullptr, FILE_BEGIN);
    field(io, 0x50) = offset;
}

Word file_read(void* io, void* destination, Word size) {
    DWORD read;
    ReadFile(field<HANDLE>(io, 0x4c), destination, size, &read, nullptr);
    return read;
}

void update_available(void* io) {
    field(io, 0x44) = (std::min)(field(io, 0x3c), field(io, 0x7c) - field(io, 0x54));
}

// 3000B810: unbuffered header and table reads.
Word __stdcall read_header(void* io, Word offset, void* destination, Word count) {
    enter_io(io);
    if (offset != unset && offset != field(io, 0x50)) seek_file(io, offset);
    const Word read = file_read(io, destination, count);
    field(io, 0x50) += read;
    field(io, 0x54) = field(io, 0x50);
    update_available(io);
    leave_io(io);
    return read;
}

// 3000BB70: charge artificial I/O delay and carry the time credit forward.
void simulate_io(void* io, Word read, Word started) {
    Word now = RADTimerRead();
    auto& credit = field(io, 0x84);
    credit += started + scaled(read, 1000, field(io, 0x80)) - now;
    while (static_cast<std::int32_t>(credit) > 0) {
        Word after;
        do {
            Sleep(0);
            after = RADTimerRead();
        } while (static_cast<std::int32_t>(after - now) < static_cast<std::int32_t>(credit));
        credit -= after - now;
        now = after;
    }
}

// 3000B8C0: consume the cached span before reading the remainder directly.
Word __stdcall read_frame(void* io, Word, Word offset, void* destination, Word remaining) {
    if (field(io, 0x1c)) return 0;
    const Word started = RADTimerRead();
    bool locked = false;
    auto& logical = field(io, 0x54);
    auto& physical = field(io, 0x50);
    auto& cached = field(io, 0x48);
    auto& free_bytes = field(io, 0x5c);
    auto& read_head = field(io, 0x58);
    const Word ring_start = field(io, 0x68);
    const Word ring_end = field(io, 0x6c);
    if (offset != unset && offset != logical) {
        enter_io(io);
        locked = true;
        if (logical < offset && offset <= physical) {
            const Word skip = offset - logical;
            logical = offset;
            free_bytes += skip;
            cached -= skip;
            read_head += skip;
            if (read_head > ring_end) read_head -= field(io, 0x3c);
        } else {
            seek_file(io, offset);
            logical = offset;
            free_bytes = field(io, 0x3c);
            cached = 0;
            read_head = field(io, 0x70) = ring_start;
        }
    }
    auto* out = static_cast<Byte*>(destination);
    Word total = 0;
    for (;;) {
        if (cached) {
            const Word take = (std::min)(remaining, cached);
            const Word before_wrap = (std::min)(take, ring_end - read_head);
            remaining -= take;
            total += take;
            logical += take;
            std::memcpy(out, bytes(read_head), before_wrap);
            out += before_wrap;
            read_head = read_head + before_wrap == ring_end ? ring_start : read_head + before_wrap;
            const Word after_wrap = take - before_wrap;
            if (after_wrap) {
                std::memcpy(out, bytes(read_head), after_wrap);
                out += after_wrap;
                read_head += after_wrap;
            }
            cached -= take;
            free_bytes += take;
        }
        if (!remaining) {
            field(io, 0x30) += RADTimerRead() - started;
            break;
        }
        if (!locked) {
            enter_io(io);
            locked = true;
            continue;
        }
        const Word read_started = RADTimerRead();
        const Word count = file_read(io, out, remaining);
        if (count < remaining) field(io, 0x1c) = 1;
        physical += count;
        logical += count;
        field(io, 0x24) += count;
        total += count;
        if (field(io, 0x80)) simulate_io(io, count, read_started);
        const Word now = RADTimerRead();
        field(io, 0x2c) += now - read_started;
        field(io, 0x30) += now - started;
        break;
    }
    update_available(io);
    if (field(io, 0x44) < cached + 0x1000) field(io, 0x44) = cached;
    if (locked) leave_io(io);
    return total;
}

// 3000BC00 / 3000BC60 / 3000BCE0.
Word __stdcall file_buffer_size(void* io, Word requested) {
    enter_io(io);
    leave_io(io);
    return (requested + 0xfff) & ~0xfffu;
}

void __stdcall setup_file_buffer(void* io, void* buffer, Word size, Word file_end, Word simulate) {
    enter_io(io);
    size &= ~0xfffu;
    field(io, 0x68) = field(io, 0x58) = field(io, 0x70) = address(buffer);
    field(io, 0x6c) = address(buffer) + size;
    field(io, 0x3c) = field(io, 0x5c) = size;
    field(io, 0x48) = 0;
    field(io, 0x7c) = file_end;
    field(io, 0x80) = simulate;
    leave_io(io);
}

void __stdcall close_file(void* io) {
    enter_io(io);
    if (!field(io, 0x74)) CloseHandle(field<HANDLE>(io, 0x4c));
    leave_io(io);
}

// 3000BD40: fill one 4 KiB block when neither caller owns the I/O state.
Word __stdcall idle_file(void* io) {
    Word count = 0;
    const Word initial_foreground = field(io, 0x28);
    if (field(io, 0x1c)) return 0;
    change_counter(io, 0x64, 1);
    change_counter(io, 0x60, 1);
    if (field<volatile Word>(io, 0x64) == 1 && field<volatile Word>(io, 0x60) == 1) {
        if (field(io, 0x5c) < 0x1000 || field(io, 0x7c) - field(io, 0x50) < 0x1000) {
            field(io, 0x44) = field(io, 0x48);
        } else {
            const Word started = RADTimerRead();
            field(io, 0x20) = 1;
            count = file_read(io, bytes(field(io, 0x70)), 0x1000);
            field(io, 0x20) = 0;
            if (count < 0x1000) field(io, 0x1c) = 1;
            field(io, 0x24) += count;
            field(io, 0x50) += count;
            auto& write_head = field(io, 0x70);
            write_head += count;
            if (write_head >= field(io, 0x6c)) write_head = field(io, 0x68);
            field(io, 0x5c) -= count;
            field(io, 0x48) += count;
            field(io, 0x40) = (std::max)(field(io, 0x40), field(io, 0x48));
            if (field(io, 0x80)) simulate_io(io, count, started);
            const Word elapsed = RADTimerRead() - started;
            field(io, 0x2c) += elapsed;
            field(io, initial_foreground || field(io, 0x28) ? 0x38 : 0x34) += elapsed;
        }
    } else {
        count = unset;
    }
    leave_io(io);
    change_counter(io, 0x64, -1);
    if (count == unset) Sleep(0);
    return count;
}

// 3000B750: a path owns the handle; a supplied handle starts at its current offset.
Word __stdcall open_file(void* io, const char* source, Word flags) {
    std::memset(io, 0, 0xcc);
    auto& handle = field<HANDLE>(io, 0x4c);
    if (flags & 0x800000) {
        handle = reinterpret_cast<HANDLE>(const_cast<char*>(source));
        field(io, 0x74) = 1;
        field(io, 0x78) = SetFilePointer(handle, 0, nullptr, FILE_CURRENT);
    } else {
        constexpr DWORD attributes = FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL;
        handle = CreateFileA(source, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, attributes, nullptr);
        if (handle == INVALID_HANDLE_VALUE)
            handle = CreateFileA(source, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, attributes, nullptr);
        if (handle == INVALID_HANDLE_VALUE) return 0;
    }
    *static_cast<SourceCallbacks*>(io) = {read_header, read_frame, file_buffer_size, setup_file_buffer, idle_file, close_file};
    return 1;
}

using WorkerProc = void (__stdcall*)(void*, Word);
struct Worker { WorkerProc run; void* movie; Word parameter; HANDLE handle; DWORD id; };
static_assert(sizeof(Worker) == 0x14);

// 30004AF0.
void __stdcall service_worker(void* movie, Word) {
    auto& status = field<volatile Word>(movie, worker_status);
    Word next_sound = 0;
    auto* io = static_cast<Byte*>(movie) + io_offset;
    while (status == 1) {
        if (!(field(movie, 0x20) & no_io_thread) && !field(movie, 0x108)) {
            field<SourceCallbacks>(movie, io_offset).idle(io);
            if ((field(movie, 0x158) + 1) * 100 / (field(movie, 0x154) + 1) > 50) Sleep(5);
        } else {
            Sleep(10);
        }
        const Word now = RADTimerRead();
        if (next_sound < now) {
            next_sound = now + 10;
            if (field(movie, 0x1ec) != unset) service_movie_sound_30004710(movie);
        }
    }
    status = 2;
}

// 3001C160 / 3001C100 / 3001C180.
DWORD WINAPI worker_entry(void* parameter) {
    auto* worker = static_cast<Worker*>(parameter);
    if (worker->run) worker->run(worker->movie, worker->parameter);
    return 0;
}

Worker* start_worker(WorkerProc run, void* movie, Word parameter) {
    auto* worker = static_cast<Worker*>(allocate_30001020(sizeof(Worker)));
    if (!worker) return nullptr;
    worker->run = run;
    worker->movie = movie;
    worker->parameter = parameter;
    worker->handle = CreateThread(nullptr, 0, worker_entry, worker, 0, &worker->id);
    if (worker->handle) return worker;
    free_300010a0(worker);
    return nullptr;
}

void release_worker(Worker* worker) {
    if (!worker) return;
    CloseHandle(worker->handle);
    free_300010a0(worker);
}

} // namespace

// 30003A50.
void* __stdcall BinkOpen(const char* source, Word flags) {
    alignas(4) Byte initial[movie_bytes]{};
    field(initial, 0x248) = RADTimerRead();
    const bool memory = (flags & in_memory) != 0;
    auto& initial_io = field<SourceCallbacks>(initial, io_offset);
    auto* initial_receiver = initial + io_offset;
    Header header;
    *BinkGetError() = '\0';
    if (memory) {
        std::memcpy(&header, source, sizeof(header));
    } else {
        const auto open = (flags & 0x02000000) && io_open_30041b94 ? reinterpret_cast<OpenIO>(io_open_30041b94) : open_file;
        io_open_30041b94 = nullptr;
        if (!open(initial_receiver, source, flags)) {
            if (!*BinkGetError()) BinkSetError("Error opening file.");
            return nullptr;
        }
        initial_io.header(initial_receiver, 0, &header, sizeof(header));
    }
    const auto fail = [&](const char* message) -> void* {
        BinkSetError(message);
        if (!memory) initial_io.close(initial_receiver);
        return nullptr;
    };
    if (header.signature < 0x664b4942 || header.signature > 0x694b4942 ||
        (header.signature & 0xffffff) != 0x4b4942) return fail("Not a Bink file.");
    if (!header.frames) return fail("The file doesn't contain any compressed frames yet.");

    const Word chroma_width = (((header.width + 1) >> 1) + 7) & ~7u;
    const Word chroma_height = (((header.height + 1) >> 1) + 7) & ~7u;
    const Word luma_width = chroma_width * 2, luma_height = chroma_height * 2;
    field(initial, 0xcc) = luma_width;
    field(initial, 0xd0) = luma_height;
    field(initial, 0xd4) = chroma_width;
    field(initial, 0xd8) = chroma_height;
    field(initial, 0) = field(initial, 0x1e4) = header.width;
    field(initial, 4) = field(initial, 0x1e8) = header.height;
    field(initial, 0x24) = header.flags;
    const Word tile_pitch = luma_width >> 4;
    const Word last_tile = (tile_pitch * luma_height) >> 4;
    field(initial, 0xe0) = tile_pitch;
    field(initial, 0xe4) = last_tile;
    auto& movie_flags = field(initial, 0x20);
    movie_flags = (flags & 0x8fffffff) | (header.flags & 0x20000);
    if (!(header.flags & 0x100000)) movie_flags &= ~0x100000u;
    Word scale = flags & 0x70000000;
    if (scale != 0x70000000) {
        if (!scale) scale = header.flags & 0x70000000;
        movie_flags |= scale;
        if (scale == 0x30000000 || scale == 0x40000000 || scale == 0x50000000) field(initial, 0) *= 2;
        if (scale == 0x10000000 || scale == 0x20000000 || scale == 0x40000000 || scale == 0x50000000) field(initial, 4) *= 2;
    }
    if (header.signature <= 0x674b4942) movie_flags |= 0x18000;
    else if (header.signature == 0x684b4942) movie_flags |= 0x8000;
    field(initial, 8) = header.frames;
    field(initial, 0x28) = header.size;
    field(initial, 0xe8) = header.largest_frame;
    field(initial, 0xec) = header.offset_count;
    field(initial, 0xf0) = header.tracks;
    Word rate = header.rate, divisor = header.divisor;
    if ((flags & 0x1000) && frame_rate_3003a030 != unset) {
        rate = frame_rate_3003a030;
        divisor = frame_rate_divisor_30041a7c;
        frame_rate_3003a030 = unset;
    }
    field(initial, 0x14) = rate;
    field(initial, 0x18) = divisor;
    field(initial, 0x24c) = header.rate;
    field(initial, 0x250) = header.divisor;
    const Word history = (std::max)(1u, ((header.divisor >> 1) + header.rate) / header.divisor);
    field(initial, 0x258) = history;
    field(initial, 0x25c) = history * 4 - 4;
    queue_block(initial + 0xdc, last_tile + 16);
    for (unsigned offset = 0x260; offset <= 0x278; offset += 4) queue_block(initial + offset, history * 4);
    Word bundles[9];
    bundle_sizes(bundles, luma_width);
    for (unsigned i = 0; i < 9; ++i) queue_block(initial + 0x380 + i * 4, bundles[i]);
    if (!memory) {
        queue_block(initial + 0x10c, header.offset_count * 4 + 4);
        for (unsigned offset : {0x1f0, 0x1f4, 0x1f8}) queue_block(initial + offset, header.tracks * 4);
    }
    auto* movie = static_cast<Byte*>(allocate_movie_block(initial, movie_bytes));
    if (!movie) return fail("Out of memory.");
    std::memcpy(movie, initial, movie_bytes);
    field<void*>(movie, 0x128) = movie;
    for (unsigned offset = 0x264; offset <= 0x278; offset += 4) *field<Word*>(movie, offset) = 0;
    auto& callbacks = field<SourceCallbacks>(movie, io_offset);
    auto* receiver = movie + io_offset;
    if (memory) {
        const Word stride = header.tracks * 4;
        const auto* table = reinterpret_cast<const Byte*>(source) + sizeof(header);
        field<const Byte*>(movie, 0x1f0) = table;
        field<const Byte*>(movie, 0x1f4) = table + stride;
        field<const Byte*>(movie, 0x1f8) = table + stride * 2;
        field<const Byte*>(movie, 0x10c) = table + stride * 3;
    } else {
        for (unsigned offset : {0x1f0, 0x1f4, 0x1f8})
            callbacks.header(receiver, unset, field<void*>(movie, offset), header.tracks * 4);
        callbacks.header(receiver, unset, field<void*>(movie, 0x10c), header.offset_count * 4 + 4);
    }
    const auto* offsets = field<const Word*>(movie, 0x10c);
    bool all_keys;
    field(movie, 0xf4) = estimate_buffer(header.frames, offsets, history, field(movie, 0xf8), all_keys);
    const Word luma_bytes = luma_width * luma_height;
    const Word frame_bytes = luma_bytes + chroma_width * chroma_height * 2;
    if (movie_flags & 0x100000) {
        queue_block(movie + 0xc4, luma_bytes);
        if (!all_keys) queue_block(movie + 0xc8, luma_bytes);
    }
    if (!all_keys) queue_block(movie + 0xc0, frame_bytes);
    auto* planes = allocate_movie_block(movie, frame_bytes);
    field<void*>(movie, 0xbc) = planes;
    if (!planes) {
        free_300010a0(movie);
        return fail("Out of memory.");
    }
    if (all_keys) {
        field<void*>(movie, 0xc0) = planes;
        field<void*>(movie, 0xc8) = field<void*>(movie, 0xc4);
    }
    auto& io_size = field(movie, 0x1e0);
    io_size = field(movie, 0xf4);
    if ((flags & 0x01000000) && io_size_3003a034 != unset) {
        io_size = io_size_3003a034;
        io_size_3003a034 = unset;
    }
    Word simulate = 0;
    if ((flags & 0x400000) && simulate_3003a038 != unset) {
        simulate = simulate_3003a038;
        simulate_3003a038 = unset;
    }
    auto& preload = field<void*>(movie, 0x108);
    const Word first_offset = offsets[0] & ~1u;
    if (memory) {
        preload = const_cast<char*>(source) + first_offset;
    } else {
        io_size = callbacks.size(receiver, io_size);
        if (io_size >= (header.size * 9) / 10) {
            flags |= 0x2000;
            field(movie, 0x20) |= 0x2000;
        }
        if (flags & 0x2000) {
            const Word size = header.size - first_offset + 8;
            preload = allocate_movie_block(movie, size);
            if (!preload) {
                // Stock frees the zeroed stack copy of +BC here, not the live planes.
                free_300010a0(field<void*>(initial, 0xbc));
                free_300010a0(movie);
                return fail("Out of memory.");
            }
            callbacks.setup(receiver, nullptr, 0, header.size + 8, simulate);
            callbacks.frame(receiver, 0, first_offset, preload, size);
            callbacks.close(receiver);
            field(movie, 0x140) = 0;
        } else {
            queue_block(movie + 0x104, header.largest_frame);
            auto* buffer = allocate_movie_block(movie, io_size);
            field<void*>(movie, 0x1dc) = buffer;
            if (!buffer) io_size = 0;
            callbacks.setup(receiver, buffer, io_size, header.size + 8, simulate);
        }
    }
    field<Byte*>(movie, 0xdc)[last_tile] = 0;
    field(movie, 0x0c) = unset;
    field(movie, 0x218) = rate ? scaled(divisor, 2000, rate) : 2000;
    field(movie, 0x234) = 1;
    select_movie_frame_30004650(movie, 1);
    field(movie, 0x248) = RADTimerRead() - field(movie, 0x248);
    if (!preload && !(flags & 0x200000)) while (callbacks.idle(receiver)) {}

    auto& track = field(movie, 0x1ec);
    track = unset;
    if (header.tracks) {
        if (!(field(movie, 0x20) & 0x4000)) track = 0;
        else if (sound_track_3003a03c != unset) {
            const auto* ids = field<const Word*>(movie, 0x1f8);
            const auto count = static_cast<std::int32_t>(header.tracks);
            std::int32_t i = 0;
            while (i < count && ids[i] != sound_track_3003a03c) ++i;
            if (i < count) track = static_cast<Word>(i);
        }
    }
    sound_track_3003a03c = unset;
    if (track != unset) {
        const auto* types = field<const Word*>(movie, 0x1f4);
        const Word type = types[track];
        if ((type & 0x80000000) && sound_stream_open_30041b8c) {
            Word sample_rate = type & 0xffff;
            if (rate && divisor) sample_rate = scaled(sample_rate, header.divisor * rate, header.rate * divisor);
            if (sound_stream_open_30041b8c(movie + sound_offset, sample_rate, ((type >> 30) & 1) * 8 + 8,
                    ((type >> 29) & 1) + 1, field(movie, 0x20), movie)) {
                ++active_sound_streams_30041b90;
                const Word opened_type = types[track];
                const Word channels = ((opened_type >> 29) & 1) + 1;
                field(movie, 0x2a4) = (opened_type & 0x40000000) == 0;
                field(movie, 0x230) = 1;
                const Word capacity = (field<const Word*>(movie, 0x1f0)[track] + 255) & ~255u;
                field(movie, 0x284) = capacity;
                auto* ring = allocate_30001020(capacity);
                field<void*>(movie, 0x288) = field<void*>(movie, 0x290) = field<void*>(movie, 0x294) = ring;
                field(movie, 0x28c) = address(ring) + capacity;
                const Word lead = scaled(channels * sample_rate * 2, 750 - field(movie, 0x2d4), 1000) & ~3u;
                field(movie, 0x378) = (std::min)(capacity, lead);
                field<void*>(movie, 0x298) = open_audio_decoder_3001ba10(opened_type & 0xffff, channels, 1);
                field(movie, 0x29c) = 0;
                field(movie, 0x374) = field(movie, 8) - (field(movie, 0x24c) * 3) / (field(movie, 0x250) << 2);
            }
        }
        if (!field(movie, 0x230)) track = unset;
    }
    if (!field(movie, 0x2d8)) field(movie, 0x2d8) = 0x10000;
    if ((!(field(movie, 0x20) & no_io_thread) && !preload) || track != unset) {
        field<volatile Word>(movie, worker_status) = 1;
        auto* worker = start_worker(service_worker, movie, 0);
        field<Worker*>(movie, 0x100) = worker;
        if (!worker) {
            field<volatile Word>(movie, worker_status) = 0;
            BinkClose(movie);
            return nullptr;
        }
    }
    return movie;
}

// 30005E60.
void __stdcall BinkClose(void* stream) {
    if (!stream) return;
    auto* movie = static_cast<Byte*>(stream);
    BinkPause(movie, 1);
    auto& status = field<volatile Word>(movie, worker_status);
    if (status == 1) {
        status = 0;
        while (!status) Sleep(0);
    }
    release_worker(field<Worker*>(movie, 0x100));
    if (field(movie, 0x1ec) != unset) {
        field<Close>(movie, 0x2c4)(movie + sound_offset);
        close_audio_decoder_3001c0f0(field<void*>(movie, 0x298));
    }
    void* input = field<void*>(movie, 0x108);
    if (!input) {
        field<SourceCallbacks>(movie, io_offset).close(movie + io_offset);
        free_300010a0(field<void*>(movie, 0x1dc));
    } else if (!(field(movie, 0x20) & in_memory)) {
        free_300010a0(input);
    }
    if (auto* ring = field<void*>(movie, 0x288)) free_300010a0(ring);
    if (auto* planes = field<void*>(movie, 0xbc)) free_300010a0(planes);
    SecureZeroMemory(movie, movie_bytes);
    free_300010a0(movie);
}

} // namespace bink
