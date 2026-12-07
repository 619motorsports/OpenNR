#include "../platform/msvc_alias.h"
#include "core/car_resources.h"
#include "core/crt_error_text.h"
#include "core/crt_startup.h"
#include "core/session_race_cleanup.h"
#include "core/task_thread.h"
#include "graphics/renderer_appearance.h"
#include "graphics/renderer_texture_callers.h"
#include "graphics/renderer_texture_descriptor.h"
#include "graphics/surface_conversion.h"
#include "runtime/rts.h"

#include <cstring>
#include <new>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/server_startup_image.h"
#include "graphics/startup_image_decode.h"

namespace nr2003::server {
extern void *renderer_00f5d8e4;
extern const std::uint16_t *volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
extern volatile std::uint32_t crt_decimal_point_0075c4d0;
using BumpMapCrtCallback = void(__cdecl *)();
extern BumpMapCrtCallback volatile crt_float_entries_0075c4d8[6];
int __cdecl crt_classify_006cb68b(int, int);
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
std::int32_t __cdecl register_exit_006c4a50(BumpMapCrtCallback);
bool __cdecl release_resource_005d3970(core::ReferenceResource *);
} // namespace nr2003::server
#else
#include "core/crt_locale.h"
#include "core/player_directory.h"
#include "core/series_profiles.h"
#include "core/series_selection.h"
#include "graphics/main_image.h"
#include "menus/bff_input.h"
#endif

namespace nr2003::track_bump_map_detail {
namespace {
using core::SessionRaceTree;
using menus::RendererAppearance;
using menus::RendererTextureDescriptor;
using menus::ResourceNodeBase;
using nr::graphics::PixelSurface;

#pragma pack(push, 1)
struct BumpMapRecord {
  char name[256];
  char filename[256];
  float parameters[3];
  std::int32_t index;
  std::uint8_t shared_directory;
  void *texture;
};
#pragma pack(pop)

struct BumpMapNode {
  ResourceNodeBase links;
  BumpMapRecord *record;
};

NR_ASSERT_LAYOUT_32((offsetof(BumpMapRecord, filename) == 0x100 &&
              offsetof(BumpMapRecord, parameters) == 0x200 &&
              offsetof(BumpMapRecord, index) == 0x20c &&
              offsetof(BumpMapRecord, shared_directory) == 0x210 &&
              offsetof(BumpMapRecord, texture) == 0x211 &&
              sizeof(BumpMapRecord) == 0x215), "");
NR_ASSERT_LAYOUT_32((offsetof(BumpMapNode, record) == 0x10 &&
              sizeof(BumpMapNode) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionRaceTree, sentinel) +
                  offsetof(ResourceNodeBase, left) ==
              0x0c), "");

#if defined(NR2003_SERVER_FOREGROUND)
SessionRaceTree &primary_tree() {
  return server::session_race_primary_00d7bbb8;
}
SessionRaceTree &secondary_tree() {
  return server::session_race_secondary_00d7bba4;
}
volatile std::uint8_t &active_index() {
  return server::session_race_active_00d7bbcc;
}
constexpr auto compare_names = server::compare_strings_006c6040;
constexpr auto release_texture = server::release_resource_005d3970;
constexpr auto register_exit = server::register_exit_006c4a50;
constexpr auto &renderer_slot = server::renderer_00f5d8e4;
constexpr auto create_descriptor = server::create_texture_descriptor_005d8210;
constexpr auto load_texture = server::load_texture_file_005d36c0;
using TextureFile = ::PapyFile;
constexpr auto release_surface = server::release_startup_surface_005eb550;

std::int32_t create_surface(void **output, std::uint32_t format,
                            std::int32_t width, std::int32_t height) {
  return graphics::detail::create_surface(
      output, format, width, height, server::startup_surface_bytes_00f6d8f4);
}

constexpr auto retain_texture = server::retain_graphics_object_005d3960;

template <int Mask> int classify_character(int character) {
  if (server::crt_character_width_0075c4cc > 1)
    return server::crt_classify_006cb68b(character, Mask);
  const auto address =
      reinterpret_cast<std::uintptr_t>(server::crt_ctype_0075c2c0) +
      2u * static_cast<std::uint32_t>(character);
  if constexpr (Mask > 0xff)
    return *reinterpret_cast<const volatile std::uint16_t *>(address) & Mask;
  else
    return *reinterpret_cast<const volatile std::uint8_t *>(address) & Mask;
}

// Server 006C45D9/006CAB5B, restricted to the two formats used by the index.
// The scan sees the whole C string, not a line cut at CR or LF.
class IndexScan {
public:
  explicit IndexScan(const char *text)
      : next_(text), end_(text + core::crt_strlen_006cbb00(text)) {
    read();
  }

  bool string(char *output) {
    skip_space();
    auto *const start = output;
    // The narrow %s set at 0075C2B0 is fixed, unlike its leading whitespace
    // check.
    while (character_ != -1 && character_ != ' ' &&
           (character_ < '\t' || character_ > '\r')) {
      *output++ = static_cast<char>(character_);
      read();
    }
    if (output == start)
      return false;
    *output = '\0';
    return true;
  }

  bool integer(std::int32_t &output) {
    skip_space();
    const bool negative = character_ == '-';
    if (negative || character_ == '+')
      read();
    if (!classify_character<4>(character_))
      return false;
    std::uint32_t number = 0;
    do {
      number = number * 10u + static_cast<std::uint32_t>(character_ - '0');
      read();
    } while (classify_character<4>(character_));
    output = static_cast<std::int32_t>(negative ? 0u - number : number);
    return true;
  }

  bool floating(float &output) {
    skip_space();
    char token[352];
    auto *tail = token;
    if (character_ == '-')
      *tail++ = '-';
    if (character_ == '-' || character_ == '+')
      read();
    std::uint32_t width = 349;
    bool matched = false;
    const auto digits = [&] {
      while (classify_character<4>(character_) && width-- != 0) {
        *tail++ = static_cast<char>(character_);
        matched = true;
        read();
      }
    };
    const auto decimal = [] {
      return *reinterpret_cast<const volatile std::uint8_t *>(
          &server::crt_decimal_point_0075c4d0);
    };
    digits();
    if (static_cast<std::uint8_t>(character_) == decimal() && width-- != 0) {
      read();
      *tail++ = static_cast<char>(decimal());
      digits();
    }
    if (matched && (character_ == 'e' || character_ == 'E') && width-- != 0) {
      *tail++ = 'e';
      read();
      if (character_ == '-')
        *tail++ = '-';
      if (character_ == '-' || character_ == '+') {
        if (width-- != 0)
          read();
        else
          width = 0;
      }
      digits();
    }
    if (!matched)
      return false;
    *tail = '\0';
    using Assign = void(__cdecl *)(int, void *, const char *);
    reinterpret_cast<Assign>(server::crt_float_entries_0075c4d8[2])(0, &output,
                                                                    token);
    return true;
  }

private:
  const char *next_;
  const char *const end_;
  int character_;

  void read() {
    character_ = next_ == end_ ? -1 : static_cast<unsigned char>(*next_++);
  }
  void skip_space() {
    while (classify_character<8>(character_))
      read();
  }
};

bool line_start(int character) {
  // Server 006C4831, followed by 006C4809 if needed.
  return classify_character<0x107>(character) != 0 ||
         classify_character<0x10>(character) != 0;
}
#else
SessionRaceTree &primary_tree() { return core::session_race_primary_00d7cb48; }
SessionRaceTree &secondary_tree() {
  return core::session_race_secondary_00d7cb34;
}
volatile std::uint8_t &active_index() {
  return core::session_race_active_00d7cb5c;
}
constexpr auto compare_names = core::compare_strings_006c6530;
constexpr auto release_texture = core::release_resource_005d3e60;
constexpr auto register_exit = core::register_exit_006c4f40;
constexpr auto &renderer_slot = menus::renderer_00f5e874;
constexpr auto create_descriptor = menus::create_texture_descriptor_005d8700;
constexpr auto load_texture = menus::load_texture_file_005d3bb0;
using TextureFile = menus::PapyFile;
constexpr auto create_surface = menus::create_main_surface_005eaa10;
constexpr auto release_surface = menus::release_main_surface_005eba40;
constexpr auto retain_texture = menus::retain_graphics_object_005d3e50;

// Main 006C4CF9. The single-byte path reads only the low byte of the table
// entry.
std::uint32_t __cdecl is_punctuation_006c4cf9(int character) {
  if (core::multibyte_width_0075d45c > 1)
    return core::classify_character_006cbb7b(character, 0x10);
  const auto address =
      reinterpret_cast<std::uintptr_t>(core::ctype_table_0075d250) +
      2u * static_cast<std::uint32_t>(character);
  return *reinterpret_cast<const volatile std::uint8_t *>(address) & 0x10;
}

bool line_start(int character) {
  return core::is_alnum_006c4d21(character) != 0 ||
         is_punctuation_006c4cf9(character) != 0;
}
#endif

// CRT destructors 00586AB0/00586B10 and 005865C0/00586620 clear the roots and
// counts only.
void __cdecl clear_primary_tree() {
  *static_cast<ResourceNodeBase *volatile *>(&primary_tree().sentinel.left) =
      nullptr;
  primary_tree().count = 0;
}

void __cdecl clear_secondary_tree() {
  *static_cast<ResourceNodeBase *volatile *>(&secondary_tree().sentinel.left) =
      nullptr;
  secondary_tree().count = 0;
}

// Main 00586A70/00586AD0 and Server 00586580/005865E0 construct the same
// sentinel layout.
void initialize_tree(SessionRaceTree &tree, void(__cdecl *finish)()) {
  auto &sentinel = static_cast<volatile ResourceNodeBase &>(tree.sentinel);
  sentinel.parent = &tree.sentinel;
  tree.count = 0;
  sentinel.color = 0;
  sentinel.left = nullptr;
  sentinel.right = nullptr;
  register_exit(finish);
}

// 00586E70 / 00586980. The loader ignores this status and still attempts to
// open the index.
std::int32_t __cdecl change_to_track_directory(const char *name) {
  return ::fileChDir(::fileGetHomeDir()) != 0 && ::fileChDir("tracks") != 0 &&
         ::fileChDir(name) != 0;
}

// 00587390 / 00586EA0. A failed lookup returns this tree's sentinel, not null.
ResourceNodeBase *tree_end(SessionRaceTree &tree) { return &tree.sentinel; }

const char *node_name(ResourceNodeBase *node) {
  return reinterpret_cast<const char *>(
      reinterpret_cast<BumpMapNode *>(node)->record);
}

// 005873A0 / 00586EB0. Keep both argument orders of the case-insensitive
// comparison.
ResourceNodeBase *find_record(SessionRaceTree &tree, const char *name) {
  ResourceNodeBase *candidate = nullptr;
  for (auto *node = tree.sentinel.left; node;) {
    if (compare_names(node_name(node), name) < 0)
      node = node->right;
    else {
      candidate = node;
      node = node->left;
    }
  }
  return candidate && compare_names(name, node_name(candidate)) >= 0
             ? candidate
             : tree_end(tree);
}

// Main 005D5090 / Server 005D4BA0 use this slot as a gate; the converter reads
// it again.
std::uint32_t bump_format() {
  auto *const renderer = static_cast<void *volatile &>(renderer_slot);
  using GetFormat = std::uint32_t(__thiscall *)(void *);
  const auto table = *static_cast<void ***>(renderer);
  return reinterpret_cast<GetFormat>(table[0x1ac / sizeof(void *)])(renderer);
}

// Main 005ED190..005ED4F5 / Server 005ECCA0..005ED005.
// These converters advance through packed pixels, not the surface stride.
template <std::uint32_t Format>
PixelSurface *convert_bump_surface(const PixelSurface &source) {
  void *allocation = nullptr;
  if (create_surface(&allocation, Format, source.width, source.height) == 0)
    return nullptr;
  auto *const surface = static_cast<PixelSurface *>(allocation);
  const auto *pixel = source.pixels;
  auto *output = surface->pixels;
  for (std::int32_t y = 0; y < source.height; ++y) {
    for (std::int32_t x = 0; x < source.width; ++x, pixel += 4) {
      if constexpr (Format == 13) {
        const auto u = static_cast<std::uint32_t>((pixel[2] - 127) >> 3) & 31u;
        const auto v = static_cast<std::uint32_t>((pixel[1] - 127) >> 3) & 31u;
        const auto luminance = static_cast<std::uint32_t>(pixel[3] >> 2);
        const auto packed =
            static_cast<std::uint16_t>((luminance << 10) | (v << 5) | u);
        std::memcpy(output, &packed, sizeof(packed));
        output += 2;
      } else {
        *output++ = static_cast<std::uint8_t>(pixel[2] - 127);
        *output++ = static_cast<std::uint8_t>(pixel[1] - 127);
        if constexpr (Format == 14) {
          *output++ = pixel[3];
          *output++ = 0;
        } else if constexpr (Format == 15) {
          *output++ = 0xff;
        } else if constexpr (Format == 16) {
          *output++ = 0xff;
          *output++ = pixel[3];
        }
      }
    }
  }
  return surface;
}

PixelSurface *convert_bump_surface(const PixelSurface &source,
                                   std::uint32_t format) {
  if (source.format != 7)
    return nullptr;
  switch (format) {
  case 1:
    return convert_bump_surface<12>(source);
  case 2:
    return convert_bump_surface<13>(source);
  case 3:
    return convert_bump_surface<14>(source);
  case 4:
    return convert_bump_surface<15>(source);
  case 5:
    return convert_bump_surface<16>(source);
  case 6:
    return convert_bump_surface<17>(source);
  default:
    return nullptr;
  }
}

// Main 005EA4F0 / Server 005EA000 replace nothing until every level converts.
bool convert_bump_image(void *object) {
  const auto format = bump_format();
  if (format == 0)
    return false;
  auto *const image = static_cast<volatile nr::graphics::SurfaceSet *>(object);
  const auto count = image->count;
  if (count <= 0 || count > 32)
    return false;

  PixelSurface *converted[32];
  for (std::int32_t i = 0; i < image->count; ++i) {
    converted[i] = convert_bump_surface(*image->surfaces[i], format);
    if (!converted[i]) {
      for (std::int32_t j = 0; j < i; ++j)
        release_surface(converted[j]);
      return false;
    }
  }
  for (std::int32_t i = 0; i < image->count; ++i) {
    release_surface(image->surfaces[i]);
    image->surfaces[i] = converted[i];
  }
  return true;
}

void publish_bump_map(RendererAppearance &appearance,
                      RendererTextureDescriptor &descriptor,
                      BumpMapRecord &record, std::int32_t index,
                      const float (&scales)[3]) {
  auto &cached = static_cast<volatile BumpMapRecord &>(record).texture;
  retain_texture(cached);
  descriptor.image = cached;
  appearance.environment_index = index;
  appearance.bump_map = &descriptor;
  appearance.forced_bumpmap = 1;
  std::memcpy(&appearance.embm_texcoord_scale, scales, sizeof(scales));
}

// Main 00587010..005872C8 / Server 00586B20..00586DD8.
void assign_bump_map(void *object) {
  if (bump_format() == 0)
    return;
  auto &appearance = *static_cast<RendererAppearance *>(object);
  const auto *const base =
      static_cast<const RendererTextureDescriptor *>(appearance.base_texture);
  const auto *const filename = base ? base->filename : nullptr;
  if (!filename)
    return;

  auto &tree = base->flag_14 != 0 ? secondary_tree() : primary_tree();
  // 00587300 / 00586E10 copy 255 bytes. The lookup uses only the name.
  char key[256];
  core::copy_n_006c4b00(key, filename, 0xff);
  auto *const node = find_record(tree, key);
  if (node == tree_end(tree))
    return;
  auto &record = *reinterpret_cast<BumpMapNode *>(node)->record;
  const auto shared = record.shared_directory;
  const auto index = record.index;
  float scales[3];
  std::memcpy(scales, record.parameters, sizeof(scales));
  const bool cached = record.texture != nullptr;
  if (!cached && index < 0)
    return;

  auto *const descriptor =
      static_cast<RendererTextureDescriptor *>(create_descriptor());
  if (!descriptor)
    return;
  using SetFilename = std::uint32_t(__fastcall *)(void *, void *, const char *);
  auto *const table = descriptor->base.table;
  reinterpret_cast<SetFilename>(table[7])(descriptor, table, record.filename);
  if (cached) {
    descriptor->flag_15 = 0;
    descriptor->flag_14 = shared;
    publish_bump_map(appearance, *descriptor, record, index, scales);
    return;
  }
  descriptor->flag_14 = shared;

  if (shared != 0) {
    ::filePushDir();
    change_to_track_directory("shared");
  }
  ::PapyFile *file;
  if (::libfileOpenRead(&file, record.filename) == 1) {
    if (load_texture(reinterpret_cast<TextureFile *>(file), &record.texture, 0,
                     0, 1) != 1) {
      PersistentObject::release(
          reinterpret_cast<PersistentObject *>(descriptor));
    } else if (convert_bump_image(record.texture)) {
      publish_bump_map(appearance, *descriptor, record, index, scales);
    } else {
      // A conversion failure releases the cached image, not the descriptor.
      release_texture(static_cast<core::ReferenceResource *>(record.texture));
      record.texture = nullptr;
    }
    ::fileClose(file);
  } else {
    PersistentObject::release(reinterpret_cast<PersistentObject *>(descriptor));
  }
  if (shared != 0)
    ::filePopDir();
}

// 005872D0 / 00586DE0. The alternate-tree duplicate path inlines these same
// actions.
BumpMapRecord *__fastcall delete_record(BumpMapRecord *record, void *,
                                        std::uint8_t flags) {
  if (auto *const texture =
          static_cast<core::ReferenceResource *>(record->texture))
    release_texture(texture);
  if (flags & 1u)
    ::_memFree(record);
  return record;
}

void balance_inserted_node(SessionRaceTree &tree, ResourceNodeBase *node) {
  while (node->parent != tree_end(tree) && node->parent->color == 1) {
    auto *const parent = node->parent;
    auto *const grandparent = parent->parent;
    const bool left = parent == grandparent->left;
    auto *const uncle = left ? grandparent->right : grandparent->left;
    if (uncle && uncle->color == 1) {
      parent->color = 0;
      uncle->color = 0;
      grandparent->color = 1;
      node = grandparent;
    } else {
      if (node == (left ? parent->right : parent->left)) {
        node = parent;
        if (left)
          menus::rotate_left_0045bad0(node);
        else
          menus::rotate_right_0045bb10(node);
      }
      node->parent->color = 0;
      node->parent->parent->color = 1;
      if (left)
        menus::rotate_right_0045bb10(node->parent->parent);
      else
        menus::rotate_left_0045bad0(node->parent->parent);
    }
  }
  tree.sentinel.left->color = 0;
  tree.count = tree.count + 1u;
}

// 00587410 / 00586F20. Node allocation does not take ownership on failure.
ResourceNodeBase *insert_record(SessionRaceTree &tree, BumpMapRecord *record) {
#if defined(NR2003_SERVER_FOREGROUND)
  server::session_race_allocator_00587210();
  // Server 0045BAA0 ignores the allocator receiver, count and "Node" label.
  void *allocation = nullptr;
  if (::_memAlloc(&allocation, sizeof(BumpMapNode)) == 0 || !allocation)
    return tree_end(tree);
#else
  auto *const pool =
      static_cast<std::uint8_t *>(core::session_race_allocator_00587700());
  auto *const allocator =
      reinterpret_cast<menus::ResourceNodeAllocator *>(pool + 0x14);
  void *const allocation = allocator->allocate_0045baa0(
      sizeof(BumpMapNode), 1, menus::node_allocation_name_0073473c);
  if (!allocation)
    return tree_end(tree);
#endif
  auto *const node = ::new (allocation) BumpMapNode;
  menus::initialize_node_base_0045b1f0(&node->links);
  node->record = record;
  auto *parent = tree_end(tree);
  auto **child = &parent->left;
  const auto *const name = reinterpret_cast<const char *>(record);
  while (*child) {
    parent = *child;
    child = compare_names(name, node_name(parent)) < 0 ? &parent->left
                                                       : &parent->right;
  }
  node->links.parent = parent;
  *child = &node->links;
  node->links.color = 1;
  balance_inserted_node(tree, &node->links);
  return &node->links;
}

void scan_header(const char *line, std::int32_t &value) {
  char name[32];
#if defined(NR2003_SERVER_FOREGROUND)
  IndexScan scan(line);
  if (scan.string(name))
    scan.integer(value);
#else
  core::scan_006c4ac9(line, "%s %d", name, &value);
#endif
}

void scan_record(const char *line) {
  char name[256], filename[256];
  std::int32_t alternate, shared_directory, index;
  float parameters[3];
#if defined(NR2003_SERVER_FOREGROUND)
  IndexScan scan(line);
  if (!scan.string(name) || !scan.integer(alternate) ||
      !scan.string(filename) || !scan.integer(shared_directory) ||
      !scan.floating(parameters[0]) || !scan.floating(parameters[1]) ||
      !scan.floating(parameters[2]) || !scan.integer(index))
    return;
#else
  if (core::scan_006c4ac9(line, "%s %d %s %d %f %f %f %d", name, &alternate,
                          filename, &shared_directory, &parameters[0],
                          &parameters[1], &parameters[2], &index) != 8)
    return;
#endif
  if (index < 0 || index >= 16)
    return;
  const bool in_shared_directory = shared_directory != 0;
  const bool use_secondary_tree = alternate != 0;

  void *allocation;
  BumpMapRecord *record = nullptr;
  if (::_memAlloc(&allocation, sizeof(BumpMapRecord)) != 0 && allocation) {
    record = ::new (allocation) BumpMapRecord;
    std::memcpy(record->parameters, parameters, sizeof(parameters));
    record->index = index;
    record->shared_directory = in_shared_directory;
    record->texture = nullptr;
    // Both copies leave byte 255 of the destination untouched.
    core::copy_n_006c4b00(record->name, name, 0xff);
    core::copy_n_006c4b00(record->filename, filename, 0xff);
  }
  auto &tree = use_secondary_tree ? secondary_tree() : primary_tree();
  if (find_record(tree, reinterpret_cast<const char *>(record)) ==
      tree_end(tree))
    insert_record(tree, record);
  else if (record)
    delete_record(record, nullptr, 1);
}

bool line_break(char character) {
  return character == '\r' || character == '\n';
}

void parse_index(const char *bytes, std::int32_t size) {
  std::int32_t header = -1;
  std::int32_t cursor = 0;
  while (cursor < size) {
    while (cursor < size &&
           !line_start(static_cast<signed char>(bytes[cursor])))
      ++cursor;
    if (cursor == size)
      break;
    const auto *const line = bytes + cursor;
    while (cursor < size && !line_break(bytes[cursor]))
      ++cursor;
    while (cursor < size && line_break(bytes[cursor]))
      ++cursor;
    if (*line == ';')
      continue;
    if (*line == '#')
      scan_header(line, header);
    else if (header == 0)
      scan_record(line);
  }
}

// The active byte is set after the directory pop, even after open, allocation
// or read failure.
void load_index() {
  if (active_index() != 0)
    return;
  ::filePushDir();
  change_to_track_directory("shared");
  PapyFile *file;
  if (::libfileOpenRead(&file, "trkembm.inf") == 1) {
    const auto size = ::fileSize(file);
    void *buffer;
    if (size != 0 && ::_memAlloc(&buffer, size) != 0 && buffer) {
      if (::_fileReadExact(file, buffer, size) != 0)
        parse_index(static_cast<const char *>(buffer),
                    static_cast<std::int32_t>(size));
      ::_memFree(buffer);
    }
    ::fileClose(file);
  }
  ::filePopDir();
  active_index() = 1;
}
} // namespace
} // namespace nr2003::track_bump_map_detail

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __cdecl cpp_initializer_00586570() {
  using namespace track_bump_map_detail;
  initialize_tree(primary_tree(), clear_primary_tree);
}
void __cdecl cpp_initializer_005865d0() {
  using namespace track_bump_map_detail;
  initialize_tree(secondary_tree(), clear_secondary_tree);
}
void __cdecl load_track_bump_map_index_00586630() {
  track_bump_map_detail::load_index();
}
void __cdecl assign_track_bump_map_00586b20(void *appearance) {
  track_bump_map_detail::assign_bump_map(appearance);
}
} // namespace nr2003::server
#else
namespace nr2003::core {
void __cdecl cpp_initializer_00586a60() {
  using namespace track_bump_map_detail;
  initialize_tree(primary_tree(), clear_primary_tree);
}
void __cdecl cpp_initializer_00586ac0() {
  using namespace track_bump_map_detail;
  initialize_tree(secondary_tree(), clear_secondary_tree);
}
} // namespace nr2003::core
namespace nr::physics {
void __cdecl load_track_bump_map_index_00586b20() {
  nr2003::track_bump_map_detail::load_index();
}
void __cdecl assign_track_bump_map_00587010(void *appearance) {
  nr2003::track_bump_map_detail::assign_bump_map(appearance);
}
} // namespace nr::physics
#endif
