#include "../platform/platform_ini.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr const char* kGraphicsSection = "Graphics";
constexpr const char* kRendererId = "rend_vk";

#if defined(__APPLE__)
constexpr const char* kRendererLibrary = "librend_vk.dylib";
constexpr const char* kRendererDescription = "Vulkan via MoltenVK";
#elif defined(_WIN32)
constexpr const char* kRendererLibrary = "rend_vk.dll";
constexpr const char* kRendererDescription = "Vulkan";
#else
constexpr const char* kRendererLibrary = "librend_vk.so";
constexpr const char* kRendererDescription = "Vulkan";
#endif

struct DisplayModeInfo {
    int width = 1920;
    int height = 1080;
    int refresh_hz = 60;
};

struct GraphicsConfig {
    std::string renderer = kRendererId;
    int width = 1920;
    int height = 1080;
    int bpp = 32;
    bool windowed = false;
    bool software_cursor = false;
    bool enable_xegtao = true;
    bool enable_realtime_reflections = true;
    bool enable_volumetric_smoke = true;
    bool enable_smaa_t2x = true;
};

std::vector<DisplayModeInfo> make_fallback_modes() {
    return {
        {1920, 1080, 60},
        {1280, 720, 60},
        {800, 600, 60},
    };
}

std::vector<DisplayModeInfo> enumerate_display_modes(bool* used_fallback = nullptr) {
    if (used_fallback) {
        *used_fallback = false;
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        if (used_fallback) {
            *used_fallback = true;
        }
        return make_fallback_modes();
    }

    std::vector<DisplayModeInfo> modes;
    const SDL_DisplayID display_id = SDL_GetPrimaryDisplay();
    if (display_id != 0) {
        int count = 0;
        SDL_DisplayMode** sdl_modes = SDL_GetFullscreenDisplayModes(display_id, &count);
        if (sdl_modes != nullptr && count > 0) {
            for (int i = 0; i < count; ++i) {
                const SDL_DisplayMode* mode = sdl_modes[i];
                if (!mode || mode->w < 640 || mode->h < 480) {
                    continue;
                }
                const int hz = (mode->refresh_rate > 0.0f)
                                   ? static_cast<int>(std::lround(mode->refresh_rate))
                                   : 60;
                const bool duplicate = std::any_of(
                    modes.begin(), modes.end(), [&](const DisplayModeInfo& existing) {
                        return existing.width == mode->w &&
                               existing.height == mode->h &&
                               existing.refresh_hz == hz;
                    });
                if (!duplicate) {
                    modes.push_back({mode->w, mode->h, hz});
                }
            }
            SDL_free(sdl_modes);
        } else {
            if (sdl_modes != nullptr) {
                SDL_free(sdl_modes);
            }
            if (const SDL_DisplayMode* desktop = SDL_GetDesktopDisplayMode(display_id)) {
                if (desktop->w >= 640 && desktop->h >= 480) {
                    const int hz = (desktop->refresh_rate > 0.0f)
                                       ? static_cast<int>(std::lround(desktop->refresh_rate))
                                       : 60;
                    modes.push_back({desktop->w, desktop->h, hz});
                }
            }
        }
    }

    SDL_Quit();

    if (modes.empty()) {
        if (used_fallback) {
            *used_fallback = true;
        }
        return make_fallback_modes();
    }

    std::sort(modes.begin(), modes.end(), [](const DisplayModeInfo& a, const DisplayModeInfo& b) {
        if (a.width != b.width) {
            return a.width > b.width;
        }
        if (a.height != b.height) {
            return a.height > b.height;
        }
        return a.refresh_hz > b.refresh_hz;
    });
    return modes;
}

GraphicsConfig load_config(const std::string& ini_path, const DisplayModeInfo& default_mode) {
    GraphicsConfig cfg{};
    cfg.renderer = kRendererId;
    cfg.width = default_mode.width;
    cfg.height = default_mode.height;
    cfg.bpp = 32;

    nr::platform::IniFile ini;
    if (!ini.load(ini_path)) {
        return cfg;
    }

    // Vulkan (rend_vk) is the only supported renderer on Linux and macOS.
    cfg.renderer = kRendererId;

    const int legacy_width = ini.get_int(kGraphicsSection, "windowWidth", default_mode.width);
    const int legacy_height = ini.get_int(kGraphicsSection, "windowHeight", default_mode.height);
    const int legacy_bpp = ini.get_int(kGraphicsSection, "windowDepth", 32);
    const bool legacy_fullscreen = ini.get_bool(kGraphicsSection, "fullScreen", true);

    cfg.width = ini.get_int(kGraphicsSection, "width", legacy_width);
    cfg.height = ini.get_int(kGraphicsSection, "height", legacy_height);
    cfg.bpp = ini.get_int(kGraphicsSection, "bpp", legacy_bpp);
    if (cfg.width <= 0) {
        cfg.width = default_mode.width;
    }
    if (cfg.height <= 0) {
        cfg.height = default_mode.height;
    }
    if (cfg.bpp != 16 && cfg.bpp != 32) {
        cfg.bpp = 32;
    }

    cfg.windowed = ini.has_key(kGraphicsSection, "windowed")
                       ? ini.get_bool(kGraphicsSection, "windowed", false)
                       : !legacy_fullscreen;
    cfg.software_cursor = ini.get_bool(kGraphicsSection, "softwareCursor", false);
    cfg.enable_xegtao = ini.get_bool(kGraphicsSection, "enableXeGTAO", true);
    cfg.enable_realtime_reflections =
        ini.get_bool(kGraphicsSection, "enableRealtimeReflections", true);
    cfg.enable_volumetric_smoke = ini.get_bool(kGraphicsSection, "enableVolumetricSmoke", true);
    cfg.enable_smaa_t2x = ini.get_bool(kGraphicsSection, "enableSmaaT2x", true);
    return cfg;
}

bool save_config(const std::string& ini_path, const GraphicsConfig& cfg) {
    nr::platform::IniFile ini;
    ini.load(ini_path);

    // Always write Vulkan (rend_vk) as the active renderer.
    ini.set_string(kGraphicsSection, "renderer", kRendererId);
    ini.set_string(kGraphicsSection, "lastRendererDLL", kRendererLibrary);
    ini.set_int(kGraphicsSection, "width", cfg.width);
    ini.set_int(kGraphicsSection, "height", cfg.height);
    ini.set_int(kGraphicsSection, "bpp", cfg.bpp);
    ini.set_bool(kGraphicsSection, "windowed", cfg.windowed);
    ini.set_bool(kGraphicsSection, "softwareCursor", cfg.software_cursor);
    ini.set_bool(kGraphicsSection, "enableXeGTAO", cfg.enable_xegtao);
    ini.set_bool(kGraphicsSection, "enableRealtimeReflections", cfg.enable_realtime_reflections);
    ini.set_bool(kGraphicsSection, "enableVolumetricSmoke", cfg.enable_volumetric_smoke);
    ini.set_bool(kGraphicsSection, "enableSmaaT2x", cfg.enable_smaa_t2x);

    // Keep legacy NR2003 [Graphics] keys synchronized.
    ini.set_int(kGraphicsSection, "windowWidth", cfg.width);
    ini.set_int(kGraphicsSection, "windowHeight", cfg.height);
    ini.set_int(kGraphicsSection, "windowDepth", cfg.bpp);
    ini.set_bool(kGraphicsSection, "fullScreen", !cfg.windowed);

    return ini.save(ini_path);
}

void print_renderers() {
    std::printf("%s\t%s\t%s\n", kRendererId, kRendererLibrary, kRendererDescription);
}

void print_modes(const std::vector<DisplayModeInfo>& modes, bool used_fallback) {
    for (const auto& mode : modes) {
        std::printf("%dx%d @ %dHz (32-bit)%s\n",
                    mode.width,
                    mode.height,
                    mode.refresh_hz,
                    used_fallback ? " [fallback]" : "");
    }
}

void print_summary(const std::string& ini_path, const GraphicsConfig& cfg) {
    std::printf("Configuration saved to %s:\n", ini_path.c_str());
    std::printf("  renderer                 = %s (%s - %s)\n",
                kRendererId,
                kRendererLibrary,
                kRendererDescription);
    std::printf("  resolution               = %dx%d (%d bpp)\n", cfg.width, cfg.height, cfg.bpp);
    std::printf("  windowed                 = %d\n", cfg.windowed ? 1 : 0);
    std::printf("  softwareCursor           = %d\n", cfg.software_cursor ? 1 : 0);
    std::printf("  enableXeGTAO             = %d\n", cfg.enable_xegtao ? 1 : 0);
    std::printf("  enableRealtimeReflections= %d\n", cfg.enable_realtime_reflections ? 1 : 0);
    std::printf("  enableVolumetricSmoke    = %d\n", cfg.enable_volumetric_smoke ? 1 : 0);
    std::printf("  enableSmaaT2x            = %d\n", cfg.enable_smaa_t2x ? 1 : 0);
}

void print_usage(const char* argv0) {
    std::printf(
        "OpenNR2003 Graphics Configuration Utility (Vulkan)\n"
        "Usage: %s [options]\n\n"
        "Options:\n"
        "  --list-renderers           List supported renderers (Vulkan only)\n"
        "  --list-modes               List available display resolutions\n"
        "  --auto                     Auto-configure best Vulkan mode and write app.ini\n"
        "  --width W                  Set display width in pixels\n"
        "  --height H                 Set display height in pixels\n"
        "  --bpp B                    Set color depth (32)\n"
        "  --windowed 0|1             Run in windowed (1) or fullscreen (0) mode\n"
        "  --software-cursor 0|1      Enable (1) or disable (0) software cursor\n"
        "  --xegtao 0|1               Enable (1) or disable (0) XeGTAO\n"
        "  --reflections 0|1          Enable (1) or disable (0) realtime reflections\n"
        "  --smoke 0|1                Enable (1) or disable (0) volumetric smoke\n"
        "  --smaa 0|1                 Enable (1) or disable (0) SMAA T2x\n"
        "  --ini PATH                 Path to app.ini (default: app.ini)\n"
        "  -h, --help                 Show this help message\n",
        argv0);
}

bool parse_int_arg(const char* text, int* out) {
    if (!text || !out || text[0] == '\0') {
        return false;
    }
    char* end = nullptr;
    const long val = std::strtol(text, &end, 10);
    if (end == text || *end != '\0') {
        return false;
    }
    *out = static_cast<int>(val);
    return true;
}

bool parse_bool_arg(const char* text, bool* out) {
    if (!text || !out) {
        return false;
    }
    if (std::strcmp(text, "1") == 0 || std::strcmp(text, "true") == 0 ||
        std::strcmp(text, "on") == 0 || std::strcmp(text, "yes") == 0) {
        *out = true;
        return true;
    }
    if (std::strcmp(text, "0") == 0 || std::strcmp(text, "false") == 0 ||
        std::strcmp(text, "off") == 0 || std::strcmp(text, "no") == 0) {
        *out = false;
        return true;
    }
    return false;
}

int run_interactive_menu(const std::string& ini_path,
                         const std::vector<DisplayModeInfo>& modes,
                         bool used_fallback,
                         GraphicsConfig& cfg) {
    std::string line;
    for (;;) {
        std::printf("\n=== OpenNR2003 Graphics Config ===\n");
        std::printf("  Renderer : %s (%s - %s)\n",
                    kRendererId,
                    kRendererLibrary,
                    kRendererDescription);
        std::printf("  [1] Resolution            : %dx%d (%d bpp)%s\n",
                    cfg.width,
                    cfg.height,
                    cfg.bpp,
                    used_fallback ? " [headless fallback]" : "");
        std::printf("  [2] Windowed Mode         : %s\n", cfg.windowed ? "ON" : "OFF");
        std::printf("  [3] Software Cursor       : %s\n", cfg.software_cursor ? "ON" : "OFF");
        std::printf("  [4] XeGTAO                : %s\n", cfg.enable_xegtao ? "ON" : "OFF");
        std::printf("  [5] Realtime Reflections  : %s\n",
                    cfg.enable_realtime_reflections ? "ON" : "OFF");
        std::printf("  [6] Volumetric Smoke      : %s\n",
                    cfg.enable_volumetric_smoke ? "ON" : "OFF");
        std::printf("  [7] SMAA T2x              : %s\n", cfg.enable_smaa_t2x ? "ON" : "OFF");
        std::printf("  [S] Save to %s and Exit\n", ini_path.c_str());
        std::printf("  [Q] Quit without saving\n");
        std::printf("Select option: ");
        std::fflush(stdout);

        if (!std::getline(std::cin, line)) {
            return 0;
        }
        if (line.empty()) {
            continue;
        }

        const char choice = line[0];
        if (choice == '1') {
            std::printf("\nAvailable Display Modes:\n");
            for (std::size_t i = 0; i < modes.size(); ++i) {
                std::printf("  [%zu] %dx%d @ %dHz\n",
                            i + 1,
                            modes[i].width,
                            modes[i].height,
                            modes[i].refresh_hz);
            }
            std::printf("Select mode number (or press Enter to cancel): ");
            std::fflush(stdout);
            std::string pick;
            if (!std::getline(std::cin, pick)) {
                return 0;
            }
            int idx = 0;
            if (parse_int_arg(pick.c_str(), &idx) && idx >= 1 &&
                static_cast<std::size_t>(idx) <= modes.size()) {
                cfg.width = modes[static_cast<std::size_t>(idx - 1)].width;
                cfg.height = modes[static_cast<std::size_t>(idx - 1)].height;
            }
        } else if (choice == '2') {
            cfg.windowed = !cfg.windowed;
        } else if (choice == '3') {
            cfg.software_cursor = !cfg.software_cursor;
        } else if (choice == '4') {
            cfg.enable_xegtao = !cfg.enable_xegtao;
        } else if (choice == '5') {
            cfg.enable_realtime_reflections = !cfg.enable_realtime_reflections;
        } else if (choice == '6') {
            cfg.enable_volumetric_smoke = !cfg.enable_volumetric_smoke;
        } else if (choice == '7') {
            cfg.enable_smaa_t2x = !cfg.enable_smaa_t2x;
        } else if (choice == 's' || choice == 'S') {
            if (!save_config(ini_path, cfg)) {
                std::fprintf(stderr, "Error: failed to write %s\n", ini_path.c_str());
                return 1;
            }
            print_summary(ini_path, cfg);
            return 0;
        } else if (choice == 'q' || choice == 'Q') {
            return 0;
        }
    }
}

} // namespace

int main(int argc, char** argv) {
    bool list_renderers = false;
    bool list_modes = false;
    bool auto_mode = false;
    bool non_interactive = false;
    std::string ini_path = "app.ini";

    bool has_width = false;
    bool has_height = false;
    bool has_bpp = false;
    bool has_windowed = false;
    bool has_software_cursor = false;
    bool has_xegtao = false;
    bool has_reflections = false;
    bool has_smoke = false;
    bool has_smaa = false;

    int arg_width = 0;
    int arg_height = 0;
    int arg_bpp = 32;
    bool arg_windowed = false;
    bool arg_software_cursor = false;
    bool arg_xegtao = true;
    bool arg_reflections = true;
    bool arg_smoke = true;
    bool arg_smaa = true;

    for (int i = 1; i < argc; ++i) {
        const char* arg = argv[i];
        auto require_value = [&](const char* flag) -> const char* {
            if (i + 1 >= argc) {
                std::fprintf(stderr, "Error: %s requires a value.\n", flag);
                return nullptr;
            }
            return argv[++i];
        };

        if (std::strcmp(arg, "-h") == 0 || std::strcmp(arg, "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (std::strcmp(arg, "--list-renderers") == 0) {
            list_renderers = true;
        } else if (std::strcmp(arg, "--list-modes") == 0) {
            list_modes = true;
        } else if (std::strcmp(arg, "--auto") == 0) {
            auto_mode = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--ini") == 0) {
            const char* val = require_value(arg);
            if (!val) {
                return 2;
            }
            ini_path = val;
        } else if (std::strcmp(arg, "--width") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_int_arg(val, &arg_width) || arg_width < 320) {
                std::fprintf(stderr, "Error: invalid --width value.\n");
                return 2;
            }
            has_width = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--height") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_int_arg(val, &arg_height) || arg_height < 240) {
                std::fprintf(stderr, "Error: invalid --height value.\n");
                return 2;
            }
            has_height = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--bpp") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_int_arg(val, &arg_bpp) || (arg_bpp != 16 && arg_bpp != 32)) {
                std::fprintf(stderr, "Error: invalid --bpp value (expected 16 or 32).\n");
                return 2;
            }
            has_bpp = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--windowed") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_windowed)) {
                std::fprintf(stderr, "Error: invalid --windowed value (expected 0 or 1).\n");
                return 2;
            }
            has_windowed = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--software-cursor") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_software_cursor)) {
                std::fprintf(stderr, "Error: invalid --software-cursor value (expected 0 or 1).\n");
                return 2;
            }
            has_software_cursor = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--xegtao") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_xegtao)) {
                std::fprintf(stderr, "Error: invalid --xegtao value (expected 0 or 1).\n");
                return 2;
            }
            has_xegtao = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--reflections") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_reflections)) {
                std::fprintf(stderr, "Error: invalid --reflections value (expected 0 or 1).\n");
                return 2;
            }
            has_reflections = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--smoke") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_smoke)) {
                std::fprintf(stderr, "Error: invalid --smoke value (expected 0 or 1).\n");
                return 2;
            }
            has_smoke = true;
            non_interactive = true;
        } else if (std::strcmp(arg, "--smaa") == 0) {
            const char* val = require_value(arg);
            if (!val || !parse_bool_arg(val, &arg_smaa)) {
                std::fprintf(stderr, "Error: invalid --smaa value (expected 0 or 1).\n");
                return 2;
            }
            has_smaa = true;
            non_interactive = true;
        } else {
            std::fprintf(stderr, "Error: unknown option '%s'. Use --help for usage.\n", arg);
            return 2;
        }
    }

    if (list_renderers) {
        print_renderers();
        if (!list_modes && !non_interactive) {
            return 0;
        }
    }

    bool used_fallback = false;
    const std::vector<DisplayModeInfo> modes = enumerate_display_modes(&used_fallback);

    if (list_modes) {
        print_modes(modes, used_fallback);
        if (!non_interactive) {
            return 0;
        }
    }

    const DisplayModeInfo default_mode =
        modes.empty() ? DisplayModeInfo{1920, 1080, 60} : modes.front();
    GraphicsConfig cfg = load_config(ini_path, default_mode);

    if (auto_mode) {
        cfg.renderer = kRendererId;
        cfg.width = default_mode.width;
        cfg.height = default_mode.height;
        cfg.bpp = 32;
    }
    if (has_width) {
        cfg.width = arg_width;
    }
    if (has_height) {
        cfg.height = arg_height;
    }
    if (has_bpp) {
        cfg.bpp = arg_bpp;
    }
    if (has_windowed) {
        cfg.windowed = arg_windowed;
    }
    if (has_software_cursor) {
        cfg.software_cursor = arg_software_cursor;
    }
    if (has_xegtao) {
        cfg.enable_xegtao = arg_xegtao;
    }
    if (has_reflections) {
        cfg.enable_realtime_reflections = arg_reflections;
    }
    if (has_smoke) {
        cfg.enable_volumetric_smoke = arg_smoke;
    }
    if (has_smaa) {
        cfg.enable_smaa_t2x = arg_smaa;
    }

    if (non_interactive) {
        if (!save_config(ini_path, cfg)) {
            std::fprintf(stderr, "Error: failed to write %s\n", ini_path.c_str());
            return 1;
        }
        print_summary(ini_path, cfg);
        return 0;
    }

    return run_interactive_menu(ini_path, modes, used_fallback, cfg);
}
