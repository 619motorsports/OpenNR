// ============================================================================
// Multiplayer Screen (multi.win / multi.lyt, 008CD6C0, stock vtable 006F0FC8)
// and Multiplayer Config Modal (dlg_mlt_config.win / dlg_mlt_config.lyt)
//
// Stock NR2003.exe addresses recovered via static analysis:
//   - UIMulti vtable:               006F0FC8
//   - UIMulti controls table:       0073CD48 (26 entries)
//   - UIMulti ProfileCacheDesc:     0073CFE8 ("multi.win" / "multi.lyt")
//   - UIMulti::bindWidgets:         00491B90
//   - UIMulti::initWidgets:         00491CD0
//   - UIMulti::onOpen:              00491E80
//   - UIMulti::onClose:             00492310
//   - UIMulti::onTick:              004925B0
//   - UIMulti::onConnectComplete:   00494890 (Host -> 008D5360, Join -> 008D4568)
//   - UIMulti::onBack:              00494BE0
//   - UIMulti::onAdvance:           00494D60
//   - UIMulti::onKeyEvent:          00494EC0
//   - UIMulti::chkLogChat:          00491DA0
//   - UIMulti::chkMaxLatency:       00495190 / 004951C0
//   - UIMulti::btnDnMaxLatency:     00495210
//   - UIMulti::btnUpMaxLatency:     00495230
//   - UIMulti::btnMltConfig:        00495250 -> dlg_mlt_config (0043BF60)
//   - UIMulti::btnConnectToFlipside:00495460 -> flipside.win (008B85D8)
//   - UIMPHarness::onOpen:          0058B280
//   - UIMPHarness::bindWidgets:     0058C810
//   - UIMPHarness::onSelectConnect: 0058CC20 (grpEntryFields transport toggle)
//   - UIMPHarness::onSelectJoin:    0058CE20 (show grpClient, hide grpHost)
//   - UIMPHarness::onSelectHost:    0058CE70 (show grpHost, hide grpClient)
//   - UIMPHarness::onSpeedSelect:   0058F050
//   - UIMPHarness::onMaxPlrSelect:  0058F290
//   - UIMPHarness::onAddressAdd:    0058F420
//   - UIMPHarness::onSortColumn:    0058FFF0
//   - UIMPHarness::canAdvance:      005903E0
//   - TCP/IP device ctor/strings:   00596680 (PapyRes 0x7E6, 0x829, 0x8D4)
//   - MltConfig dialog:             0043BF60 ("dlg_mlt_config.win")
//
// Included by src/core/cpp_initializers_low.cpp inside:
//   namespace nr2003::core { namespace { ... } }
// ============================================================================

} // close anonymous namespace temporarily for network/menus declarations
} // close nr2003::core

#include "network/address_enumeration.h"

namespace nr2003::core {
namespace {

constexpr std::int32_t kMultiMaxDevices = 8;
constexpr std::int32_t kMultiMaxAddressBook = 50; // stock 0058F431 (0x32)
constexpr std::int32_t kMultiMaxPlayersLimit = 42; // stock 005968E3 (0x2A)
constexpr std::int32_t kMultiSpeedCount = 6;

constexpr const char *kMultiSpeedLabels[kMultiSpeedCount] = {
    "Auto", "28800", "33600", "56000", "57600", "115200",
};
constexpr std::int32_t kMultiSpeedValues[kMultiSpeedCount] = {
    0, 28800, 33600, 56000, 57600, 115200,
};

enum MultiDeviceType : std::int32_t {
  kMultiDevTcpIp = 1,
  kMultiDevIpx = 2,
  kMultiDevModem = 3,
  kMultiDevSerial = 4,
};

struct MultiDeviceEntry {
  std::int32_t type; // 1=TCP/IP, 2=IPX, 3=Modem, 4=Serial
  std::int32_t type_index;
  std::uint8_t selected;
  std::int32_t max_players; // 1..42
  std::int32_t speed_idx;   // 0..5
  char addr[64];
  char subnet[32];
  char display_name[128];
};

struct MultiAddressBookEntry {
  std::int32_t type; // 1=TCP/IP, 2=IPX, 3=Modem
  std::int32_t index;
  char name[64];
  char address[128];
};

enum MultiAddybookInputMode : std::int32_t {
  kAddybookInputNone = 0,
  kAddybookInputAdd = 1,
  kAddybookInputRename = 2,
};

struct MultiScreenState {
  // Overlays / popups
  void *grp_motd;
  void *grp_chk_tou;
  void *grp_modem_status;

  // Top-level Join / Host submenus
  void *grp_host;
  void *grp_client;
  void *rad_join_or_host;
  void *btn_advance;
  void *btn_connect_flipside;
  void *btn_dn_max_latency;
  void *btn_up_max_latency;

  // Host controls (multi.win + UIMPHarness)
  void *chk_device[kMultiMaxDevices];
  void *txt_device[kMultiMaxDevices];
  void *ddn_server_speeds[kMultiMaxDevices];
  void *lst_server_speeds[kMultiMaxDevices];
  void *ddn_max_players[kMultiMaxDevices];
  void *lst_max_players[kMultiMaxDevices];
  void *edt_server_name;
  void *edt_connection_type;
  void *edt_location;
  void *edt_host_password;

  // Client / Join controls (UIMPHarness)
  void *ddn_connect_via;
  void *lst_connect_via;
  void *grp_entry_fields;
  void *lbl_ip_addy;
  void *inp_ip_addy;
  void *lbl_ipx_subnet;
  void *inp_ipx_subnet;
  void *lbl_ipx_node;
  void *inp_ipx_node;
  void *lbl_phone_number;
  void *inp_phone_number;
  void *ddn_client_speeds;
  void *lst_client_speeds;
  void *edt_client_password;

  // Address book controls
  void *tbl_addressbook;
  void *lbl_addybook_input;
  void *inp_addybook_input;
  void *btn_addybook_add;
  void *btn_addybook_delete;
  void *btn_addybook_rename;

  // Local games table & sort marker
  void *tbl_local_games;
  void *txt_no_races_found;
  void *txt_sort_marker;

  // Persistent state
  std::int32_t user_mode; // 0 = Join, 1 = Host (stock 00D86E8C)
  std::int32_t last_dev_sel;
  std::int32_t client_speed_idx;
  std::int32_t device_count;
  MultiDeviceEntry devices[kMultiMaxDevices];

  std::int32_t addybook_count;
  std::int32_t addybook_selected;
  MultiAddressBookEntry addybook[kMultiMaxAddressBook];
  std::int32_t addybook_input_mode;

  std::int32_t sort_col;
  std::uint8_t sort_ascending;

  // Saved editbox strings
  char tcpip_address[128];
  char ipx_subnet[64];
  char ipx_node[64];
  char phone_number[64];
  char server_name[64];
  char connection_type[64];
  char location[64];
  char host_password[64];
  char client_password[64];

  // dlg_mlt_config flags (stock core.ini [Communications])
  std::uint8_t detect_modems;
  std::uint8_t detect_serial_ports;
  std::uint8_t find_network_addy;
  std::uint8_t settings_loaded;
};

MultiScreenState multi_state = {};

// --- Local widget helpers ---

void multi_widget_set_enabled(void *widget, bool enabled) {
  if (!widget)
    return;
  auto *const vtbl = field<void *const *>(widget, 0);
  if (!vtbl)
    return;
  if (enabled) {
    if (vtbl[0x44 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x44 / 4])(
          widget, nullptr);
  } else {
    if (vtbl[0x48 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x48 / 4])(
          widget, nullptr);
  }
}

const char *multi_edit_get_text(void *edit) {
  if (!edit)
    return "";
  auto *const vtbl = field<void *const *>(edit, 0);
  if (vtbl && vtbl[0x74 / 4]) {
    const char *const text =
        reinterpret_cast<const char *(__fastcall *)(void *, void *)>(
            vtbl[0x74 / 4])(edit, nullptr);
    return text ? text : "";
  }
  return "";
}

void multi_append_list_ascii(void *lst, const char *text) {
  if (!lst || !text)
    return;
  std::uint16_t wide[128] = {};
  std::size_t i = 0;
  for (; text[i] != '\0' && i < 127; ++i)
    wide[i] = static_cast<std::uint8_t>(text[i]);
  wide[i] = 0;
  menus::append_file_list_text_00606460(lst, nullptr, wide);
}

void multi_format_localized_1arg(Word str_id, const char *arg, char *out,
                                 std::size_t out_cap, const char *fallback_fmt) {
  if (!out || out_cap == 0u)
    return;
  std::uint16_t wide[256] = {};
  if (menus::format_lap_localized_005f9900(menus::layout_text_catalog_00f72794,
                                           str_id, wide, 255u,
                                           arg ? arg : "") == 1u &&
      wide[0] != 0u) {
    std::size_t i = 0;
    for (; i + 1u < out_cap && wide[i] != 0u; ++i)
      out[i] = static_cast<char>(wide[i] & 0xffu);
    out[i] = '\0';
    return;
  }
  if (fallback_fmt)
    std::snprintf(out, out_cap, fallback_fmt, arg ? arg : "");
  else
    copy_cstr(out, out_cap, arg ? arg : "");
}

void multi_core_ini_path(char *out, std::size_t out_cap) {
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0')
    std::snprintf(out, out_cap, "%s\\core.ini", home);
  else
    copy_cstr(out, out_cap, ".\\core.ini");
}

void multi_app_ini_path(char *out, std::size_t out_cap) {
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0')
    std::snprintf(out, out_cap, "%s\\app.ini", home);
  else
    copy_cstr(out, out_cap, ".\\app.ini");
}

void multi_write_ini_int(const char *path, const char *sec, const char *key,
                         std::int32_t value) {
  char buf[32] = {};
  std::snprintf(buf, sizeof(buf), "%d", value);
  ::WritePrivateProfileStringA(sec, key, buf, path);
}

// --- Settings persistence (core.ini + app.ini + stock arena globals) ---

void multi_load_settings() {
  char core_ini[512] = {};
  char app_ini[512] = {};
  multi_core_ini_path(core_ini, sizeof(core_ini));
  multi_app_ini_path(app_ini, sizeof(app_ini));

  multi_state.user_mode =
      ::GetPrivateProfileIntA("CLIENT", "userMode", 0, core_ini) ? 1 : 0;
  multi_state.last_dev_sel =
      ::GetPrivateProfileIntA("CLIENT", "lastDevSel", 0, core_ini);
  ::GetPrivateProfileStringA("CLIENT", "tcpipAddress", "",
                             multi_state.tcpip_address,
                             sizeof(multi_state.tcpip_address), core_ini);
  ::GetPrivateProfileStringA("CLIENT", "ipxSubnet", "", multi_state.ipx_subnet,
                             sizeof(multi_state.ipx_subnet), core_ini);
  ::GetPrivateProfileStringA("CLIENT", "ipxNode", "", multi_state.ipx_node,
                             sizeof(multi_state.ipx_node), core_ini);
  ::GetPrivateProfileStringA("CLIENT", "phoneNumber", "",
                             multi_state.phone_number,
                             sizeof(multi_state.phone_number), core_ini);

  // Stock NR2003.exe 0055D530..0055D560: inverted disable_* flags in [Communications].
  const int dis_modem =
      ::GetPrivateProfileIntA("Communications", "disable_modem", 1, core_ini);
  const int dis_serial =
      ::GetPrivateProfileIntA("Communications", "disable_serial", 1, core_ini);
  const int dis_net =
      ::GetPrivateProfileIntA("Communications", "disable_network", 0, core_ini);
  multi_state.detect_modems = dis_modem ? 0u : 1u;
  multi_state.detect_serial_ports = dis_serial ? 0u : 1u;
  multi_state.find_network_addy = dis_net ? 0u : 1u;

  // Server/Client profile strings (app.ini [Multiplayer] + stock arena globals)
  ::GetPrivateProfileStringA("Multiplayer", "serverName", "OpenNR2003 Server",
                             multi_state.server_name,
                             sizeof(multi_state.server_name), app_ini);
  ::GetPrivateProfileStringA("Multiplayer", "connectionType", "Broadband",
                             multi_state.connection_type,
                             sizeof(multi_state.connection_type), app_ini);
  ::GetPrivateProfileStringA("Multiplayer", "location", "",
                             multi_state.location, sizeof(multi_state.location),
                             app_ini);
  ::GetPrivateProfileStringA("Multiplayer", "hostPassword", "",
                             multi_state.host_password,
                             sizeof(multi_state.host_password), app_ini);
  ::GetPrivateProfileStringA("Multiplayer", "clientPassword", "",
                             multi_state.client_password,
                             sizeof(multi_state.client_password), app_ini);

  const int log_chat = ::GetPrivateProfileIntA(
      "Multiplayer", "logChat", static_cast<int>(mp_read_log_chat()), app_ini);
  mp_write_log_chat(log_chat ? 1u : 0u);

  const int max_lat_en = ::GetPrivateProfileIntA(
      "Multiplayer", "maxLatencyEnabled",
      static_cast<int>(mp_read_max_latency_enabled()), app_ini);
  mp_write_max_latency_enabled(max_lat_en ? 1u : 0u);

  const int max_lat = ::GetPrivateProfileIntA(
      "Multiplayer", "maxLatency", static_cast<int>(mp_read_max_latency_ms()),
      app_ini);
  mp_write_max_latency_ms(max_lat);

  // Address Book entries [entry0]..[entry49] (stock 0058AB65)
  multi_state.addybook_count = 0;
  multi_state.addybook_selected = -1;
  for (std::int32_t i = 0; i < kMultiMaxAddressBook; ++i) {
    char sec[32] = {};
    std::snprintf(sec, sizeof(sec), "entry%d", i);
    char name[64] = {};
    char addr[128] = {};
    ::GetPrivateProfileStringA(sec, "name", "", name, sizeof(name), core_ini);
    ::GetPrivateProfileStringA(sec, "address", "", addr, sizeof(addr),
                               core_ini);
    if (name[0] == '\0' && addr[0] == '\0')
      continue;
    auto &e = multi_state.addybook[multi_state.addybook_count++];
    e.type = ::GetPrivateProfileIntA(sec, "type", kMultiDevTcpIp, core_ini);
    if (e.type < kMultiDevTcpIp || e.type > kMultiDevModem)
      e.type = kMultiDevTcpIp;
    e.index = ::GetPrivateProfileIntA(sec, "index", 0, core_ini);
    copy_cstr(e.name, sizeof(e.name), name[0] != '\0' ? name : addr);
    copy_cstr(e.address, sizeof(e.address), addr);
  }

  multi_state.settings_loaded = 1u;
}

void multi_capture_editboxes() {
  if (multi_state.inp_ip_addy)
    copy_cstr(multi_state.tcpip_address, sizeof(multi_state.tcpip_address),
              multi_edit_get_text(multi_state.inp_ip_addy));
  if (multi_state.inp_ipx_subnet)
    copy_cstr(multi_state.ipx_subnet, sizeof(multi_state.ipx_subnet),
              multi_edit_get_text(multi_state.inp_ipx_subnet));
  if (multi_state.inp_ipx_node)
    copy_cstr(multi_state.ipx_node, sizeof(multi_state.ipx_node),
              multi_edit_get_text(multi_state.inp_ipx_node));
  if (multi_state.inp_phone_number)
    copy_cstr(multi_state.phone_number, sizeof(multi_state.phone_number),
              multi_edit_get_text(multi_state.inp_phone_number));
  if (multi_state.edt_server_name)
    copy_cstr(multi_state.server_name, sizeof(multi_state.server_name),
              multi_edit_get_text(multi_state.edt_server_name));
  if (multi_state.edt_connection_type)
    copy_cstr(multi_state.connection_type, sizeof(multi_state.connection_type),
              multi_edit_get_text(multi_state.edt_connection_type));
  if (multi_state.edt_location)
    copy_cstr(multi_state.location, sizeof(multi_state.location),
              multi_edit_get_text(multi_state.edt_location));
  if (multi_state.edt_host_password)
    copy_cstr(multi_state.host_password, sizeof(multi_state.host_password),
              multi_edit_get_text(multi_state.edt_host_password));
  if (multi_state.edt_client_password)
    copy_cstr(multi_state.client_password, sizeof(multi_state.client_password),
              multi_edit_get_text(multi_state.edt_client_password));
}

void multi_save_addressbook_to_ini() {
  char core_ini[512] = {};
  multi_core_ini_path(core_ini, sizeof(core_ini));
  for (std::int32_t i = 0; i < kMultiMaxAddressBook; ++i) {
    char sec[32] = {};
    std::snprintf(sec, sizeof(sec), "entry%d", i);
    if (i < multi_state.addybook_count) {
      const auto &e = multi_state.addybook[i];
      multi_write_ini_int(core_ini, sec, "type", e.type);
      multi_write_ini_int(core_ini, sec, "index", e.index);
      ::WritePrivateProfileStringA(sec, "name", e.name, core_ini);
      ::WritePrivateProfileStringA(sec, "address", e.address, core_ini);
    } else {
      ::WritePrivateProfileStringA(sec, nullptr, nullptr, core_ini);
    }
  }
}

void multi_save_settings() {
  multi_capture_editboxes();

  char core_ini[512] = {};
  char app_ini[512] = {};
  multi_core_ini_path(core_ini, sizeof(core_ini));
  multi_app_ini_path(app_ini, sizeof(app_ini));

  // [CLIENT]
  multi_write_ini_int(core_ini, "CLIENT", "userMode", multi_state.user_mode);
  multi_write_ini_int(core_ini, "CLIENT", "lastDevSel",
                      multi_state.last_dev_sel);
  ::WritePrivateProfileStringA("CLIENT", "tcpipAddress",
                               multi_state.tcpip_address, core_ini);
  ::WritePrivateProfileStringA("CLIENT", "ipxSubnet", multi_state.ipx_subnet,
                               core_ini);
  ::WritePrivateProfileStringA("CLIENT", "ipxNode", multi_state.ipx_node,
                               core_ini);
  ::WritePrivateProfileStringA("CLIENT", "phoneNumber",
                               multi_state.phone_number, core_ini);

  // [Communications]
  multi_write_ini_int(core_ini, "Communications", "disable_modem",
                      multi_state.detect_modems ? 0 : 1);
  multi_write_ini_int(core_ini, "Communications", "disable_serial",
                      multi_state.detect_serial_ports ? 0 : 1);
  multi_write_ini_int(core_ini, "Communications", "disable_network",
                      multi_state.find_network_addy ? 0 : 1);

  // Per-device sections [ip%d] / [ipx%d]
  for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
    const auto &d = multi_state.devices[i];
    char sec[32] = {};
    if (d.type == kMultiDevTcpIp) {
      std::snprintf(sec, sizeof(sec), "ip%d", d.type_index);
      multi_write_ini_int(core_ini, sec, "selected", d.selected ? 1 : 0);
      multi_write_ini_int(core_ini, sec, "max_players", d.max_players);
      ::WritePrivateProfileStringA(sec, "addr", d.addr, core_ini);
    } else if (d.type == kMultiDevIpx) {
      std::snprintf(sec, sizeof(sec), "ipx%d", d.type_index);
      multi_write_ini_int(core_ini, sec, "selected", d.selected ? 1 : 0);
      multi_write_ini_int(core_ini, sec, "max_players", d.max_players);
      ::WritePrivateProfileStringA(sec, "addr", d.addr, core_ini);
    }
  }

  multi_save_addressbook_to_ini();

  // [Multiplayer] in app.ini + stock arena globals
  ::WritePrivateProfileStringA("Multiplayer", "serverName",
                               multi_state.server_name, app_ini);
  ::WritePrivateProfileStringA("Multiplayer", "connectionType",
                               multi_state.connection_type, app_ini);
  ::WritePrivateProfileStringA("Multiplayer", "location", multi_state.location,
                               app_ini);
  ::WritePrivateProfileStringA("Multiplayer", "hostPassword",
                               multi_state.host_password, app_ini);
  ::WritePrivateProfileStringA("Multiplayer", "clientPassword",
                               multi_state.client_password, app_ini);
  multi_write_ini_int(app_ini, "Multiplayer", "logChat",
                      mp_read_log_chat() ? 1 : 0);
  multi_write_ini_int(app_ini, "Multiplayer", "maxLatencyEnabled",
                      mp_read_max_latency_enabled() ? 1 : 0);
  multi_write_ini_int(app_ini, "Multiplayer", "maxLatency",
                      mp_read_max_latency_ms());

  // Sync stock global string slots (00491D27..00491D71)
  copy_cstr(reinterpret_cast<char *>(arena_cell(0x008cca48u)), 32,
            multi_state.client_password);
  copy_cstr(reinterpret_cast<char *>(arena_cell(0x008cd738u)), 32,
            multi_state.host_password);
  copy_cstr(reinterpret_cast<char *>(arena_cell(0x008cc930u)), 32,
            multi_state.server_name);
  copy_cstr(reinterpret_cast<char *>(arena_cell(0x008cd6b0u)), 32,
            multi_state.connection_type);
  copy_cstr(reinterpret_cast<char *>(arena_cell(0x008cdc0cu)), 32,
            multi_state.location);
  field<std::int32_t>(arena_cell(0x00d86e8cu)) = multi_state.user_mode;
  field<std::int32_t>(arena_cell(0x00d86e90u)) = multi_state.last_dev_sel;
}

// --- Network device discovery (stock 0058B603..0058C070) ---

void multi_discover_devices() {
  char core_ini[512] = {};
  multi_core_ini_path(core_ini, sizeof(core_ini));

  multi_state.device_count = 0;

  // 1. Enumerate local IPv4 adapters via recovered nr2003::network::enumerate_ipv4_005c7720
  if (multi_state.find_network_addy) {
    nr2003::network::ipv4_disabled_00f542e3 = 0u;
    nr2003::network::enumerate_ipv4_005c7720();
  }
  const std::int32_t ip_count = nr2003::network::ipv4_count_00f542d0;
  for (std::int32_t i = 0;
       i < ip_count && multi_state.device_count < kMultiMaxDevices; ++i) {
    const auto &rec = nr2003::network::ipv4_records_00f48490[i];
    if (rec.address_text[0] == '\0')
      continue;
    auto &dev = multi_state.devices[multi_state.device_count++];
    std::memset(&dev, 0, sizeof(dev));
    dev.type = kMultiDevTcpIp;
    dev.type_index = i;
    copy_cstr(dev.addr, sizeof(dev.addr), rec.address_text);
    // Stock 005966F6: format TCP/IP device name with PapyRes ID 0x7E6
    multi_format_localized_1arg(0x7e6u, dev.addr, dev.display_name,
                                sizeof(dev.display_name), "TCP/IP (%s)");
    char sec[32] = {};
    std::snprintf(sec, sizeof(sec), "ip%d", i);
    dev.selected =
        ::GetPrivateProfileIntA(sec, "selected", (i == 0 ? 1 : 0), core_ini)
            ? 1u
            : 0u;
    dev.max_players = ::GetPrivateProfileIntA(sec, "max_players", 16, core_ini);
    if (dev.max_players < 1)
      dev.max_players = 1;
    if (dev.max_players > kMultiMaxPlayersLimit)
      dev.max_players = kMultiMaxPlayersLimit;
  }

  // Always guarantee at least one TCP/IP loopback device so the screen is usable
  // even when find_network_addy is off or offline.
  if (multi_state.device_count == 0) {
    auto &dev = multi_state.devices[multi_state.device_count++];
    std::memset(&dev, 0, sizeof(dev));
    dev.type = kMultiDevTcpIp;
    dev.type_index = 0;
    copy_cstr(dev.addr, sizeof(dev.addr), "127.0.0.1");
    multi_format_localized_1arg(0x7e6u, dev.addr, dev.display_name,
                                sizeof(dev.display_name), "TCP/IP (%s)");
    dev.selected =
        ::GetPrivateProfileIntA("ip0", "selected", 1, core_ini) ? 1u : 0u;
    dev.max_players =
        ::GetPrivateProfileIntA("ip0", "max_players", 16, core_ini);
    if (dev.max_players < 1)
      dev.max_players = 1;
    if (dev.max_players > kMultiMaxPlayersLimit)
      dev.max_players = kMultiMaxPlayersLimit;
  }

  // 2. Enumerate IPX adapters if available
  if (multi_state.find_network_addy) {
    nr2003::network::enumerate_ipx_005c7b90();
    const std::int32_t ipx_count = nr2003::network::ipx_count_00f542d8;
    for (std::int32_t i = 0;
         i < ipx_count && multi_state.device_count < kMultiMaxDevices; ++i) {
      const auto &rec = nr2003::network::ipx_records_00f48b98[i];
      if (rec.node_text[0] == '\0')
        continue;
      auto &dev = multi_state.devices[multi_state.device_count++];
      std::memset(&dev, 0, sizeof(dev));
      dev.type = kMultiDevIpx;
      dev.type_index = i;
      copy_cstr(dev.subnet, sizeof(dev.subnet), rec.network_text);
      std::snprintf(dev.addr, sizeof(dev.addr), "%s:%s", rec.network_text,
                    rec.node_text);
      std::snprintf(dev.display_name, sizeof(dev.display_name), "IPX (%s)",
                    dev.addr);
      char sec[32] = {};
      std::snprintf(sec, sizeof(sec), "ipx%d", i);
      dev.selected =
          ::GetPrivateProfileIntA(sec, "selected", 0, core_ini) ? 1u : 0u;
      dev.max_players =
          ::GetPrivateProfileIntA(sec, "max_players", 16, core_ini);
      if (dev.max_players < 1)
        dev.max_players = 1;
      if (dev.max_players > kMultiMaxPlayersLimit)
        dev.max_players = kMultiMaxPlayersLimit;
    }
  }

  if (multi_state.last_dev_sel < 0 ||
      multi_state.last_dev_sel >= multi_state.device_count)
    multi_state.last_dev_sel = 0;
}

// --- Stock visibility & enable state helpers ---

void multi_update_max_latency_controls(void *self) {
  const bool enabled = mp_read_max_latency_enabled() != 0u;
  multi_widget_set_enabled(multi_state.btn_dn_max_latency, enabled);
  multi_widget_set_enabled(multi_state.btn_up_max_latency, enabled);
  multi_update_latency_label(self);
}

// Stock NR2003.exe 005903E0: canAdvance validation for btnAdvance
bool multi_can_advance_005903e0() {
  if (multi_state.user_mode == 1) {
    // Host mode: at least one device checkbox must be checked.
    for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
      if (multi_state.devices[i].selected != 0u)
        return true;
    }
    return false;
  }

  // Join mode: validate active transport entry fields.
  if (multi_state.device_count <= 0)
    return false;
  const std::int32_t sel =
      (multi_state.last_dev_sel >= 0 &&
       multi_state.last_dev_sel < multi_state.device_count)
          ? multi_state.last_dev_sel
          : 0;
  const auto &dev = multi_state.devices[sel];
  if (dev.type == kMultiDevTcpIp) {
    const char *const text = multi_edit_get_text(multi_state.inp_ip_addy);
    if (!text || text[0] == '\0')
      return false;
    std::uint32_t addr_out = 0u;
    return nr2003::network::parse_ipv4_005c8050(&addr_out, text, nullptr) != 0;
  }
  if (dev.type == kMultiDevIpx) {
    const char *const sub = multi_edit_get_text(multi_state.inp_ipx_subnet);
    const char *const node = multi_edit_get_text(multi_state.inp_ipx_node);
    std::uint8_t ipx_out[16] = {};
    return nr2003::network::parse_ipx_005c8160(ipx_out, sub, node) != 0;
  }
  if (dev.type == kMultiDevModem) {
    const char *const phone = multi_edit_get_text(multi_state.inp_phone_number);
    return phone && phone[0] != '\0';
  }
  return true;
}

void multi_refresh_advance_button() {
  multi_widget_set_enabled(multi_state.btn_advance,
                           multi_can_advance_005903e0());
}

// Stock NR2003.exe 0058CC20: toggle grpEntryFields sub-controls for selected transport
void multi_apply_connect_via_visibility_0058cc20() {
  widget_hide(multi_state.grp_entry_fields);
  widget_hide(multi_state.lbl_ip_addy);
  widget_hide(multi_state.inp_ip_addy);
  widget_hide(multi_state.lbl_ipx_subnet);
  widget_hide(multi_state.inp_ipx_subnet);
  widget_hide(multi_state.lbl_ipx_node);
  widget_hide(multi_state.inp_ipx_node);
  widget_hide(multi_state.lbl_phone_number);
  widget_hide(multi_state.inp_phone_number);
  widget_hide(multi_state.ddn_client_speeds);

  if (multi_state.user_mode != 0 || multi_state.device_count <= 0)
    return;

  const std::int32_t sel =
      (multi_state.last_dev_sel >= 0 &&
       multi_state.last_dev_sel < multi_state.device_count)
          ? multi_state.last_dev_sel
          : 0;
  const auto &dev = multi_state.devices[sel];

  widget_show(multi_state.grp_entry_fields);
  switch (dev.type) {
  case kMultiDevTcpIp:
    widget_show(multi_state.lbl_ip_addy);
    widget_show(multi_state.inp_ip_addy);
    break;
  case kMultiDevIpx:
    widget_show(multi_state.lbl_ipx_subnet);
    widget_show(multi_state.inp_ipx_subnet);
    widget_show(multi_state.lbl_ipx_node);
    widget_show(multi_state.inp_ipx_node);
    if (multi_edit_get_text(multi_state.inp_ipx_subnet)[0] == '\0' &&
        dev.subnet[0] != '\0') {
      edit_set_text(multi_state.inp_ipx_subnet, dev.subnet);
    }
    break;
  case kMultiDevModem:
    widget_show(multi_state.lbl_phone_number);
    widget_show(multi_state.inp_phone_number);
    widget_show(multi_state.ddn_client_speeds);
    break;
  case kMultiDevSerial:
    widget_show(multi_state.ddn_client_speeds);
    break;
  default:
    break;
  }
  multi_refresh_advance_button();
}

// Stock NR2003.exe 0058CE20 (Join) / 0058CE70 (Host)
void multi_apply_mode_visibility(std::int32_t mode) {
  multi_state.user_mode = (mode != 0) ? 1 : 0;
  field<std::int32_t>(arena_cell(0x00d86e8cu)) = multi_state.user_mode;

  if (multi_state.user_mode == 0) {
    // Join mode (0058CE20): show grpClient, hide grpHost, hide addybook input box
    widget_show(multi_state.grp_client);
    widget_hide(multi_state.grp_host);
    multi_state.addybook_input_mode = kAddybookInputNone;
    widget_hide(multi_state.lbl_addybook_input);
    widget_hide(multi_state.inp_addybook_input);
    multi_apply_connect_via_visibility_0058cc20();
  } else {
    // Host mode (0058CE70): show grpHost, hide grpClient
    widget_show(multi_state.grp_host);
    widget_hide(multi_state.grp_client);

    // Hide unused device rows (i >= device_count)
    for (std::int32_t i = multi_state.device_count; i < kMultiMaxDevices; ++i) {
      widget_hide(multi_state.chk_device[i]);
      widget_hide(multi_state.txt_device[i]);
      widget_hide(multi_state.ddn_server_speeds[i]);
      widget_hide(multi_state.ddn_max_players[i]);
    }
    // For active device rows, show MaxPlayers for TCP/IP & IPX (hide Speeds),
    // or show Speeds for Modem/Serial (hide MaxPlayers).
    for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
      widget_show(multi_state.chk_device[i]);
      widget_show(multi_state.txt_device[i]);
      const std::int32_t dtype = multi_state.devices[i].type;
      if (dtype == kMultiDevTcpIp || dtype == kMultiDevIpx) {
        widget_hide(multi_state.ddn_server_speeds[i]);
        widget_show(multi_state.ddn_max_players[i]);
      } else {
        widget_hide(multi_state.ddn_max_players[i]);
        widget_show(multi_state.ddn_server_speeds[i]);
      }
    }
  }
  multi_refresh_advance_button();
}

// --- Address Book table & Add/Rename/Delete workflow (stock 0058FC90 / 0058F420) ---

void multi_refresh_addressbook_table() {
  if (!multi_state.tbl_addressbook)
    return;
  while (menus::column_control_row_count_006090a0(multi_state.tbl_addressbook,
                                                 nullptr) > 0) {
    menus::remove_column_control_row_00608f80(multi_state.tbl_addressbook,
                                              nullptr, 0);
  }
  for (std::int32_t i = 0; i < multi_state.addybook_count; ++i) {
    const std::int32_t row = menus::append_column_control_row_00608f60(
        multi_state.tbl_addressbook, nullptr);
    if (row >= 0) {
      menus::set_column_byte_text_default_00608ea0(
          multi_state.tbl_addressbook, nullptr, row, 0,
          reinterpret_cast<const std::uint8_t *>(multi_state.addybook[i].name));
      menus::set_column_byte_text_default_00608ea0(
          multi_state.tbl_addressbook, nullptr, row, 1,
          reinterpret_cast<const std::uint8_t *>(
              multi_state.addybook[i].address));
    }
  }
  if (multi_state.addybook_selected >= multi_state.addybook_count)
    multi_state.addybook_selected = multi_state.addybook_count - 1;
  if (multi_state.addybook_selected >= 0) {
    menus::set_column_control_selection_00608ba0(
        multi_state.tbl_addressbook, nullptr, multi_state.addybook_selected, -1,
        0u);
  }
  const bool has_sel = (multi_state.addybook_selected >= 0 &&
                        multi_state.addybook_selected <
                            multi_state.addybook_count);
  multi_widget_set_enabled(multi_state.btn_addybook_delete, has_sel);
  multi_widget_set_enabled(multi_state.btn_addybook_rename, has_sel);
  multi_widget_set_enabled(multi_state.btn_addybook_add,
                           multi_state.addybook_count < kMultiMaxAddressBook);
}

void multi_addybook_cancel_input() {
  multi_state.addybook_input_mode = kAddybookInputNone;
  widget_hide(multi_state.lbl_addybook_input);
  widget_hide(multi_state.inp_addybook_input);
}

void multi_addybook_commit_input() {
  if (multi_state.addybook_input_mode == kAddybookInputNone)
    return;
  const char *const label = multi_edit_get_text(multi_state.inp_addybook_input);
  if (label && label[0] != '\0') {
    if (multi_state.addybook_input_mode == kAddybookInputAdd &&
        multi_state.addybook_count < kMultiMaxAddressBook) {
      const std::int32_t sel_dev =
          (multi_state.last_dev_sel >= 0 &&
           multi_state.last_dev_sel < multi_state.device_count)
              ? multi_state.last_dev_sel
              : 0;
      const std::int32_t dtype = (multi_state.device_count > 0)
                                     ? multi_state.devices[sel_dev].type
                                     : kMultiDevTcpIp;
      char addr[128] = {};
      if (dtype == kMultiDevTcpIp) {
        copy_cstr(addr, sizeof(addr),
                  multi_edit_get_text(multi_state.inp_ip_addy));
      } else if (dtype == kMultiDevIpx) {
        std::snprintf(addr, sizeof(addr), "%s:%s",
                      multi_edit_get_text(multi_state.inp_ipx_subnet),
                      multi_edit_get_text(multi_state.inp_ipx_node));
      } else if (dtype == kMultiDevModem) {
        copy_cstr(addr, sizeof(addr),
                  multi_edit_get_text(multi_state.inp_phone_number));
      }
      if (addr[0] != '\0') {
        auto &e = multi_state.addybook[multi_state.addybook_count];
        e.type = dtype;
        e.index = (multi_state.device_count > 0)
                      ? multi_state.devices[sel_dev].type_index
                      : 0;
        copy_cstr(e.name, sizeof(e.name), label);
        copy_cstr(e.address, sizeof(e.address), addr);
        multi_state.addybook_selected = multi_state.addybook_count++;
        multi_save_addressbook_to_ini();
        multi_refresh_addressbook_table();
      }
    } else if (multi_state.addybook_input_mode == kAddybookInputRename &&
               multi_state.addybook_selected >= 0 &&
               multi_state.addybook_selected < multi_state.addybook_count) {
      copy_cstr(multi_state.addybook[multi_state.addybook_selected].name,
                sizeof(multi_state.addybook[0].name), label);
      multi_save_addressbook_to_ini();
      multi_refresh_addressbook_table();
    }
  }
  multi_addybook_cancel_input();
}

// --- Control callbacks ---

void __fastcall multi_rad_join_or_host_cb(void *, void *, Word idx) {
  multi_apply_mode_visibility(idx ? 1 : 0);
}

void __fastcall multi_ddn_connect_via_cb(void *, void *) {
  if (!multi_state.lst_connect_via)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      multi_state.lst_connect_via, nullptr);
  if (sel >= 0 && sel < multi_state.device_count) {
    multi_state.last_dev_sel = sel;
    field<std::int32_t>(arena_cell(0x00d86e90u)) = sel;
    multi_apply_connect_via_visibility_0058cc20();
  }
}

void __fastcall multi_ddn_client_speeds_cb(void *, void *) {
  if (!multi_state.lst_client_speeds)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      multi_state.lst_client_speeds, nullptr);
  if (sel >= 0 && sel < kMultiSpeedCount)
    multi_state.client_speed_idx = sel;
}

void __fastcall multi_chk_device_cb(void *, void *, Word checked,
                                    std::uint32_t idx) {
  if (idx < static_cast<std::uint32_t>(multi_state.device_count)) {
    multi_state.devices[idx].selected = checked ? 1u : 0u;
    multi_refresh_advance_button();
  }
}

void __fastcall multi_ddn_max_players_0058f290(void *, void *,
                                               std::uint32_t idx) {
  if (idx >= static_cast<std::uint32_t>(multi_state.device_count) ||
      !multi_state.lst_max_players[idx])
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      multi_state.lst_max_players[idx], nullptr);
  if (sel >= 0 && sel < kMultiMaxPlayersLimit)
    multi_state.devices[idx].max_players = sel + 1;
}

void __fastcall multi_ddn_server_speeds_0058f050(void *, void *,
                                                 std::uint32_t idx) {
  if (idx >= static_cast<std::uint32_t>(multi_state.device_count) ||
      !multi_state.lst_server_speeds[idx])
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      multi_state.lst_server_speeds[idx], nullptr);
  if (sel >= 0 && sel < kMultiSpeedCount)
    multi_state.devices[idx].speed_idx = sel;
}

void __fastcall multi_chk_max_latency_wired_00495190(void *self, void *,
                                                     Word checked) {
  mp_write_max_latency_enabled(checked ? 1u : 0u);
  multi_update_max_latency_controls(self);
}

void __fastcall multi_tbl_addressbook_select_cb(void *, void *, Word row) {
  const std::int32_t idx = static_cast<std::int32_t>(row);
  if (idx < 0 || idx >= multi_state.addybook_count)
    return;
  multi_state.addybook_selected = idx;
  const auto &e = multi_state.addybook[idx];

  // Switch ddnConnectVia to first device matching entry type
  for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
    if (multi_state.devices[i].type == e.type) {
      multi_state.last_dev_sel = i;
      if (multi_state.lst_connect_via) {
        menus::set_file_list_selection_00606850(multi_state.lst_connect_via,
                                                nullptr, static_cast<Word>(i));
      }
      break;
    }
  }
  multi_apply_connect_via_visibility_0058cc20();

  if (e.type == kMultiDevTcpIp) {
    edit_set_text(multi_state.inp_ip_addy, e.address);
  } else if (e.type == kMultiDevIpx) {
    const char *const colon = std::strchr(e.address, ':');
    if (colon) {
      char sub[64] = {};
      const std::size_t n = static_cast<std::size_t>(colon - e.address);
      copy_cstr(sub, (n + 1 < sizeof(sub)) ? (n + 1) : sizeof(sub), e.address);
      edit_set_text(multi_state.inp_ipx_subnet, sub);
      edit_set_text(multi_state.inp_ipx_node, colon + 1);
    } else {
      edit_set_text(multi_state.inp_ipx_node, e.address);
    }
  } else if (e.type == kMultiDevModem) {
    edit_set_text(multi_state.inp_phone_number, e.address);
  }
  multi_widget_set_enabled(multi_state.btn_addybook_delete, true);
  multi_widget_set_enabled(multi_state.btn_addybook_rename, true);
  multi_refresh_advance_button();
}

void __fastcall multi_btn_addybook_add_cb(void *, void *) {
  if (multi_state.addybook_count >= kMultiMaxAddressBook)
    return;
  if (multi_state.addybook_input_mode == kAddybookInputAdd) {
    multi_addybook_commit_input();
    return;
  }
  multi_state.addybook_input_mode = kAddybookInputAdd;
  widget_show(multi_state.lbl_addybook_input);
  widget_show(multi_state.inp_addybook_input);
  // Pre-fill with current IP/address as default entry name
  const char *const def_name = multi_edit_get_text(multi_state.inp_ip_addy);
  edit_set_text(multi_state.inp_addybook_input,
                (def_name && def_name[0] != '\0') ? def_name : "Server");
}

void __fastcall multi_btn_addybook_rename_cb(void *, void *) {
  if (multi_state.addybook_selected < 0 ||
      multi_state.addybook_selected >= multi_state.addybook_count)
    return;
  if (multi_state.addybook_input_mode == kAddybookInputRename) {
    multi_addybook_commit_input();
    return;
  }
  multi_state.addybook_input_mode = kAddybookInputRename;
  widget_show(multi_state.lbl_addybook_input);
  widget_show(multi_state.inp_addybook_input);
  edit_set_text(multi_state.inp_addybook_input,
                multi_state.addybook[multi_state.addybook_selected].name);
}

void __fastcall multi_btn_addybook_delete_cb(void *, void *) {
  const std::int32_t idx = multi_state.addybook_selected;
  if (idx < 0 || idx >= multi_state.addybook_count)
    return;
  for (std::int32_t i = idx; i + 1 < multi_state.addybook_count; ++i)
    multi_state.addybook[i] = multi_state.addybook[i + 1];
  --multi_state.addybook_count;
  if (multi_state.addybook_selected >= multi_state.addybook_count)
    multi_state.addybook_selected = multi_state.addybook_count - 1;
  multi_addybook_cancel_input();
  multi_save_addressbook_to_ini();
  multi_refresh_addressbook_table();
}

void __fastcall multi_btn_sort_column_0058fff0(void *, void *,
                                               std::uint32_t col_idx) {
  if (multi_state.sort_col == static_cast<std::int32_t>(col_idx))
    multi_state.sort_ascending = multi_state.sort_ascending ? 0u : 1u;
  else {
    multi_state.sort_col = static_cast<std::int32_t>(col_idx);
    multi_state.sort_ascending = 1u;
  }
  if (multi_state.txt_sort_marker)
    label_set_text(multi_state.txt_sort_marker,
                   multi_state.sort_ascending ? "^" : "v");
}

void __fastcall multi_btn_motd_dismiss(void *, void *) {
  widget_hide(multi_state.grp_motd);
  widget_hide(multi_state.grp_chk_tou);
}

void __fastcall multi_btn_modem_status_cancel(void *, void *) {
  widget_hide(multi_state.grp_modem_status);
}

// --- Multiplayer Config Modal Dialog (dlg_mlt_config.win, stock 0043BF60) ---

struct MltConfigDialog {
  void *const *vtable;  // +0x00
  void *session;        // +0x04
  std::uint32_t result; // +0x08 (1 = OK, 2 = Cancel)
  void *cache;          // +0x0C
  std::uint8_t detect_modems;
  std::uint8_t detect_serial_ports;
  std::uint8_t find_network_addy;
  std::uint8_t initialized;
};

MltConfigDialog mlt_config_dialog_state = {};

void __fastcall mlt_cfg_chk_modems(void *, void *, Word checked) {
  mlt_config_dialog_state.detect_modems = checked ? 1u : 0u;
}
void __fastcall mlt_cfg_chk_serial(void *, void *, Word checked) {
  mlt_config_dialog_state.detect_serial_ports = checked ? 1u : 0u;
}
void __fastcall mlt_cfg_chk_net_addy(void *, void *, Word checked) {
  mlt_config_dialog_state.find_network_addy = checked ? 1u : 0u;
}
void __fastcall mlt_cfg_btn_ok(void *self, void *) {
  menus::set_dialog_result_00603de0(self ? self : &mlt_config_dialog_state,
                                    nullptr, 1u);
}
void __fastcall mlt_cfg_btn_cancel(void *self, void *) {
  menus::set_dialog_result_00603de0(self ? self : &mlt_config_dialog_state,
                                    nullptr, 2u);
}

const menus::WindowDialogBinding mlt_config_controls[] = {
    {"chkDetectModems", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&mlt_cfg_chk_modems), 0u},
    {"chkDetectSerialPorts", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&mlt_cfg_chk_serial), 0u},
    {"chkFindNetworkAddy", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&mlt_cfg_chk_net_addy), 0u},
    {"btnOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&mlt_cfg_btn_ok), 0u},
    {"btnCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&mlt_cfg_btn_cancel), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

ProfileCacheDescriptor mlt_config_cache = {
    "dlg_mlt_config.win", nullptr, mlt_config_controls, "dlg_mlt_config.lyt",
    nullptr, &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

Word __fastcall mlt_cfg_on_open(void *self, void *) {
  auto *const dlg = reinterpret_cast<MltConfigDialog *>(self);
  if (!dlg || !dlg->session)
    return 0u;
  checkbox_set_checked(dlg->session, "chkDetectModems", dlg->detect_modems);
  checkbox_set_checked(dlg->session, "chkDetectSerialPorts",
                       dlg->detect_serial_ports);
  checkbox_set_checked(dlg->session, "chkFindNetworkAddy",
                       dlg->find_network_addy);
  return 1u;
}

Word __fastcall mlt_cfg_on_event(void *self, void *, const Word *ev) {
  if (!ev || !self)
    return 0u;
  if (ev[0] == 0x0b0bu) {
    const std::uint8_t ch = static_cast<std::uint8_t>(ev[1] & 0xffu);
    if (ch == 0x1bu) {
      mlt_cfg_btn_cancel(self, nullptr);
      return 1u;
    }
    if (ch == 0x0du) {
      mlt_cfg_btn_ok(self, nullptr);
      return 1u;
    }
  }
  return 0u;
}

void *const mlt_config_vtable[42] = {
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret16_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&mlt_cfg_on_event),
    reinterpret_cast<void *>(&slot_ret4_zero),
    reinterpret_cast<void *>(&mlt_cfg_on_open),
    reinterpret_cast<void *>(&slot_ret0_one),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&mlt_cfg_on_event),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret20_dims),
    reinterpret_cast<void *>(&slot_ret0_null),
    reinterpret_cast<void *>(&slot_ret0_null),
    reinterpret_cast<void *>(&slot_ret0_one),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
    reinterpret_cast<void *>(&slot_ret0_zero),
};

// Stock NR2003.exe 00495250: open dlg_mlt_config.win modal (0043BF60)
void __fastcall multi_btn_config_wired_00495250(void *, void *) {
  auto &dlg = mlt_config_dialog_state;
  if (!dlg.initialized) {
    menus::initialize_window_dialog_00602e80(&dlg, nullptr, &mlt_config_cache);
    dlg.vtable = mlt_config_vtable;
    dlg.initialized = 1u;
  }
  dlg.result = 0u;
  dlg.detect_modems = multi_state.detect_modems;
  dlg.detect_serial_ports = multi_state.detect_serial_ports;
  dlg.find_network_addy = multi_state.find_network_addy;

  menus::run_window_dialog_00602f10(&dlg, nullptr, 1u);
  if (dlg.result == 1u) {
    multi_state.detect_modems = dlg.detect_modems;
    multi_state.detect_serial_ports = dlg.detect_serial_ports;
    multi_state.find_network_addy = dlg.find_network_addy;
    multi_save_settings();
  }
}

// --- Screen lifecycle: onOpen, onClose, onTick, onEvent, onAdvance, onBack ---

// Stock NR2003.exe 00494D60 / 00494B30: Continue (Host or Join)
Word __fastcall multi_on_advance_00494d60(void *, void *) {
  if (!multi_can_advance_005903e0())
    return 0u;

  multi_save_settings();

  // Compute total max players across selected Host devices (capped at 42, +1 for host)
  std::int32_t max_players = 0;
  for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
    if (multi_state.devices[i].selected)
      max_players += multi_state.devices[i].max_players;
  }
  if (max_players < 1)
    max_players = 16;
  if (max_players > kMultiMaxPlayersLimit)
    max_players = kMultiMaxPlayersLimit;
  field<std::int32_t>(arena_cell(0x008d33acu)) = max_players + 1;

  if (multi_state.user_mode == 1) {
    // Stock 00494B4D: Host -> trksel_mult.win (008D5360)
    push_screen_view_005fb3b0(arena_cell(0x008d5360u));
  } else {
    // Stock 00494BA5: Join -> trksel_mult.win client lobby (008D4568)
    push_screen_view_005fb3b0(arena_cell(0x008d4568u));
  }
  return 1u;
}

void __fastcall multi_tbl_dblclick_00494ea0(void *self, void *, Word) {
  multi_on_advance_00494d60(self, nullptr);
}

// Stock NR2003.exe 00494BE0: Back -> save settings and pop view
void __fastcall multi_on_back_00494be0(void *self, void *) {
  multi_save_settings();
  field<Word>(arena_cell(0x008cdfe0u)) = 0u;
  ui_screen_pop_back(self, nullptr);
}

// Stock NR2003.exe 00491E80 + UIMPHarness::onOpen 0058B280
Word __fastcall multi_on_open_00491e80(void *self, void *) {
  if (!multi_state.settings_loaded)
    multi_load_settings();
  multi_discover_devices();

  // Reset cached widget pointers (they belong to the active resource)
  multi_state.grp_motd = nullptr;
  multi_state.grp_chk_tou = nullptr;
  multi_state.grp_modem_status = nullptr;
  multi_state.grp_host = nullptr;
  multi_state.grp_client = nullptr;
  multi_state.rad_join_or_host = nullptr;
  multi_state.btn_advance = nullptr;
  multi_state.btn_connect_flipside = nullptr;
  multi_state.btn_dn_max_latency = nullptr;
  multi_state.btn_up_max_latency = nullptr;
  for (std::int32_t i = 0; i < kMultiMaxDevices; ++i) {
    multi_state.chk_device[i] = nullptr;
    multi_state.txt_device[i] = nullptr;
    multi_state.ddn_server_speeds[i] = nullptr;
    multi_state.lst_server_speeds[i] = nullptr;
    multi_state.ddn_max_players[i] = nullptr;
    multi_state.lst_max_players[i] = nullptr;
  }
  multi_state.edt_server_name = nullptr;
  multi_state.edt_connection_type = nullptr;
  multi_state.edt_location = nullptr;
  multi_state.edt_host_password = nullptr;
  multi_state.ddn_connect_via = nullptr;
  multi_state.lst_connect_via = nullptr;
  multi_state.grp_entry_fields = nullptr;
  multi_state.lbl_ip_addy = nullptr;
  multi_state.inp_ip_addy = nullptr;
  multi_state.lbl_ipx_subnet = nullptr;
  multi_state.inp_ipx_subnet = nullptr;
  multi_state.lbl_ipx_node = nullptr;
  multi_state.inp_ipx_node = nullptr;
  multi_state.lbl_phone_number = nullptr;
  multi_state.inp_phone_number = nullptr;
  multi_state.ddn_client_speeds = nullptr;
  multi_state.lst_client_speeds = nullptr;
  multi_state.edt_client_password = nullptr;
  multi_state.tbl_addressbook = nullptr;
  multi_state.lbl_addybook_input = nullptr;
  multi_state.inp_addybook_input = nullptr;
  multi_state.btn_addybook_add = nullptr;
  multi_state.btn_addybook_delete = nullptr;
  multi_state.btn_addybook_rename = nullptr;
  multi_state.tbl_local_games = nullptr;
  multi_state.txt_no_races_found = nullptr;
  multi_state.txt_sort_marker = nullptr;
  multi_state.addybook_input_mode = kAddybookInputNone;

  if (void *const resource = field<void *>(self, 0x20)) {
    // 1. Bind overlays and hide popups / legacy unused GPL widgets
    find_widget_by_kind(resource, &multi_state.grp_motd, "grpMOTD", 0x16u);
    find_widget_by_kind(resource, &multi_state.grp_chk_tou, "grpChkTOU", 0x16u);
    find_widget_by_kind(resource, &multi_state.grp_modem_status,
                        "grpModemStatus", 0x16u);
    static const char *const kAlwaysHidden[] = {
        "grpMOTD",
        "grpChkTOU",
        "chkTOU",
        "btnConnectToGameRanger",
        "grpModemStatus",
        "radmaxclassallowed",
        "radminclassallowed",
        "inpMaxLatency",
    };
    for (const char *name : kAlwaysHidden)
      widget_hide(find_named_widget_any_kind(resource, name));

    // 2. Bind top-level groups & shared buttons
    find_widget_by_kind(resource, &multi_state.grp_host, "grpHost", 0x16u);
    find_widget_by_kind(resource, &multi_state.grp_client, "grpClient", 0x16u);
    find_widget_by_kind(resource, &multi_state.rad_join_or_host,
                        "radJoinOrHost", 0x12u);
    multi_state.btn_advance = find_named_widget_any_kind(resource, "btnAdvance");
    multi_state.btn_connect_flipside =
        find_named_widget_any_kind(resource, "btnConnectToFlipside");
    multi_state.btn_dn_max_latency =
        find_named_widget_any_kind(resource, "btnDnMaxLatency");
    multi_state.btn_up_max_latency =
        find_named_widget_any_kind(resource, "btnUpMaxLatency");

    // 3. Bind Host device rows & server info edit boxes (00491B90 + 0058C8D5)
    for (std::int32_t i = 0; i < kMultiMaxDevices; ++i) {
      char nm[48] = {};
      std::snprintf(nm, sizeof(nm), "chkDevice%d", i);
      find_widget_by_kind(resource, &multi_state.chk_device[i], nm, 2u);
      std::snprintf(nm, sizeof(nm), "txtDevice%d", i);
      menus::find_dialog_title_005fbf80(resource, nullptr,
                                        &multi_state.txt_device[i], nm);
      std::snprintf(nm, sizeof(nm), "ddnServerSpeeds%d", i);
      find_widget_by_kind(resource, &multi_state.ddn_server_speeds[i], nm,
                          0x10u);
      std::snprintf(nm, sizeof(nm), "lstServerSpeeds%d", i);
      find_widget_by_kind(resource, &multi_state.lst_server_speeds[i], nm,
                          0x11u);
      std::snprintf(nm, sizeof(nm), "ddnMaxPlayers%d", i);
      find_widget_by_kind(resource, &multi_state.ddn_max_players[i], nm, 0x10u);
      std::snprintf(nm, sizeof(nm), "lstMaxPlayers%d", i);
      find_widget_by_kind(resource, &multi_state.lst_max_players[i], nm, 0x11u);
    }
    multi_state.edt_server_name =
        find_named_widget_any_kind(resource, "txtServerName");
    multi_state.edt_connection_type =
        find_named_widget_any_kind(resource, "txtConnectionType");
    multi_state.edt_location =
        find_named_widget_any_kind(resource, "txtLocation");
    multi_state.edt_host_password =
        find_named_widget_any_kind(resource, "HostPassword");

    // 4. Bind Client / Join controls (0058C9A4..0058CBB5)
    find_widget_by_kind(resource, &multi_state.ddn_connect_via, "ddnConnectVia",
                        0x10u);
    find_widget_by_kind(resource, &multi_state.lst_connect_via, "lstConnectVia",
                        0x11u);
    find_widget_by_kind(resource, &multi_state.grp_entry_fields,
                        "grpEntryFields", 0x16u);
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &multi_state.lbl_ip_addy, "lblIPAddy");
    multi_state.inp_ip_addy = find_named_widget_any_kind(resource, "inpIPAddy");
    menus::find_dialog_title_005fbf80(
        resource, nullptr, &multi_state.lbl_ipx_subnet, "lblIPXSubnet");
    multi_state.inp_ipx_subnet =
        find_named_widget_any_kind(resource, "inpIPXSubnet");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &multi_state.lbl_ipx_node, "lblIPXNode");
    multi_state.inp_ipx_node =
        find_named_widget_any_kind(resource, "inpIPXNode");
    menus::find_dialog_title_005fbf80(
        resource, nullptr, &multi_state.lbl_phone_number, "lblPhoneNumber");
    multi_state.inp_phone_number =
        find_named_widget_any_kind(resource, "inpPhoneNumber");
    find_widget_by_kind(resource, &multi_state.ddn_client_speeds,
                        "ddnClientSpeeds", 0x10u);
    find_widget_by_kind(resource, &multi_state.lst_client_speeds,
                        "lstClientSpeeds", 0x11u);
    multi_state.edt_client_password =
        find_named_widget_any_kind(resource, "ClientPassword");

    find_widget_by_kind(resource, &multi_state.tbl_addressbook,
                        "tblAddressbook", 0x13u);
    menus::find_dialog_title_005fbf80(
        resource, nullptr, &multi_state.lbl_addybook_input, "lblAddybookInput");
    multi_state.inp_addybook_input =
        find_named_widget_any_kind(resource, "inpAddybookInput");
    multi_state.btn_addybook_add =
        find_named_widget_any_kind(resource, "btnAddybookAdd");
    multi_state.btn_addybook_delete =
        find_named_widget_any_kind(resource, "btnAddybookDelete");
    multi_state.btn_addybook_rename =
        find_named_widget_any_kind(resource, "btnAddybookRename");

    find_widget_by_kind(resource, &multi_state.tbl_local_games, "tblLocalGames",
                        0x13u);
    menus::find_dialog_title_005fbf80(
        resource, nullptr, &multi_state.txt_no_races_found, "txtNoRacesFound");
    menus::find_dialog_title_005fbf80(
        resource, nullptr, &multi_state.txt_sort_marker, "txtSortMarker");

    // 5. Populate ddnConnectVia (lstConnectVia) with discovered network devices
    if (multi_state.lst_connect_via) {
      menus::clear_file_list_control_006063b0(multi_state.lst_connect_via,
                                              nullptr);
      for (std::int32_t i = 0; i < multi_state.device_count; ++i)
        multi_append_list_ascii(multi_state.lst_connect_via,
                                multi_state.devices[i].display_name);
      if (multi_state.device_count > 0) {
        menus::set_file_list_selection_00606850(
            multi_state.lst_connect_via, nullptr,
            static_cast<Word>(multi_state.last_dev_sel));
      }
    }

    // 6. Populate ddnClientSpeeds (lstClientSpeeds)
    if (multi_state.lst_client_speeds) {
      menus::clear_file_list_control_006063b0(multi_state.lst_client_speeds,
                                              nullptr);
      for (std::int32_t s = 0; s < kMultiSpeedCount; ++s)
        multi_append_list_ascii(multi_state.lst_client_speeds,
                                kMultiSpeedLabels[s]);
      menus::set_file_list_selection_00606850(
          multi_state.lst_client_speeds, nullptr,
          static_cast<Word>(multi_state.client_speed_idx));
    }

    // 7. Populate Host device rows (txtDevice%d, chkDevice%d, lstMaxPlayers%d, lstServerSpeeds%d)
    for (std::int32_t i = 0; i < multi_state.device_count; ++i) {
      const auto &dev = multi_state.devices[i];
      label_set_text(multi_state.txt_device[i], dev.display_name);
      char chk_name[32] = {};
      std::snprintf(chk_name, sizeof(chk_name), "chkDevice%d", i);
      checkbox_set_checked(resource, chk_name, dev.selected);

      if (multi_state.lst_max_players[i]) {
        menus::clear_file_list_control_006063b0(multi_state.lst_max_players[i],
                                                nullptr);
        for (std::int32_t p = 1; p <= kMultiMaxPlayersLimit; ++p) {
          char num_str[16] = {};
          char item_str[64] = {};
          std::snprintf(num_str, sizeof(num_str), "%d", p);
          // Stock 005967D9: format Max Players with PapyRes ID 0x829
          multi_format_localized_1arg(0x829u, num_str, item_str,
                                      sizeof(item_str), "%s");
          multi_append_list_ascii(multi_state.lst_max_players[i], item_str);
        }
        menus::set_file_list_selection_00606850(
            multi_state.lst_max_players[i], nullptr,
            static_cast<Word>(dev.max_players - 1));
      }

      if (multi_state.lst_server_speeds[i]) {
        menus::clear_file_list_control_006063b0(
            multi_state.lst_server_speeds[i], nullptr);
        for (std::int32_t s = 0; s < kMultiSpeedCount; ++s)
          multi_append_list_ascii(multi_state.lst_server_speeds[i],
                                  kMultiSpeedLabels[s]);
        menus::set_file_list_selection_00606850(
            multi_state.lst_server_speeds[i], nullptr,
            static_cast<Word>(dev.speed_idx));
      }
    }

    // 8. Populate all text edit boxes & checkboxes
    edit_set_text(multi_state.inp_ip_addy, multi_state.tcpip_address);
    edit_set_text(multi_state.inp_ipx_subnet, multi_state.ipx_subnet);
    edit_set_text(multi_state.inp_ipx_node, multi_state.ipx_node);
    edit_set_text(multi_state.inp_phone_number, multi_state.phone_number);
    edit_set_text(multi_state.edt_server_name, multi_state.server_name);
    edit_set_text(multi_state.edt_connection_type, multi_state.connection_type);
    edit_set_text(multi_state.edt_location, multi_state.location);
    edit_set_text(multi_state.edt_host_password, multi_state.host_password);
    edit_set_text(multi_state.edt_client_password, multi_state.client_password);

    checkbox_set_checked(resource, "chkLogChat", mp_read_log_chat());
    checkbox_set_checked(resource, "chkMaxLatency",
                         mp_read_max_latency_enabled());
    multi_update_max_latency_controls(self);

    // 9. Populate Address Book & Local Games status label (stock 0058C169: 0x8D4)
    multi_refresh_addressbook_table();
    if (multi_state.txt_no_races_found) {
      char no_races[128] = {};
      options_lookup_string(0x8d4u, no_races, sizeof(no_races),
                            "No local races found.");
      label_set_text(multi_state.txt_no_races_found, no_races);
    }
    if (multi_state.txt_sort_marker)
      label_set_text(multi_state.txt_sort_marker,
                     multi_state.sort_ascending ? "^" : "v");

    // 10. Select Join vs Host radio button and toggle submenu visibility
    radio_set_index(resource, "radJoinOrHost", multi_state.user_mode);
    multi_apply_mode_visibility(multi_state.user_mode);
  }

  return ui_screen_on_open_004c1290(self, nullptr);
}

// Stock NR2003.exe 00492310: onClose -> persist settings
Word __fastcall multi_on_close_00492310(void *, void *) {
  multi_save_settings();
  return 1u;
}

// Stock NR2003.exe 004925B0: onTick -> keep btnAdvance enabled state synced with edits
Word __fastcall multi_on_tick_004925b0(void *, void *) {
  multi_refresh_advance_button();
  return 0u;
}

// Stock NR2003.exe 00494EC0: onEvent -> Enter/Escape handling for addybook input & screen
void __fastcall multi_on_event_00494ec0(void *self, void *, const Word *ev) {
  if (!ev)
    return;
  if (ev[0] == 0x0b0bu) {
    const std::uint8_t ch = static_cast<std::uint8_t>(ev[1] & 0xffu);
    if (multi_state.addybook_input_mode != kAddybookInputNone) {
      if (ch == 0x0du) {
        multi_addybook_commit_input();
        return;
      }
      if (ch == 0x1bu) {
        multi_addybook_cancel_input();
        return;
      }
    } else {
      if (ch == 0x1bu) {
        multi_on_back_00494be0(self, nullptr);
        return;
      }
      if (ch == 0x0du && multi_can_advance_005903e0()) {
        multi_on_advance_00494d60(self, nullptr);
        return;
      }
    }
  }
}

// Full stock + UIMPHarness control binding table for multi.win (0073CD48 + 0058B51D)
const menus::WindowDialogBinding multi_controls[] = {
    // Join / Host submenu radio group
    {"radJoinOrHost", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_rad_join_or_host_cb), 0u},

    // Client transport & speed dropdowns
    {"ddnConnectVia", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_connect_via_cb), 0u},
    {"ddnClientSpeeds", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_client_speeds_cb), 0u},

    // Host device checkboxes (chkDevice0..7)
    {"chkDevice0", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 0u},
    {"chkDevice1", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 1u},
    {"chkDevice2", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 2u},
    {"chkDevice3", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 3u},
    {"chkDevice4", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 4u},
    {"chkDevice5", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 5u},
    {"chkDevice6", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 6u},
    {"chkDevice7", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&multi_chk_device_cb), 7u},

    // Host max players dropdowns (ddnMaxPlayers0..7)
    {"ddnMaxPlayers0", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 0u},
    {"ddnMaxPlayers1", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 1u},
    {"ddnMaxPlayers2", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 2u},
    {"ddnMaxPlayers3", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 3u},
    {"ddnMaxPlayers4", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 4u},
    {"ddnMaxPlayers5", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 5u},
    {"ddnMaxPlayers6", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 6u},
    {"ddnMaxPlayers7", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_max_players_0058f290), 7u},

    // Host server speed dropdowns (ddnServerSpeeds0..7)
    {"ddnServerSpeeds0", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 0u},
    {"ddnServerSpeeds1", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 1u},
    {"ddnServerSpeeds2", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 2u},
    {"ddnServerSpeeds3", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 3u},
    {"ddnServerSpeeds4", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 4u},
    {"ddnServerSpeeds5", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 5u},
    {"ddnServerSpeeds6", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 6u},
    {"ddnServerSpeeds7", 0x0aaa4000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_ddn_server_speeds_0058f050), 7u},

    // Address book controls
    {"tblAddressbook", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_tbl_addressbook_select_cb), 0u},
    {"tblAddressbook", 0x0aaa4001u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_tbl_dblclick_00494ea0), 0u},
    {"btnAddybookAdd", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_addybook_add_cb), 0u},
    {"btnAddybookRename", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_addybook_rename_cb), 0u},
    {"btnAddybookDelete", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_addybook_delete_cb), 0u},

    // Local games table & 18 stock sort header buttons (0073CD48[6..25])
    {"tblLocalGames", 0x0aaa4001u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_tbl_dblclick_00494ea0), 0u},
    {"btnDedicatedServer", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 0u},
    {"btnPassword", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 1u},
    {"btnNetworkType", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 2u},
    {"btnHost", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 3u},
    {"btnTrack", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 4u},
    {"btnPlayers", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 5u},
    {"btnRatings", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 6u},
    {"btnLaps", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 7u},
    {"btnDamage", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 8u},
    {"btnYellowFlags", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 9u},
    {"btnFixedSetup", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 10u},
    {"btnHardCoreMode", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 11u},
    {"btnComputerOpponents", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 12u},
    {"btnDrivingMode", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 13u},
    {"btnPitStopFrequency", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 14u},
    {"btnMaxLatency", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 15u},
    {"btnPingSort", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 16u},
    {"btnStatus", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&multi_btn_sort_column_0058fff0), 17u},

    // Host chat / latency / Flipside / Config / overlay buttons
    {"chkLogChat", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_chk_log_chat_00491da0), 0u},
    {"chkMaxLatency", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_chk_max_latency_wired_00495190), 0u},
    {"btnDnMaxLatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_dn_latency_00495210), 0u},
    {"btnUpMaxLatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_up_latency_00495230), 0u},
    {"btnConnectToFlipside", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_flipside_00495460), 0u},
    {"btnMltConfig", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_config_wired_00495250), 0u},
    {"btnMOTDOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_motd_dismiss), 0u},
    {"btnMOTDCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_motd_dismiss), 0u},
    {"btnModemStatusCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_modem_status_cancel), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

ProfileCacheDescriptor multi_cache = {
    "multi.win", nullptr, multi_controls, "multi.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
