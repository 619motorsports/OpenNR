// Legacy DLL resource IDs used by the WRS converter.
namespace {

struct LegacyResourceId {
    WORD source, destination;
    const char* name;
};

// 00468A30: call order, including IDs with a different destination.
constexpr LegacyResourceId legacyTextIds[]{
    {0x44C, 0x44C, "IDS_COMMON_DLG_YES"},
    {0x44D, 0x44D, "IDS_COMMON_DLG_NO"},
    {0x44E, 0x44E, "IDS_COMMON_DLG_OK"},
    {0x44F, 0x44F, "IDS_COMMON_DLG_CANCEL"},
    {0x454, 0x454, "IDS_COMMON_DLG_CLOSE"},
    {0x578, 0x578, "IDS_SELECT_HOST_DLG_TITLE"},
    {0x579, 0x579, "IDS_SELECT_HOST_DLG_INFO_1"},
    {0x57A, 0x57A, "IDS_SELECT_HOST_DLG_INFO_2"},
    {0x57B, 0x57B, "IDS_SELECT_HOST_DLG_INFO_3"},
    {0x57C, 0x57C, "IDS_SELECT_HOST_DLG_INFO_4"},
    {0x57D, 0x57D, "IDS_SELECT_HOST_DLG_INFO_5"},
    {0x57E, 0x57E, "IDS_SELECT_HOST_DLG_INFO_6"},
    {0x580, 0x580, "IDS_SELECT_HOST_DLG_CONFIG_PROXY"},
    {0x581, 0x581, "IDS_SELECT_HOST_DLG_HELP"},
    {0x582, 0x582, "IDS_SELECT_HOST_DLG_NEXT"},
    {0x583, 0x583, "IDS_SELECT_HOST_DLG_HAVE_PATCH"},
    {0x584, 0x584, "IDS_SELECT_HOST_DLG_PATCH_FILTER"},
    {0x585, 0x585, "IDS_SELECT_HOST_DLG_INFO_MANUAL"},
    {0x6A4, 0x6A4, "IDS_CONFIG_PROXY_DLG_TITLE"},
    {0x6A5, 0x6A5, "IDS_CONFIG_PROXY_DLG_INFO_1"},
    {0x6A6, 0x6A6, "IDS_CONFIG_PROXY_DLG_INFO_2"},
    {0x6A7, 0x6A7, "IDS_CONFIG_PROXY_DLG_INFO_3"},
    {0x6A8, 0x6A8, "IDS_CONFIG_PROXY_DLG_INFO_4"},
    {0x6A9, 0x6A9, "IDS_CONFIG_PROXY_DLG_INFO_5"},
    {0x6AA, 0x6AA, "IDS_CONFIG_PROXY_DLG_INFO_6"},
    {0x6AB, 0x6AB, "IDS_CONFIG_PROXY_DLG_USE_PROXY"},
    {0x6AC, 0x6AC, "IDS_CONFIG_PROXY_DLG_HOST"},
    {0x6AD, 0x6AD, "IDS_CONFIG_PROXY_DLG_PORT"},
    {0x6AE, 0x6AE, "IDS_CONFIG_PROXY_DLG_HELP"},
    {0x7D0, 0x7D0, "IDS_DOWNLOAD_DLG_TITLE"},
    {0x7D1, 0x7D1, "IDS_DOWNLOAD_DLG_INFO_1"},
    {0x7D2, 0x7D2, "IDS_DOWNLOAD_DLG_INFO_2"},
    {0x7D3, 0x7D3, "IDS_DOWNLOAD_DLG_INFO_3"},
    {0x7D4, 0x7D4, "IDS_DOWNLOAD_DLG_INFO_4"},
    {0x7D5, 0x7D5, "IDS_DOWNLOAD_DLG_INFO_5"},
    {0x7D6, 0x7D6, "IDS_DOWNLOAD_DLG_INFO_6"},
    {0x7D7, 0x7D7, "IDS_DOWNLOAD_DLG_HOST"},
    {0x7D8, 0x7D8, "IDS_DOWNLOAD_DLG_PROGRESS"},
    {0x7D9, 0x7D9, "IDS_DOWNLOAD_DLG_PREPARING"},
    {0x7DA, 0x7DA, "IDS_DOWNLOAD_DLG_ESTIMATING"},
    {0x7DB, 0x7DB, "IDS_DOWNLOAD_DLG_HELP"},
    {0x7DC, 0x7DC, "IDS_DOWNLOAD_DLG_BACK"},
    {0x7DD, 0x7DD, "IDS_DOWNLOAD_DLG_VISIT_HOST"},
    {0x7DE, 0x7DE, "IDS_DOWNLOAD_DLG_HOSTED_BY"},
    {0x7DF, 0x7DF, "IDS_DOWNLOAD_DLG_BYTES_TRANSFERRED"},
    {0x7E6, 0x7E6, "IDS_DOWNLOAD_DLG_CONNECTION_REFUSED"},
    {0x7E7, 0x7E7, "IDS_DOWNLOAD_DLG_INVALID_HTTP_HEADER"},
    {0x7E8, 0x7E8, "IDS_DOWNLOAD_DLG_INVALID_HTTP_REDIRECT"},
    {0x7E9, 0x7E9, "IDS_DOWNLOAD_DLG_TOO_MANY_HTTP_REDIRECTS"},
    {0x7EA, 0x7EA, "IDS_DOWNLOAD_DLG_DOWNLOAD_ERROR"},
    {0x7EB, 0x7EB, "IDS_DOWNLOAD_DLG_UNKNOWN_HTTP_ERROR"},
    {0x7EC, 0x7EC, "IDS_DOWNLOAD_DLG_HTTP_ERROR"},
    {0x7ED, 0x7ED, "IDS_DOWNLOAD_DLG_HTTP_404_ERROR"},
    {0x7EE, 0x7EE, "IDS_DOWNLOAD_DLG_CONFIRM"},
    {0x7EF, 0x7EF, "IDS_DOWNLOAD_DLG_ABANDON_DOWNLOAD"},
    {0x7F0, 0x7F0, "IDS_DOWNLOAD_DLG_ABORT_PATCH"},
    {0x7F1, 0x7F1, "IDS_DOWNLOAD_DLG_UNKNOWN_FTP_ERROR"},
    {0x7F2, 0x7F2, "IDS_DOWNLOAD_DLG_FTP_ERROR"},
    {0x7F3, 0x7F3, "IDS_DOWNLOAD_DLG_INVALID_FTP_RESP"},
    {0x7F4, 0x7F4, "IDS_DOWNLOAD_DLG_INVALID_FTP_PASV_RESP"},
    {0x7F5, 0x7F5, "IDS_DOWNLOAD_DLG_NO_DATA"},
    {0x7F6, 0x7F6, "IDS_DOWNLOAD_DLG_INVALID_FTP_FILE"},
    {0x7F7, 0x7F7, "IDS_DOWNLOAD_DLG_INVALID_FTP_USER"},
    {0x7F8, 0x7F8, "IDS_DOWNLOAD_DLG_INVALID_FTP_PASSWORD"},
    {0x7F9, 0x7F9, "IDS_DOWNLOAD_DLG_TIME_HOURS_MINUTES"},
    {0x7FA, 0x7FA, "IDS_DOWNLOAD_DLG_TIME_HOUR_MINUTES"},
    {0x7FB, 0x7FB, "IDS_DOWNLOAD_DLG_TIME_MINUTES_SECONDS"},
    {0x7FC, 0x7FC, "IDS_DOWNLOAD_DLG_TIME_MINUTE_SECONDS"},
    {0x7FD, 0x7FD, "IDS_DOWNLOAD_DLG_TIME_SECONDS"},
    {0x7FE, 0x7FE, "IDS_DOWNLOAD_DLG_HTTP_421_ERROR"},
    {0xB54, 0xB54, "IDS_ABOUT_DLG_ABORT"},
    {0xC80, 0xC80, "IDS_WELCOME_DLG_CONTINUE"},
    {0xC81, 0xC81, "IDS_WELCOME_DLG_CANCEL"},
    {0xC82, 0xC82, "IDS_WELCOME_DLG_CONFIG_PROXY"},
    {0xC83, 0xC83, "IDS_WELCOME_DLG_HELP"},
    {0xC84, 0xC84, "IDS_BAD_HELP_EXE"},
    {0xC85, 0xC85, "IDS_WELCOME_DLG_INFO_1"},
    {0xC86, 0xC86, "IDS_WELCOME_DLG_INFO_2"},
    {0xC87, 0xC87, "IDS_WELCOME_DLG_INFO_3"},
    {0xC88, 0xC88, "IDS_WELCOME_DLG_INFO_4"},
    {0xC89, 0xC89, "IDS_WELCOME_DLG_INFO_5"},
    {0xC8A, 0xC8A, "IDS_WELCOME_DLG_INFO_6"},
    {0xDAC, 0xDAC, "IDS_ABOUT_DLG_VERSION"},
    {0xDAD, 0xDAD, "IDS_ABOUT_DLG_COPYRIGHT"},
    {0xDAE, 0xDAE, "IDS_ABOUT_DLG_TITLE"},
    {0xED8, 0xED8, "IDS_MOTD_DLG_SYSTEM_TITLE"},
    {0xED9, 0xED9, "IDS_MOTD_DLG_PRODUCT_TITLE"},
    {0x1004, 0x1004, "IDS_VISIT_HOST_DLG_TITLE"},
    {0x1005, 0x1005, "IDS_VISIT_HOST_DLG_INFO_1"},
    {0x1006, 0x1006, "IDS_VISIT_HOST_DLG_INFO_2"},
    {0x1007, 0x1007, "IDS_VISIT_HOST_DLG_INFO_3"},
    {0x1008, 0x1008, "IDS_VISIT_HOST_DLG_INFO_4"},
    {0x1009, 0x1009, "IDS_VISIT_HOST_DLG_INFO_5"},
    {0x100A, 0x100A, "IDS_VISIT_HOST_DLG_INFO_6"},
    {0x100B, 0x100B, "IDS_VISIT_HOST_DLG_HELP"},
    {0x100C, 0x100C, "IDS_VISIT_HOST_DLG_BACK"},
    {0x100D, 0x100D, "IDS_VISIT_HOST_DLG_NEXT"},
    {0x1130, 0x1130, "IDS_OPTIONAL_PATCH_DLG_TITLE"},
    {0x1131, 0x1131, "IDS_OPTIONAL_PATCH_DLG_INFO_1"},
    {0x1132, 0x1132, "IDS_OPTIONAL_PATCH_DLG_INFO_2"},
    {0x1133, 0x1133, "IDS_OPTIONAL_PATCH_DLG_INFO_3"},
    {0x1134, 0x1134, "IDS_OPTIONAL_PATCH_DLG_INFO_4"},
    {0x1135, 0x1135, "IDS_OPTIONAL_PATCH_DLG_INFO_5"},
    {0x1136, 0x1136, "IDS_OPTIONAL_PATCH_DLG_INFO_6"},
    {0x1137, 0x1137, "IDS_OPTIONAL_PATCH_DLG_VIEW_DETAILS"},
    {0x1138, 0x1138, "IDS_OPTIONAL_PATCH_DLG_HELP"},
    {0x1139, 0x1139, "IDS_OPTIONAL_PATCH_DLG_NEXT"},
    {0x113A, 0x113A, "IDS_OPTIONAL_PATCH_DLG_BAD_DESC_EXE"},
    {0x113B, 0x113B, "IDS_OPTIONAL_PATCH_DLG_DESC_TITLE"},
    {0x113C, 0x113C, "IDS_OPTIONAL_PATCH_DLG_FETCHING_DESC"},
    {0x113D, 0x113D, "IDS_OPTIONAL_PATCH_DLG_TIMED_OUT"},
    {0x113E, 0x113E, "IDS_OPTIONAL_PATCH_DLG_DOWNLOAD_FAILED"},
    {0x2328, 0x2328, "IDS_CHECKING_FOR_PATCH"},
    {0x2329, 0x2329, "IDS_DOWNLOADING_INFO"},
    {0x232A, 0x232A, "IDS_ABORT_TITLE"},
    {0x232B, 0x232B, "IDS_VISIT"},
    {0x2332, 0x2332, "IDS_WRONG_SIZE"},
    {0x2333, 0x2333, "IDS_INVALID_CHECKSUM"},
    {0x2334, 0x2334, "IDS_INVALID_PATCH"},
    {0x2335, 0x2335, "IDS_VALIDATION"},
    {0x2336, 0x2336, "IDS_VALIDATING"},
    {0x233C, 0x233C, "IDS_DOWNLOAD_FAILURES"},
    {0x233D, 0x233D, "IDS_DOWNLOAD_ABORTS"},
    {0x233E, 0x233E, "IDS_NO_STRING_RES"},
    {0x233F, 0x233F, "IDS_MENU_ABOUT"},
    {0x2340, 0x2340, "IDS_PARAM_ERR_TITLE"},
    {0x2341, 0x2341, "IDS_CFG_FILE_TOO_BIG"},
    {0x2342, 0x2342, "IDS_NO_READ_CFG_FILE"},
    {0x2343, 0x2343, "IDS_NO_OPEN_CFG_FILE"},
    {0x2344, 0x2344, "IDS_PATCHER_DISP_NAME"},
    {0x2345, 0x2345, "IDS_BAD_HELP_FILE"},
    {0x2348, 0x2348, "IDS_BAD_RES_FILE"},
    {0x2349, 0x2349, "IDS_UNKNOWN_PARAM"},
    {0x234A, 0x234A, "IDS_IP_NO_PROD_NAME"},
    {0x234B, 0x234B, "IDS_IP_NO_DISP_NAME"},
    {0x234C, 0x234C, "IDS_IP_NO_PATCH_FOLDER"},
    {0x234D, 0x234D, "IDS_IP_NO_VERSION"},
    {0x234E, 0x234E, "IDS_IP_NO_DIR_SERVER"},
    {0x2350, 0x2350, "IDS_PR_UNKNOWN"},
    {0x2351, 0x2351, "IDS_PR_UP_TO_DATE"},
    {0x2352, 0x2352, "IDS_PR_PATCH_FOUND"},
    {0x2353, 0x2353, "IDS_PR_PATCH_FETCHED"},
    {0x2354, 0x2354, "IDS_PR_USER_ABORT"},
    {0x2355, 0x2355, "IDS_PR_NO_SERVER_CONNECTION"},
    {0x2356, 0x2356, "IDS_PR_NO_HOST_LIST"},
    {0x2357, 0x2357, "IDS_PR_NO_DOWNLOAD"},
    {0x2358, 0x2358, "IDS_NO_MONITOR"},
    {0x2359, 0x2359, "IDS_PS_UNDETERMINED"},
    {0x235A, 0x235A, "IDS_NO_FIND_PATCH"},
    {0x235B, 0x235B, "IDS_NO_RUN_PATCH"},
    {0x235C, 0x235C, "IDS_PATCH_FAILED"},
    {0x235D, 0x235D, "IDS_PREP_PATCHER"},
    {0x235E, 0x235E, "IDS_CHECKING_FOR_THE_PATCH"},
    {0x235F, 0x235F, "IDS_VER_CHECK_FAILED"},
    {0x2360, 0x2360, "IDS_PATCH_FOUND"},
    {0x2361, 0x2361, "IDS_NO_RETRIEVE_PATCH"},
    {0x2362, 0x2362, "IDS_APPLYING"},
    {0x2363, 0x2363, "IDS_ANOTHER_PATCH"},
    {0x2364, 0x2364, "IDS_PATCH_APPLIED"},
    {0x2365, 0x2365, "IDS_LAUNCHING_EXE"},
    {0x2366, 0x2366, "IDS_CHECKING_MOTD"},
    {0x2367, 0x2367, "IDS_CHECKING_FOR_MOTD"},
    {0x2368, 0x2368, "IDS_UP_TO_DATE"},
    {0x2369, 0x2369, "IDS_PATCHER_INFO_TITLE"},
    {0x236A, 0x236A, "IDS_VERSION_MISSING"},
    {0x236B, 0x236B, "IDS_PATCH_RETURNED_ERROR"},
    {0x236C, 0x236C, "IDS_CHECK_CONNECTION"},
    {0x236D, 0x236D, "IDS_TIMEOUT"},
    {0x236E, 0x236E, "IDS_SKIP_MOTD"},
    {0x236F, 0x236F, "IDS_WARNING"},
    {0x2370, 0x2370, "IDS_INCOMPLETE_PATCH"},
    {0x2371, 0x2371, "IDS_SELF_UP_TO_DATE"},
    {0x2372, 0x2372, "IDS_CHECKING_SELF_FOR_PATCH"},
    {0x2373, 0x2373, "IDS_CLOSE_FOR_SELF_PATCH"},
    {0x2374, 0x2374, "IDS_SELF_NO_HOST_LIST"},
    {0x2375, 0x2375, "IDS_NO_FIND_RESTARTER"},
    {0x2376, 0x2376, "IDS_NO_RUN_RESTARTER"},
    {0x2377, 0x2377, "IDS_RESTARTER_FAILED"},
    {0x2378, 0x2378, "IDS_SIERRA_UPDATE"},
    {0x2379, 0x2379, "IDS_SELF_UPDATE_LANG"},
    {0x237A, 0x237A, "IDS_NO_WRITE_PSAPI"},
    {0x237B, 0x237B, "IDS_NO_WRITE_RESTARTER"},
    {0x237C, 0x237C, "IDS_ERROR"},
    {0x237D, 0x237D, "IDS_HOST"},
    {0x237E, 0x237E, "IDS_BYTES"},
    {0x237F, 0x237F, "IDS_KILOBYTES"},
    {0x2380, 0x2380, "IDS_MEGABYTES"},
    {0x2381, 0x2381, "IDS_PR_OPTIONAL_PATCH"},
    {0x2382, 0x2382, "IDS_PR_MANUAL_DOWNLOAD"},
    {0x2383, 0x2383, "IDS_OPTIONAL_PATCH_FOUND"},
    {0x2384, 0x2384, "IDS_POSSIBLE_PATCH"},
    {0x2385, 0x2385, "IDS_CHECK_FOR_POSSIBLE_PATCH"},
    {0x2386, 0x2386, "IDS_NO_PATCH_URL"},
    {0x2EE2, 0x2EE2, "IDS_OPTION_START_WIDTH"},
    {0x2EE3, 0x2EE3, "IDS_OPTION_START_HEIGHT"},
};

// 0046CEF0: fourteen direct palette reads followed by the gray-text blend.
constexpr LegacyResourceId legacyPaletteIds[]{
    {0x4DB, 0x4B1, "IDS_COLOR_3D_FACE"},
    {0x4D3, 0x4B2, "IDS_COLOR_3D_HILIGHT"},
    {0x4D8, 0x4B3, "IDS_COLOR_3D_SHADOW"},
    {0x4D7, 0x4B0, "IDS_COLOR_3D_DARK_SHADOW"},
    {0x4DC, 0x4B5, "IDS_COLOR_BUTTON_TEXT"},
    {0x4C4, 0x4B4, "IDS_COLOR_SCROLLBAR"},
    {0x4FB, 0x4B7, "IDS_COLOR_HILIGHT"},
    {0x4FC, 0x4B8, "IDS_COLOR_HILIGHT_TEXT"},
    {0x4B1, 0x4B9, "IDS_COLOR_TOOL_TIP_BACK"},
    {0x4B0, 0x4BA, "IDS_COLOR_TOOL_TIP_TEXT"},
    {0x4B1, 0x4BB, "IDS_COLOR_MENU_BACK"},
    {0x4B0, 0x4BC, "IDS_COLOR_MENU_TEXT"},
    {0x4B1, 0x4BD, "IDS_COLOR_BACK"},
    {0x4B0, 0x4BE, "IDS_COLOR_TEXT"},
};
constexpr LegacyResourceId legacyGrayText{0x4B2, 0x4B6, "IDS_COLOR_GRAY_TEXT"};

template<class Fill>
Ref make_legacy_resource_packet(DWORD size, Fill fill) {
    auto* const bytes = static_cast<BYTE*>(cpp_allocate_0048c65e(size));
    UpdaterCleanup packet{[&] { crt_free_0048f17d(bytes); }};
    if (!bytes || !fill(bytes)) return nullptr;
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    if (!storage) return nullptr;
    auto* const buffer = ::new (storage) ResourceByteBuffer{
        resource_byte_buffer_vtable_004a9330, 0, bytes, size};
    packet.dismiss();
    return reinterpret_cast<Ref>(retain(buffer));
}

// 004840A0: write the Windows bitmap header, color data and bottom-up bits.
Ref encode_legacy_bmp_004840a0(HDC dc, HBITMAP bitmap) {
    if (!dc || !bitmap) return nullptr;
    struct BitmapInfo {
        BITMAPINFOHEADER header;
        RGBQUAD colors[256];
    } info{};
    info.header.biSize = sizeof info.header;
    auto* const dib = reinterpret_cast<BITMAPINFO*>(&info);
    if (!GetDIBits(dc, bitmap, 0, 0, nullptr, dib, DIB_RGB_COLORS)) return nullptr;
    const auto depth = info.header.biBitCount;
    DWORD infoSize = sizeof info.header;
    if (depth == 16 || depth == 32) infoSize += 3 * sizeof(DWORD);
    else if (depth && depth <= 8) infoSize += (1u << depth) * sizeof(RGBQUAD);
    else if (depth != 24) return nullptr;
    const auto pixelSize = info.header.biSizeImage;
    constexpr DWORD fileHeaderSize = sizeof(BITMAPFILEHEADER);
    static_assert(fileHeaderSize == 14);
    const auto pixelOffset = fileHeaderSize + infoSize;
    if (!pixelSize || pixelSize > (std::numeric_limits<DWORD>::max)() - pixelOffset - 40u) return nullptr;

    // The stock size word is forty bytes longer than the actual payload.
    const BITMAPFILEHEADER header{0x4d42, pixelOffset + pixelSize + 40u, 0, 0, pixelOffset};
    const auto scratch = CreateCompatibleBitmap(dc, info.header.biWidth, info.header.biHeight);
    if (!scratch) return nullptr;
    const auto previous = SelectObject(dc, scratch);
    UpdaterCleanup restore{[&] { SelectObject(dc, previous); DeleteObject(scratch); }};
    return make_legacy_resource_packet(pixelOffset + pixelSize, [&](BYTE* bytes) {
        if (!GetDIBits(dc, bitmap, 0, info.header.biHeight, bytes + pixelOffset, dib, DIB_RGB_COLORS) ||
            info.header.biSizeImage != pixelSize) return false;
        std::memcpy(bytes, &header, fileHeaderSize);
        std::memcpy(bytes + fileHeaderSize, &info, infoSize);
        return true;
    });
}

// 0042A910: the WIM encoder accepts only the 32-bit raw image storage.
Ref encode_legacy_wim_0042a910(const RawColorImage& image) {
    if (image.pixels.format != 2) return nullptr;
    const DWORD width = image.pixels.width, height = image.pixels.height;
    const auto pixelSize = std::uint64_t{width} * height * 4u;
    constexpr DWORD headerSize = 16;
    if (pixelSize > (std::numeric_limits<DWORD>::max)() - headerSize) return nullptr;
    return make_legacy_resource_packet(headerSize + static_cast<DWORD>(pixelSize), [&](BYTE* bytes) {
        std::memcpy(bytes, "WIM", 3);
        constexpr DWORD depth = 32;
        std::memcpy(bytes + 3, &depth, sizeof depth);
        bytes[7] = image.usesAlpha != 0;
        std::memcpy(bytes + 8, &width, sizeof width);
        std::memcpy(bytes + 12, &height, sizeof height);
        if (pixelSize) std::memcpy(bytes + headerSize, image.pixels.data, static_cast<DWORD>(pixelSize));
        return true;
    });
}

// 00435C20 supplies the color bitmap and AND mask to the standard image reader.
Ref encode_legacy_icon_00467800(ImageDisplay* display, HICON icon) {
    ICONINFO info{};
    if (!GetIconInfo(icon, &info)) return nullptr;
    UpdaterCleanup bitmaps{[&] { DeleteObject(info.hbmColor); DeleteObject(info.hbmMask); }};
    auto* const mask = static_cast<Ref>(cpp_allocate_0048c65e(0x10));
    if (!mask) return nullptr;
    field<NativeMethod const*, 0>(mask) = image_mask_vtable_004a918c;
    field<LONG, 4>(mask) = 0;
    field<ImageDisplay*, 8>(mask) = retain(display);
    field<HBITMAP, 0xc>(mask) = std::exchange(info.hbmMask, nullptr);
    const ScopedText maskOwner{retain(mask)};
    auto* const image = static_cast<NativeImage*>(cpp_allocate_0048c65e(sizeof(NativeImage)));
    if (!image) return nullptr;
    construct_wrapped_image_00435e70(::new (image) NativeImage, display, info.hbmColor, maskOwner.object);
    info.hbmColor = nullptr;
    const ScopedText color{reinterpret_cast<Ref>(retain(image))};
    ScopedText raw{nullptr};
    read_native_image_00436150(reinterpret_cast<NativeImage*>(color.object), nullptr, &raw.object);
    return raw.object ? encode_legacy_wim_0042a910(*reinterpret_cast<RawColorImage*>(raw.object)) : nullptr;
}

// The string-reader part of 00467CF0 and 00467E90.
Ref read_legacy_resource_text(HINSTANCE module, WORD id, bool blendGray) {
    char bytes[MAX_PATH]{};
    if (!LoadStringA(module, id, bytes, sizeof bytes)) return nullptr;
    ScopedText text{make_resource_text(bytes)};
    if (blendGray && has_palette_components_0043b7b0(text.object)) {
        const auto color = pack_palette_components_0043b9e0(text.object);
        const auto halfWhite = [](DWORD channel) { return 255 - static_cast<int>(255 - (channel & 0xffu)) / 2; };
        wsprintfA(bytes, "%d, %d, %d", halfWhite(color >> 16), halfWhite(color >> 8), halfWhite(color));
        return make_resource_text(bytes);
    }
    return std::exchange(text.object, nullptr);
}

} // namespace
