// Main 0050E280..0050E6A1 / Server 0050DD90..0050E1B1, inclusive.
// Included in the active edition namespace by track_path_scratch.cpp.
// Mutable backing shifts by -0xF90; initialized path globals have separate symbols.
namespace {
#if !defined(NR2003_SERVER_FOREGROUND)
using nr2003::core::main_zero_state_00761000;
using nr2003::core::track_notify_rows_00749378;
#endif

constexpr float reflap_half = 0.5f;
constexpr float reflap_smoothing_max = 5.0f;
constexpr float reflap_sample_spacing = 3.0f;
constexpr float reflap_splice_scale = -36.0f;
constexpr std::uint32_t reflap_blend_angle_bits = 0x3fc90fa6u;

const char copy_line_message[] = "Copying from AI line %d:%s";
const char copy_unloaded_message[] = "Can't copy, line %d:%s is not loaded!";
const char copy_unselected_message[] = "Can't copy, select a line first!";
const char copy_to_work_message[] = "Copy from temp to work reflap";
const char splice_to_work_message[] = "Splice from temp into work reflap";
const char splice_missing_points_message[] = "Splice failed, set both start and end points!";
const char stash_on_message[] = "Reflap stashing turned on";
const char stash_off_message[] = "Reflap stashing turned off";
const char splice_start_message[] = "Reflap splice start point set";
const char splice_end_message[] = "Reflap splice end point set";
const char splice_clear_message[] = "Reflap splice points cleared";
const char position_marker_message[] = "Position marker set";
const char reflap_track_directory[] = "tracks";
const char reflap_file_extension[] = ".lp";
const char reflap_file_prefix[] = "reflap";
const char reflap_filename_format[] = "%s%0d%s";
const char saving_reflap_message[] = "Saving working reflap '%s'";

struct ReflapSample {
    float speed;
    float slope;
    float lateral;
    float field_0c;
    float chord;
    float field_14;
};
static_assert(sizeof(ReflapSample) == 0x18);

struct ReflapPathRow {
    std::uint32_t words[7];
};
static_assert(sizeof(ReflapPathRow) == 0x1c);

struct ReflapTrackFrame {
    float x;
    float y;
    float z;
    std::uint32_t remainder[19];
};
static_assert(sizeof(ReflapTrackFrame) == 0x58);

inline std::uint32_t reflap_float_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline float reflap_bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline void publish_reflap_status(const char* message) {
    auto* const output = reinterpret_cast<char*>(cell(0xb8f830));
    auto* dst = output;
    const char* src = message;
    while ((*dst++ = *src++) != '\0') {}
    field<char*>(0xb8fa94) = output;
}

inline void sample_reflap_frame(ReflapTrackFrame& frame, float distance, float lateral) {
#if defined(NR2003_SERVER_FOREGROUND)
    calculate_track_range_frame_005f5470(
        reinterpret_cast<TrackRangeFrame*>(&frame),
        reflap_float_bits(distance), reflap_float_bits(lateral), 0);
#else
    calculate_track_frame_005f5960(&frame, distance, lateral, 0.0f);
#endif
}

inline void derive_reflap_geometry() {
    auto* const geometry = field<TrackPathGeometry*>(0xb8faf0);
#if defined(NR2003_SERVER_FOREGROUND)
    geometry->derive_0050baf0(0x64);
    (void)derive_track_path_distance_0050b3f0(geometry, nullptr, 0);
#else
    geometry->derive_0050bfe0(0x64);
    (void)derive_track_path_distance_0050b8e0(geometry, nullptr, 0);
#endif
}

inline bool reflap_input_active(std::int32_t input_id) {
#if defined(NR2003_SERVER_FOREGROUND)
    return (sampled_input_is_one_0057aa50(input_id) & 0xffu) != 0;
#else
    return (nr2003::core::sampled_input_is_one_0057af40(input_id) & 0xffu) != 0;
#endif
}

inline void reflap_release_slot(std::uint32_t slot) {
#if defined(NR2003_SERVER_FOREGROUND)
    release_track_slot_0050d290(slot);
#else
    nr2003::core::release_track_slot_0050d780(slot);
#endif
}

inline void copy_temp_sample_to_work(std::int32_t index) {
    const auto* const temp = field<const ReflapSample*>(0xb8fae4);
    auto* const work = field<ReflapSample*>(0xb8faec);
    work[index].speed = temp[index].speed;
    work[index].slope = temp[index].slope;
    work[index].lateral = temp[index].lateral;

    auto* const geom = field<ReflapPathRow*>(0xb8faf0);
    geom[index].words[2] = reflap_float_bits(work[index].speed);
    geom[index].words[3] = reflap_float_bits(work[index].slope);
    geom[index].words[5] = reflap_float_bits(work[index].lateral);
}

// Main 0050E6B0 / Server 0050E1C0.
void __cdecl save_work_reflap(void*, void*) {
    if (!reflap_rts_file_change_dir(reflap_rts_file_get_home_dir())) return;
    if (!reflap_rts_file_change_dir(reflap_track_directory)) return;
    if (!reflap_rts_file_change_dir(reinterpret_cast<const char*>(cell(0xb8f370)))) return;

    char filename[32]{};
    const auto file_index = field<std::int32_t>(0xb8facc);
    format(filename, reflap_filename_format, reflap_file_prefix, file_index, reflap_file_extension);
    auto* const text = reinterpret_cast<char*>(cell(0xb8f268));
    format(text, saving_reflap_message, filename);
    publish_reflap_status(text);

    if (reflap_rts_file_exists(filename) && !reflap_rts_file_delete(filename)) return;
    PapyFile* file = nullptr;
    if (!reflap_rts_file_create(&file, filename)) return;

    const std::int32_t last = field<std::int32_t>(0xb8faa0) - 1;
    auto* work = field<ReflapSample*>(0xb8faec);
    work[last].speed = (work[last - 1].speed + work[0].speed) * reflap_half;
    work = field<ReflapSample*>(0xb8faec);
    work[last].slope = (work[last - 1].slope + work[0].slope) * reflap_half;
    work = field<ReflapSample*>(0xb8faec);
    work[last].lateral = (work[last - 1].lateral + work[0].lateral) * reflap_half;

    ReflapTrackFrame prev_frame{};
    ReflapTrackFrame curr_frame{};
    sample_reflap_frame(prev_frame, 0.0f, field<const ReflapSample*>(0xb8faec)[0].lateral);

    for (std::int32_t i = 1; i <= last; ++i) {
        const float lateral = field<const ReflapSample*>(0xb8faec)[i].lateral;
        sample_reflap_frame(curr_frame, static_cast<float>(i) * reflap_sample_spacing, lateral);
        const double dx = static_cast<double>(prev_frame.x) - static_cast<double>(curr_frame.x);
        const double dy = static_cast<double>(prev_frame.y) - static_cast<double>(curr_frame.y);
        const double dz = static_cast<double>(prev_frame.z) - static_cast<double>(curr_frame.z);
        field<ReflapSample*>(0xb8faec)[i - 1].chord = static_cast<float>(std::sqrt(dz * dz + dy * dy + dx * dx));
        prev_frame = curr_frame;
    }

    sample_reflap_frame(curr_frame, 0.0f, field<const ReflapSample*>(0xb8faec)[0].lateral);
    {
        const double dx = static_cast<double>(prev_frame.x) - static_cast<double>(curr_frame.x);
        const double dy = static_cast<double>(prev_frame.y) - static_cast<double>(curr_frame.y);
        const double dz = static_cast<double>(prev_frame.z) - static_cast<double>(curr_frame.z);
        field<ReflapSample*>(0xb8faec)[last].chord = static_cast<float>(std::sqrt(dz * dz + dy * dy + dx * dx));
    }

    const std::int32_t count = field<std::int32_t>(0xb8faa0);
    if (reflap_rts_file_write_int32(file, 0x10003) && reflap_rts_file_write_int32(file, count)) {
        reflap_rts_file_write(file, field<const ReflapSample*>(0xb8faec),
                              static_cast<unsigned long>(count * static_cast<std::int32_t>(sizeof(ReflapSample))));
    }
    field<std::int32_t>(0xb8facc) = field<std::int32_t>(0xb8facc) + 1;
    reflap_rts_file_close(file);
}

// Main 0050D930 / Server 0050D440.
std::int32_t __cdecl reflap_splice_endpoint(std::int32_t start, float duration) {
    const auto* const temp = field<const ReflapSample*>(0xb8fae4);
    const double delta = static_cast<double>(field<float>(0xb8f814)) *
                         static_cast<double>(temp[start].speed) *
                         static_cast<double>(duration) *
                         static_cast<double>(reflap_splice_scale);
    std::int32_t endpoint = start - static_cast<std::int32_t>(delta);
    if (duration < 0.0f) {
        if (endpoint >= start) endpoint = start - 1;
    } else {
        if (endpoint <= start) endpoint = start + 1;
    }
    const std::int32_t count = field<std::int32_t>(0xb8faa0);
    if (endpoint < 0) endpoint += count;
    if (endpoint >= count) endpoint -= count;
    return endpoint;
}

// Main 0050E120 / Server 0050DC30.
void __cdecl blend_reflap_end(std::int32_t start, float duration, std::uint32_t to_work) {
    auto* const temp = field<ReflapSample*>(0xb8fae4);
    auto* const stash = field<ReflapSample*>(0xb8fae8);
    ReflapSample* src_a = temp;
    ReflapSample* src_b = stash;
    ReflapSample* dst = temp;
    if (static_cast<std::uint8_t>(to_work) != 0) {
        src_a = field<ReflapSample*>(0xb8faec);
        src_b = temp;
        dst = src_a;
    }

    std::int32_t first = start;
    std::int32_t second = reflap_splice_endpoint(start, duration);
    if (duration < 0.0f) {
        std::swap(first, second);
        std::swap(src_a, src_b);
    }

    const std::int32_t initial_count = field<std::int32_t>(0xb8faa0);
    const std::int32_t span = (first > second) ? (initial_count - first + second) : (second - first);
    if (span < 1) return;

    const double blend_angle = static_cast<double>(reflap_bits_to_float(reflap_blend_angle_bits));
    std::int32_t pos = first + span;
    for (std::int32_t step = span; step >= 0; --step, --pos) {
        const std::int32_t count = field<std::int32_t>(0xb8faa0);
        std::int32_t idx = pos;
        if (idx < 0) idx += count;
        if (idx >= count) idx -= count;

        const double c = std::cos((static_cast<double>(step) / static_cast<double>(span)) * blend_angle);
        const double w = c * c;
        dst[idx].lateral = static_cast<float>(
            (static_cast<double>(src_b[idx].lateral) - static_cast<double>(src_a[idx].lateral)) * w +
            static_cast<double>(src_a[idx].lateral));
        dst[idx].speed = static_cast<float>(
            (static_cast<double>(src_b[idx].speed) - static_cast<double>(src_a[idx].speed)) * w +
            static_cast<double>(src_a[idx].speed));
        dst[idx].slope = static_cast<float>(
            (static_cast<double>(src_b[idx].slope) - static_cast<double>(src_a[idx].slope)) * w +
            static_cast<double>(src_a[idx].slope));

        if (static_cast<std::uint8_t>(to_work) != 0) {
            auto* const geom = field<ReflapPathRow*>(0xb8faf0);
            geom[idx].words[5] = reflap_float_bits(dst[idx].lateral);
            geom[idx].words[2] = reflap_float_bits(dst[idx].speed);
            geom[idx].words[3] = reflap_float_bits(dst[idx].slope);
        }
    }
}

// Main 0050DED0 / Server 0050D9E0.
void __cdecl splice_work_reflap() {
    const std::int32_t start = field<std::int32_t>(0xb8fad4);
    const std::int32_t end = field<std::int32_t>(0xb8fad8);
    if (start == 0 && end == 0) {
        for (std::int32_t i = 0; i < field<std::int32_t>(0xb8faa0); ++i) {
            copy_temp_sample_to_work(i);
        }
        derive_reflap_geometry();
        publish_reflap_status(copy_to_work_message);
        return;
    }

    if (field<std::int32_t>(0xb8fadc) == start || field<std::int32_t>(0xb8fae0) == end) {
        publish_reflap_status(splice_missing_points_message);
        return;
    }

    const std::int32_t limit = (start <= end) ? end : (field<std::int32_t>(0xb8faa0) + end);
    for (std::int32_t i = start; i <= limit; ++i) {
        const std::int32_t count = field<std::int32_t>(0xb8faa0);
        const std::int32_t idx = (i < count) ? i : (i - count);
        copy_temp_sample_to_work(idx);
    }

    const float smooth_start = *reinterpret_cast<const volatile float*>(smoothing);
    blend_reflap_end(field<std::int32_t>(0xb8fad4), -smooth_start, 1);
    const float smooth_end = *reinterpret_cast<const volatile float*>(smoothing);
    blend_reflap_end(field<std::int32_t>(0xb8fad8), smooth_end, 1);
    derive_reflap_geometry();
    publish_reflap_status(splice_to_work_message);
}

// Main 0050DE50 / Server 0050D960.
void __cdecl cycle_reflap_line(std::int32_t direction) {
    const std::int32_t step = (direction >= 0) ? 1 : -1;
    auto& selected = *reinterpret_cast<volatile std::int32_t*>(selection);
    std::int32_t start = selected;
    if (start >= 13) {
        start = 0;
    } else if (start < 0) {
        start = -1;
    }

    std::int32_t current = (step < 0 && start < 0) ? 13 : start;
    const auto* const loaded = cell(0xb8fa7c);
    for (;;) {
        current += step;
        if (current >= 13) {
            current = 0;
            if (start < 0) {
                selected = -1;
                return;
            }
        } else if (current < 0) {
            current = 12;
            if (start < 0) {
                selected = -1;
                return;
            }
        }
        if (current == start) {
            selected = current;
            return;
        }
        if (loaded[current] != 0) {
            selected = current;
            return;
        }
    }
}

// Main 0050D7F0 / Server 0050D300.
void __cdecl copy_ai_reflap(std::int32_t line) {
    if (line < 0 || line > 13) {
        publish_reflap_status(copy_unselected_message);
        return;
    }

    const auto* const name_table = reinterpret_cast<const char* const volatile*>(names);
    auto* const text = reinterpret_cast<char*>(cell(0xb8f268));
    if (cell(0xb8fa7c)[line] == 0) {
        format(text, copy_unloaded_message, line, name_table[line]);
        publish_reflap_status(text);
        return;
    }

#if defined(NR2003_SERVER_FOREGROUND)
    const auto* const notify_rows = reinterpret_cast<const ReflapPathRow* const*>(track_notify_rows_007483e0);
#else
    const auto* const notify_rows = reinterpret_cast<const ReflapPathRow* const*>(track_notify_rows_00749378);
#endif
    const auto* const src_rows = notify_rows[line];
    for (std::int32_t i = 0; i < field<std::int32_t>(0xb8faa0); ++i) {
        auto* const work = field<ReflapSample*>(0xb8faec);
        work[i].speed = reflap_bits_to_float(src_rows[i].words[2]);
        work[i].slope = reflap_bits_to_float(src_rows[i].words[3]);
        work[i].lateral = reflap_bits_to_float(src_rows[i].words[5]);

        auto* const geom = field<ReflapPathRow*>(0xb8faf0);
        std::memcpy(reinterpret_cast<Byte*>(&geom[i]) + 8,
                    reinterpret_cast<const Byte*>(&src_rows[i]) + 8,
                    sizeof(ReflapPathRow));
    }

    derive_reflap_geometry();
    format(text, copy_line_message, line, name_table[line]);
    publish_reflap_status(text);
}

inline void update_splice_endpoints() {
    const std::int32_t start = field<std::int32_t>(0xb8fad4);
    if (field<std::int32_t>(0xb8fadc) != start) {
        const float smooth = *reinterpret_cast<const volatile float*>(smoothing);
        field<std::int32_t>(0xb8fadc) = reflap_splice_endpoint(start, -smooth);
    }
    const std::int32_t end = field<std::int32_t>(0xb8fad8);
    if (field<std::int32_t>(0xb8fae0) != end) {
        const float smooth = *reinterpret_cast<const volatile float*>(smoothing);
        field<std::int32_t>(0xb8fae0) = reflap_splice_endpoint(end, smooth);
    }
}

// Main 0050E280..0050E6A1 / Server 0050DD90..0050E1B1.
void __cdecl after_refresh_body() {
    if (reflap_input_active(0x7d)) {
        if (field<Byte>(0xb8fac4) != 0) {
#if defined(NR2003_SERVER_FOREGROUND)
            release_after_refresh_pending_0050d220();
#else
            nr2003::core::release_track_pending_0050d710();
#endif
            field<Byte>(0xb8fac4) = 0;
            return;
        }
        field<Byte>(0xb8fac4) = 1;
    } else if (field<Byte>(0xb8fac4) == 0) {
        return;
    }

    for (std::int32_t key = 0x8a; key < 0x95; ++key) {
        if (!reflap_input_active(key)) continue;
        if (key == 0x93) {
            const Byte next_a = field<Byte>(0xb8f215) == 0 ? 1 : 0;
            field<Byte>(0xb8f215) = next_a;
            if (next_a == 0) reflap_release_slot(9);
            const Byte next_b = field<Byte>(0xb8f216) == 0 ? 1 : 0;
            field<Byte>(0xb8f216) = next_b;
            if (next_b == 0) reflap_release_slot(10);
        } else if (key == 0x94) {
            const Byte next_a = field<Byte>(0xb8f219) == 0 ? 1 : 0;
            field<Byte>(0xb8f219) = next_a;
            if (next_a == 0) reflap_release_slot(13);
            const Byte next_b = field<Byte>(0xb8f21a) == 0 ? 1 : 0;
            field<Byte>(0xb8f21a) = next_b;
            if (next_b == 0) reflap_release_slot(14);
        } else {
            auto& flag = *reinterpret_cast<volatile Byte*>(cell(0xb8f182) + key);
            const Byte next_flag = flag == 0 ? 1 : 0;
            flag = next_flag;
            if (next_flag == 0) reflap_release_slot(static_cast<std::uint32_t>(key - 0x8a));
        }
    }

    if (reflap_input_active(0x7f)) {
#if defined(NR2003_SERVER_FOREGROUND)
        stop_recording_00501640();
        request_foreground_action_005f74b0(save_work_reflap, nullptr, nullptr);
#else
        nr2003::network::stop_recording_00501b30();
        nr2003::core::request_foreground_action_005f79a0(save_work_reflap, nullptr, nullptr);
#endif
    }

    if (reflap_input_active(0x80)) {
        if (field<Byte>(0xb8fac5) != 0) {
            const float smooth = *reinterpret_cast<const volatile float*>(smoothing);
            blend_reflap_end(field<std::int32_t>(0xb8fb00), -smooth, 0);
        }
        splice_work_reflap();
    }

    if (reflap_input_active(0x7e)) {
#if defined(NR2003_SERVER_FOREGROUND)
        const auto mode = selected_double_mode_0055a1a0();
#else
        const auto mode = nr2003::network::selected_double_mode_0055a690();
#endif
        if (mode != 2) {
            field<Byte>(0xb8fac5) = 0;
        } else {
            const Byte next_stash = field<Byte>(0xb8fac5) == 0 ? 1 : 0;
            field<Byte>(0xb8fac5) = next_stash;
            if (next_stash != 0) {
                reinterpret_cast<volatile Word&>(surface_scale) = 0;
                publish_reflap_status(stash_on_message);
            } else {
                const float smooth = *reinterpret_cast<const volatile float*>(smoothing);
                const std::int32_t pos = field<std::int32_t>(0xb8fb00);
                reinterpret_cast<volatile Word&>(surface_scale) = field<Word>(0xb8fac8);
                blend_reflap_end(pos, -smooth, 0);
                publish_reflap_status(stash_off_message);
            }
        }
    }

    if (reflap_input_active(0x81)) {
        field<Byte>(0xb8fad0) = 1;
        publish_reflap_status(splice_start_message);
    }
    if (reflap_input_active(0x82)) {
        field<Byte>(0xb8fad1) = 1;
        publish_reflap_status(splice_end_message);
    }
    if (reflap_input_active(0x83)) {
        field<Byte>(0xb8fad2) = 1;
        publish_reflap_status(splice_clear_message);
    }
    if (reflap_input_active(0x95)) {
        field<Byte>(0xb8fad3) = 1;
        publish_reflap_status(position_marker_message);
    }

    if (reflap_input_active(0x84)) cycle_reflap_line(-1);
    if (reflap_input_active(0x85)) cycle_reflap_line(1);
    if (reflap_input_active(0x89)) {
        copy_ai_reflap(*reinterpret_cast<const volatile std::int32_t*>(selection));
    }

    if (reflap_input_active(0x86)) {
        auto& smooth = *reinterpret_cast<volatile float*>(smoothing);
        const float decreased = smooth - reflap_half;
        smooth = decreased;
        if (decreased < reflap_half) smooth = reflap_half;
        update_splice_endpoints();
    }

    if (reflap_input_active(0x87)) {
        auto& smooth = *reinterpret_cast<volatile float*>(smoothing);
        const float increased = smooth + reflap_half;
        smooth = increased;
        if (increased > reflap_smoothing_max) smooth = reflap_smoothing_max;
        update_splice_endpoints();
    }
}
} // namespace
