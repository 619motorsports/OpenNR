#pragma once
#include "ogg_native.h"
#include <cstddef>
#include <cstdint>
#ifndef _WIN32
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#endif

#ifdef _WIN32
#define NR_VF_CDECL __cdecl
#define NR_VF_EXPORT
#else
#define NR_VF_CDECL
#define NR_VF_EXPORT __attribute__((visibility("default")))
#endif

#pragma pack(push, 8)
#if defined(_WIN32) && !defined(_WIN64)
struct VorbisInfo {
    std::int32_t version, channels, rate;
    std::int32_t bitrate_upper, bitrate_nominal, bitrate_lower, bitrate_window;
    void* codec_setup;
};
struct VorbisComment {
    char** comments;
    std::int32_t* lengths;
    std::int32_t count;
    char* vendor;
};
struct alignas(8) VorbisDspWindow { std::uint8_t bytes[112]; };
struct alignas(8) VorbisBlockWindow { std::uint8_t bytes[112]; };
#else
struct VorbisInfo {
    int version;
    int channels;
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    void* codec_setup;
};
struct VorbisComment {
    char** comments;
    std::int32_t* lengths;
    std::int32_t count;
    char* vendor;
};
struct alignas(8) VorbisDspWindow { std::uint8_t bytes[160]; };
struct alignas(8) VorbisBlockWindow { std::uint8_t bytes[208]; };
#endif
struct VorbisCallbacks {
    std::uint32_t (NR_VF_CDECL* read)(void*, std::uint32_t, std::uint32_t, void*);
    std::int32_t (NR_VF_CDECL* seek)(void*, std::int64_t, std::int32_t);
    std::int32_t (NR_VF_CDECL* close)(void*);
    std::int32_t (NR_VF_CDECL* tell)(void*);
};
// 10001150/10001000 zero 720 bytes; callback slots are 704..716.
struct VorbisFile {
    void* datasource;
    std::int32_t seekable;
    std::int64_t offset, end;
    OggSyncState sync;
    std::int32_t links;
    std::int64_t* offsets;
    std::int64_t* data_offsets;
    std::int32_t* serial_numbers;
    std::int64_t* pcm_lengths;
    VorbisInfo* info;
    VorbisComment* comments;
    std::int64_t pcm_offset;
    std::int32_t ready_state, current_serial, current_link;
    std::uint32_t padding_100;
    double bittrack, samptrack;
    OggStreamState stream;
    VorbisDspWindow dsp;
    VorbisBlockWindow block;
    VorbisCallbacks callbacks;
};
#pragma pack(pop)
#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(void*) == 4 && sizeof(VorbisInfo) == 32 && sizeof(VorbisComment) == 16);
static_assert(sizeof(VorbisCallbacks) == 16 && sizeof(VorbisFile) == 720);
static_assert(offsetof(VorbisFile, sync) == 24 && offsetof(VorbisFile, links) == 52);
static_assert(offsetof(VorbisFile, info) == 72 && offsetof(VorbisFile, pcm_offset) == 80);
static_assert(offsetof(VorbisFile, ready_state) == 88 && offsetof(VorbisFile, bittrack) == 104);
static_assert(offsetof(VorbisFile, stream) == 120 && offsetof(VorbisFile, dsp) == 480);
static_assert(offsetof(VorbisFile, block) == 592 && offsetof(VorbisFile, callbacks) == 704);
#endif

namespace vorbisfile_native {
using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using u8 = std::uint8_t;
using Extended = long double;
using ogg_native::malloc;
using ogg_native::realloc;
using ogg_native::free;
inline i32 add(i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) + static_cast<u32>(b)); }
inline i32 sub(i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) - static_cast<u32>(b)); }
inline i32 multiply(i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) * static_cast<u32>(b)); }
inline u8* offset(void* pointer, i32 amount) {
    return reinterpret_cast<u8*>(
        reinterpret_cast<std::uintptr_t>(pointer) +
        static_cast<std::uintptr_t>(static_cast<std::ptrdiff_t>(amount)));
}
inline const u8* offset(const void* pointer, i32 amount) {
    return reinterpret_cast<const u8*>(
        reinterpret_cast<std::uintptr_t>(pointer) +
        static_cast<std::uintptr_t>(static_cast<std::ptrdiff_t>(amount)));
}
inline volatile u32* words(void* pointer) { return reinterpret_cast<volatile u32*>(pointer); }
inline const volatile u32* words(const void* pointer) { return reinterpret_cast<const volatile u32*>(pointer); }
inline void copy_pair(void* to, const void* from) {
    words(to)[0] = words(from)[0];
    words(to)[1] = words(from)[1];
}
inline void clear_words(void* pointer, u32 count) {
    auto* target = words(pointer);
    while (count--) *target++ = 0;
}
inline void copy_forward(void* to, const void* from, u32 bytes) {
    auto* target = words(to);
    auto* source = words(from);
    u32 count = bytes >> 2;
    while (count--) *target++ = *source++;
    auto* tail = reinterpret_cast<volatile u8*>(target);
    auto* input = reinterpret_cast<const volatile u8*>(source);
    count = bytes & 3;
    while (count--) *tail++ = *input++;
}

i64 NR_VF_CDECL truncate_extended_10003300(Extended);
i32 NR_VF_CDECL round_pcm_word(Extended);

i32 NR_VF_CDECL open1_10001150(void*, VorbisFile*, const void*, u32, VorbisCallbacks);
i32 NR_VF_CDECL fetch_headers_10001260(VorbisFile*, VorbisInfo*, VorbisComment*, i32*, OggPage*);
i32 NR_VF_CDECL get_next_page_100013a0(VorbisFile*, OggPage*, i32);
i32 NR_VF_CDECL get_data_10001440(VorbisFile*);
i32 NR_VF_CDECL open2_100014b0(VorbisFile*);
i32 NR_VF_CDECL open_seekable2_10001500(VorbisFile*);
i32 NR_VF_CDECL get_prev_page_100015f0(VorbisFile*, OggPage*);
void NR_VF_CDECL seek_helper_100016d0(VorbisFile*, i32);
i32 NR_VF_CDECL bisect_serials_10001710(VorbisFile*, i32, i32, i32, i32, i32);
void NR_VF_CDECL prefetch_headers_10001860(VorbisFile*, i32);
void NR_VF_CDECL decode_clear_10002160(VorbisFile*);
void NR_VF_CDECL make_decode_ready_100027e0(VorbisFile*);
i32 NR_VF_CDECL process_packet_10002830(VorbisFile*, i32);
i32 NR_VF_CDECL host_is_big_endian_10002e20();

#ifdef _WIN32
extern "C" {
__declspec(dllimport) void* __cdecl calloc(u32, u32);
__declspec(dllimport) i32* __cdecl _errno();
__declspec(dllimport) i32 __cdecl ftell(void*);
__declspec(dllimport) i32 __cdecl fclose(void*);
__declspec(dllimport) i32 __cdecl fseek(void*, i32, i32);
__declspec(dllimport) u32 __cdecl fread(void*, u32, u32, void*);
__declspec(dllimport) double __cdecl floor(double);
__declspec(dllimport) void __cdecl vorbis_info_init(VorbisInfo*);
__declspec(dllimport) void __cdecl vorbis_comment_init(VorbisComment*);
__declspec(dllimport) void __cdecl vorbis_info_clear(VorbisInfo*);
__declspec(dllimport) void __cdecl vorbis_comment_clear(VorbisComment*);
__declspec(dllimport) void __cdecl vorbis_dsp_clear(VorbisDspWindow*);
__declspec(dllimport) i32 __cdecl vorbis_block_clear(VorbisBlockWindow*);
__declspec(dllimport) i32 __cdecl vorbis_synthesis_init(VorbisDspWindow*, VorbisInfo*);
__declspec(dllimport) i32 __cdecl vorbis_block_init(VorbisDspWindow*, VorbisBlockWindow*);
__declspec(dllimport) i32 __cdecl vorbis_synthesis_headerin(VorbisInfo*, VorbisComment*, OggPacket*);
__declspec(dllimport) i32 __cdecl vorbis_synthesis(VorbisBlockWindow*, OggPacket*);
__declspec(dllimport) i32 __cdecl vorbis_synthesis_blockin(VorbisDspWindow*, VorbisBlockWindow*);
__declspec(dllimport) i32 __cdecl vorbis_synthesis_pcmout(VorbisDspWindow*, float***);
__declspec(dllimport) i32 __cdecl vorbis_synthesis_read(VorbisDspWindow*, i32);
__declspec(dllimport) i32 __cdecl vorbis_packet_blocksize(VorbisInfo*, OggPacket*);
}
#else
using std::calloc;
inline int* _errno() { return &errno; }
inline i32 ftell(void* stream) { return static_cast<i32>(std::ftell(static_cast<std::FILE*>(stream))); }
inline i32 fclose(void* stream) { return static_cast<i32>(std::fclose(static_cast<std::FILE*>(stream))); }
inline i32 fseek(void* stream, i32 off, i32 whence) { return static_cast<i32>(std::fseek(static_cast<std::FILE*>(stream), off, whence)); }
inline u32 fread(void* ptr, u32 size, u32 nmemb, void* stream) { return static_cast<u32>(std::fread(ptr, size, nmemb, static_cast<std::FILE*>(stream))); }
using std::floor;
extern "C" {
void vorbis_info_init(VorbisInfo*);
void vorbis_comment_init(VorbisComment*);
void vorbis_info_clear(VorbisInfo*);
void vorbis_comment_clear(VorbisComment*);
void vorbis_dsp_clear(VorbisDspWindow*);
i32 vorbis_block_clear(VorbisBlockWindow*);
i32 vorbis_synthesis_init(VorbisDspWindow*, VorbisInfo*);
i32 vorbis_block_init(VorbisDspWindow*, VorbisBlockWindow*);
i32 vorbis_synthesis_headerin(VorbisInfo*, VorbisComment*, OggPacket*);
i32 vorbis_synthesis(VorbisBlockWindow*, OggPacket*);
i32 vorbis_synthesis_blockin(VorbisDspWindow*, VorbisBlockWindow*);
i32 vorbis_synthesis_pcmout(VorbisDspWindow*, float***);
i32 vorbis_synthesis_read(VorbisDspWindow*, i32);
long vorbis_packet_blocksize(VorbisInfo*, OggPacket*);
}
#endif
}

extern "C" {
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_clear(VorbisFile*);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_open_callbacks(void*, VorbisFile*, const void*, std::uint32_t, VorbisCallbacks);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_open(void*, VorbisFile*, const void*, std::uint32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_test_callbacks(void*, VorbisFile*, const void*, std::uint32_t, VorbisCallbacks);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_test(void*, VorbisFile*, const void*, std::uint32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_test_open(VorbisFile*);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_streams(VorbisFile*);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_seekable(VorbisFile*);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_bitrate(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_bitrate_instant(VorbisFile*);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_serialnumber(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int64_t NR_VF_CDECL ov_raw_total(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int64_t NR_VF_CDECL ov_pcm_total(VorbisFile*, std::int32_t);
NR_VF_EXPORT vorbisfile_native::Extended NR_VF_CDECL ov_time_total(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_raw_seek(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_pcm_seek_page(VorbisFile*, std::int64_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_pcm_seek(VorbisFile*, std::int64_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_time_seek(VorbisFile*, double);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_time_seek_page(VorbisFile*, double);
NR_VF_EXPORT std::int64_t NR_VF_CDECL ov_raw_tell(VorbisFile*);
NR_VF_EXPORT std::int64_t NR_VF_CDECL ov_pcm_tell(VorbisFile*);
NR_VF_EXPORT vorbisfile_native::Extended NR_VF_CDECL ov_time_tell(VorbisFile*);
NR_VF_EXPORT VorbisInfo* NR_VF_CDECL ov_info(VorbisFile*, std::int32_t);
NR_VF_EXPORT VorbisComment* NR_VF_CDECL ov_comment(VorbisFile*, std::int32_t);
NR_VF_EXPORT std::int32_t NR_VF_CDECL ov_read(VorbisFile*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t*);
}
