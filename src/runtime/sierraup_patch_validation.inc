namespace {

const char* patch_path_bytes(const CountedString& path) { return path.bytes ? path.bytes : ""; }

void append_download_path(CountedString& path, const char* suffix, DWORD length) {
    if (!length) return;
    if (length > max_string_length - path.length) throw_string_length_0048c05b();
    const auto end = path.length + length;
    reserve_counted_string(path, end);
    std::memcpy(path.bytes + path.length, suffix, length);
    path.bytes[end] = '\0';
    path.length = end;
}

// 0042DF70 concatenates the configured directory and PatchSettings.cfg as-is.
void copy_download_profile_path(CountedString& value, const UpdaterContext* context) {
    copy_resource_context_string(value, context->configuration[2]);
    const auto& filename = patch_settings_path_004c8a58;
    append_download_path(value, patch_path_bytes(filename), filename.length);
}

DWORD get_download_file_size_00439d20(const CountedString& path) {
    return path.length ? sierra_pt::patchFileSize_100141f0(path.bytes) : 0;
}

class PatchChecksumWork final : public WONAPI::RefCount {
public:
    explicit PatchChecksumWork(const CountedString& source) {
        copy_resource_context_string(path, source);
    }
    ~PatchChecksumWork() noexcept(false) override { release_string(path); } // 00457DF0

    CountedString path;
    volatile BYTE canceled = 0;
    DWORD checksum = 0;
};
static_assert(sizeof(PatchChecksumWork) == 0x20 && offsetof(PatchChecksumWork, canceled) == 0x18);

// 004A9640 owns the work until the modal loop sees the result on the UI thread.
class PatchChecksumComplete final : public WONAPI::WindowEventBase {
public:
    explicit PatchChecksumComplete(Ref work) : work_(retain(work)) {}
    ~PatchChecksumComplete() noexcept(false) override { release(work_); } // 004578D0
    void deliver() override { // 00457890
        if (!reinterpret_cast<PatchChecksumWork*>(work_)->canceled) {
            finish_modal_loop_0041fb20(window_manager_004c897c, nullptr, 6, nullptr, nullptr);
        }
    }
private:
    Ref work_;
};
static_assert(sizeof(PatchChecksumComplete) == 0x14);

unsigned __stdcall check_patch_checksum_00457740(void* argument) {
    auto& work = *static_cast<PatchChecksumWork*>(argument);
    const ScopedText owner{static_cast<Ref>(argument)};
    work.checksum = sierra_pt::updaterFileChecksum_00483df0(work.path.bytes ? work.path.bytes : "",
                                                           work.canceled, 0xffffffffu);
    if (!work.canceled) {
        auto* const manager = window_manager_004c897c;
        const ScopedText managerOwner{retain(reinterpret_cast<Ref>(manager))};
        auto* const event = ::new (cpp_allocate_0048c65e(sizeof(PatchChecksumComplete))) PatchChecksumComplete(owner.object);
        enqueue_window_event_00420470(manager, nullptr, event);
    }
    return !work.canceled;
}

int show_patch_validation_message(Window* window, unsigned messageId, unsigned captionId, unsigned buttons) {
    auto& reader = *context_reader(context_004345e0());
    ScopedText caption{nullptr}, message{nullptr};
    reader.get_resource_text_0042f210(&caption.object, captionId);
    reader.get_resource_text_0042f210(&message.object, messageId);
    return show_startup_message_00439110(window, &message.object, &caption.object, buttons);
}

} // namespace

int __cdecl validate_downloaded_patch_00457930(Window* window) {
    auto* const context = context_004345e0();
    auto* const patch = static_cast<ProductPatch*>(context->selectedPatch);
    if (!patch) return -5;

    const ScopedCountedString path([&](CountedString& value) {
        copy_secondary_update_path_00403540(context, nullptr, &value);
    });
    const auto* const filename = path.value.bytes ? path.value.bytes : "";
    const auto started = GetTickCount();
    startup_log_00439070("Validating update file: %s\n", filename);

    auto* const work = ::new (cpp_allocate_0048c65e(sizeof(PatchChecksumWork))) PatchChecksumWork(path.value);
    const ScopedText owner{retain(reinterpret_cast<Ref>(work))};
    auto* const manager = window_manager_004c897c;
    const auto previousLimit = manager->loopLimit;
    {
        // Creating the HWND can pump a fast checksum result before the modal loop starts.
        manager->loopLimit = manager->loopDepth - 1;
        const UpdaterCleanup restoreLimit{[&] { manager->loopLimit = previousLimit; }};
        unsigned threadId = 0;
        const auto thread = reinterpret_cast<HANDLE>(_beginthreadex(nullptr, 0, check_patch_checksum_00457740,
                                                                   retain(owner.object), 0, &threadId));
        if (!thread) {
            release(owner.object);
            return -2;
        }
        int result = 0;
        const UpdaterCleanup cleanup{[&] {
            if (result != 6) work->canceled = 1;
            CloseHandle(thread);
        }};
        result = show_patch_validation_message(window, 0x2336, 0x2335, 5);
    }
    if (work->canceled) return -2;

    const auto size = get_download_file_size_00439d20(path.value);
    unsigned messageId;
    if (size != patch->size) {
        startup_log_00439070("Validation failed, expected %d bytes, file is %d\n", patch->size, size);
        messageId = 0x2332;
    } else if (patch->checksum && patch->checksum != work->checksum) {
        startup_log_00439070("Validation failed, incorrect checksum\n");
        messageId = 0x2333;
    } else {
        startup_log_00439070("Validation succeeded, validation time = %d ms.\n", GetTickCount() - started);
        return 2;
    }

    ++patch->field7c;
    const auto result = show_patch_validation_message(window, messageId, 0x2334, 3);
    if (result == 3) DeleteFileA(filename);
    return result == 4 ? -2 : -5;
}

namespace {

// 0047E070 / 0047DDB0 use the transport directory without adding a separator.
void build_motd_cache_paths_0047e070(int mode, const CountedString& product,
                                     CountedString& system, CountedString& news) {
    const auto& directory = transport_version_path_00438ea0();
    const auto append = [](CountedString& output, const char* suffix) {
        append_download_path(output, suffix, static_cast<DWORD>(std::strlen(suffix)));
    };
    if (mode != 0 && mode != 1) return;
    append(system, patch_path_bytes(directory));
    append(system, mode ? "_wonsystou.txt" : "_wonsysmotd.txt");
    append(news, patch_path_bytes(directory));
    append(news, "_won");
    append_download_path(news, patch_path_bytes(product), product.length);
    append(news, mode ? "tou.txt" : "motd.txt");
}

void remove_motd_cache_004584b0(const UpdaterContext& context) {
    ScopedCountedString system{[](CountedString& path) { initialize_updater_string(path); }};
    ScopedCountedString news{[](CountedString& path) { initialize_updater_string(path); }};
    build_motd_cache_paths_0047e070(0, context.configuration[0], system.value, news.value);
    DeleteFileA(patch_path_bytes(system.value));
    DeleteFileA(patch_path_bytes(news.value));
}

void pump_patch_messages_00439930() {
    MSG message;
    while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}

bool launch_downloaded_update_00456e30(const UpdaterContext& context, Window* window, const CountedString& path) {
    ScopedCountedString command([&](CountedString& value) {
        initialize_updater_string(value);
        append_download_path(value, "\"", 1);
        append_download_path(value, patch_path_bytes(path), path.length);
        append_download_path(value, "\"", 1);
    });
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process;
    if (!CreateProcessA(nullptr, command.value.bytes, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) {
        const auto error = GetLastError();
        show_patch_validation_message(window, error == ERROR_FILE_NOT_FOUND ? 0x235a : 0x235b, 0x235c, 1);
        return false;
    }
    UpdaterCleanup handles{[&] {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    }};
    if (!context.requestFlags[1]) return true;

    if (WaitForInputIdle(process.hProcess, INFINITE) != WAIT_OBJECT_0) {
        show_patch_validation_message(window, 0x2358, 0x2359, 1);
        return false;
    }
    DWORD code;
    BOOL queried;
    while ((queried = GetExitCodeProcess(process.hProcess, &code)) && code == STILL_ACTIVE) {
        pump_patch_messages_00439930();
        Sleep(500);
    }
    handles.dismiss();
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    if (!queried) {
        show_patch_validation_message(window, 0x2358, 0x2359, 1);
        return false;
    }
    if (context.hasPatchSuccessCode && code != context.patchSuccessCode) {
        startup_log_00439070("Patch Failed: Return code (%d) from patch did not match 'success' value (%d)\n",
                             code, context.patchSuccessCode);
        show_patch_validation_message(window, 0x236b, 0x235c, 1);
        return false;
    }
    return true;
}

int compare_patch_versions_0043bd50(const char* left, const char* right) {
    for (int part = 1; part <= 4; ++part) {
        const auto first = static_cast<std::int32_t>(parse_resource_decimal_0048dce2(left));
        const auto second = static_cast<std::int32_t>(parse_resource_decimal_0048dce2(right));
        if (first != second) return first < second ? -part : part;
        if (part == 4) break;
        const auto* const leftDot = std::strchr(left, '.');
        const auto* const rightDot = std::strchr(right, '.');
        left = leftDot ? leftDot + 1 : "";
        right = rightDot ? rightDot + 1 : "";
    }
    return 0;
}

bool read_monitored_version_00456970(UpdaterContext& context, Window* window, Ref& version) {
    const auto path = patch_path_bytes(context.restarterText);
    if (std::strcmp(path, reader_tag_text_004c8950) == 0) return true;
    char installed[MAX_PATH];
    GetPrivateProfileStringA("VersionInfo", "CurrentVersion", patch_path_bytes(startup_text_004c8ec0),
                             installed, sizeof(installed), path);
    version = make_resource_text(installed);
    if (*installed && std::strcmp(installed, patch_path_bytes(default_version_004c8da8)) != 0 &&
        compare_patch_versions_0043bd50(installed, patch_path_bytes(context.configuration[5])) < 0) {
        show_patch_validation_message(window, 0x2370, 0x236f, 1);
        fill_counted_text(context.configuration[5], installed);
        return false;
    }
    return true;
}

void save_monitored_version_00434560(const UpdaterContext& context) {
    const ScopedCountedString profile([&](CountedString& value) { copy_download_profile_path(value, &context); });
    WritePrivateProfileStringA("Monitored", "LastVersion", patch_path_bytes(context.configuration[5]),
                               patch_path_bytes(profile.value));
}

} // namespace

int __fastcall apply_downloaded_patch_00457370(UpdateControlWorkers* workers, void*, Window* window) {
    auto& context = *context_004345e0();
    remove_motd_cache_004584b0(context);
    if (field<int, 0x68>(workers) == -1) return 5;

    const ScopedCountedString path([&](CountedString& value) {
        copy_secondary_update_path_00403540(&context, nullptr, &value);
    });
    startup_log_00439070("Applying update file: %s\n", patch_path_bytes(path.value));
    if (!launch_downloaded_update_00456e30(context, window, path.value)) return -8;
    if (!context.requestFlags[1] || !context.restarterText.length) return 4;

    ScopedText version{nullptr};
    if (read_monitored_version_00456970(context, window, version.object)) {
        const ScopedCountedString installed([&](CountedString& value) {
            copy_text_bytes_0041c0d0(version.object ? version.object : get_command_seed(), &value);
        });
        fill_counted_text(context.configuration[5], patch_path_bytes(installed.value));
        save_monitored_version_00434560(context);
        return 6;
    }
    auto& reader = *context_reader(&context);
    ScopedText message{nullptr}, caption{nullptr};
    reader.get_resource_text_0042f210(&message.object, 0x236a);
    const ScopedText filename{retain(allocate_view(0x10, [&](void* storage) {
        return construct_counted_text_0041bac0(storage, context.restarterText);
    }))};
    const ScopedText fileToken{make_resource_text("%FILE%")};
    const ScopedText versionToken{make_resource_text("%EXP_VERSION%")};
    replace_resource_text_0043ac70(&message.object, &fileToken.object, &filename.object);
    replace_resource_text_0043ac70(&message.object, &versionToken.object, &version.object);
    reader.get_resource_text_0042f210(&caption.object, 0x2364);
    show_startup_message_00439110(window, &message.object, &caption.object, 1);
    return -8;
}
