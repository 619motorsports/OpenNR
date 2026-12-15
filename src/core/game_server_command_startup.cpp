#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif
#include "core/crt_startup.h"
#include "core/game_server_command_list.h"
#include "core/task_clock_math.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/server_startup_data.h"
#include "network/server_context_lifecycle.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
void __cdecl pure_call_006c45d0();
std::int32_t __cdecl context_mode_005c2830(void *);
bool __cdecl is_socket_context_005c2800(const void *);
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
void __cdecl mark_race_model_updated_004f7a30(std::uint8_t *, std::uint32_t);
void __cdecl format_socket_status_00619150(char *, std::int32_t, std::int32_t,
                                           const char *);
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
std::int32_t __cdecl
compare_track_name_prefix_006d7ba0(const char *, const char *, std::uint32_t);
std::uint32_t __cdecl interrupt_count_005f77e0();
bool __cdecl next_enabled_model_004f5a80(void **);
std::int32_t __cdecl context_state_005c2850(const void *);
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
extern std::uint8_t dedicated_mode_veto_00c5e489;
extern std::uint8_t dedicated_mode_default_00c5c3ee;
extern std::uint8_t dedicated_mode_override_00c5e495;
struct StartupSession;
struct StartupFlagFields;
struct StartupTrackRules;
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
extern std::uint8_t startup_flag_rule_0086d308[];
StartupSession *__cdecl server_session_interface_005385d0();
StartupTrackRules *__cdecl track_session_rules_00415210();
StartupTrackRules *__cdecl race_interface_005385f0();
bool __cdecl publish_context_status_004f9980(std::uint8_t *, std::uint32_t,
                                             std::int32_t, const char *);
void set_flag_word(volatile std::uint32_t *, std::uint32_t, std::uint32_t);
#else
#include "core/crt_formatted_output.h"
#include "core/crt_scan.h"
#include "core/crt_strings.h"
#include "core/game_server.h"
#include "core/game_server_configuration.h"
#include "core/game_server_discovery_storage.h"
#include "core/game_server_phase_service.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_status_packets.h"
#include "core/game_server_track_geometry.h"
#include "core/game_server_transfer_dispatch.h"
#include "core/game_server_view_selection.h"
#include "core/short_model_reset.h"
#include "network/communication.h"
#include "network/record_controller_finish.h"
#include "network/session_contexts.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include "network/socket_startup.h"
#include "physics/model_wear.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
// Main profile row 2658 and the 0056E2A0 command gate share this byte.
unsigned char server_boss_commands_disabled_0074eea1 = 1;
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Result = std::int32_t;
using NoArgument = Result(__cdecl *)();
using WithArgument = Result(__cdecl *)(char *);
struct Command;
using Invoke = Result(__fastcall *)(Command *, void *, char *);
using Table = Invoke[1];

struct Command {
  const Table *table;
  Command *next;
  const char *name;
  union {
    NoArgument no_argument;
    WithArgument with_argument;
  };
};
NR_ASSERT_LAYOUT_32((sizeof(Command) == 16 && offsetof(Command, name) == 8 &&
              offsetof(Command, no_argument) == 12), "");

#pragma pack(push, 1)
template <class T> struct Cell {
  volatile T value;
};
#pragma pack(pop)
template <class T> volatile T &at(const void *base, std::size_t offset = 0) {
  return reinterpret_cast<Cell<T> *>(
             const_cast<Byte *>(static_cast<const Byte *>(base)) + offset)
      ->value;
}

template <class T> T get_cmd_ptr(const void *base, std::size_t offset = 0) {
#ifndef _WIN32
  return reinterpret_cast<T>(nr::platform::u32_to_ptr<void>(at<Word>(base, offset)));
#else
  return at<T>(base, offset);
#endif
}

template <class T> void set_cmd_ptr(const void *base, std::size_t offset, T value) {
#ifndef _WIN32
  at<Word>(base, offset) = nr::platform::ptr_to_u32(reinterpret_cast<const void *>(value));
#else
  at<T>(base, offset) = value;
#endif
}

template <class Return, class... Args>
Return invoke_method(void *receiver, unsigned slot, Args... args) {
  using Method = Return(__fastcall *)(void *, void *, Args...);
  auto *table = at<void *>(receiver);
  return at<Method>(table, slot * sizeof(Method))(receiver, nullptr, args...);
}

struct Reply {
  Word type;
  char text[80];
};
NR_ASSERT_LAYOUT_32((sizeof(Reply) == 84 && offsetof(Reply, text) == 4), "");
Word reply_size(const Reply &reply) {
  return static_cast<Word>(std::strlen(reply.text)) + 5;
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr Byte *home(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}
constexpr auto register_exit = register_exit_006c4a50;
constexpr auto context_mode = context_mode_005c2830;
constexpr auto context_index = context_index_005c2920;
constexpr auto next_context = next_state_context_005c28c0;
constexpr auto close_context = close_race_context_005c2530;
constexpr auto context_state = context_state_005c2850;
constexpr auto race_phase = race_phase_00544970;
constexpr auto race_mode = race_mode_005094c0;
constexpr auto session_interface = server_session_interface_005385d0;
constexpr auto format = format_006c4a91;
constexpr auto format_status = format_socket_status_00619150;
constexpr auto submit_transfer = submit_context_transfer_005c33c0;
constexpr auto name_format = "%s";
constexpr auto prefix_format = "%c %s";
constexpr auto black_flag = startup_flag_rule_0086d308;
constexpr auto phase_service = home(0x00e0af60);
constexpr auto publish_model_status = publish_context_status_004f9980;
constexpr auto compare = compare_strings_006c6040;
constexpr auto mark_updated = mark_race_model_updated_004f7a30;
constexpr auto valid_context = is_socket_context_005c2800;
constexpr auto ticks = interrupt_count_005f77e0;
constexpr auto model_cells = home(0x00be0217);
constexpr auto boss_records = home(0x00be0088);
constexpr auto shutdown_home = home(0x00c5e494);
constexpr auto chat_context = home(0x00e0af44);
char *limits() { return reinterpret_cast<char *>(home(0x00beae69)); }

bool limits_enabled() { // 0056DC10 / 0056DC40
  return !at<Byte>(&dedicated_mode_veto_00c5e489) &&
         (at<Byte>(home(0x00c5e488)) ||
          at<Byte>(&dedicated_mode_default_00c5c3ee) ||
          at<Byte>(&dedicated_mode_override_00c5e495)) &&
         at<Byte>(home(0x00c5e48a));
}
bool boss_commands_disabled() {
  return at<Byte>(server_launch_defaults_0074def0.flags, 1) != 0;
}
constexpr auto race_interface = race_interface_005385f0;
void *rules() { return model_reset_interface_00bdaa48; }
Result track_mode() {
  return at<Result>(track_session_rules_00415210(), 0x3f54);
}

// 005A5CB0 / 005A5D10 and 005A6650 / 005A6520. The registry and
// its pool live in the same address-backed storage as the other Server state.
constexpr auto registry = home(0x00e0ada8);
constexpr auto registry_guard = home(0x00e0adf4);
constexpr auto pool = home(0x00fa7de0);
constexpr auto pool_head = pool + 0xe00;
constexpr auto pool_guard = home(0x00fa7dd8);
void __cdecl finish_pool() {} // 005A66C0: RET; the entire node bank is static.

void reset_pool() {
  auto *node = get_cmd_ptr<Byte *>(pool_head, 4);
  while (node < pool_head) {
    set_cmd_ptr<Byte *>(node, 0, node + at<Word>(pool_head, 12));
    node += at<Word>(pool_head, 12);
  }
  set_cmd_ptr<Byte *>(node - at<Word>(pool_head, 12), 0, nullptr);
  set_cmd_ptr<Byte *>(pool_head, 0, get_cmd_ptr<Byte *>(pool_head, 4));
}

void initialize_pool(Byte guard) {
  at<Byte>(pool_guard) = guard | 1;
  set_cmd_ptr<Byte *>(pool_head, 4, pool);
  at<Word>(pool_head, 8) = 0xe00;
  at<Word>(pool_head, 12) = 28;
  reset_pool();
  register_exit(finish_pool);
}

void recycle_node(Byte *node) {
  set_cmd_ptr<Byte *>(node, 0, get_cmd_ptr<Byte *>(pool_head, 0));
  set_cmd_ptr<Byte *>(pool_head, 0, node);
}

void release_node(Byte *node) {
  if (auto *left = get_cmd_ptr<Byte *>(node, 8))
    release_node(left);
  auto *right = get_cmd_ptr<Byte *>(node, 12);
  set_cmd_ptr<Byte *>(node, 8, nullptr);
  if (right)
    release_node(right);
  set_cmd_ptr<Byte *>(node, 12, nullptr);
  auto guard = at<Byte>(pool_guard);
  if (!(guard & 1)) {
    // Recursive release publishes the pool start before setting the guard.
    set_cmd_ptr<Byte *>(pool_head, 4, pool);
    at<Byte>(pool_guard) = guard | 1;
    at<Word>(pool_head, 8) = 0xe00;
    at<Word>(pool_head, 12) = 28;
    reset_pool();
    register_exit(finish_pool);
    guard = at<Byte>(pool_guard);
    if (!(guard & 1))
      initialize_pool(guard);
  }
  recycle_node(node);
  at<Word>(registry) = at<Word>(registry) - 1;
}

void __cdecl finish_registry() {
  if (auto *root = get_cmd_ptr<Byte *>(registry, 12)) {
    if (auto *left = get_cmd_ptr<Byte *>(root, 8))
      release_node(left);
    auto *right = get_cmd_ptr<Byte *>(root, 12);
    set_cmd_ptr<Byte *>(root, 8, nullptr);
    if (right)
      release_node(right);
    set_cmd_ptr<Byte *>(root, 12, nullptr);
    // The first guard check is the lazy accessor at 005A6650.
    auto guard = at<Byte>(pool_guard);
    if (!(guard & 1))
      initialize_pool(guard);
    guard = at<Byte>(pool_guard);
    if (!(guard & 1))
      initialize_pool(guard);
    recycle_node(root);
  }
  set_cmd_ptr<Byte *>(registry, 12, nullptr);
  at<Word>(registry) = 0;
}

} // namespace

// 005A5CB0. Command registration and list traversal acquire this same tree.
__declspec(noinline) std::uint8_t *__cdecl server_command_registry_005a5cb0() {
  const auto guard = at<Byte>(registry_guard);
  if (!(guard & 1)) {
    at<Byte>(registry_guard) = guard | 1;
    at<Word>(registry) = 0;
    at<Word>(registry, 4) = 0;
    set_cmd_ptr<Byte *>(registry, 12, nullptr);
    at<Word>(registry, 16) = 0;
    set_cmd_ptr<Byte *>(registry, 8, registry + 4);
    at<Byte>(registry, 20) = 0;
    set_cmd_ptr<Command *>(registry, 21, nullptr);
    register_exit(finish_registry);
  }
  return registry;
}

namespace {

void attach(Command *command) {
  set_cmd_ptr<Command *>(command, 4,
      get_cmd_ptr<Command *>(server_command_registry_005a5cb0(), 21));
  set_cmd_ptr<Command *>(server_command_registry_005a5cb0(), 21, command);
  at<Byte>(server_command_registry_005a5cb0(), 20) = 1;
}

void detach(Command *command) {
  Command *previous = nullptr;
  auto *current = get_cmd_ptr<Command *>(server_command_registry_005a5cb0(), 21);
  while (current && current != command) {
    previous = current;
    current = get_cmd_ptr<Command *>(current, 4);
  }
  if (!current)
    return;
  auto *next = get_cmd_ptr<Command *>(command, 4);
  if (previous)
    set_cmd_ptr<Command *>(previous, 4, next);
  else
    set_cmd_ptr<Command *>(server_command_registry_005a5cb0(), 21, next);
  at<Byte>(server_command_registry_005a5cb0(), 20) = 1;
}

void submit_reply(Byte *context, Reply &reply) {
  submit_transfer(context, 0x41, reply_size(reply), &reply);
}
constexpr auto report_text = report_server_command_text_005a6180;
void report_error(Word error) { // 005A61D0
  Reply reply;
  format_status(reply.text, 80, error, nullptr);
  reply.type = 1;
  const auto size = reply_size(reply);
  submit_transfer(at<Byte *>(chat_context), 0x41, size, &reply);
}

// 004FD670.
Result __fastcall invoke_no_argument(Command *command, void *, char *) {
  using Callback = Result(__cdecl *)();
  return get_cmd_ptr<Callback>(command, 0x0c)();
}
const Table no_argument_table{
    reinterpret_cast<Invoke>(invoke_no_argument)}; // 006F2E80
const Table base_table{
    reinterpret_cast<Invoke>(pure_call_006c45d0)}; // 006F2E84

#else
constexpr Byte *home(Word address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}
constexpr auto register_exit = register_exit_006c4f40;
constexpr auto context_mode = network::context_mode_005c2d20;
constexpr auto context_index = network::context_index_005c2e10;
constexpr auto next_context = network::next_state_context_005c2db0;
constexpr auto close_context = network::close_alternative_context_005c2a20;
constexpr auto context_state = network::context_state_005c2d40;
constexpr auto race_phase = game_server_phase_00544e60;
constexpr auto race_mode = nr::physics::race_mode_005099b0;
constexpr auto session_interface = server_session_interface_00538ac0;
constexpr auto race_interface = nr::physics::race_interface_00538ae0;
constexpr auto format = format_006c4f81;
constexpr auto format_status = network::format_network_message_00619640;
constexpr auto submit_transfer = network::submit_context_transfer_005c38b0;
constexpr auto name_format = game_server_name_format_00722324;
constexpr auto prefix_format = game_server_prefix_format_0072231c;
constexpr auto black_flag = home(0x0086e298);
constexpr auto publish_model_status = report_server_model_004f9e70;
bool limits_enabled() {
  return (server_configuration_limits_enabled_0056e130() & 0xff) != 0;
}
bool boss_commands_disabled() {
  return at<Byte>(&server_boss_commands_disabled_0074eea1) != 0;
}
void *rules() { return at<void *>(model_reset_interface_00bdb9d8); }
Result track_mode() { return track_session_rules_00415210()->mode_00417fc0(); }
constexpr auto compare = compare_strings_006c6530;
constexpr auto mark_updated = mark_server_model_updated_004f7f20;
constexpr auto valid_context = network::valid_context_005c2cf0;
constexpr auto ticks = network::interrupt_count_005f7cd0;
constexpr auto model_cells = game_server_records_00be11a7;
constexpr auto shutdown_home = home(0x00c5f424);
constexpr auto chat_context = server_chat_context_00e0bed4;
char *limits() { return reinterpret_cast<char *>(race_result_limits_00bebdf9); }
constexpr auto report_text = report_server_command_text_005a6670;
constexpr auto report_error = report_server_chat_error_005a66c0;
void attach(Command *command) { attach_server_command_005a65e0(command); }
void detach(Command *command) { detach_server_command_005a6610(command); }
void submit_reply(Byte *context, Reply &reply) {
  submit_transfer(context, 0x41, reply_size(reply), &reply);
}
#endif

// Both wrappers latch the name pointer once but rescan its bytes after the
// length gate. Only the callback slot is fetched after the conversion.
std::size_t command_argument_offset(const volatile char *name) {
  const auto *end = name;
  while (*end)
    ++end;
  return static_cast<std::size_t>(end - name) + 1;
}

Result __fastcall invoke_argument(Command *command, void *, char *text) {
  char argument[256];
  const auto *name = get_cmd_ptr<const char *>(command, 8);
  const auto first = command_argument_offset(name);
  if (std::strlen(text) <= first)
    return 0;
  const auto *input = text + command_argument_offset(name);
#if defined(NR2003_SERVER_FOREGROUND)
  // 004FD6A0 uses 006C45D9 with the widthless %[^\n] at 00747878.
  // A match requires at least one byte; spaces and CR are ordinary bytes.
  if (!*input || *input == '\n')
    return 0;
  auto *out = argument;
  do {
    *out++ = *input++;
  } while (*input && *input != '\n');
  *out = 0;
#else
  if (scan_006c4ac9(input, "%[^\n]", argument) != 1)
    return 0;
#endif
  return get_cmd_ptr<WithArgument>(command, 12)(argument);
}
const Table argument_table{invoke_argument};

Byte *sender() { return at<Byte *>(chat_context); }
Byte *model_for(Byte *context) {
  return at<Byte *>(model_cells,
                    static_cast<Word>(context_index(context)) * 1004u);
}

template <Byte Role> bool permit(Byte *context) {
  if (context_mode(context) == 1 ||
      (at<Byte>(model_for(context), 0x1234) & Role))
    return true;
  report_error(Role == 1 ? 0x884 : 0x885);
  return false;
}

// 004F8F60 / 004F8A70: keep the delimiter in each optional field. A later
// occurrence of the same delimiter replaces its previous field.
void split_credentials(char *server_password, char *boss_password,
                       char *boss_user, const char *text) {
  if (server_password)
    *server_password = 0;
  const auto *begin = text;
  while (*text && *text != '/' && *text != '=')
    ++text;
  if (server_password) {
    const auto size = text - begin;
    std::memcpy(server_password, begin, size);
    server_password[size] = 0;
  }
  if (boss_user)
    *boss_user = 0;
  if (boss_password)
    *boss_password = 0;
  while (*text) {
    const char marker = *text;
    begin = text++;
    while (*text && *text != (marker == '/' ? '=' : '/'))
      ++text;
    auto *output = marker == '/' ? boss_password : boss_user;
    if (output) {
      const auto size = text - begin;
      std::memcpy(output, begin, size);
      output[size] = 0;
    }
  }
}

// 004F9010 / 004F8B20. The capacity includes the terminator. Failure
// leaves any earlier fields already appended, including in clear commands.
bool join_credentials(char *text, const char *password,
                      const char *boss_password, const char *boss_user) {
  constexpr std::size_t capacity = 32;
  std::size_t used = 0;
  *text = 0;
  const auto append = [&](const char *source, char delimiter) {
    if (!source || !*source)
      return true;
    const auto size = std::strlen(source);
    const bool insert = delimiter && *source != delimiter;
    if (used + size + insert >= capacity)
      return false;
    if (insert)
      text[used++] = delimiter;
    std::memcpy(text + used, source, size + 1);
    used += size;
    return true;
  };
  return append(password, 0) && append(boss_password, '/') &&
         append(boss_user, '=');
}

Result __cdecl show_password() {
  if (!permit<1>(sender()))
    return 0;
  const auto *text = limits();
  if (*text)
    report_text(text);
  return 1;
}

template <unsigned Field> Result __cdecl clear_password() {
  if (!permit<Field == 0 ? 1 : 2>(sender()))
    return 0;
  auto *text = limits();
  char first[32], second[32];
  char *password = Field == 0 ? nullptr : first;
  char *boss_password = Field == 1 ? nullptr : Field == 0 ? first : second;
  char *boss_user = Field == 2 ? nullptr : second;
  split_credentials(password, boss_password, boss_user, text);
  join_credentials(text, password, boss_password, boss_user);
  report_text(text);
  return 1;
}

template <unsigned Field> Result __cdecl set_password(char *argument) {
  if (!permit<Field == 0 ? 1 : 2>(sender()))
    return 0;
  auto *text = limits();
  char first[32], second[32], replacement[256], result[32];
  char *password = Field == 0 ? replacement : first;
  char *boss_password = Field == 1 ? replacement : Field == 0 ? first : second;
  char *boss_user = Field == 2 ? replacement : second;
  split_credentials(Field == 0 ? nullptr : password,
                    Field == 1 ? nullptr : boss_password,
                    Field == 2 ? nullptr : boss_user, text);
  if constexpr (Field != 0) {
    if (!std::strchr(argument, '/') && !std::strchr(argument, '=')) {
      nr2003::core::copy_n_006c4b00(replacement, argument, 31);
      replacement[31] = 0;
    } else {
      split_credentials(nullptr, Field == 1 ? replacement : nullptr,
                        Field == 2 ? replacement : nullptr, argument);
    }
  } else {
    split_credentials(replacement, nullptr, nullptr, argument);
  }
  if (!join_credentials(result, password, boss_password, boss_user)) {
    report_error(0x87a);
    return 0;
  }
  nr2003::core::copy_n_006c4b00(text, result, 31);
  text[31] = 0;
  report_text(text);
  return 1;
}

Result __cdecl set_admin_password(char *argument) {
  if (!permit<2>(sender()))
    return 0;
  auto *text = limits() + 32;
  nr2003::core::copy_n_006c4b00(text, argument, 32);
  text[31] = 0;
  report_text(text);
  return 1;
}

Result __cdecl clear_admin_password() {
  if (!permit<2>(sender()))
    return 0;
  std::memset(limits() + 32, 0, 32);
  return 1;
}

Result __cdecl show_admin_password() {
  if (!permit<2>(sender()))
    return 0;
  const auto *text = limits() + 32;
  if (*text)
    report_text(text);
  return 1;
}

Result __cdecl become_boss(char *argument) {
  auto *model = model_for(sender());
  if (at<Byte>(model, 0x1234) & 1)
    return 0;
  auto *credentials = limits();
  char required[32];
  split_credentials(nullptr, required, nullptr, credentials);
  if (*argument == '/')
    ++argument;
  if (required[0] == '/' &&
      (!required[1] || compare(argument, required + 1) == 0 ||
       (credentials[32] && compare(argument, credentials + 32) == 0))) {
    const auto flags = at<Byte>(model, 0x1234);
    const auto identity = at<Word>(model, 0x5b2);
    at<Byte>(model, 0x1234) = flags | 1;
    mark_updated(nullptr, identity);
    return 1;
  }
  report_error(0x7e0);
  return 0;
}

Result __cdecl become_admin(char *argument) {
  auto *model = model_for(sender());
  if (at<Byte>(model, 0x1234) & 2)
    return 0;
  const auto *required = limits() + 32;
  if (*required && compare(argument, required) == 0) {
    at<Byte>(model, 0x1234) = at<Byte>(model, 0x1234) | 3;
    mark_updated(nullptr, at<Word>(model, 0x5b2));
    return 1;
  }
  report_error(0x7e0);
  return 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
bool horizontal_space(char byte) { return byte == ' ' || byte == '\t'; }
void skip_horizontal_space(char *&text) {
  while (horizontal_space(*text))
    ++text;
}

// Server 004FABB0. Numeric targets preserve the width-dependent ID, and
// duplicate eligible model matches are an error even if one was already found.
bool find_target(Byte *&target, char *&remainder, Word &error, char *text,
                 bool require_owner) {
  char first[16]{at<char>(home(0x00b6d9c4))};
  char last[20]{at<char>(home(0x00b6d9c5))};
  target = nullptr;
  remainder = nullptr;
  error = 0x3ee;
  skip_horizontal_space(text);
  Word number = 0xffffffffu;
  const char *full = nullptr;
  if (*text == '#') {
    ++text;
    skip_horizontal_space(text);
    Word digits = 0, value = 0;
    while (digits < 7 && *text >= '0' && *text <= '9') {
      value = 10 * value + (*text++ - '0');
      ++digits;
    }
    if (digits && digits <= 3) {
      if (digits == 1 || (digits == 2 && value > 9) ||
          (digits == 3 && value > 99))
        digits = 0;
      number = value + 1000 * digits;
    }
  } else {
    full = text;
    unsigned size = 0;
    while (*text && *text != '.' && !horizontal_space(*text) && size < 15)
      first[size++] = *text++;
    first[size] = 0;
    if (*text == '.') {
      ++text;
      size = 0;
      while (*text && !horizontal_space(*text) && size < 19)
        last[size++] = *text++;
      last[size] = 0;
    } else {
      core::copy_n_006c4b00(last, first, 20);
      last[19] = 0;
      first[0] = 0;
    }
  }

  Byte *match = nullptr;
  auto *next = text;
  for (void *cursor = nullptr; next_enabled_model_004f5a80(&cursor);) {
    auto *model = static_cast<Byte *>(cursor);
    auto *end = next;
    if ((number == 0xffffffffu || at<Word>(model, 0x1222) != number) &&
        (!last[0] ||
         compare_track_name_prefix_006d7ba0(
             first, reinterpret_cast<const char *>(model + 0x1186),
             std::strlen(first)) ||
         compare_track_name_prefix_006d7ba0(
             last, reinterpret_cast<const char *>(model + 0x1196),
             std::strlen(last)))) {
      const auto *name = reinterpret_cast<const char *>(model + 0x11aa);
      if (!at<char>(name) || !full ||
          compare_track_name_prefix_006d7ba0(full, name, std::strlen(name)))
        continue;
      end = const_cast<char *>(full + std::strlen(name));
    }
    if (match) {
      error = 0x82b;
      return false;
    }
    match = model;
    next = end;
  }
  if (!match || (require_owner && !at<Byte *>(match, 0x138f))) {
    error = 0x82e;
    return false;
  }
  target = match;
  skip_horizontal_space(next);
  remainder = next;
  return true;
}
#else
bool find_target(Byte *&target, char *&remainder, Word &error, char *text,
                 bool require_owner) {
  return find_server_chat_target_004fb0a0(&target, &remainder, &error, text,
                                          require_owner) != 0;
}
#endif

// 004FC3C0 / 004FBED0. Only a socket caller can mutate a non-host owner.
template <bool Set> Result __cdecl change_boss(char *argument) {
  auto *context = sender();
  if (!permit<1>(context))
    return 0;
  Byte *target;
  char *remainder;
  Word error;
  if (!find_target(target, remainder, error, argument, true)) {
    report_error(error);
    return 0;
  }
  if (!valid_context(context) ||
      context_mode(at<Byte *>(target, 0x138f)) == 1) {
    report_error(0x887);
    return 0;
  }
  const auto flags = at<Byte>(target, 0x1234);
  if ((flags & 1) != Set) {
    at<Byte>(target, 0x1234) = (flags & ~1u) | Set;
    if constexpr (Set) {
      const auto offset =
          static_cast<Word>(context_index(at<Byte *>(target, 0x138f))) * 1004u;
#if defined(NR2003_SERVER_FOREGROUND)
      const auto *record = boss_records + offset;
#else
      const auto *record = model_cells + offset - 0x18f;
#endif
      at<Byte>(record, 0x196) = 1;
      at<Word>(record, 0x197) = ticks();
    }
    mark_updated(nullptr, at<Word>(target, 0x5b2));
  }
  return 1;
}

// 004FC9F0 / 004FC500. The two role reads precede even the local-host test.
bool permit_race_command(Byte *context, Word &error) {
  const auto boss = at<Byte>(model_for(context), 0x1234) & 1;
  const auto admin = at<Byte>(model_for(context), 0x1234) & 2;
  if (context_mode(context) == 1 || admin ||
      (boss && (!limits_enabled() || !boss_commands_disabled()))) {
    error = 0;
    return true;
  }
  error = 0x885;
  return false;
}

Result command_error(Word error) {
  report_error(error);
  return 0;
}

void format_model_name(char *name, Byte *model) {
  const auto *alias = reinterpret_cast<const char *>(model + 0x11aa);
  const auto *surname = reinterpret_cast<const char *>(model + 0x1196);
  if (at<char>(alias)) {
    format(name, name_format, alias);
  } else if (const auto first = at<signed char>(model, 0x1186)) {
    format(name, prefix_format, static_cast<int>(first), surname);
  } else {
    format(name, name_format, surname);
  }
}

void format_notice(Reply &reply, Byte *issuer, Result status) {
  reply.type = 1;
  char name[256];
  format_model_name(name, model_for(issuer));
  char detail[32];
  nr2003::core::copy_n_006c4b00(detail, name, 31);
  detail[31] = 0;
  format_status(reply.text, 80, status, detail);
}

// 004FC850 / 004FC360 reloads the race interface after its test callback.
Result __cdecl yellow() {
  auto *issuer = sender();
  Word error = 0;
  if (!permit_race_command(issuer, error) ||
      !invoke_method<Byte>(race_interface(), 11, &error))
    return command_error(error);
  invoke_method<void>(race_interface(), 12);
  Reply reply;
  format_notice(reply, issuer, 0x892);
  Byte *context = nullptr;
  while (next_context(&context)) {
    if (context != issuer && context_state(context) == 2)
      submit_reply(context, reply);
  }
  return 1;
}

// 00534ED0 / 005349E0 latches one interface for each iterator call.
// Each rule-accessor call instead reacquires the current interface.
void *rule_at(const void *owner, Result index) {
  return at<void *>(at<void *>(owner, 4), static_cast<Word>(index) * 4);
}
bool next_rule(Result &index) {
  const auto *owner = rules();
  while (++index < at<Result>(owner, 8)) {
    if (at<Byte>(rule_at(owner, index), 0xc4))
      break;
  }
  return index < at<Result>(owner, 8);
}
bool black_allowed(Word lane, Word &error, bool clear) {
  error = 0x8bb;
  if (race_phase() != 2 || !at<Byte>(black_flag, 0xc4))
    return false;
  for (Result index = -1; next_rule(index);) {
    if (invoke_method<Byte>(rule_at(rules(), index), 12, lane)) {
      error = clear ? 0 : 0x8bc;
      return clear;
    }
  }
  error = clear ? 0x8bd : 0;
  return !clear;
}
void set_black(Word lane) {
  auto &word = at<Word>(black_flag, lane * 4 + 4);
#if defined(NR2003_SERVER_FOREGROUND)
  set_flag_word(&word, 3, 1);
#else
  const auto with_kind = (word & ~0xfu) | 3u;
  word = with_kind;
  word = (with_kind & 0xffff000fu) | 0x10u;
#endif
}
void clear_black(Word lane) {
  for (Result index = -1; next_rule(index);) {
    if (!invoke_method<Byte>(rule_at(rules(), index), 12, lane))
      continue;
    invoke_method<void>(rule_at(rules(), index), 14, lane);
    invoke_method<void>(rule_at(rules(), index), 1, lane);
    invoke_method<void>(rule_at(rules(), index), 5, lane);
  }
}

template <Result Notice> Result __cdecl alter_penalty(char *argument) {
  auto *issuer = sender();
  Word error = 0;
  Byte *target;
  char *remainder;
  if (!permit_race_command(issuer, error) ||
      !find_target(target, remainder, error, argument, true))
    return command_error(error);
  if constexpr (Notice == 0x8be || Notice == 0x8bf) {
    if (!black_allowed(at<Word>(target, 0x5b2), error, Notice == 0x8bf))
      return command_error(error);
    if constexpr (Notice == 0x8be)
      set_black(at<Word>(target, 0x5b2));
    else
      clear_black(at<Word>(target, 0x5b2));
  } else {
    if (race_phase() != 2 || race_mode() != 7)
      return command_error(0x8c5);
    if (track_mode() != 7)
      return command_error(0x8c6);
    const auto lane = at<Word>(target, 0x5b2);
    auto &laps = at<Word>(session_interface(), 0x3c8 + 4 * lane);
    laps = Notice == 0x8c7 ? laps + 1 : laps - 1;
  }
  Reply reply;
  format_notice(reply, issuer, Notice);
  submit_reply(at<Byte *>(target, 0x138f), reply);
  return 1;
}

// Eject reaches the non-ban branch of 004FB400 / 004FAF10. The target
// owner is checked again and is reacquired after the status notification.
Result __cdecl eject(char *argument) {
  auto *issuer = sender();
  const auto admin = at<Byte>(model_for(issuer), 0x1234) & 2;
  const auto boss = at<Byte>(model_for(issuer), 0x1234) & 1;
  Word error = 0;
  Byte *target;
  char *remainder;
  if (!permit_race_command(issuer, error) ||
      !find_target(target, remainder, error, argument, true))
    return command_error(error);
  if (context_mode(at<Byte *>(target, 0x138f)) == 1)
    return command_error(0x82c);
  if (!admin && boss <= (at<Byte>(target, 0x1234) & 1))
    return command_error(0x885);
  if (at<Byte>(target, 0x1234) & 2)
    return command_error(0x82d);
  if (context_mode(at<Byte *>(target, 0x138f)) == 1)
    return command_error(0x82c);

  char detail[68];
  detail[0] = 0;
  if (auto *model = model_for(sender())) {
    char name[256];
    format_model_name(name, model);
    nr2003::core::copy_n_006c4b00(detail, name, 67);
    detail[67] = 0;
  }
  publish_model_status(at<Byte *>(target, 0x138f), 2, 0x7e1, detail);
  auto *owner = at<Byte *>(target, 0x138f);
  at<Byte>(target, 0x1183) = 1;
#if defined(NR2003_SERVER_FOREGROUND)
  // 00544730 writes four bytes just before the model pointer.
  at<Word>(model_cells - 4, static_cast<Word>(context_index(owner)) * 1004u) =
      1;
  // 0054AFA0 calls 00547AB0 with event 0x20, the fixed-event branch.
  auto *packet = invoke_method<void *>(target, 2);
  auto &flags = at<Word>(packet, 0xc);
  flags = (flags & ~0xfc00u) | 0x8000u;
#else
  set_game_server_record_state_00544c20(owner, 1);
  network::adjust_record_controller_packet_0054b490(
      invoke_method<void *>(target, 2), nullptr, 0x20);
#endif
  invoke_method<void>(target, 3);
  return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
// 005A7F90.
const float phase_one = 1.0f;
const Word phase_margin = 0x38d1b717;
void record_response(Result model, Word response) {
  auto *state = phase_service;
  const float margin = *reinterpret_cast<const float *>(&phase_margin);
  const double ratio =
      static_cast<double>(at<float>(state, 0x2e8)) + static_cast<double>(margin);
  at<Result>(state, 0x0c + response * 4u) =
      at<Result>(state, 0x0c + response * 4u) + 1;
  const Word row_offset = static_cast<Word>(model) * 10u;
  at<Word>(state, 0x1e + row_offset) = response;
  at<Byte>(state, 0x1d + row_offset) = 0;
  const auto required = static_cast<Result>(
      ratio * static_cast<double>(at<Result>(state, 8)) +
      static_cast<double>(phase_one));
  const auto accepted = at<Result>(state, 0x18);
  const auto other = at<Result>(state, 0x14);
  const auto rejected = at<Result>(state, 0x10);
  const auto passed = accepted >= required;
  if (!passed) {
    const auto remaining = at<Word>(state, 8) - static_cast<Word>(required) + 1;
    const auto failed = static_cast<Word>(other) + static_cast<Word>(rejected);
    if (static_cast<Result>(failed) < static_cast<Result>(remaining))
      return;
  }
  auto *descriptor = at<void *>(state);
  invoke_method<void>(descriptor, 3,
                      (response & 0xffffff00u) | static_cast<Word>(passed),
                      accepted, rejected, other);
  at<void *>(state) = nullptr; // 005A8030(0) does not report an error.
}

bool choose_response(Word *error, Word response, Result model) {
  auto &output = *static_cast<volatile Word *>(error);
  if (!at<void *>(phase_service)) {
    output = 0x899;
    return false;
  }
  const auto row = static_cast<Word>(model) * 10;
  output = 0x89d;
  if (!at<Byte>(phase_service, 0x1c + row))
    return false;
  output = 0x89e;
  if (at<Word>(phase_service, 0x1e + row))
    return false;
  if (!response) {
    output = 0x89f;
    return false;
  }
  record_response(model, response);
  return true;
}
#else
constexpr auto choose_response = choose_server_response_005a8550;
#endif

template <Word Response> Result __cdecl vote() {
  Word error = 0;
  auto *model = model_for(sender());
  if (!model)
    return command_error(0x8a1);
  if (choose_response(&error, Response, at<Result>(model, 0x122e)))
    return 1;
  return command_error(error);
}

Result __cdecl shutdown() {
  if (!permit<2>(sender()))
    return 0;
  Byte *context = nullptr;
  while (next_context(&context) && context_mode(context) != 1) {
  }
  if (context)
    close_context(context);
  return 1;
}

Result __cdecl do_not_auto_start_next_race() {
  if (!permit<1>(sender()))
    return 0;
  at<Byte>(shutdown_home) = 1;
  return 1;
}

template <Word Address> void __cdecl finish_command() {
  auto *command = reinterpret_cast<Command *>(home(Address));
  const auto *name = get_cmd_ptr<const char *>(command, 8);
#if defined(NR2003_SERVER_FOREGROUND)
  set_cmd_ptr<const Table *>(command, 0, &base_table);
#else
  set_cmd_ptr<const Table *>(command, 0,
      reinterpret_cast<const Table *>(&base_command_table_006f3e84));
#endif
  if (name)
    detach(command);
}

template <Word Address, class Callback>
Result start_command(const char *name, Callback callback) {
  auto *command = reinterpret_cast<Command *>(home(Address));
  set_cmd_ptr<const char *>(command, 8, name);
  set_cmd_ptr<Callback>(command, 12, callback);
  if constexpr (std::is_same_v<Callback, WithArgument>) {
    set_cmd_ptr<const Table *>(command, 0, &argument_table);
  } else {
#if defined(NR2003_SERVER_FOREGROUND)
    set_cmd_ptr<const Table *>(command, 0, &no_argument_table);
#else
    set_cmd_ptr<const Table *>(command, 0,
        reinterpret_cast<const Table *>(&list_command_table_006f3e80));
#endif
  }
  attach(command);
  return register_exit(finish_command<Address>);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
#define IMAGE(main, server) server
#else
#define IMAGE(main, server) main
#endif

// CRT2388 (00544B60 / 00544670): seed four unaligned sentinel DWORDs per
// record.
void __cdecl IMAGE(cpp_initializer_00544b50, cpp_initializer_00544660)() {
  constexpr std::size_t record_count = 44;
  constexpr std::size_t record_stride = 0x3ec;
  constexpr Word sentinel = 0xffffffffu;
  auto address = reinterpret_cast<std::uintptr_t>(model_cells);
  for (auto left = record_count; left != 0; --left, address += record_stride) {
    auto *const record = reinterpret_cast<Byte *>(address);
    at<Word>(record, 0x0c) = sentinel;
    at<Word>(record, 0x10) = sentinel;
    at<Word>(record, 0x14) = sentinel;
    at<Word>(record, 0x18) = sentinel;
  }
}

#define COMMAND(main_entry, server_entry, main_home, server_home, name,        \
                callback)                                                      \
  std::int32_t __cdecl IMAGE(cpp_initializer_##main_entry,                     \
                             cpp_initializer_##server_entry)() {               \
    return start_command<IMAGE(main_home, server_home)>(name, &callback);      \
  }

COMMAND(004fb830, 004fb340, 0x00b40814, 0x00b3f884, "show_password",
        show_password)
COMMAND(004fb910, 004fb420, 0x00b3c7b0, 0x00b3b820, "clear_password",
        clear_password<0>)
COMMAND(004fba20, 004fb530, 0x00b63914, 0x00b62984, "clear_boss_password",
        clear_password<1>)
COMMAND(004fbb30, 004fb640, 0x00b638a4, 0x00b62914, "clear_boss_user",
        clear_password<2>)
COMMAND(004fbc40, 004fb750, 0x00b638f4, 0x00b62964, "set_password",
        set_password<0>)
COMMAND(004fbda0, 004fb8b0, 0x00b3c700, 0x00b3b770, "set_boss_password",
        set_password<1>)
COMMAND(004fbf30, 004fba40, 0x00b63850, 0x00b628c0, "set_boss_user",
        set_password<2>)
COMMAND(004fc0c0, 004fbbd0, 0x00b40824, 0x00b3f894, "set_admin_password",
        set_admin_password)
COMMAND(004fc1b0, 004fbcc0, 0x00b638c4, 0x00b62934, "clear_admin_password",
        clear_admin_password)
COMMAND(004fc290, 004fbda0, 0x00b3c780, 0x00b3b7f0, "show_admin_password",
        show_admin_password)
COMMAND(004fc370, 004fbe80, 0x00b63840, 0x00b628b0, "make_boss",
        change_boss<true>)
COMMAND(004fc540, 004fc050, 0x00b3c7e0, 0x00b3b850, "make_non_boss",
        change_boss<false>)
COMMAND(004fc5c0, 004fc0d0, 0x00b3c7c0, 0x00b3b830, "boss", become_boss)
COMMAND(004fc710, 004fc220, 0x00b638d4, 0x00b62944, "admin", become_admin)
COMMAND(004fc810, 004fc320, 0x00b407f4, 0x00b3f864, "yellow", yellow)
COMMAND(004fcac0, 004fc5d0, 0x00b63904, 0x00b62974, "black",
        alter_penalty<0x8be>)
COMMAND(004fccc0, 004fc7d0, 0x00b3c730, 0x00b3b7a0, "clear_black",
        alter_penalty<0x8bf>)
COMMAND(004fcec0, 004fc9d0, 0x00b638b4, 0x00b62924, "lap+",
        alter_penalty<0x8c7>)
COMMAND(004fd0c0, 004fcbd0, 0x00b3c7a0, 0x00b3b810, "lap-",
        alter_penalty<0x8c8>)
COMMAND(004fd2c0, 004fcdd0, 0x00b3c748, 0x00b3b7b8, "eject", eject)
COMMAND(004fd7b0, 004fd2c0, 0x00b3c6f0, 0x00b3b760, "yes", vote<3>)
COMMAND(004fd890, 004fd3a0, 0x00b3c790, 0x00b3b800, "no", vote<1>)
COMMAND(004fd970, 004fd480, 0x00b63894, 0x00b62904, "shutdown", shutdown)
COMMAND(004fda90, 004fd5a0, 0x00b638e4, 0x00b62954,
        "do_not_auto_start_next_race", do_not_auto_start_next_race)

#if defined(NR2003_SERVER_FOREGROUND)
// 005A5C40 / 005A5C50 / 005A5C80 / 005A5C90. The two bytes between
// the 14-byte name at 007506D8 and the separator are alignment.
std::int32_t __cdecl cpp_initializer_005a5c40() {
  static char list_command_name_007506d8[14] = "list_commands";
  return start_command<0x00e0ade0>(list_command_name_007506d8,
                                   list_server_commands_005a5da0);
}
#endif

#undef COMMAND
#undef IMAGE
} // namespace nr2003 image
