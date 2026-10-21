#include "track_model_group_profile.h"
#include "core/series_profiles.h"
#include "core/task_thread.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#pragma float_control(precise, off, push)

namespace nr::physics {
#pragma pack(push, 1)
struct ModelGroupWord { volatile std::uint32_t value; };
struct ModelGroupFloat { volatile float value; };
#pragma pack(pop)
static_assert(sizeof(ModelGroupWord) == 4 && alignof(ModelGroupWord) == 1);
static_assert(sizeof(ModelGroupFloat) == 4 && alignof(ModelGroupFloat) == 1);

void __cdecl clear_track_model_profile_text_00525bb0() {
    for (std::uint32_t offset = 0; offset != 0xcc0; offset += 4) {
        reinterpret_cast<ModelGroupWord*>(track_model_profile_text_00bd5828 + offset)->value = 0;
    }
}

std::uint32_t __cdecl initialize_track_model_group_00525bd0(std::uint8_t* group, const char* section) {
    group[0] = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x40)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x104)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x108)->value = 0;
    group[0x20] = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x116)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1da)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1de)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1ec)->value = 0;
    for (unsigned index = 0; index != 48; ++index) {
        reinterpret_cast<ModelGroupWord*>(group + 0x1f4 + index * 8)->value = 0;
        reinterpret_cast<ModelGroupWord*>(group + 0x1f0 + index * 8)->value = 0;
    }
    clear_track_model_profile_text_00525bb0();
    for (unsigned index = 0; index != 51; ++index) {
        const char* key;
        if (index < 3) {
            key = track_model_profile_keys_0074bae0[index];
        } else {
            auto* action_key = track_model_action_keys_00bd1cf8 + (index - 3) * 0x20;
            nr2003::core::format_006c4f81(action_key, track_model_action_format_0074bb24, index - 3);
            key = action_key;
        }
        const auto current_section = *static_cast<const char* const volatile*>(&section);
        auto* profile = track_model_profiles_00bd2388 + index * 0xa6;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->initialize_005cfcc6(
            0x65, current_section, key, nullptr, 2, 2);
        auto* text = track_model_profile_text_00bd5828 + index * 0x40;
        reinterpret_cast<ModelGroupWord*>(profile + 0x22)->value = reinterpret_cast<std::uintptr_t>(text);
        nr2003::core::copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x26), reinterpret_cast<char*>(text), 0x40);
        nr2003::core::copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x66), reinterpret_cast<char*>(profile + 0x26), 0x40);
    }
    nr2003::core::load_profile_005cfd26(0x65, track_model_profile_file_0074bb30);
    for (unsigned index = 0; index != 51; ++index) {
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_model_profiles_00bd2388 + index * 0xa6)->uninitialize_005cfcc0();
    }
    auto* current_group = *static_cast<std::uint8_t* const volatile*>(&group);
    auto* text = track_model_profile_text_00bd5828;
    if (*reinterpret_cast<volatile std::uint8_t*>(text) != 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(text);
        const auto suffix = track_model_left_suffix_0074bb3c;
        for (std::uint32_t remaining = 0xffffffffu; remaining != 0; --remaining) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor++);
            if (byte == 0) break;
        }
        --cursor;
        const auto last = track_model_left_suffix_0074bb40;
        reinterpret_cast<ModelGroupWord*>(cursor)->value = suffix;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 4u) = last;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
            *reinterpret_cast<volatile std::uint8_t*>(current_group++) = byte;
        } while (byte != 0);
    }
    current_group = *static_cast<std::uint8_t* const volatile*>(&group);
    auto* output = current_group + 0x20;
    text = track_model_profile_text_00bd5828 + 0x40;
    if (*reinterpret_cast<volatile std::uint8_t*>(text) != 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(text);
        const auto last = track_model_right_suffix_0074bb48;
        for (std::uint32_t remaining = 0xffffffffu; remaining != 0; --remaining) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor++);
            if (byte == 0) break;
        }
        --cursor;
        const auto suffix = track_model_right_suffix_0074bb44;
        reinterpret_cast<ModelGroupWord*>(cursor)->value = suffix;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 4u) = last;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
            *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
        } while (byte != 0);
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(current_group) != 0 ||
        *reinterpret_cast<volatile std::uint8_t*>(current_group + 0x20) != 0) {
        volatile float scale = 1.0f;
        nr2003::core::scan_006c4ac9(reinterpret_cast<char*>(track_model_profile_text_00bd5828 + 0x80),
            track_model_scale_format_0074bb4c, const_cast<float*>(&scale));
        for (unsigned index = 0; index != 48; ++index) {
            std::int32_t first, second;
            if (nr2003::core::scan_006c4ac9(reinterpret_cast<char*>(track_model_profile_text_00bd5828 + 0xc0 + index * 0x40),
                    track_model_pair_format_0074bb50, &first, &second) != 2) break;
            reinterpret_cast<ModelGroupFloat*>(current_group + 0x1f0 + index * 8)->value =
                static_cast<float>(static_cast<double>(first) * scale);
            reinterpret_cast<ModelGroupFloat*>(current_group + 0x1f4 + index * 8)->value =
                static_cast<float>(static_cast<double>(second) * scale);
            auto* count = reinterpret_cast<ModelGroupWord*>(current_group + 0x1ec);
            count->value = count->value + 1u;
        }
    }
    return 1;
}
}
#pragma float_control(pop)
#pragma optimize("", on)
#pragma runtime_checks("", restore)
