extern TextReference custom_resource_file_004c8dc4, language_resource_file_004c8de0,
    language_dll_file_004c8ddc, resource_dll_file_004c8e20;

namespace {

// 004441D0 replaces %FILE% with the original wide option, not the probe bytes.
bool probe_startup_resource_path(CommandRefs& inputs, ResourceReader& reader,
                                 Ref path, const CountedString& filename) {
    if (probe_config_path_00439e50(filename)) return true;
    report_config_file_004441d0(inputs, reader, 0x2348, path);
    return false;
}

void open_startup_resource_collection(ResourceCollection& collection, const CountedString& filename) {
    const ScopedText path{retain(allocate_text([&](void* storage) {
        return construct_counted_text_0041bac0(storage, filename);
    }))};
    using Open = signed char (__thiscall*)(ResourceCollection*, const Ref*);
    method<Open, 4>(&collection)(&collection, &path.object);
}

void read_startup_resource_file(CommandRefs& inputs, Ref& command, const TextReference& key,
                                ResourceReader& reader, ResourceCollection& collection) {
    const ScopedText path{take_empty_startup_option(command, key)};
    if (!field<WORD, 0xc>(path.object)) return;
    const ScopedCountedString filename([&](CountedString& output) {
        copy_text_bytes_0041c0d0(path.object, &output);
    });
    if (probe_startup_resource_path(inputs, reader, path.object, filename.value))
        open_startup_resource_collection(collection, filename.value);
}

// 00447589 / 00447591: custom first, then language.
void __fastcall read_custom_resource_switch_00446610(CommandRefs* inputs, void*, Ref* command) {
    auto& reader = *context_reader(context_004345e0());
    read_startup_resource_file(*inputs, *command, custom_resource_file_004c8dc4, reader, reader.customResources);
}

void __fastcall read_language_resource_switch_00446830(CommandRefs* inputs, void*, Ref* command) {
    auto& reader = *context_reader(context_004345e0());
    read_startup_resource_file(*inputs, *command, language_resource_file_004c8de0, reader, reader.languageResources);
}

// 00447596 / 004475A5 test the ID index count, not the open result.
static_assert(offsetof(ResourceReader, languageResources) + 8 + offsetof(IdIndexTree, count) == 0x70);
static_assert(offsetof(ResourceReader, customResources) + 8 + offsetof(IdIndexTree, count) == 0xc4);
bool legacy_resource_switch_enabled(ResourceCollection& collection) {
    return field<const IdIndexTree, 8>(&collection).count == 0;
}

// 004399A0 searches the entire counted path for its last dot.
void replace_resource_extension_004399a0(CountedString& output, const CountedString& path,
                                         std::string_view name, std::string_view suffix) {
    auto prefix = path.length;
    while (prefix && path.bytes[prefix - 1] != '.') --prefix;
    prefix = prefix ? prefix - 1 : path.length;
    const auto length = std::uint64_t{prefix} + name.size() + suffix.size() + 1;
    if (length > max_string_length) throw_string_length_0048c05b();
    output = {path.allocator, nullptr, 0, 0};
    reserve_counted_string(output, static_cast<DWORD>(length));
    if (prefix) std::memcpy(output.bytes, path.bytes, prefix);
    output.bytes[prefix++] = '.';
    if (!name.empty()) std::memcpy(output.bytes + prefix, name.data(), name.size());
    std::memcpy(output.bytes + prefix + name.size(), suffix.data(), suffix.size());
    output.bytes[length] = 0;
    output.length = static_cast<DWORD>(length);
}

constexpr DWORD resource_timestamp_flags = FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN;

FILETIME read_legacy_resource_time_00439d80(const CountedString& filename) {
    FILETIME modified{};
    if (filename.length) {
        const auto file = CreateFileA(filename.bytes ? filename.bytes : "", 0, FILE_SHARE_READ,
                                      nullptr, OPEN_EXISTING, resource_timestamp_flags, nullptr);
        if (file != INVALID_HANDLE_VALUE) {
            GetFileTime(file, nullptr, nullptr, &modified);
            CloseHandle(file);
        }
    }
    return modified;
}

void write_legacy_resource_time_00439df0(const CountedString& filename, const FILETIME& modified) {
    if (!filename.length) return;
    const auto file = CreateFileA(filename.bytes ? filename.bytes : "", GENERIC_WRITE, FILE_SHARE_READ,
                                  nullptr, OPEN_EXISTING, resource_timestamp_flags, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    SetFileTime(file, nullptr, nullptr, &modified);
    CloseHandle(file);
}

// 00446C63..00446D80 and 00447243..00447360: ignore open status and re-probe
// after attempting deletion. A failed deletion can leave the cache in use.
bool check_legacy_wrs_cache(const CountedString& wrs, const FILETIME& dllTime) {
    if (probe_config_path_00439e50(wrs)) {
        const auto wrsTime = read_legacy_resource_time_00439d80(wrs);
        const auto* const filename = wrs.bytes ? wrs.bytes : "";
        if (wrsTime.dwLowDateTime != dllTime.dwLowDateTime || wrsTime.dwHighDateTime != dllTime.dwHighDateTime) {
            DeleteFileA(filename);
        } else {
            ResourceCollection cache;
            cache.construct_004272a0();
            UpdaterCleanup lifetime{[&] { cache.destroy_00427570(); }};
            {
                const ScopedText path{make_resource_text(filename)};
                open_resource_file_00427880(&cache, nullptr, &path.object);
            }
            const auto version = field<DWORD, 0x4c>(&cache);
            close_resources_004279d0(&cache);
            if (version != 1) DeleteFileA(filename); // 00427B00 returns 1.
        }
    }
    return probe_config_path_00439e50(wrs) != 0;
}

void register_legacy_resource(ResourceCollectionWriter& writer, const LegacyResourceId& id,
                              DWORD type, Ref value, Ref payload = nullptr) {
    const ScopedText name{make_resource_text(id.name)};
    auto* const entry = writer.add_0042a0f0(type, &name.object, &value, payload);
    writer.set_id_0042a3f0(entry, id.destination);
}

// 00467AA0: having a bitmap is enough to register the record.
bool convert_legacy_bitmap_00467aa0(ResourceCollectionWriter& writer, HMODULE module,
                                   const CountedString& output, const LegacyResourceId& id) {
    const auto bitmap = LoadBitmapA(module, MAKEINTRESOURCEA(id.source));
    if (!bitmap) return false;
    const UpdaterCleanup bitmapOwner{[&] { DeleteObject(bitmap); }};
    const auto* const display = field<ImageDisplay*, 0x28>(default_window_0041da50());
    const ScopedText packet{encode_legacy_bmp_004840a0(display->dc, bitmap)};
    const ScopedCountedString path([&](CountedString& file) {
        replace_resource_extension_004399a0(file, output, id.name, ".bmp");
    });
    const ScopedText location{retain(allocate_text([&](void* storage) {
        return construct_counted_text_0041bac0(storage, path.value);
    }))};
    register_legacy_resource(writer, id, 0, location.object, packet.object);
    return true;
}

// 004681A0: update the common logo only until one source succeeds.
void convert_legacy_bitmaps_004681a0(ResourceCollectionWriter& writer, HMODULE module,
                                     const CountedString& output, bool oldSkin) {
    const auto add = [&](LegacyResourceId id) { return convert_legacy_bitmap_00467aa0(writer, module, output, id); };
    constexpr char background[] = "IDB_COMMON_DLG_BACKGROUND";
    constexpr char commonLogo[] = "IDB_COMMON_DLG_GAME_LOGO";
    if (!add({0x515, 0x515, background})) add({0x514, 0x515, background});
    bool haveLogo = !oldSkin && add({0x516, 0x516, commonLogo});
    constexpr LegacyResourceId pageLogos[]{
        {0xd4b, 0xd4b, "IDB_WELCOME_DLG_GAME_LOGO"},
        {0x642, 0x642, "IDB_SELECT_HOST_DLG_GAME_LOGO"},
        {0x89a, 0x89a, "IDB_DOWNLOAD_DLG_GAME_LOGO"},
        {0x10ce, 0x10ce, "IDB_VISIT_HOST_DLG_GAME_LOGO"},
        {0x11fa, 0x11fa, "IDB_OPTIONAL_PATCH_DLG_GAME_LOGO"},
        {0x76e, 0x76e, "IDB_CONFIG_PROXY_DLG_GAME_LOGO"},
    };
    for (const auto& logo : pageLogos) {
        if (add(logo) && !haveLogo) haveLogo = add({logo.source, 0x516, commonLogo});
    }
    add({0xd4a, 0x517, "IDB_COMMON_DLG_MPS_LOGO"});
}

void convert_legacy_text(ResourceCollectionWriter& writer, HMODULE module,
                         const LegacyResourceId& id, bool blendGray = false) {
    const ScopedText value{read_legacy_resource_text(module, id.source, blendGray)};
    if (value.object) register_legacy_resource(writer, id, 1, value.object);
}

void convert_legacy_icon_settings_0046d550(ResourceCollectionWriter& writer, HMODULE module,
                                          const CountedString& output, bool papyrus) {
    constexpr LegacyResourceId mainIcon{0x2710, 11, "IDB_MAIN_ICON"};
    if (const auto icon = LoadIconA(module, MAKEINTRESOURCEA(mainIcon.source))) {
        const UpdaterCleanup iconOwner{[&] { DestroyIcon(icon); }};
        const ScopedText packet{encode_legacy_icon_00467800(
            field<ImageDisplay*, 0x28>(default_window_0041da50()), icon)};
        const ScopedCountedString path([&](CountedString& file) {
            replace_resource_extension_004399a0(file, output, mainIcon.name, ".wim");
        });
        const ScopedText location{retain(allocate_text([&](void* storage) {
            return construct_counted_text_0041bac0(storage, path.value);
        }))};
        register_legacy_resource(writer, mainIcon, 0, location.object, packet.object);
    }
    if (papyrus) {
        const ScopedText zero{make_resource_text("0")};
        register_legacy_resource(writer, {0, 12000, "IDS_OPTION_RESIZEABLE"}, 1, zero.object);
        const ScopedText upperLeft{make_resource_text("UL")};
        register_legacy_resource(writer, {0, 12001, "IDS_OPTION_GAME_LOGO_POS"}, 1, upperLeft.object);
    }
}

// 00467620 tests the lowercase full path, not only the last component.
bool legacy_resource_path_contains(const CountedString& path, std::string_view name) {
    const std::string_view source{path.bytes ? path.bytes : "", path.length};
    return std::search(source.begin(), source.end(), name.begin(), name.end(), [](char left, char right) {
        return fold_startup_option(static_cast<unsigned char>(left)) == static_cast<unsigned char>(right);
    }) != source.end();
}

bool convert_legacy_resource_0046d7d0(ResourceCollectionWriter& writer, const CountedString& source,
                                      const CountedString& output) {
    const bool oldSkin = legacy_resource_path_contains(source, "eeskin.dll");
    const bool papyrus = legacy_resource_path_contains(source, "papyres.dll");
    const auto module = LoadLibraryA(source.bytes ? source.bytes : "");
    if (!module) return false;
    const UpdaterCleanup moduleOwner{[&] { FreeLibrary(module); }};
    {
        const ScopedText path{retain(allocate_text([&](void* storage) {
            return construct_counted_text_0041bac0(storage, output);
        }))};
        if (!writer.prepare_00428bf0(&path.object)) return false;
    }
    convert_legacy_bitmaps_004681a0(writer, module, output, oldSkin);
    for (const auto& id : legacyTextIds) convert_legacy_text(writer, module, id);
    for (const auto& id : legacyPaletteIds) convert_legacy_text(writer, module, id);
    convert_legacy_text(writer, module, legacyGrayText, true);
    convert_legacy_icon_settings_0046d550(writer, module, output, papyrus);
    writer.save_00428da0();
    writer.close_00428d70();
    const ScopedText header{writer.header_path_004291a0()};
    const ScopedCountedString filename([&](CountedString& value) { copy_text_bytes_0041c0d0(header.object, &value); });
    DeleteFileA(filename.value.bytes ? filename.value.bytes : "");
    return true;
}

// 00446A50 and 00447030 use the same converter and re-probe the same path.
void read_legacy_resource_switch(CommandRefs& inputs, Ref& command, const TextReference& key,
                                 ResourceReader& reader, ResourceCollection& collection) {
    const ScopedText path{take_empty_startup_option(command, key)};
    if (!field<WORD, 0xc>(path.object)) return;
    const ScopedCountedString dll([&](CountedString& value) { copy_text_bytes_0041c0d0(path.object, &value); });
    if (!probe_startup_resource_path(inputs, reader, path.object, dll.value)) return;
    const auto timestamp = read_legacy_resource_time_00439d80(dll.value);
    const ScopedCountedString output([&](CountedString& value) {
        replace_resource_extension_004399a0(value, dll.value, {}, "wrs");
    });
    if (!check_legacy_wrs_cache(output.value, timestamp)) {
        startup_log_00439070("Translating old DLL to new WRS: %s\n", dll.value.bytes ? dll.value.bytes : "");
        ResourceCollectionWriter writer;
        convert_legacy_resource_0046d7d0(writer, dll.value, output.value);
        write_legacy_resource_time_00439df0(output.value, timestamp);
    }
    open_startup_resource_collection(collection, output.value);
}

void read_resource_switches_00447570(CommandRefs* inputs, Ref* command) {
    auto& reader = *context_reader(context_004345e0());
    read_custom_resource_switch_00446610(inputs, nullptr, command);
    read_language_resource_switch_00446830(inputs, nullptr, command);
    if (legacy_resource_switch_enabled(reader.languageResources))
        read_legacy_resource_switch(*inputs, *command, language_dll_file_004c8ddc, reader, reader.languageResources);
    if (legacy_resource_switch_enabled(reader.customResources))
        read_legacy_resource_switch(*inputs, *command, resource_dll_file_004c8e20, reader, reader.customResources);
}

} // namespace
