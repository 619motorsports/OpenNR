#include "audio_tick.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"
#include "../network/socket_service.h"
#include "../core/task_scheduler.h"
#include "../core/game_main.h"
#include "audio_buffer_layout.h"
#include "../runtime/rts_timestamp_import.h"

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

extern unsigned char server_zero_state_00760000[0x84f000];
extern std::uint64_t cpu_rate_00f717c8;
extern std::uint8_t audio_spatial_selection_00747491[1];
extern menus::AudioChannelList audio_registration_lists_00a6b028[3];
extern menus::AudioReferenceRingNode* audio_completed_head_00a6aff0;
extern menus::AudioReferenceRingNode* audio_completed_tail_00a6aff4;

std::int32_t __cdecl task_get_rate_005f7760();
menus::AudioChannelNode** __fastcall pending_audio_list_begin_004ef9c0(
    menus::AudioChannelList*, void*, menus::AudioChannelNode**);
menus::AudioChannelNode** __fastcall registered_audio_list_begin_004ef9d0(
    menus::AudioChannelList*, void*, menus::AudioChannelNode**);
void __fastcall limit_audio_priority_list_004f3340(menus::AudioChannelList*, void*, std::int32_t);
void __fastcall insert_audio_priority_voice_004f33b0(menus::AudioChannelList*, void*, void* const*);
void __fastcall remove_audio_priority_voice_004f35c0(menus::AudioChannelList*, void*, void* const*);
void** __fastcall assign_audio_voice_reference_004efb10(void**, void*, void* const*);
void __fastcall release_audio_channel_reference_004efb50(void**);
void __fastcall apply_audio_voice_root_004f03b0(void*, void*, menus::AudioRoot* const*);
void __fastcall update_audio_voice_position_004f0490(void*, void*, const float*);

// 004EF9B0: the cursor starts at the list's previous link, not its next link.
menus::AudioChannelNode** __fastcall active_audio_list_begin_004ef9b0(
    menus::AudioChannelList* list, void*, menus::AudioChannelNode** output) {
    *output = static_cast<menus::AudioChannelNode*>(static_cast<volatile menus::AudioChannelList*>(list)->previous);
    return output;
}

} // namespace nr2003::server
#endif

namespace {

#pragma pack(push, 1)
template<class T> struct PackedAudioField { T value; };
#pragma pack(pop)

template<class T, std::size_t Offset>
volatile T& audio_field(void* object) {
    return reinterpret_cast<volatile PackedAudioField<T>*>(
        static_cast<std::uint8_t*>(object) + Offset)->value;
}

template<class Function>
Function audio_method(void* object, unsigned slot) {
    return reinterpret_cast<Function>(audio_field<void**, 0>(object)[slot]);
}

} // namespace

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

namespace {

const float voice_duration_sentinel_006f2a2c = -1.0F;

// 005F7AC0 jumps to 005F8E50, which loads the low word before the high word.
std::uint64_t __cdecl task_cpu_rate_005f7ac0() {
    const auto low = audio_field<std::uint32_t, 0>(&cpu_rate_00f717c8);
    const auto high = audio_field<std::uint32_t, 4>(&cpu_rate_00f717c8);
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

constexpr auto audio_tick_step_ready = server_zero_state_00760000 + (0x00a6b26c - 0x00760000);
constexpr auto audio_tick_step = server_zero_state_00760000 + (0x00a6b2a0 - 0x00760000);
constexpr auto audio_poll_buffers = server_zero_state_00760000 + (0x00a6b2a4 - 0x00760000);

} // namespace

// 004F0320: keep the x87 unordered tests, not just the ordered float relation.
std::uint32_t __fastcall audio_voice_time_active_004f0320(void* voice) {
    std::uint32_t active;
    __asm {
        mov edx, voice
        fld dword ptr [edx + 18h]
        fcomp dword ptr [voice_duration_sentinel_006f2a2c]
        fnstsw ax
        test ah, 44h
        jnp inactive
        fld dword ptr [edx + 1ch]
        fcomp dword ptr [edx + 18h]
        fnstsw ax
        test ah, 5
        jp inactive
        mov active, 1
        jmp finished
    inactive:
        mov active, 0
    finished:
    }
    return active;
}

// 004F0350: store elapsed time as a float but compare the unrounded x87 sum.
void __fastcall advance_audio_voice_time_004f0350(void* voice, void*, float step) {
    if (audio_field<std::uint8_t, 0x155>(voice)) return;
    using Completion = void (__cdecl*)(void*);
    Completion completion;
    __asm {
        mov edx, voice
        fld step
        fadd dword ptr [edx + 1ch]
        fst dword ptr [edx + 1ch]
        fld dword ptr [edx + 18h]
        fcomp dword ptr [voice_duration_sentinel_006f2a2c]
        fnstsw ax
        test ah, 44h
        jnp discard_elapsed
        mov ecx, dword ptr [edx + 0ch]
        test ecx, ecx
        jz discard_elapsed
        fcomp dword ptr [edx + 18h]
        fnstsw ax
        test ah, 1
        jnz skip_completion
        mov completion, ecx
        jmp finished
    discard_elapsed:
        fstp st(0)
    skip_completion:
        mov completion, 0
    finished:
    }
    if (completion) {
        completion(audio_field<void*, 0x10>(voice));
        audio_field<Completion, 0x0c>(voice) = nullptr;
    }
}

// 004F0590: the native caller tests only AL.
std::uint8_t __fastcall audio_voice_special_004f0590(void* voice) {
    auto* source = audio_field<void*, 8>(voice);
    if (!source) return 0;
    using Special = std::uint8_t (__fastcall*)(void*);
    return audio_method<Special>(source, 9)(source);
}

} // namespace nr2003::server
#endif

namespace nr2003::menus {

namespace {

using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr2003::network::task_rate_005f7c50;
using nr2003::core::task_cpu_rate_005f7fb0;
using nr2003::core::rdtsc_005cfcfc;

#if !defined(NR2003_SERVER_AUDIO)
const double audio_poll_limit_006ecfd0 = 10.0;

struct MainChannelTick {
    static constexpr auto channels = audio_channels_00a68880;
    static constexpr auto registrations = audio_registration_lists_00a6bfb8;
    static constexpr const volatile auto& channel_count = audio_channel_count_00a6c1f8;
    static constexpr const volatile auto& spatial = audio_spatial_selection_00748429[0];
    static constexpr const volatile auto& listener_mode = listener_mode_00748430;
    static constexpr const volatile auto& special_channel = audio_special_channel_0074842c;
    static constexpr auto step_ready = audio_tick_step_ready_00a6c1fc;
    static constexpr auto step = audio_tick_step_00a6c230;
    static constexpr auto poll = audio_poll_buffers_00a6c234;
    static constexpr auto& completed_head = static_cast<AudioReferenceRingNode* volatile&>(audio_completed_head_00a6bf80);
    static constexpr auto& completed_tail = static_cast<AudioReferenceRingNode* volatile&>(audio_completed_tail_00a6bf84);
    static constexpr const void* cycles_unit = track_constant_006e9808;
    static constexpr auto tick_unit = &track_one_006e97d8;
    static constexpr auto poll_limit = &audio_poll_limit_006ecfd0;
    static constexpr auto cpu_rate = task_cpu_rate_005f7fb0;
    static constexpr auto task_rate = task_rate_005f7c50;
    static constexpr auto timestamp = rdtsc_005cfcfc;
    static constexpr auto active_begin = active_audio_list_begin_004efea0;
    static constexpr auto pending_begin = pending_audio_list_begin_004efeb0;
    static constexpr auto registered_begin = registered_audio_list_begin_004efec0;
    static constexpr auto limit = limit_audio_priority_list_004f3830;
    static constexpr auto insert = insert_audio_priority_voice_004f38a0;
    static constexpr auto remove = remove_audio_priority_voice_004f3ab0;
    static constexpr auto time_active = audio_voice_time_active_004f0810;
    static constexpr auto advance = advance_audio_voice_time_004f0840;
    static constexpr auto position = update_audio_voice_position_004f0980;
    static constexpr auto apply_root = apply_audio_voice_root_004f08a0;
    static constexpr auto special = audio_voice_special_004f0a80;
    static constexpr auto assign = assign_audio_voice_reference_004f0000;
    static constexpr auto release = release_audio_channel_reference_004f0040;
};

#else
const double server_cycles_unit_006e8808 = 1.0;
const float server_tick_unit_006e87d8 = 1.0F;
const double server_poll_limit_006ebfd0 = 10.0;

struct ServerChannelTick {
    static constexpr auto channels = server::audio_channels_00a678f0;
    static constexpr auto registrations = server::audio_registration_lists_00a6b028;
    static constexpr const volatile auto& channel_count = server::audio_channel_count_00a6b268;
    static constexpr const volatile auto& spatial = server::audio_spatial_selection_00747491[0];
    static constexpr const volatile auto& listener_mode = server::listener_mode_00747498;
    static constexpr const volatile auto& special_channel = server::audio_special_channel_00747494;
    static constexpr auto step_ready = server::audio_tick_step_ready;
    static constexpr auto step = server::audio_tick_step;
    static constexpr auto poll = server::audio_poll_buffers;
    static constexpr auto& completed_head = static_cast<AudioReferenceRingNode* volatile&>(server::audio_completed_head_00a6aff0);
    static constexpr auto& completed_tail = static_cast<AudioReferenceRingNode* volatile&>(server::audio_completed_tail_00a6aff4);
    static constexpr const void* cycles_unit = &server_cycles_unit_006e8808;
    static constexpr auto tick_unit = &server_tick_unit_006e87d8;
    static constexpr auto poll_limit = &server_poll_limit_006ebfd0;
    static constexpr auto cpu_rate = server::task_cpu_rate_005f7ac0;
    static constexpr auto task_rate = server::task_get_rate_005f7760;
    static std::uint64_t timestamp() { return ::rdtsc(); } // 005CF80C is the rts.dll import thunk.
    static constexpr auto active_begin = server::active_audio_list_begin_004ef9b0;
    static constexpr auto pending_begin = server::pending_audio_list_begin_004ef9c0;
    static constexpr auto registered_begin = server::registered_audio_list_begin_004ef9d0;
    static constexpr auto limit = server::limit_audio_priority_list_004f3340;
    static constexpr auto insert = server::insert_audio_priority_voice_004f33b0;
    static constexpr auto remove = server::remove_audio_priority_voice_004f35c0;
    static constexpr auto time_active = server::audio_voice_time_active_004f0320;
    static constexpr auto advance = server::advance_audio_voice_time_004f0350;
    static constexpr auto position = server::update_audio_voice_position_004f0490;
    static constexpr auto apply_root = server::apply_audio_voice_root_004f03b0;
    static constexpr auto special = server::audio_voice_special_004f0590;
    static constexpr auto assign = server::assign_audio_voice_reference_004efb10;
    static constexpr auto release = server::release_audio_channel_reference_004efb50;
};
#endif

std::int32_t initialize_poll_clock(std::uint64_t cpu_rate, const volatile std::int32_t* channel_count,
                                  const void* unit, double* cycle_scale) {
    const auto magnitude = cpu_rate & UINT64_C(0x7fffffffffffffff);
    const auto sign_bit = cpu_rate & UINT64_C(0x8000000000000000);
    std::int32_t channel;
    __asm {
        fild magnitude
        fild sign_bit
        mov ecx, channel_count
        mov ecx, dword ptr [ecx]
        dec ecx
        mov channel, ecx
        fchs
        faddp st(1), st(0)
        mov eax, unit
        fdivr qword ptr [eax]
        mov eax, cycle_scale
        fstp qword ptr [eax]
    }
    return channel;
}

void initialize_tick_step(std::int32_t rate, const float* unit, void* step) {
    __asm {
        fild rate
        mov eax, unit
        fdivr dword ptr [eax]
        mov eax, step
        fstp dword ptr [eax]
    }
}

bool poll_budget_exceeded(std::uint32_t scaled_cycles, const double* cycle_scale,
                          double* elapsed, const double* limit) {
    // Native zero-extends the wrapped clock delta, stores a double, and compares before rounding.
    const std::int64_t cycles = scaled_cycles;
    std::uint16_t status;
    __asm {
        fild cycles
        mov ecx, cycle_scale
        fmul qword ptr [ecx]
        mov eax, elapsed
        fadd qword ptr [eax]
        fst qword ptr [eax]
        mov eax, limit
        fcomp qword ptr [eax]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100) == 0; // Stop only for an ordered value above the limit.
}

AudioChannelNode* list_end(AudioChannelList& list) {
    return reinterpret_cast<AudioChannelNode*>(&list);
}

AudioChannelNode* last_node(AudioChannelList& list) {
    return static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList&>(list).previous);
}

volatile auto& node_next(AudioChannelNode* node) {
    return audio_field<AudioChannelNode*, offsetof(AudioChannelNode, next)>(node);
}

volatile auto& node_previous(AudioChannelNode* node) {
    return audio_field<AudioChannelNode*, offsetof(AudioChannelNode, previous)>(node);
}

void* node_payload(AudioChannelNode* node) {
    return static_cast<volatile AudioChannelNode*>(node)->payload;
}

// Both pools use the same unlink sequence, including re-reading both links.
AudioChannelNode* unlink_node(AudioChannelNode* node) {
    auto* previous = node_previous(node);
    auto* next = node_next(node);
    node_previous(next) = previous;
    auto* preceding = node_previous(node);
    node_next(preceding) = node_next(node);
    node_previous(node) = nullptr;
    node_next(node) = nullptr;
    return previous;
}

enum BufferSlot : unsigned { attach_voice = 1, detach_voice, voice_slot, update_voice, mark_buffer, poll_buffer };
using BufferAction = void (__fastcall*)(void*);

void* buffer_voice(void* buffer) {
    using VoiceSlot = void* (__fastcall*)(void*);
    const auto slot = audio_method<VoiceSlot>(buffer, voice_slot)(buffer);
    return *static_cast<void* volatile*>(slot);
}

void release_counted(void* object) {
    if (object && --audio_field<std::uint32_t, 4>(object) == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        audio_method<Destroy>(object, 0)(object, nullptr, 1);
    }
}

std::int32_t last_channel(std::int32_t count) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
}

AudioChannelRecord& channel_at(AudioChannelRecord* records, std::int32_t index) {
    // The native routing check is signed and has no lower-bound check.
    return *reinterpret_cast<AudioChannelRecord*>(reinterpret_cast<std::uintptr_t>(records)
        + static_cast<std::uint32_t>(index) * sizeof(AudioChannelRecord));
}

std::int32_t voice_state(void* voice) { return audio_field<std::int32_t, 0x4c>(voice); }
std::int32_t voice_mode(void* voice) { return audio_field<std::int32_t, 4>(voice); }

template<class Image>
bool should_detach(void* voice) {
    bool check_time = voice_state(voice) == 0;
    if (!check_time) {
        if (voice_mode(voice) < 3 && !static_cast<std::uint8_t>(Image::time_active(voice))) return true;
        check_time = voice_state(voice) == 0;
    }
    if (check_time && !static_cast<std::uint8_t>(Image::time_active(voice))) return true;
    return voice_state(voice) == 3 && voice_mode(voice) < 3;
}

template<class Image>
void prepare_active_lists(std::int32_t channel) {
    for (; channel >= 0; --channel) {
        auto& record = channel_at(Image::channels, channel);
        auto& active = record.active;
        const auto limit = static_cast<std::int32_t>(static_cast<volatile AudioChannelList&>(active).count);
        Image::limit(&record.pending, nullptr, limit);
        AudioChannelNode* node;
        Image::active_begin(&active, nullptr, &node);
        for (; node != list_end(active); node = node_previous(node)) {
            auto* buffer = node_payload(node);
            if (!buffer) continue;
            static_cast<volatile AudioBuffer*>(buffer)->flag_1d = 0;
            auto* voice = buffer_voice(node_payload(node));
            if (!voice || !should_detach<Image>(voice)) continue;
            audio_field<std::uint8_t, 0x154>(voice) = 1;
            buffer = node_payload(node);
            audio_method<BufferAction>(buffer, detach_voice)(buffer);
            static_cast<volatile AudioBuffer*>(node_payload(node))->flag_1d = 1;
            buffer = node_payload(node);
            audio_method<BufferAction>(buffer, mark_buffer)(buffer);
        }
    }
}

template<class Image>
AudioChannelList& select_pending_list(AudioChannelNode* node) {
    const auto spatial = Image::spatial;
    auto* voice = node_payload(node);
    auto channel = audio_field<std::int32_t, 0x38>(voice);
    bool use_voice_channel = false;
    if (spatial && Image::listener_mode == 2) {
        auto* position = audio_field<void*, 0x14e>(voice);
        if (!position && !audio_field<std::uint8_t, 0x152>(voice)) position = audio_field<void*, 0x14>(voice);
        use_voice_channel = position != nullptr;
    }
    if (!use_voice_channel && static_cast<std::uint8_t>(Image::special(voice))) channel = Image::special_channel;
    if (channel < Image::channel_count) {
        auto& record = channel_at(Image::channels, channel);
        if (static_cast<std::int32_t>(static_cast<volatile AudioChannelList&>(record.active).count) > 0) {
            return record.pending;
        }
    }
    return Image::channels[0].pending;
}

template<class Image>
void update_registered_voices(std::int32_t group, AudioRoot* volatile& retained_root) {
    for (std::int32_t index = 0; index != 3; ++index) {
        auto& storage = Image::registrations[index];
        auto& list = static_cast<volatile AudioChannelList&>(storage);
        auto* end = list_end(storage);
        AudioChannelNode* node;
        Image::registered_begin(&storage, nullptr, &node);
        for (; node != end; node = node_previous(node)) {
            auto* voice = node_payload(node);
            if (!voice) continue;

            bool expired;
            if (index == 0 && voice_state(voice) == 3) {
                expired = audio_field<std::uint8_t, 0x154>(voice) != 0
                    || (voice_mode(voice) <= 1 && !static_cast<std::uint8_t>(Image::time_active(voice)));
            } else {
                expired = (index == 0 || voice_mode(voice) <= 1)
                    && !static_cast<std::uint8_t>(Image::time_active(voice));
            }
            if (expired) {
                if (index == 0) {
                    auto* head = static_cast<volatile AudioReferenceRingNode*>(Image::completed_head);
                    auto* tail = Image::completed_tail;
                    if (head->next != tail) {
                        Image::assign(const_cast<void**>(&head->payload), nullptr, &node->payload);
                        head = Image::completed_head;
                        Image::completed_head = head->next;
                    }
                }
                auto* previous = node;
                if (list.count) {
                    previous = unlink_node(node);
                    Image::release(&node->payload);
                    auto& free = static_cast<volatile AudioRegistrationNodePool*>(list.pool)->head;
                    node_next(node) = free;
                    free = node;
                    list.count = list.count - 1;
                }
                node = node_next(previous);
                continue;
            }

            const auto step = audio_field<float, 0>(Image::step);
            Image::advance(node_payload(node), nullptr, step);
            if (index != 0 && index != group) continue;

            const auto listener = static_cast<volatile AudioRoot*>(retained_root)->listener;
            Image::position(node_payload(node), nullptr, listener);
            Image::apply_root(node_payload(node), nullptr, const_cast<AudioRoot* const*>(&retained_root));
            auto& pending = select_pending_list<Image>(node);
            Image::insert(&pending, nullptr, &node->payload);
        }
    }
}

template<class Image>
void match_pending_voices() {
    for (auto channel = last_channel(Image::channel_count); channel >= 0; --channel) {
        auto& record = channel_at(Image::channels, channel);
        auto& active = record.active;
        for (auto* node = last_node(active); node != list_end(active); node = node_previous(node)) {
            auto* buffer = node_payload(node);
            if (!buffer) continue;
            auto* voice = buffer_voice(buffer);
            if (!voice) continue;

            auto& pending = record.pending;
            AudioChannelNode* match;
            Image::pending_begin(&pending, nullptr, &match);
            const auto* end = list_end(pending);
            while (match != end && node_payload(match) != voice) match = node_previous(match);
            if (match != end) {
                Image::remove(&pending, nullptr, &match->payload);
            } else {
                buffer = node_payload(node);
                audio_method<BufferAction>(buffer, detach_voice)(buffer);
            }
        }
    }
}

void mark_idle_buffers(AudioChannelRecord& record) {
    auto& active = record.active;
    auto* node = last_node(active);
    auto remaining = static_cast<volatile AudioChannelList&>(record.pending).count;
    for (; node != list_end(active) && remaining; node = node_previous(node)) {
        if (buffer_voice(node_payload(node))) continue;
        auto* buffer = node_payload(node);
        audio_method<BufferAction>(buffer, mark_buffer)(buffer);
        --remaining;
        static_cast<volatile AudioBuffer*>(node_payload(node))->flag_1d = 1;
    }
}

template<class Image>
void poll_active_buffers(AudioChannelList& active, const double* cycle_scale) {
    if (!*static_cast<const volatile std::uint8_t*>(Image::poll)) return;
    double elapsed = 0.0;
    for (auto* node = last_node(active); node != list_end(active); node = node_previous(node)) {
        const auto start = static_cast<std::uint32_t>(Image::timestamp());
        auto* buffer = node_payload(node);
        audio_method<BufferAction>(buffer, poll_buffer)(buffer);
        const auto end = static_cast<std::uint32_t>(Image::timestamp());
        if (poll_budget_exceeded((end - start) * 1000u, cycle_scale, &elapsed, Image::poll_limit)) break;
    }
}

template<class Image>
void fill_and_update_buffers(AudioChannelRecord& record, AudioRoot* volatile& retained_root) {
    auto& active = record.active;
    auto& pending = record.pending;
    auto& pending_fields = static_cast<volatile AudioChannelList&>(pending);
    for (auto* node = last_node(active); node != list_end(active); node = node_previous(node)) {
        auto* buffer = node_payload(node);
        if (!buffer) continue;
        if (!buffer_voice(buffer) && pending_fields.count) {
            auto* candidate = last_node(pending);
            if (candidate != list_end(pending)) {
                auto** slot = &candidate->payload;
                buffer = node_payload(node);
                using Attach = std::uint8_t (__fastcall*)(void*, void*, void**);
                audio_method<Attach>(buffer, attach_voice)(buffer, nullptr, slot);
                buffer = node_payload(node);
                audio_method<BufferAction>(buffer, mark_buffer)(buffer);
                Image::remove(&pending, nullptr, slot);

                // The input slot still holds the voice after native removal; re-read it, not the old candidate.
                auto* root = static_cast<volatile AudioRoot*>(retained_root);
                auto* voice = *static_cast<void* volatile*>(slot);
                Image::position(voice, nullptr, root->listener);
                Image::apply_root(voice, nullptr, const_cast<AudioRoot* const*>(&retained_root));
            }
        }
        if (auto* voice = buffer_voice(node_payload(node))) {
            auto& remark = audio_field<std::uint8_t, 0x156>(voice);
            if (remark) {
                buffer = node_payload(node);
                audio_method<BufferAction>(buffer, mark_buffer)(buffer);
                remark = 0;
            }
        }
        buffer = node_payload(node);
        audio_method<BufferAction>(buffer, update_voice)(buffer);
    }
}

void clear_pending_voices(AudioChannelList& pending) {
    auto& list = static_cast<volatile AudioChannelList&>(pending);
    auto* node = last_node(pending);
    while (node != list_end(pending) && list.count) {
        auto* previous = unlink_node(node);
        release_counted(node_payload(node));
        auto& queue = static_cast<volatile AudioChannelQueuePool*>(list.pool)->queue;
        node_next(queue.tail) = node;
        queue.tail = node;
        list.count = list.count - 1;
        node = previous;
    }
}

template<class Image>
void process_audio_channels(std::int32_t group, AudioRoot* volatile retained_root) {
    const auto rate = Image::cpu_rate();
    double cycle_scale;
    const auto first_channel = initialize_poll_clock(rate, &Image::channel_count, Image::cycles_unit, &cycle_scale);
    prepare_active_lists<Image>(first_channel);

    auto& ready = *static_cast<volatile std::uint8_t*>(Image::step_ready);
    const auto flags = ready;
    if (!(flags & 1)) {
        ready = flags | 1;
        initialize_tick_step(Image::task_rate(), Image::tick_unit, Image::step);
    }

    update_registered_voices<Image>(group, retained_root);
    match_pending_voices<Image>();
    for (auto channel = last_channel(Image::channel_count); channel >= 0; --channel) {
        auto& record = channel_at(Image::channels, channel);
        mark_idle_buffers(record);
        poll_active_buffers<Image>(record.active, &cycle_scale);
        fill_and_update_buffers<Image>(record, retained_root);
        clear_pending_voices(record.pending);
    }
    release_counted(retained_root);
}

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
// Main 004EED60..004EF3E7; Server 004EE870..004EEEF7 has the same control flow.
void __cdecl process_audio_channels_004eed60(std::int32_t group, AudioRoot* retained_root) {
    process_audio_channels<MainChannelTick>(group, retained_root);
}

#endif
}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

void __cdecl process_audio_channels_004ee870(std::int32_t group, menus::AudioRoot* retained_root) {
    menus::process_audio_channels<menus::ServerChannelTick>(group, retained_root);
}

} // namespace nr2003::server
#endif
