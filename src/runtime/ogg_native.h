#pragma once

#include <cstddef>
#include <cstdint>

#pragma pack(push, 8)
struct OggPackBuffer {
    std::int32_t end_byte;
    std::int32_t end_bit;
    std::uint8_t* buffer;
    std::uint8_t* pointer;
    std::int32_t storage;
};

struct OggPage {
    std::uint8_t* header;
    std::int32_t header_bytes;
    std::uint8_t* body;
    std::int32_t body_bytes;
};

struct OggPacket {
    std::uint8_t* packet;
    std::int32_t bytes;
    std::int32_t begin_stream;
    std::int32_t end_stream;
    std::int64_t granule_position;
    std::int64_t packet_number;
};

struct OggSyncState {
    std::uint8_t* data;
    std::int32_t storage;
    std::int32_t fill;
    std::int32_t returned;
    std::int32_t unsynced;
    std::int32_t header_bytes;
    std::int32_t body_bytes;
};

struct OggStreamState {
    std::uint8_t* body_data;
    std::int32_t body_storage;
    std::int32_t body_fill;
    std::int32_t body_returned;
    std::int32_t* lacing_values;
    std::int64_t* granule_values;
    std::int32_t lacing_storage;
    std::int32_t lacing_fill;
    std::int32_t lacing_packet;
    std::int32_t lacing_returned;
    std::uint8_t header[282];
    std::int32_t header_fill;
    std::int32_t end_stream;
    std::int32_t begin_stream;
    std::int32_t serial_number;
    std::int32_t page_number;
    std::int64_t packet_number;
    std::int64_t granule_position;
};
#pragma pack(pop)

// Native clears and field accesses establish these Win32 layouts.
static_assert(sizeof(void*) == 4);
static_assert(sizeof(OggPackBuffer) == 20 && offsetof(OggPackBuffer, storage) == 16);
static_assert(sizeof(OggPage) == 16 && offsetof(OggPage, body_bytes) == 12);
static_assert(sizeof(OggPacket) == 32 && offsetof(OggPacket, granule_position) == 16);
static_assert(sizeof(OggSyncState) == 28 && offsetof(OggSyncState, body_bytes) == 24);
static_assert(sizeof(OggStreamState) == 360 && offsetof(OggStreamState, header) == 40);
static_assert(offsetof(OggStreamState, header_fill) == 324 && offsetof(OggStreamState, packet_number) == 344);

namespace ogg_native {
extern const std::uint32_t bit_masks_10004010[];
extern const std::uint32_t capture_pattern_10004094;
extern volatile std::uint32_t crc_table_100040a0[256];
extern volatile std::uint32_t crc_state_100044a0;
void __cdecl initialize_crc_10001740();
std::uint32_t __cdecl crc_entry_10001780(std::uint32_t);
void __cdecl checksum_page_10001c00(OggPage*);

extern "C" {
__declspec(dllimport) void* __cdecl malloc(std::uint32_t);
__declspec(dllimport) void* __cdecl realloc(void*, std::uint32_t);
__declspec(dllimport) void __cdecl free(void*);
__declspec(dllimport) void* __cdecl memmove(void*, const void*, std::uint32_t);
__declspec(dllimport) void* __cdecl memchr(const void*, int, std::uint32_t);
}
}

extern "C" {
void __cdecl oggpack_writeinit(OggPackBuffer*);
void __cdecl oggpack_reset(OggPackBuffer*);
void __cdecl oggpack_writeclear(OggPackBuffer*);
void __cdecl oggpack_readinit(OggPackBuffer*, std::uint8_t*, std::int32_t);
void __cdecl oggpack_write(OggPackBuffer*, std::uint32_t, std::int32_t);
std::int32_t __cdecl oggpack_look(OggPackBuffer*, std::int32_t);
std::int32_t __cdecl oggpack_look1(OggPackBuffer*);
std::uint32_t __cdecl oggpack_look_huff(OggPackBuffer*, std::int32_t);
void __cdecl oggpack_adv(OggPackBuffer*, std::int32_t);
void __cdecl oggpack_adv1(OggPackBuffer*);
std::int32_t __cdecl oggpack_adv_huff(OggPackBuffer*, std::int32_t);
std::int32_t __cdecl oggpack_read(OggPackBuffer*, std::int32_t);
std::int32_t __cdecl oggpack_read1(OggPackBuffer*);
std::int32_t __cdecl oggpack_bytes(OggPackBuffer*);
std::int32_t __cdecl oggpack_bits(OggPackBuffer*);
std::uint8_t* __cdecl oggpack_get_buffer(OggPackBuffer*);

std::int32_t __cdecl ogg_page_version(OggPage*);
std::int32_t __cdecl ogg_page_continued(OggPage*);
std::int32_t __cdecl ogg_page_bos(OggPage*);
std::int32_t __cdecl ogg_page_eos(OggPage*);
std::int64_t __cdecl ogg_page_granulepos(OggPage*);
std::int32_t __cdecl ogg_page_serialno(OggPage*);
std::int32_t __cdecl ogg_page_pageno(OggPage*);
std::int32_t __cdecl ogg_page_packets(OggPage*);
std::int32_t __cdecl ogg_stream_init(OggStreamState*, std::int32_t);
std::int32_t __cdecl ogg_stream_clear(OggStreamState*);
std::int32_t __cdecl ogg_stream_destroy(OggStreamState*);
std::int32_t __cdecl ogg_stream_packetin(OggStreamState*, OggPacket*);
std::int32_t __cdecl ogg_stream_flush(OggStreamState*, OggPage*);
std::int32_t __cdecl ogg_stream_pageout(OggStreamState*, OggPage*);
std::int32_t __cdecl ogg_stream_eos(OggStreamState*);
std::int32_t __cdecl ogg_sync_init(OggSyncState*);
std::int32_t __cdecl ogg_sync_clear(OggSyncState*);
std::int32_t __cdecl ogg_sync_destroy(OggSyncState*);
std::uint8_t* __cdecl ogg_sync_buffer(OggSyncState*, std::int32_t);
std::int32_t __cdecl ogg_sync_wrote(OggSyncState*, std::int32_t);
std::int32_t __cdecl ogg_sync_pageseek(OggSyncState*, OggPage*);
std::int32_t __cdecl ogg_sync_pageout(OggSyncState*, OggPage*);
std::int32_t __cdecl ogg_stream_pagein(OggStreamState*, OggPage*);
std::int32_t __cdecl ogg_sync_reset(OggSyncState*);
std::int32_t __cdecl ogg_stream_reset(OggStreamState*);
std::int32_t __cdecl ogg_stream_packetout(OggStreamState*, OggPacket*);
std::int32_t __cdecl ogg_stream_packetpeek(OggStreamState*, OggPacket*);
}
