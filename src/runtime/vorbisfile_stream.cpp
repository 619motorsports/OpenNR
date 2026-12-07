#include "vorbisfile_native.h"

namespace {
using namespace vorbisfile_native;

VorbisInfo* info_at(VorbisFile* file, i32 index) {
#if defined(_WIN32) && !defined(_WIN64)
    return reinterpret_cast<VorbisInfo*>(offset(file->info, multiply(index, 32)));
#else
    return &file->info[index];
#endif
}
VorbisComment* comment_at(VorbisFile* file, i32 index) {
#if defined(_WIN32) && !defined(_WIN64)
    return reinterpret_cast<VorbisComment*>(offset(file->comments, multiply(index, 16)));
#else
    return &file->comments[index];
#endif
}
void store_signed_pair(void* target, i32 value) {
    words(target)[0] = static_cast<u32>(value);
    words(target)[1] = static_cast<u32>(value >> 31);
}
void change_offset(VorbisFile* file, i32 amount, bool subtract) {
    const u32 low = words(&file->offset)[0];
    const u32 value = static_cast<u32>(amount);
    if (subtract) {
        words(&file->offset)[0] = low - value;
        words(&file->offset)[1] = words(&file->offset)[1] - static_cast<u32>(amount >> 31) - (low < value);
    } else {
        words(&file->offset)[0] = low + value;
        words(&file->offset)[1] = words(&file->offset)[1] + static_cast<u32>(amount >> 31) + (low + value < low);
    }
}
void add_tracking(double& target, Extended value) {
    target = static_cast<double>(value + static_cast<Extended>(target));
}
// Native 10001A40..10001A60 ignores the high offset word.
i32 NR_VF_CDECL stdio_seek_10001a40(void* source, i64 position, i32 whence) {
    if (!source) return -1;
    return fseek(source, static_cast<i32>(position), whence);
}
i32 quantize(float sample, Extended scale, i32 lower, i32 upper) {
    volatile double scaled = static_cast<double>(static_cast<Extended>(sample) * scale);
    i32 value = round_pcm_word(static_cast<Extended>(scaled));
    if (value > upper) value = upper;
    else if (value < lower) value = lower;
    return value;
}
}

// Native 10001000..100010F1.
extern "C" std::int32_t NR_VF_CDECL ov_clear(VorbisFile* file) {
    using namespace vorbisfile_native;
    if (file) {
        vorbis_block_clear(&file->block);
        vorbis_dsp_clear(&file->dsp);
        ogg_stream_clear(&file->stream);
        if (file->info && file->links != 0) {
            for (i32 index = 0; index < file->links; index = add(index, 1)) {
                vorbis_info_clear(info_at(file, index));
                vorbis_comment_clear(comment_at(file, index));
            }
            free(file->info);
            free(file->comments);
        }
        if (file->data_offsets) free(file->data_offsets);
        if (file->pcm_lengths) free(file->pcm_lengths);
        if (file->serial_numbers) free(file->serial_numbers);
        if (file->offsets) free(file->offsets);
        ogg_sync_clear(&file->sync);
        if (file->datasource) file->callbacks.close(file->datasource);
#if defined(_WIN32) && !defined(_WIN64)
        clear_words(file, 180);
#else
        std::memset(file, 0, sizeof(*file));
#endif
    }
    return 0;
}

// Native 10001100..1000114B.
extern "C" std::int32_t NR_VF_CDECL ov_open_callbacks(void* source, VorbisFile* file,
    const void* initial, std::uint32_t bytes, VorbisCallbacks callbacks) {
    const auto result = vorbisfile_native::open1_10001150(source, file, initial, bytes, callbacks);
    return result == 0 ? vorbisfile_native::open2_100014b0(file) : result;
}

namespace vorbisfile_native {
// Native 10001150..1000125B.
i32 NR_VF_CDECL open1_10001150(void* source, VorbisFile* file, const void* initial,
    u32 bytes, VorbisCallbacks callbacks) {
    const i32 seek_result = source ? callbacks.seek(source, 0, 1) : -1;
#if defined(_WIN32) && !defined(_WIN64)
    clear_words(file, 180);
#else
    std::memset(file, 0, sizeof(*file));
#endif
    file->datasource = source;
    file->callbacks.read = callbacks.read;
    file->callbacks.seek = callbacks.seek;
    file->callbacks.close = callbacks.close;
    file->callbacks.tell = callbacks.tell;
    ogg_sync_init(&file->sync);
    if (initial) {
        auto* buffer = ogg_sync_buffer(&file->sync, static_cast<i32>(bytes));
        copy_forward(buffer, initial, bytes);
        ogg_sync_wrote(&file->sync, static_cast<i32>(bytes));
    }
    if (seek_result != -1) file->seekable = 1;
    file->links = 1;
#if defined(_WIN32) && !defined(_WIN64)
    file->info = static_cast<VorbisInfo*>(calloc(1, 32));
    file->comments = static_cast<VorbisComment*>(calloc(static_cast<u32>(file->links), 32));
#else
    file->info = static_cast<VorbisInfo*>(calloc(1, sizeof(VorbisInfo)));
    file->comments = static_cast<VorbisComment*>(calloc(static_cast<std::size_t>(file->links), sizeof(VorbisComment)));
#endif
    const i32 result = fetch_headers_10001260(file, file->info, file->comments, &file->current_serial, nullptr);
    if (result < 0) {
        file->datasource = nullptr;
        ov_clear(file);
        return result;
    }
    if (file->ready_state < 1) file->ready_state = 1;
    return result;
}

// Native 10001260..10001390.
i32 NR_VF_CDECL fetch_headers_10001260(VorbisFile* file, VorbisInfo* info,
    VorbisComment* comments, i32* serial, OggPage* supplied) {
    OggPage local_page;
    if (!supplied) {
        const i32 result = get_next_page_100013a0(file, &local_page, 8500);
        if (result == -128) return -128;
        if (result < 0) return -132;
        supplied = &local_page;
    }
    if (serial) *serial = ogg_page_serialno(supplied);
    auto* const stream = &file->stream;
    ogg_stream_init(stream, ogg_page_serialno(supplied));
    file->ready_state = 3;
    vorbis_info_init(info);
    vorbis_comment_init(comments);
    i32 headers = 0;
    OggPacket packet;
    for (;;) {
        ogg_stream_pagein(stream, supplied);
        while (headers < 3) {
            const i32 result = ogg_stream_packetout(stream, &packet);
            if (result == 0) break;
            i32 error = -133;
            if (result != -1) {
                error = vorbis_synthesis_headerin(info, comments, &packet);
                if (error == 0) {
                    headers = add(headers, 1);
                    if (headers > 2) return 0;
                    continue;
                }
            }
            vorbis_info_clear(info);
            vorbis_comment_clear(comments);
            ogg_stream_clear(stream);
            return error;
        }
        if (headers >= 3) return 0;
        if (get_next_page_100013a0(file, supplied, 1) < 0) {
            vorbis_info_clear(info);
            vorbis_comment_clear(comments);
            ogg_stream_clear(stream);
            return -133;
        }
    }
}

// Native 100013A0..10001439; the boundary and returned offset are 32-bit.
i32 NR_VF_CDECL get_next_page_100013a0(VorbisFile* file, OggPage* page, i32 boundary) {
    if (boundary > 0) boundary = add(boundary, static_cast<i32>(words(&file->offset)[0]));
    for (;;) {
        if (boundary > 0 && static_cast<i64>(boundary) <= file->offset) return -1;
        const i32 result = ogg_sync_pageseek(&file->sync, page);
        if (result < 0) {
            change_offset(file, result, true);
            continue;
        }
        if (result != 0) {
            const u32 previous = words(&file->offset)[0];
            change_offset(file, result, false);
            return static_cast<i32>(previous);
        }
        if (boundary == 0) return -1;
        const i32 bytes = get_data_10001440(file);
        if (bytes == 0) return -2;
        if (bytes < 0) return -128;
    }
}

// Native 10001440..100014A7.
i32 NR_VF_CDECL get_data_10001440(VorbisFile* file) {
    *_errno() = 0;
    if (!file->datasource) return 0;
    void* const buffer = ogg_sync_buffer(&file->sync, 8500);
    const i32 result = static_cast<i32>(file->callbacks.read(buffer, 1, 8500, file->datasource));
    if (result > 0) ogg_sync_wrote(&file->sync, result);
    if (result == 0 && *_errno() != 0) return -1;
    return result;
}

// Native 100014B0..100014F0.
i32 NR_VF_CDECL open2_100014b0(VorbisFile* file) {
    if (file->ready_state < 2) file->ready_state = 2;
    if (!file->seekable) return 0;
    const i32 result = open_seekable2_10001500(file);
    if (result != 0) {
        file->datasource = nullptr;
        ov_clear(file);
    }
    return result;
}

// Native 10001500..100015E3.
i32 NR_VF_CDECL open_seekable2_10001500(VorbisFile* file) {
    const i32 serial = file->current_serial;
    const i32 first_data = static_cast<i32>(words(&file->offset)[0]);
    file->callbacks.seek(file->datasource, 0, 2);
    const i32 end = file->callbacks.tell(file->datasource);
    store_signed_pair(&file->end, end);
    copy_pair(&file->offset, &file->end);
    OggPage page;
    const i32 last = get_prev_page_100015f0(file, &page);
    if (last < 0) {
        ov_clear(file);
        return last;
    }
    i32 result;
    if (ogg_page_serialno(&page) == serial) {
        result = bisect_serials_10001710(file, 0, last, add(last, 1), serial, 0);
        if (result != 0) {
            ov_clear(file);
            return -128;
        }
    } else {
        result = bisect_serials_10001710(file, 0, 0, add(last, 1), serial, 0);
        if (result < 0) {
            ov_clear(file);
            return -128;
        }
    }
    prefetch_headers_10001860(file, first_data);
    return ov_raw_seek(file, 0);
}

// Native 100015F0..100016C1.
i32 NR_VF_CDECL get_prev_page_100015f0(VorbisFile* file, OggPage* page) {
    i32 previous = -1;
    i32 begin = static_cast<i32>(words(&file->offset)[0]);
    i32 end = add(begin, 8500);
    for (;;) {
        begin = sub(begin, 8500);
        end = sub(end, 8500);
        seek_helper_100016d0(file, begin);
        while (file->offset < static_cast<i64>(end)) {
            const i32 amount = add(sub(begin, static_cast<i32>(words(&file->offset)[0])), 8500);
            const i32 result = get_next_page_100013a0(file, page, amount);
            if (result == -128) return -128;
            if (result < 0) break;
            previous = result;
        }
        if (previous != -1) {
            seek_helper_100016d0(file, previous);
            return get_next_page_100013a0(file, page, 8500) >= 0 ? previous : -129;
        }
    }
}

// Native 100016D0..10001706.
void NR_VF_CDECL seek_helper_100016d0(VorbisFile* file, i32 position) {
    if (file->datasource) {
        file->callbacks.seek(file->datasource, static_cast<i64>(position), 0);
        store_signed_pair(&file->offset, position);
        ogg_sync_reset(&file->sync);
    }
}

// Native 10001710..1000185B.
i32 NR_VF_CDECL bisect_serials_10001710(VorbisFile* file, i32 begin, i32 searched,
    i32 end, i32 serial, i32 link) {
    i32 upper = end;
    i32 next = end;
    if (searched < end) {
        do {
            i32 probe = searched;
            if (sub(upper, searched) > 8499) probe = add(upper, searched) / 2;
            seek_helper_100016d0(file, probe);
            OggPage page;
            const i32 found = get_next_page_100013a0(file, &page, -1);
            if (found == -128) return -128;
            if (found < 0 || ogg_page_serialno(&page) != serial) {
                upper = probe;
                if (found >= 0) next = found;
            } else {
                searched = add(add(found, page.header_bytes), page.body_bytes);
            }
        } while (searched < upper);
    }
    seek_helper_100016d0(file, next);
    OggPage page;
    const i32 found = get_next_page_100013a0(file, &page, -1);
    if (found == -128) return -128;
    if (searched < end && found >= 0) {
        const i32 result = bisect_serials_10001710(file, next,
            static_cast<i32>(words(&file->offset)[0]), end, ogg_page_serialno(&page), add(link, 1));
        if (result == -128) return -128;
    } else {
        const i32 links = add(link, 1);
        file->links = links;
        file->offsets = static_cast<i64*>(malloc(static_cast<u32>(add(multiply(link, 8), 16))));
        store_signed_pair(offset(file->offsets, multiply(links, 8)), searched);
    }
    store_signed_pair(offset(file->offsets, multiply(link, 8)), begin);
    return 0;
}

// Native 10001860..100019E3.
void NR_VF_CDECL prefetch_headers_10001860(VorbisFile* file, i32 first_data) {
#if defined(_WIN32) && !defined(_WIN64)
    file->info = static_cast<VorbisInfo*>(realloc(file->info, static_cast<u32>(file->links) << 5));
    file->comments = static_cast<VorbisComment*>(realloc(file->comments, static_cast<u32>(file->links) << 5));
#else
    file->info = static_cast<VorbisInfo*>(realloc(file->info, static_cast<std::size_t>(file->links) * sizeof(VorbisInfo)));
    file->comments = static_cast<VorbisComment*>(realloc(file->comments, static_cast<std::size_t>(file->links) * sizeof(VorbisComment)));
#endif
    file->data_offsets = static_cast<i64*>(malloc(static_cast<u32>(file->links) << 3));
    file->pcm_lengths = static_cast<i64*>(malloc(static_cast<u32>(file->links) << 3));
    file->serial_numbers = static_cast<i32*>(malloc(static_cast<u32>(file->links) << 2));
    for (i32 index = 0; index < file->links; index = add(index, 1)) {
        if (index == 0) {
            store_signed_pair(file->data_offsets, first_data);
        } else {
            seek_helper_100016d0(file, static_cast<i32>(words(offset(file->offsets, multiply(index, 8)))[0]));
            if (fetch_headers_10001260(file, info_at(file, index), comment_at(file, index), nullptr, nullptr) < 0) {
                words(offset(file->data_offsets, multiply(index, 8)))[0] = 0xffffffffu;
                words(offset(file->data_offsets, multiply(index, 8)))[1] = 0xffffffffu;
            } else {
                copy_pair(offset(file->data_offsets, multiply(index, 8)), &file->offset);
                ogg_stream_clear(&file->stream);
            }
        }
        seek_helper_100016d0(file, static_cast<i32>(words(offset(file->offsets, multiply(add(index, 1), 8)))[0]));
        OggPage page;
        i32 previous;
        bool found = false;
        while ((previous = get_prev_page_100015f0(file, &page)) >= 0) {
            if (ogg_page_granulepos(&page) != -1) {
                *reinterpret_cast<i32*>(offset(file->serial_numbers, multiply(index, 4))) = ogg_page_serialno(&page);
                const i64 granule = ogg_page_granulepos(&page);
                copy_pair(offset(file->pcm_lengths, multiply(index, 8)), &granule);
                found = true;
                break;
            }
            store_signed_pair(&file->offset, previous);
        }
        if (!found) {
            vorbis_info_clear(info_at(file, index));
            vorbis_comment_clear(comment_at(file, index));
        }
    }
}

// Native 10002160..1000219F.
void NR_VF_CDECL decode_clear_10002160(VorbisFile* file) {
    ogg_stream_clear(&file->stream);
    vorbis_dsp_clear(&file->dsp);
    vorbis_block_clear(&file->block);
    words(&file->bittrack)[0] = 0;
    words(&file->samptrack)[0] = 0;
    file->ready_state = 2;
    words(&file->bittrack)[1] = 0;
    words(&file->samptrack)[1] = 0;
}

// Native 100027E0..1000282D.
void NR_VF_CDECL make_decode_ready_100027e0(VorbisFile* file) {
    if (file->ready_state == 3) {
        VorbisInfo* const info = file->seekable ? info_at(file, file->current_link) : file->info;
        vorbis_synthesis_init(&file->dsp, info);
        vorbis_block_init(&file->dsp, &file->block);
        file->ready_state = 4;
    }
}

// Native 10002830..10002AA0.
i32 NR_VF_CDECL process_packet_10002830(VorbisFile* file, i32 read_more) {
    OggPage page;
    for (;;) {
        if (file->ready_state == 4) {
            OggPacket packet;
            const i32 result = ogg_stream_packetout(&file->stream, &packet);
            const u32 granule_low = words(&packet.granule_position)[0];
            const u32 granule_high = words(&packet.granule_position)[1];
            if (result == -1) return -3;
            if (result > 0 && vorbis_synthesis(&file->block, &packet) == 0) {
                const i32 before = vorbis_synthesis_pcmout(&file->dsp, nullptr);
                vorbis_synthesis_blockin(&file->dsp, &file->block);
                const i32 after = vorbis_synthesis_pcmout(&file->dsp, nullptr);
                add_tracking(file->samptrack, static_cast<Extended>(sub(after, before)));
                add_tracking(file->bittrack, static_cast<Extended>(multiply(packet.bytes, 8)));
                if ((granule_low & granule_high) != 0xffffffffu && packet.end_stream == 0) {
                    i32 links = file->seekable ? file->current_link : 0;
                    const i32 available = vorbis_synthesis_pcmout(&file->dsp, nullptr);
                    u32 low = granule_low - static_cast<u32>(available);
                    u32 high = granule_high - static_cast<u32>(available >> 31) - (granule_low < static_cast<u32>(available));
                    auto* lengths = words(file->pcm_lengths);
                    while (links > 0) {
                        const u32 old = low;
                        low += lengths[0];
                        high += lengths[1] + (low < old);
                        lengths += 2;
                        links = sub(links, 1);
                    }
                    words(&file->pcm_offset)[0] = low;
                    words(&file->pcm_offset)[1] = high;
                }
                return 1;
            }
        }
        if (file->ready_state > 2) {
            if (!read_more) return 0;
            if (get_next_page_100013a0(file, &page, -1) < 0) return -2;
            add_tracking(file->bittrack, static_cast<Extended>(multiply(page.header_bytes, 8)));
            if (file->ready_state == 4 && file->current_serial != ogg_page_serialno(&page)) {
                decode_clear_10002160(file);
                if (!file->seekable) {
                    vorbis_info_clear(file->info);
                    vorbis_comment_clear(file->comments);
                }
            }
        }
        if (file->ready_state != 4) {
            if (file->ready_state < 3) {
                if (!file->seekable) {
                    fetch_headers_10001260(file, file->info, file->comments, &file->current_serial, &page);
                    file->current_link = add(file->current_link, 1);
                } else {
                    const i32 serial = ogg_page_serialno(&page);
                    const i32 links = file->links;
                    i32 index = 0;
                    file->current_serial = serial;
                    if (links > 0) {
                        auto* numbers = file->serial_numbers;
                        while (index < links && *numbers != serial) {
                            index = add(index, 1);
                            ++numbers;
                        }
                    }
                    if (index == links) return -137;
                    file->current_link = index;
                    ogg_stream_init(&file->stream, serial);
                    ogg_stream_reset(&file->stream);
                    file->ready_state = 3;
                }
            }
            make_decode_ready_100027e0(file);
        }
        ogg_stream_pagein(&file->stream, &page);
    }
}

// Native 10002E20..10002E22.
i32 NR_VF_CDECL host_is_big_endian_10002e20() { return 0; }
}

// Native 100019F0..10001A36.
extern "C" std::int32_t NR_VF_CDECL ov_open(void* source, VorbisFile* file, const void* initial, std::uint32_t bytes) {
    return ov_open_callbacks(source, file, initial, bytes,
        {vorbisfile_native::fread, stdio_seek_10001a40, vorbisfile_native::fclose, vorbisfile_native::ftell});
}
// Native 10001A70..10001AAC.
extern "C" std::int32_t NR_VF_CDECL ov_test_callbacks(void* source, VorbisFile* file,
    const void* initial, std::uint32_t bytes, VorbisCallbacks callbacks) {
    return vorbisfile_native::open1_10001150(source, file, initial, bytes, callbacks);
}
// Native 10001AB0..10001AF6.
extern "C" std::int32_t NR_VF_CDECL ov_test(void* source, VorbisFile* file, const void* initial, std::uint32_t bytes) {
    return ov_test_callbacks(source, file, initial, bytes,
        {vorbisfile_native::fread, stdio_seek_10001a40, vorbisfile_native::fclose, vorbisfile_native::ftell});
}
// Native 10001B00..10001B19.
extern "C" std::int32_t NR_VF_CDECL ov_test_open(VorbisFile* file) {
    return file->ready_state == 1 ? vorbisfile_native::open2_100014b0(file) : -131;
}

// Native 10001EB0..1000215A.
extern "C" std::int32_t NR_VF_CDECL ov_raw_seek(VorbisFile* file, std::int32_t position) {
    using namespace vorbisfile_native;
    if (file->ready_state < 2) return -131;
    if (!file->seekable) return -138;
    if (position < 0 || static_cast<i64>(position) > file->offsets[file->links]) return -131;
    words(&file->pcm_offset)[0] = 0xffffffffu;
    words(&file->pcm_offset)[1] = 0xffffffffu;
    decode_clear_10002160(file);
    seek_helper_100016d0(file, position);
    u32 accumulated = 0;
    i32 previous_block = 0;
    // Native keeps this private slot until a codec supplies a block size.
    volatile i32 current_block;
    OggStreamState scratch;
#if defined(_WIN32) && !defined(_WIN64)
    clear_words(&scratch, 90);
#else
    std::memset(&scratch, 0, sizeof(scratch));
#endif
    OggPage page;
    OggPacket packet;
    i32 eos = 0;
    for (;;) {
        while (file->ready_state != 3 || ogg_stream_packetout(&scratch, &packet) < 1) {
            if (previous_block != 0) {
                words(&file->pcm_offset)[0] = 0xffffffffu;
                words(&file->pcm_offset)[1] = 0xffffffffu;
                ogg_stream_clear(&scratch);
                return 0;
            }
            if (get_next_page_100013a0(file, &page, -1) < 0) {
                const i64 total = ov_pcm_total(file, -1);
                copy_pair(&file->pcm_offset, &total);
                ogg_stream_clear(&scratch);
                return 0;
            }
            if (file->ready_state == 3 && file->current_serial != ogg_page_serialno(&page)) {
                decode_clear_10002160(file);
                ogg_stream_clear(&scratch);
            }
            if (file->ready_state < 3) {
                const i32 serial = ogg_page_serialno(&page);
                const i32 links = file->links;
                i32 index = 0;
                file->current_serial = serial;
                if (links > 0) {
                    auto* numbers = file->serial_numbers;
                    while (index < links && *numbers != serial) {
                        index = add(index, 1);
                        ++numbers;
                    }
                }
                if (index == links) {
                    words(&file->pcm_offset)[0] = 0xffffffffu;
                    words(&file->pcm_offset)[1] = 0xffffffffu;
                    ogg_stream_clear(&scratch);
                    decode_clear_10002160(file);
                    return -137;
                }
                file->current_link = index;
                ogg_stream_init(&file->stream, serial);
                ogg_stream_reset(&file->stream);
                ogg_stream_init(&scratch, file->current_serial);
                ogg_stream_reset(&scratch);
                file->ready_state = 3;
            }
            ogg_stream_pagein(&file->stream, &page);
            ogg_stream_pagein(&scratch, &page);
            eos = ogg_page_eos(&page);
        }
        VorbisInfo* const info = info_at(file, file->current_link);
        if (info->codec_setup) current_block = static_cast<i32>(vorbis_packet_blocksize(info, &packet));
        if (eos == 0) {
            if (previous_block != 0) accumulated += static_cast<u32>(add(current_block, previous_block) >> 2);
        } else {
            ogg_stream_packetout(&file->stream, nullptr);
        }
        previous_block = current_block;
        if ((words(&packet.granule_position)[0] & words(&packet.granule_position)[1]) != 0xffffffffu) break;
    }
    u32 low = words(&packet.granule_position)[0];
    u32 high = words(&packet.granule_position)[1];
    i32 links = file->current_link;
    auto* lengths = words(file->pcm_lengths);
    while (links > 0) {
        const u32 old = low;
        low += lengths[0];
        high += lengths[1] + (low < old);
        lengths += 2;
        links = sub(links, 1);
    }
    words(&file->pcm_offset)[0] = low - accumulated;
    words(&file->pcm_offset)[1] = high - static_cast<u32>(static_cast<i32>(accumulated) >> 31) - (low < accumulated);
    ogg_stream_clear(&scratch);
    return 0;
}

// Native 10002E30..100031A0; its compressed dispatch data is 100031A4..1000323D.
extern "C" std::int32_t NR_VF_CDECL ov_read(VorbisFile* file, void* output, std::int32_t length,
    std::int32_t big_endian, std::int32_t word, std::int32_t signed_samples, std::int32_t* bitstream) {
    using namespace vorbisfile_native;
    const i32 host = host_is_big_endian_10002e20();
    if (file->ready_state < 2) return -131;
    if (file->ready_state == 2) return -2;
    i32 samples;
    float** pcm;
    for (;;) {
        if (file->ready_state >= 3 && (samples = vorbis_synthesis_pcmout(&file->dsp, &pcm)) != 0) break;
        switch (process_packet_10002830(file, 1)) {
        case -137: return -137;
        case -3: return -3;
        case -2:
        case 0: return 0;
        }
    }
    const i32 channels = ov_info(file, -1)->channels;
    const i32 frame_bytes = multiply(channels, word);
    const i32 capacity = length / frame_bytes;
    if (capacity < samples) samples = capacity;
    auto* destination = static_cast<volatile u8*>(output);
    if (word == 1) {
        for (i32 sample = 0; sample < samples; sample = add(sample, 1)) {
            for (i32 channel = 0; channel < channels; channel = add(channel, 1)) {
                const i32 value = quantize(pcm[channel][sample], 128.L, -128, 127);
                *destination++ = static_cast<u8>(static_cast<u32>(value) + (signed_samples ? 0u : 128u));
            }
        }
    } else if (host == big_endian) {
        for (i32 channel = 0; channel < channels; channel = add(channel, 1)) {
            const float* input = pcm[channel];
            auto* target = destination;
            for (i32 sample = 0; sample < samples; sample = add(sample, 1)) {
                const i32 value = quantize(*input++, 32768.L, -32768, 32767);
                *reinterpret_cast<volatile std::uint16_t*>(target) = static_cast<std::uint16_t>(static_cast<u32>(value) + (signed_samples ? 0u : 32768u));
                target += static_cast<u32>(channels) * 2u;
            }
            destination += 2;
        }
    } else {
        const u32 bias = signed_samples ? 0u : 32768u;
        for (i32 sample = 0; sample < samples; sample = add(sample, 1)) {
            for (i32 channel = 0; channel < channels; channel = add(channel, 1)) {
                const u32 value = static_cast<u32>(quantize(pcm[channel][sample], 32768.L, -32768, 32767)) + bias;
                if (big_endian == 0) {
                    *destination++ = static_cast<u8>(value);
                    *destination++ = static_cast<u8>(value >> 8);
                } else {
                    *destination++ = static_cast<u8>(value >> 8);
                    *destination++ = static_cast<u8>(value);
                }
            }
        }
    }
    vorbis_synthesis_read(&file->dsp, samples);
    const u32 low = words(&file->pcm_offset)[0];
    words(&file->pcm_offset)[0] = low + static_cast<u32>(samples);
    words(&file->pcm_offset)[1] = words(&file->pcm_offset)[1] + static_cast<u32>(samples >> 31) + (low + static_cast<u32>(samples) < low);
    if (bitstream) *bitstream = file->current_link;
    return multiply(frame_bytes, samples);
}
