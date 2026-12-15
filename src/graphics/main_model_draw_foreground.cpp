#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "main_model_draw_dependencies.h"

#include "core/embedded_car_interface.h"
#include "core/series_flag.h"
#include "menus/startup_audio_bank_lifecycle.h"
#include "runtime/rts.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define BANK_IMAGE nr2003::server
#define BANK_QUERY_SYMBOL "?query_model_sound_banks_00412050@server@nr2003@@YA_NIPAX0HI@Z"
#define REQUEST_LOAD request_foreground_action_005f74b0
#define READ_BANK read_sound_bank_004e9de0
#define LOAD_SAMPLE load_sound_sample_004e9b60
#define RELEASE_SAMPLE release_sound_sample_004e9b40
#define BUILD_RESOURCES build_model_bank_resources_004ea630
#define BANK_DIRECTORY model_bank_directory_00720734
#else
#include "core/task_scheduler.h"
#include "menus/startup_audio.h"
#define BANK_IMAGE nr2003::graphics
#define BANK_QUERY_SYMBOL "?query_model_sound_banks_00412050@graphics@nr2003@@YA_NIPAX0HI@Z"
#define REQUEST_LOAD nr2003::core::request_foreground_action_005f79a0
#define READ_BANK nr2003::menus::read_sound_bank_004ea2d0
#define LOAD_SAMPLE nr2003::menus::load_sound_sample_004ea050
#define RELEASE_SAMPLE nr2003::menus::release_sound_sample_004ea030
#define BUILD_RESOURCES nr2003::menus::build_model_bank_resources_004eab20
#define BANK_DIRECTORY model_bank_directory_00721734
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
extern std::uint8_t foreground_class_slots_0072233c[];
}
#endif

namespace BANK_IMAGE {
#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void*, void*);
void __fastcall read_sound_bank_004e9de0(void*, void*, PapyFile*);
std::int32_t __fastcall load_sound_sample_004e9b60(menus::SoundSample*, void*);
void __fastcall release_sound_sample_004e9b40(menus::SoundSample*, void*);
std::uint32_t __cdecl car_context_004233a0();
std::int32_t* __cdecl car_classes_004279f0(std::int32_t*);
bool __cdecl allows_class_0056bc60(std::int32_t, std::int32_t);
extern std::int32_t camera_class_slots_0072133c[5];
extern std::uint32_t car_configuration_map_00724ab8[];
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using BankDescriptor = menus::sound_bank_startup::ModelBankDescriptor;
using menus::SoundSample;

#pragma pack(push, 1)
struct BankCountOutput { std::int32_t count; };
#pragma pack(pop)

struct BankLoadRequest {
    Word index;
    Byte selected;
};

struct BankLoadFrame {
    volatile menus::SoundFieldPtr<SoundSample*>* volatile next_sample;
    PapyFile* volatile file;
    char saved_directory[512];
};

NR_ASSERT_LAYOUT_32((sizeof(BankLoadRequest) == 8 && offsetof(BankLoadRequest, selected) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(BankLoadFrame) == 520 && offsetof(BankLoadFrame, file) == 4 &&
    offsetof(BankLoadFrame, saved_directory) == 8), "");
}

#if defined(NR2003_SERVER_FOREGROUND)
static constexpr auto default_bank = server_zero_state_00760000 + (0x007627f0 - 0x00760000);
// All 16 file-backed slots point to the same live pair at startup.
Byte* model_bank_descriptors_007206d8[16] = {
    default_bank, default_bank, default_bank, default_bank,
    default_bank, default_bank, default_bank, default_bank,
    default_bank, default_bank, default_bank, default_bank,
    default_bank, default_bank, default_bank, default_bank
};
char model_bank_directory_00720734[6] = "SOUND";
volatile Byte& model_bank_loading_enabled_00765948 = server_zero_state_00760000[0x5948];
#else
extern const char model_bank_directory_00721734[] = "SOUND";
#endif

namespace {
BankDescriptor* bank_descriptor(Word index, Byte selected) {
#if defined(NR2003_SERVER_FOREGROUND)
    auto* base = static_cast<Byte* volatile&>(model_bank_descriptors_007206d8[index]);
#else
    auto* base = reinterpret_cast<Byte* volatile*>(model_bank_descriptors_007216d8)[index];
#endif
    return reinterpret_cast<BankDescriptor*>(selected ? base : base + sizeof(BankDescriptor));
}

// Main and Server 00412240 drop the resources before closing sample buffers.
void release_bank(Word index, Byte selected) {
    auto& descriptor = *static_cast<volatile BankDescriptor*>(bank_descriptor(index, selected));
    for (auto& slot : descriptor.resources) {
        if (menus::SoundBankResource* resource = slot) {
            menus::sound_bank_startup::delete_sound_instance(resource);
            slot = nullptr;
        }
    }
    const auto count = descriptor.bank.sample_count;
    for (std::int32_t sample_index = 0; sample_index < count; ++sample_index) {
        SoundSample* const sample = descriptor.bank.ordered_samples[sample_index];
        RELEASE_SAMPLE(sample, nullptr);
        for (auto& pair : static_cast<volatile SoundSample*>(sample)->buffer_pairs) {
            for (auto& buffer : pair.buffers) {
                if (void* decoder = buffer.decoder) {
                    ::_memFree(decoder);
                    buffer.decoder = nullptr;
                }
                buffer.decoder_kind = 3;
            }
        }
    }
    descriptor.resource_count = 0;
}

void reset_bank_for_track(Word index, Byte selected) {
    auto* const descriptor = bank_descriptor(index, selected);
    static_cast<volatile BankDescriptor*>(descriptor)->load_failed = 0;
    const auto* const probe = reinterpret_cast<const volatile BankCountOutput*>(
        reinterpret_cast<std::uintptr_t>(descriptor) + offsetof(BankDescriptor, resources) + index * 4u);
    // The native loop reads the same indexed word up to four times.
    for (unsigned attempt = 0; attempt != 4; ++attempt) {
        if (probe->count != 0) {
            release_bank(index, selected);
            return;
        }
    }
}

std::int32_t car_slots(std::int32_t car_class) {
#if defined(NR2003_SERVER_FOREGROUND)
    return static_cast<volatile std::int32_t*>(camera_class_slots_0072133c)[car_class];
#else
    return reinterpret_cast<const volatile std::int32_t*>(core::foreground_class_slots_0072233c)[car_class];
#endif
}

const volatile Word* bank_configuration(Word context, std::int32_t car_class, std::int32_t car_index) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)car_index; // Server 00432CF0 reads the first and third key words.
    const auto index = context + static_cast<Word>(car_class) * 6u;
    return reinterpret_cast<const volatile Word*>(static_cast<const volatile Word*>(car_configuration_map_00724ab8)[index]);
#else
    const Word key[]{context, static_cast<Word>(car_index), static_cast<Word>(car_class)};
    return static_cast<const volatile Word*>(core::map_car_configuration_00432cf0(key));
#endif
}

Word __cdecl query_banks(volatile Word* homes, volatile BankLoadRequest* request) {
    auto* const result = reinterpret_cast<volatile Byte*>(homes + 4);
    const Byte selected = *result;
    const Word index = homes[0];
    auto* const descriptor = bank_descriptor(index, selected);
    auto& bank = static_cast<volatile BankDescriptor&>(*descriptor);
    const Byte ready = bank.load_failed == 0;
#if defined(NR2003_SERVER_FOREGROUND)
    const Byte enabled = model_bank_loading_enabled_00765948;
#else
    const Byte enabled = *static_cast<volatile Byte*>(model_bank_loading_enabled_007668d8);
#endif
    *result = ready;
    if (!enabled || !ready) return ready;

    // The callback can set a new count, but this query keeps the old count.
    const auto count = bank.resource_count;
    Byte success = ready;
    if (count == 0) {
        request->index = index;
        request->selected = selected;
        REQUEST_LOAD(load_model_sound_banks_004120f0,
            const_cast<BankLoadRequest*>(request), const_cast<Byte*>(result));
        bank.load_failed = *result == 0;
        success = *result;
    }
    if (success) {
        if (count > 0) {
            __movsd(reinterpret_cast<unsigned long*>(homes[1]),
                reinterpret_cast<const unsigned long*>(descriptor->resources), count);
        }
        reinterpret_cast<volatile BankCountOutput*>(homes[2])->count = count;
    }
    return success;
}
void preload_banks(Word bank, menus::SoundBankResource** resources, std::int32_t& count) {
    BankLoadRequest request;
    const auto out = nr::platform::ptr_to_u32(resources);
    const auto length = nr::platform::ptr_to_u32(&count);
    Word selected_homes[]{bank, out, length, 4, 1};
    query_banks(selected_homes, &request);
    Word other_homes[]{bank, out, length, 4, 0};
    query_banks(other_homes, &request);
}


void load_bank_file(volatile Word* homes, BankLoadFrame& frame, volatile Byte* result) {
    const auto* request = reinterpret_cast<const volatile BankLoadRequest*>(homes[0]);
    const Byte selected = request->selected;
    auto* const descriptor = bank_descriptor(request->index, selected);
    auto& bank = static_cast<volatile BankDescriptor&>(*descriptor);
    if (static_cast<int>(::libfileOpenRead(const_cast<PapyFile**>(&frame.file), bank.filename)) == 0) return;

    READ_BANK(&descriptor->bank, nullptr, frame.file);
    ::fileClose(frame.file);
    *result = 1;
    std::int32_t previous = -1;
    frame.next_sample = bank.bank.ordered_samples;
    for (;;) {
        const auto candidate = previous + 1;
        if (candidate >= bank.bank.sample_count) break;
        if (LOAD_SAMPLE(*frame.next_sample, nullptr) != 1) {
            // Rollback leaves the last successfully loaded sample in place.
            if (previous > 0) {
                auto* cursor = bank.bank.ordered_samples;
                do {
                    RELEASE_SAMPLE(*cursor++, nullptr);
                } while (--previous != 0);
                result = reinterpret_cast<volatile Byte*>(homes[1]);
            }
            *result = 0;
        }
        auto* const cursor = frame.next_sample;
        const Byte success = *result;
        frame.next_sample = cursor + 1;
        previous = candidate;
        if (!success) return;
    }
    if (*result) {
#ifndef _WIN32
        menus::SoundBankResource* built[4]{};
        const auto built_count = BUILD_RESOURCES(&descriptor->bank, built, 4);
        for (std::int32_t i = 0; i < built_count && i < 4; ++i)
            descriptor->resources[i] = built[i];
        bank.resource_count = built_count;
#else
        bank.resource_count = BUILD_RESOURCES(&descriptor->bank, descriptor->resources, 4);
#endif
    }
}

void __cdecl load_banks(volatile Word* homes, BankLoadFrame* frame) {
    auto* const result = reinterpret_cast<volatile Byte*>(homes[1]);
    *result = 0;
    if (static_cast<int>(::fileGetDir(frame->saved_directory)) == 0) return;
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
        static_cast<int>(::fileChDir(BANK_DIRECTORY)) != 0) {
        load_bank_file(homes, *frame, result);
    }
    ::fileChDir(frame->saved_directory);
}
}

Word __cdecl query_model_sound_banks_in_frame(volatile Word* homes, volatile Word* packet) {
    return query_banks(homes, reinterpret_cast<volatile BankLoadRequest*>(packet));
}

Byte __cdecl query_model_sound_banks_entry(Word, void*, void*, std::int32_t, Word) NR_MSVC_ALIAS(BANK_QUERY_SYMBOL);

// Main and Server 00412050 write the fifth argument's low byte.
__declspec(noinline) Byte __cdecl query_model_sound_banks_entry(Word, void*, void*, std::int32_t, Word) {
    auto* const homes = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    BankLoadRequest request;
    return static_cast<Byte>(query_banks(homes, &request));
}

// Main and Server 004120F0 keep the file and directory in one packet.
__declspec(noinline) void __cdecl load_model_sound_banks_004120f0(void*, void*) {
    auto* const homes = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    BankLoadFrame frame;
    load_banks(homes, &frame);
}

// 00412020 is the tail target for both foreground actions.
void __cdecl release_model_sound_banks_00412020(void*, void*) {
#if defined(NR2003_SERVER_FOREGROUND)
    auto& enabled = model_bank_loading_enabled_00765948;
#else
    auto& enabled = *static_cast<volatile Byte*>(model_bank_loading_enabled_007668d8);
#endif
    if (!enabled) return;
    for (Word index = 0; index != 16; ++index) {
        release_bank(index, 1);
        release_bank(index, 0);
    }
    enabled = 0;
}

// Both images 00411EB0. Clear stale banks before preloading the active classes.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl publish_track_views_00411eb0() {
    auto& enabled = model_bank_loading_enabled_00765948;
    constexpr auto allowed = allows_class_0056bc60;
    constexpr auto classes = car_classes_004279f0;
    constexpr auto context_id = car_context_004233a0;
#else
} // namespace nr2003::graphics
namespace nr2003::core {
void __cdecl publish_track_views_00411eb0() {
    using namespace nr2003::graphics;
    auto& enabled = *static_cast<volatile std::uint8_t*>(model_bank_loading_enabled_007668d8);
    constexpr auto allowed = allows_class_0056c150;
    constexpr auto classes = car_classes_004279f0;
    constexpr auto context_id = car_context_004233a0;
#endif
    if (enabled) return;
    for (std::uint32_t index = 0; index != 16; ++index) {
        reset_bank_for_track(index, 1);
        reset_bank_for_track(index, 0);
    }
    enabled = 1;

    const auto context = context_id();
    std::int32_t class_count = 0;
    const volatile auto* const listed_classes = classes(&class_count);
    auto& live_count = static_cast<volatile std::int32_t&>(class_count);
    menus::SoundBankResource* resources[4];
    std::int32_t count;
    for (std::int32_t i = 0; i < live_count; ++i) {
        const auto car_class = listed_classes[i];
        if (!allowed(car_class, -1)) continue;
        for (std::int32_t car = 0; car < car_slots(car_class); ++car) {
            if (const auto* configuration = bank_configuration(context, car_class, car)) {
                preload_banks(*configuration, resources, count);
            }
        }
    }
}
}
