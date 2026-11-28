// Private SierraUp help file options and page callbacks.
extern TextReference welcome_help_file_004c8dd0, version_check_help_file_004c8e60,
    optional_patch_help_file_004c8dd4, select_help_file_004c8e3c,
    proxy_help_file_004c8e40, download_help_file_004c8e34,
    visit_host_help_file_004c8e10, help_executable_004c8e00;

namespace {
using HelpCallback = void (__cdecl*)();
enum class HelpPage : DWORD {
    welcome = 1, proxy, motd, versionCheck, optionalPatch, patchDetails, select, download, visitHost,
};

// 004C8D5C..004C8D7C, in controller page order. MOTD and patch details
// have native slots, but no writer in the help file options.
HelpCallback pageHelpCallbacks[static_cast<DWORD>(HelpPage::visitHost)]{};

HelpCallback page_help_callback(HelpPage page) {
    const auto index = static_cast<DWORD>(page) - 1u;
    return index < std::size(pageHelpCallbacks) ? pageHelpCallbacks[index] : nullptr;
}

// 00432270 builds an unquoted ANSI command and accepts WinExec results >= 32.
void open_help_file_00432270(const CountedString& path) {
    const ScopedCountedString editor([&](CountedString& value) {
        copy_resource_context_string(value, startup_text_004c8ad8); // 00432560
    });
    constexpr char notepad[] = "notepad.exe";
    const std::string_view filename(path.bytes ? path.bytes : "");
    char command[MAX_PATH];
    // The stock buffer is MAX_PATH. Keep the full command if it does not fit.
    ScopedCountedString extended([](CountedString& value) { value = {}; });
    const auto launch = [&](std::string_view executable) {
        const auto length = executable.size() + 1 + filename.size();
        char* text = command;
        if (length >= sizeof command) {
            reserve_counted_string(extended.value, static_cast<DWORD>(length));
            text = extended.value.bytes;
        }
        std::memcpy(text, executable.data(), executable.size());
        text[executable.size()] = ' ';
        std::memcpy(text + executable.size() + 1, filename.data(), filename.size());
        text[length] = '\0';
        return WinExec(text, SW_SHOW) >= 32;
    };
    if (launch(editor.value.length ? (editor.value.bytes ? editor.value.bytes : "") : notepad)) return;
    // 00432344 passes the counted object, not its byte pointer, to the
    // fallback %s. Use the path bytes instead of reading an invalid pointer.
    if (launch(notepad)) return;

    auto& reader = *context_reader(context_004345e0());
    ScopedText message{nullptr};
    reader.get_resource_text_0042f210(&message.object, 0xc84);
    {
        const ScopedText filenameText{retain(allocate_text([&](void* storage) {
            return construct_counted_text_0041bac0(storage, path);
        }))};
        const ScopedText token{make_resource_text("%FILE%")};
        replace_resource_text_0043ac70(&message.object, &token.object, &filenameText.object);
    }
    ScopedText caption{nullptr};
    reader.get_resource_text_0042f210(&caption.object, 0x237c);
    const auto page = current_update_page(get_update_control_00442230());
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr));
    show_startup_message_00439110(window, &message.object, &caption.object, 1);
}

template<CountedString& Path>
void __cdecl show_page_help() {
    const ScopedCountedString path([](CountedString& value) { copy_resource_context_string(value, Path); });
    open_help_file_00432270(path.value);
}

struct HelpFileOption {
    const TextReference& key;
    CountedString& path;
    HelpPage page;
    HelpCallback callback;
};

template<CountedString& Path>
constexpr HelpFileOption help_file_option(const TextReference& key, HelpPage page) {
    return {key, Path, page, show_page_help<Path>};
}

constexpr HelpFileOption helpFileOptions[] = {
    // Native setter / callback / callback slot, in 00445480 lookup order.
    help_file_option<startup_text_004c8a68>(welcome_help_file_004c8dd0, HelpPage::welcome),           // 00432850 / 004326A0 / 004C8D5C
    help_file_option<startup_text_004c8a78>(version_check_help_file_004c8e60, HelpPage::versionCheck), // 00432E70 / 00432CC0 / 004C8D68
    help_file_option<startup_text_004c8ac8>(optional_patch_help_file_004c8dd4, HelpPage::optionalPatch), // 00433180 / 00432FD0 / 004C8D6C
    help_file_option<startup_text_004c8aa8>(select_help_file_004c8e3c, HelpPage::select),             // 00433490 / 004332E0 / 004C8D74
    help_file_option<startup_text_004c8a98>(proxy_help_file_004c8e40, HelpPage::proxy),               // 00432B60 / 004329B0 / 004C8D60
    help_file_option<startup_text_004c8ab8>(download_help_file_004c8e34, HelpPage::download),         // 004337A0 / 004335F0 / 004C8D78
    help_file_option<startup_text_004c8ae8>(visit_host_help_file_004c8e10, HelpPage::visitHost),      // 00433AB0 / 00433900 / 004C8D7C
};

void set_help_file(const HelpFileOption& option, const CountedString& path) {
    assign_string_00404580(option.path, path, 0, 0xffffffffu);
    pageHelpCallbacks[static_cast<DWORD>(option.page) - 1u] = option.callback;
}

void __fastcall dispatch_page_help_004431e0(Ref control, void*) {
    if (const auto callback = page_help_callback(static_cast<HelpPage>(field<DWORD, 0x94>(control)))) callback();
}

[[maybe_unused]] BYTE __fastcall handle_page_help_press_00459b20(Ref page, void*, Ref event) {
    if (field<DWORD, 0x14>(event) != 0xf) return 0;
    dispatch_page_help_004431e0(field<Ref, 8>(page), nullptr);
    return 1;
}
} // namespace

// 00445480. Missing or empty options leave the path and callback unchanged.
void __fastcall read_help_switches_00445480(CommandRefs* inputs, void*, Ref* commandLine) {
    auto& reader = *context_reader(context_004345e0());
    for (const auto& option : helpFileOptions) {
        const ScopedText text{take_empty_startup_option(*commandLine, option.key)};
        if (!field<WORD, 0xc>(text.object)) continue;
        {
            const ScopedCountedString path([&](CountedString& value) { copy_text_bytes_0041c0d0(text.object, &value); });
            if (probe_config_path_00439e50(path.value)) {
                set_help_file(option, path.value);
                continue;
            }
        }
        report_config_file_004441d0(*inputs, reader, 0x2345, text.object);
    }
    const ScopedText editor{take_empty_startup_option(*commandLine, help_executable_004c8e00)};
    if (field<WORD, 0xc>(editor.object)) assign_startup_string(startup_text_004c8ad8, editor.object);
}
