#include "server_context_lifecycle.h"
#include "context_protected_values.h"
#include "context_protocol_internal.h"
#include "core/game_main.h"
#include "core/x87_integer.h"
#include "runtime/rts.h"

namespace nr2003::server {

extern std::uint8_t socket_contexts_00f0c708[44][0x128D];
extern std::uint8_t connection_log_flag_00f44f49;
void __cdecl set_context_state_005c2f90(std::uint8_t*, std::uint32_t);
void __cdecl report_context_status_005c2c00(void*, std::int32_t, const char*);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());

namespace {

using network::context_load;
using network::context_store;
using network::allocate_protected_cell_004f6900;
using network::free_protected_cell_004f69a0;
using network::initialize_protected_pool_004f6a80;

constexpr auto context_count = sizeof socket_contexts_00f0c708 / sizeof socket_contexts_00f0c708[0];
constexpr auto context_stride = sizeof socket_contexts_00f0c708[0];
constexpr std::size_t plain_offset = 0x5A;
constexpr std::size_t check_offset = 0x5E;
constexpr std::size_t key_offset = 0x62;
constexpr std::size_t lock_offset = 0x66;

constexpr std::uint8_t* image_bytes(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

std::uint32_t* cell(const std::uint8_t* context, std::size_t offset) {
    return context_load<std::uint32_t*>(context, offset);
}

template<bool DirectStamp = false>
void ensure_protected_pool(std::uint8_t* context) {
    auto& ready = *static_cast<volatile std::uint8_t*>(protected_values::ready());
    if (ready != 0) return;
    // Server 004F6590 / 004F6410 / 004F64B0 are byte-identical to the shared pool routines.
    initialize_protected_pool_004f6a80(protected_values::pool(), nullptr, protected_values::storage(), 0x1800, 5);
    ready = 1;
    if constexpr (DirectStamp) {
        *protected_values::mask() = static_cast<std::uint32_t>(rdtsc_005cf80c());
    } else {
        refill_key_004f63d0(context + plain_offset, nullptr, protected_values::mask(), 4);
    }
}

template<std::size_t Offset>
void move_cell(std::uint8_t* context, std::uint32_t* previous) {
    // 004F62E0 supplies the direct timestamp mask path for the check cell.
    ensure_protected_pool<Offset == check_offset>(context);
    const auto saved = *previous;
    auto* pool = protected_values::pool();
    auto* replacement = allocate_protected_cell_004f6900(pool);
    free_protected_cell_004f69a0(pool, nullptr, previous);
    context_store(context, Offset, replacement);
    *replacement = saved;
}

template<bool Attaching>
void reset_receive_threshold(std::uint8_t* context) {
    auto* lock = context + lock_offset;
    lock_protected_005f53a0(lock);
    auto* encoded = cell(context, check_offset);
    auto& mask = *static_cast<volatile std::uint32_t*>(protected_values::mask());
    const auto previous_mask = mask;
    auto* plain = cell(context, plain_offset);
    if ((*encoded ^ previous_mask) != *plain) {
        std::uint32_t stamp;
        do {
            stamp = static_cast<std::uint32_t>(rdtsc_005cf80c());
            *protected_values::fault() = stamp;
        } while (stamp == 0);
    }
    if ((rdtsc_005cf80c() & 0x3F) == 0) {
        if constexpr (Attaching) {
            auto* key = cell(context, key_offset);
            *key = static_cast<std::uint32_t>(rdtsc_005cf80c());
        } else {
            const auto stamp = static_cast<std::uint32_t>(rdtsc_005cf80c());
            *cell(context, key_offset) = stamp;
        }
    }
    auto* key = cell(context, key_offset);
    if constexpr (Attaching) {
        const auto zero = *key;
        encoded = cell(context, check_offset);
        *plain = zero;
        *encoded = zero ^ mask;
    } else {
        const auto live_mask = mask;
        const auto zero = *key;
        *plain = zero;
        *cell(context, check_offset) = zero ^ live_mask;
    }
    if ((rdtsc_005cf80c() & 0x3FF) == 0) move_cell<key_offset>(context, key);
    if ((rdtsc_005cf80c() & 0x1FF) == 0) move_cell<plain_offset>(context, cell(context, plain_offset));
    if ((rdtsc_005cf80c() & 0x7FF) == 0) move_cell<check_offset>(context, cell(context, check_offset));
    unlock_protected_005f53b0(lock);
}

// Server 005C1B70: the protected cell pointers and their locks outlive each connection.
void initialize_context_storage() {
    auto* pool = protected_values::pool();
    for (auto& context : socket_contexts_00f0c708) {
        ensure_protected_pool(context);
        auto* key = allocate_protected_cell_004f6900(pool);
        context_store(context, key_offset, key);
        auto* plain = allocate_protected_cell_004f6900(pool);
        context_store(context, plain_offset, plain);
        auto* encoded = allocate_protected_cell_004f6900(pool);
        key = cell(context, key_offset);
        context_store(context, check_offset, encoded);
        *key = static_cast<std::uint32_t>(rdtsc_005cf80c());
        plain = cell(context, plain_offset);
        *plain = *cell(context, key_offset);
        network::xor_bytes_00425e80(context + plain_offset, nullptr, cell(context, check_offset),
                                   plain, protected_values::mask(), 4);
        InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(context + lock_offset));
        context_store(context, 0x86, 0u);
        context_store(context, 0x8A, 0u);
    }
}

// Server 005C1CC0: return key, plain and check cells in reverse row order.
void __cdecl destroy_context_storage() {
    auto* pool = protected_values::pool();
    for (auto index = context_count; index != 0;) {
        auto* context = socket_contexts_00f0c708[--index];
        free_protected_cell_004f69a0(pool, nullptr, cell(context, key_offset));
        free_protected_cell_004f69a0(pool, nullptr, cell(context, plain_offset));
        free_protected_cell_004f69a0(pool, nullptr, cell(context, check_offset));
        DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(context + lock_offset));
    }
}

std::int32_t timeout_ticks(float seconds) {
    const auto rate = task_get_rate_005f7760();
    const auto ticks = core::binding_truncate_integer(static_cast<long double>(rate) * seconds);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(ticks));
}

} // namespace

// The existing Server CRT table calls this before 005C2070 publishes communication callbacks.
void __cdecl cpp_initializer_005c1b60() {
    initialize_context_storage();
    register_exit_006c4a50(destroy_context_storage);
}

void __fastcall initialize_context_record_005c2120(std::uint8_t* context) {
    std::memset(context, 0, 0x3A);
    // Keep the send/receive counters at +3A and +3E until 005CDFE0 resets them.
    std::memset(context + 0x42, 0, plain_offset - 0x42);
    reset_receive_threshold<false>(context);
    // Do not clear the queue at +86; 005C2450 binds it after claiming the row.
    std::memset(context + 0xA2, 0, context_stride - 0xA2);
}

std::int32_t __cdecl acquire_alternative_context_005c2450(std::uint8_t** output) {
    for (std::size_t index = 1; index != context_count; ++index) {
        auto* context = socket_contexts_00f0c708[index];
        if (context[0] != 0) continue;
        initialize_context_record_005c2120(context);
        context[0] = 1;
        context_store(context, 9, static_cast<void*>(nullptr));
        set_context_state_005c2f90(context, 0);
        *output = context;
        reinterpret_cast<messageQueue*>(context + 0x86)->init(0x200, image_bytes(0x00F3F748) + index * 0x200);
        return 1;
    }
    *output = nullptr;
    return 0;
}

void __cdecl attach_alternative_context_005c24f0(std::uint8_t* context, float connect_seconds,
                                               float close_seconds, void* socket) {
    attach_context_socket_005c2560(context, connect_seconds, close_seconds, socket);
    if (static_cast<const volatile std::uint8_t&>(connection_log_flag_00f44f49) != 0)
        report_context_status_005c2c00(context, 0x401, nullptr);
}

void __cdecl close_race_context_005c2530(std::uint8_t* context) {
    // 005C27F0 sets this byte before 005C2530 reads the logging flag.
    static_cast<volatile std::uint8_t*>(context)[0x24] = 1;
    if (static_cast<const volatile std::uint8_t&>(connection_log_flag_00f44f49) != 0)
        report_context_status_005c2c00(context, 0x403, nullptr);
}

void __cdecl attach_context_socket_005c2560(std::uint8_t* context, float connect_seconds,
                                          float close_seconds, void* socket) {
    const auto index = context_index_005c2920(context);
    context_store(context, 9, socket);
    context_store(context, 0xD, timeout_ticks(connect_seconds));
    context_store(context, 0x11, timeout_ticks(close_seconds));
    context_store(context, 0x15, timeout_ticks(connect_seconds));
    context[0x21] = 0;
    context[0x24] = 0;
    context[0x25] = 0;
    context_store(context, 0x26, 0u);
    context_store(context, 0x56, 1u);
    context[0x23] = 0;
    reset_receive_threshold<true>(context);
    context_store(context, 0x1289, 0u);
    ::ringbufInit(context + 0xA2, 0x41, 0x10, image_bytes(0x00F01438) + index * 0x410);
    ::ringbufInit(context + 0x11F9, 0xC1, 0x10, image_bytes(0x00EE0128) + index * 0xC10);
    initialize_context_transfers_005c3bd0(context);
    set_context_state_005c2f90(context, 1);
}

std::int32_t __cdecl context_index_005c2920(const std::uint8_t* context) {
    const auto distance = reinterpret_cast<std::uintptr_t>(context) -
        reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[0]);
    return static_cast<std::int32_t>(distance) / static_cast<std::int32_t>(context_stride);
}

void __cdecl initialize_context_transfers_005c3bd0(std::uint8_t* context) {
    const auto index = context_index_005c2920(context);
    context[0x5DE] = 0;
    ::ringbufInit(context + 0xB6, 6, 0x24, image_bytes(0x00F44F60) + index * 0xD8);
    for (std::size_t slot = 0; slot != 5; ++slot) context_store(context, 0x1CA + slot * 0x104, 0u);
    context_store(context, 0x5E7, 0u);
    context[0x5EB] = 0;
    context[0x5EC] = 0;
    context_store(context, 0x11F1, 0u);
    context[0x11F6] = 0;
    context[0x11F7] = 0;
    context[0x11F8] = 0;
}

// Server 005C2AC0. Drop each queued incoming record.
void __cdecl clear_context_received_005c2ac0(std::uint8_t* context) {
    auto* const queue = context + 0x11f9;
    ::ringbufAdvanceTail(queue, ::ringbufUsed(queue));
}

// Server 005C33C0. Copy forward in native words, then copy the tail bytes.
bool __cdecl submit_context_transfer_005c33c0(std::uint8_t* context, std::uint8_t kind,
                                             std::uint32_t bytes, const void* source) {
    if (bytes > 0x100) return false;
    auto* const queue = context + 0xb6;
    auto* const record = static_cast<std::uint8_t*>(::ringbufHead(queue));
    if (!record) return false;

    context_store(record, 0x14, static_cast<void*>(nullptr));
    if (bytes != 0) {
        for (std::size_t offset = 0; offset != 5 * 0x104; offset += 0x104) {
            if (context_load<std::uint32_t>(context, 0x1ca + offset)) continue;
            context_store(context, 0x1ca + offset, 1u);
            context_store(record, 0x14, context + 0xca + offset);
            break;
        }
        auto* const payload = context_load<std::uint8_t*>(record, 0x14);
        if (!payload) return false;
        const auto* input = static_cast<const std::uint8_t*>(source);
        const auto end_words = bytes & ~3u;
        for (std::uint32_t offset = 0; offset != end_words; offset += 4)
            context_store(payload, offset, context_load<std::uint32_t>(input, offset));
        for (auto offset = end_words; offset != bytes; ++offset) payload[offset] = input[offset];
    }

    context_store(record, 0, bytes);
    for (std::size_t offset = 4; offset != 0x14; offset += 4) context_store(record, offset, 0u);
    context_store(record, 0x18, 0u);
    context_store(record, 0x1c, interrupt_count_005f77e0());
    record[0x20] = 0;
    record[0x21] = kind;
    const auto tag = static_cast<std::uint8_t>(context[0x5de] + 1);
    context[0x5de] = tag;
    record[0x22] = tag;
    const auto pending = context_load<std::int32_t>(context, 0x2a);
    record[0x23] = 1;
    if (pending <= 0) context_store(context, 0x2a, 1);
    ::ringbufAdvanceHead(queue, 1);
    return true;
}

} // namespace nr2003::server
