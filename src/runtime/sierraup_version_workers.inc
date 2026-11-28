namespace {

struct ProductPatch {
    CountedString name, host, destination, description, url, newVersion, product;
    BYTE opensBrowser;
    DWORD size, checksum, field7c, field80;
};
static_assert(sizeof(ProductPatch) == 0x84 && offsetof(ProductPatch, url) == 0x40 &&
              offsetof(ProductPatch, opensBrowser) == 0x70 && offsetof(ProductPatch, size) == 0x74);

void destroy_product_patch_00432130(ProductPatch& patch) {
    release_string(patch.product);
    release_string(patch.newVersion);
    release_string(patch.url);
    release_string(patch.description);
    release_string(patch.destination);
    release_string(patch.host);
    release_string(patch.name);
}

// 004320C0 drops the selection before freeing each patch and its list node.
void clear_update_patches_004320c0(UpdaterContext& context) {
    context.selectedPatch = nullptr;
    clear_updater_list(context.patchList, [](UpdaterPatchNode& node) {
        if (auto* const patch = static_cast<ProductPatch*>(node.patch)) {
            destroy_product_patch_00432130(*patch);
            crt_free_0048f17d(patch);
        }
    });
}

// 00458190 copies the version operation's offers into the updater's patch list.
void copy_product_patch_offers_00458190(UpdaterContext& context, const UpdaterList<UpdaterPatchNode>& offers) {
    clear_update_patches_004320c0(context);
    auto& reader = *context_reader(&context);
    auto& patches = context.patchList;
    const auto copy = [](CountedString& to, const CountedString& from) {
        assign_string_00404580(to, from, 0, 0xffffffffu);
    };
    for (auto* offer = offers.head->next; offer != offers.head; offer = offer->next) {
        const auto source = offer->patch;
        auto* const storage = cpp_allocate_0048c65e(sizeof(ProductPatch));
        if (!storage) throw std::bad_alloc();
        auto& patch = *::new (storage) ProductPatch{};
        UpdaterCleanup owner{[&] { destroy_product_patch_00432130(patch); crt_free_0048f17d(&patch); }};
        copy(patch.name, field<CountedString, 0x38>(source));
        copy(patch.destination, field<CountedString, 0x90>(source));
        copy(patch.host, field<CountedString, 0x60>(source));
        copy(patch.url, field<CountedString, 0x70>(source));
        copy(patch.product, field<CountedString, 0x18>(source));
        patch.opensBrowser = field<BYTE, 0xa0>(source);
        const auto& description = field<CountedString, 0x80>(source);
        if (description.length) {
            copy(patch.description, description);
        } else {
            ScopedText caption{nullptr};
            reader.get_resource_text_0042f210(&caption.object, 0x232b);
            const ScopedText host{retain(allocate_text([&](void* textStorage) {
                return construct_counted_text_0041bac0(textStorage, patch.host);
            }))};
            append_about_version_00401cc0(caption.object, host.object);
            const ScopedCountedString text([&](CountedString& value) { copy_text_bytes_0041c0d0(caption.object, &value); });
            copy(patch.description, text.value);
        }
        copy(patch.newVersion, field<CountedString, 0x48>(source));
        patch.size = field<DWORD, 0x5c>(source);
        patch.checksum = field<DWORD, 0x58>(source);
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(UpdaterPatchNode)))
            UpdaterPatchNode{patches.head, patches.head->previous, &patch};
        node->previous->next = node;
        patches.head->previous = node;
        ++patches.count;
        owner.dismiss();
    }
}

struct VersionOffer {
    NativeMethod const* table;
    LONG references;
    CountedString category, product, targetVersion, name, version;
    DWORD checksum, size;
    CountedString host, url, description, destination;
    BYTE opensBrowser, fromVersionReply;
};
static_assert(sizeof(VersionOffer) == 0xa4 && offsetof(VersionOffer, name) == 0x38 &&
              offsetof(VersionOffer, checksum) == 0x58 && offsetof(VersionOffer, url) == 0x70 &&
              offsetof(VersionOffer, opensBrowser) == 0xa0);

void* __fastcall delete_version_offer_00481b50(VersionOffer* offer, void*, unsigned flags) {
    release_string(offer->destination);
    release_string(offer->description);
    release_string(offer->url);
    release_string(offer->host);
    release_string(offer->version);
    release_string(offer->name);
    release_string(offer->targetVersion);
    release_string(offer->product);
    release_string(offer->category);
    offer->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(offer);
    return offer;
}

NativeMethod const version_offer_vtable_004a9f54[]{
    reinterpret_cast<NativeMethod>(delete_version_offer_00481b50),
};

// 0043F610 reads a counted range without accepting a partial value.
struct VersionReplyReader {
    const BYTE* bytes;
    std::uint32_t remaining;

    const BYTE* take(std::uint32_t count) {
        if (count > remaining) {
            char message[] = "Attempt to read past end of buffer.";
            throw WONAPI::ReadBufferException({static_cast<BYTE>(count), message, sizeof(message) - 1, 0});
        }
        const auto* const first = bytes;
        if (count) bytes += count;
        remaining -= count;
        return first;
    }
    template<class Int>
    Int read() {
        Int result;
        std::memcpy(&result, take(sizeof(result)), sizeof(result));
        return result;
    }
    void read_text(CountedString& destination) {
        const auto length = read<WORD>();
        const auto* const source = reinterpret_cast<const char*>(take(length));
        const CountedString view{destination.allocator, const_cast<char*>(source), length, 0};
        assign_string_00404580(destination, view, 0, length);
    }
};

// 00481F90 reads the payload after the server header and sequence checks.
void read_version_offers_00481f90(Ref operation, VersionReplyReader reply) {
    auto& version = field<CountedString, 0x158>(operation);
    reply.read_text(version);
    reply.read_text(field<CountedString, 0x168>(operation));
    auto& offers = field<UpdaterList<UpdaterPatchNode>, 0x148>(operation);
    for (auto count = reply.read<WORD>(); count; --count) {
        const auto size = reply.read<WORD>();
        const ScopedText owner{retain(allocate_view(sizeof(VersionOffer), [](void* storage) {
            auto& offer = *::new (storage) VersionOffer{};
            offer.table = version_offer_vtable_004a9f54;
            return static_cast<Ref>(storage);
        }))};
        auto& offer = field<VersionOffer, 0>(owner.object);
        assign_string_00404580(offer.targetVersion, version, 0, 0xffffffffu);
        offer.fromVersionReply = 1;
        const auto settings = field<Ref, 0x144>(operation);
        assign_string_00404580(offer.category, field<CountedString, 8>(settings), 0, 0xffffffffu);
        VersionReplyReader row{reply.take(size), size};
        row.read_text(offer.name);
        row.read_text(offer.version);
        offer.checksum = row.read<DWORD>();
        offer.size = row.read<DWORD>();
        row.read_text(offer.host);
        row.read_text(offer.url);
        row.read_text(offer.description);
        row.read_text(offer.destination);
        offer.opensBrowser = row.read<BYTE>() != 0;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(UpdaterPatchNode)))
            UpdaterPatchNode{offers.head, offers.head->previous, retain(owner.object)};
        node->previous->next = node;
        offers.head->previous = node;
        ++offers.count;
    }
}

void prepare_updater_patch_004552d0(UpdaterContext& context) {
    const ScopedText name{make_resource_text("SierraUpdate")};
    assign_reference(context.displayName, name.object);
    assign_string_00404580(context.configuration[0], updater_name_004c8ed0, 0, 0xffffffffu);
    assign_string_00404580(context.configuration[5], context.configuration[8], 0, 0xffffffffu);
    assign_string_00404580(context.configuration[1], language_code_004c8ee0, 0, 0xffffffffu);
    const CountedString empty{};
    assign_string_00404580(context.requestText[1], empty, 0, 0xffffffffu);
    context.requestFlags[1] = 0;
    assign_string_00404580(context.configuration[3], empty, 0, 0xffffffffu);
    assign_string_00404580(context.restarterText, empty, 0, 0xffffffffu);
}

void set_version_worker_error(UpdateControlRequest& request, int status) {
    set_update_request_text(request, 0x2396);
    const ScopedText name{make_resource_text(transport_status_name_00482d80(status))};
    const ScopedText token{make_resource_text("%ERROR%")};
    replace_resource_text_0043ac70(&request.text.object, &token.object, &name.object);
}

} // namespace

void __fastcall complete_updater_version_worker_00455560(void* storage, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& request = workers.requests[3];
    auto& context = *context_004345e0();
    assign_string_00404580(context.configuration[6], field<CountedString, 0x158>(operation), 0, 0xffffffffu);
    switch (const int status = update_control_operation_status(operation)) {
    case 0:
    case -2816:
        workers.firstSelection = 0;
        set_update_request_text(request, 0x238a);
        break;
    case -2814:
        prepare_updater_patch_004552d0(context);
        workers.firstSelection = 1;
        set_update_request_text(request, 0x2390);
        copy_product_patch_offers_00458190(context, field<UpdaterList<UpdaterPatchNode>, 0x148>(operation));
        break;
    case -2815:
        startup_log_00439070("SierraUp's version is out of date, but no updates (from this version) found.\n");
        workers.firstSelection = static_cast<DWORD>(-7);
        set_update_request_text(request, 0x2395);
        break;
    case 100001:
        startup_log_00439070("Version request timed out.\n");
        workers.firstSelection = static_cast<DWORD>(-3);
        set_update_request_text(request, 0x2397);
        break;
    default:
        startup_log_00439070("SierraUp version info request failed.\n");
        workers.firstSelection = static_cast<DWORD>(-3);
        set_version_worker_error(request, status);
        break;
    }
    dispatch_update_control_listeners(request);
    const int status = update_control_operation_status(operation);
    if (status == 0 || status == -2816) start_update_control_workers_004562c0(workers);
}

void __fastcall complete_product_version_worker_00455b20(void* storage, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& request = workers.requests[4];
    auto& context = *context_004345e0();
    assign_string_00404580(context.workPath, field<CountedString, 0x168>(operation), 0, 0xffffffffu);
    assign_string_00404580(context.configuration[6], field<CountedString, 0x158>(operation), 0, 0xffffffffu);
    switch (const int status = update_control_operation_status(operation)) {
    case 0:
        context.selectedPatchFlags[1] = 0;
        workers.secondSelection = 0;
        set_update_request_text(request, 0x238a);
        break;
    case -2816:
    case -2814: {
        const bool optional = status == -2816;
        context.selectedPatchFlags[1] = optional;
        workers.secondSelection = optional ? 3u : 1u;
        set_update_request_text(request, optional ? 0x2391 : 0x2390);
        copy_product_patch_offers_00458190(context, field<UpdaterList<UpdaterPatchNode>, 0x148>(operation));
        break;
    }
    case -2815:
        startup_log_00439070("Version is out of date, but no updates (from this version) found.\n");
        workers.secondSelection = static_cast<DWORD>(-7);
        set_update_request_text(request, 0x2394);
        break;
    case 100001:
        startup_log_00439070("Version request timed out.\n");
        workers.secondSelection = static_cast<DWORD>(-3);
        set_update_request_text(request, 0x2397);
        break;
    default: {
        startup_log_00439070("Game version info request failed.\n");
        workers.secondSelection = static_cast<DWORD>(-3);
        set_version_worker_error(request, status);
        break;
    }
    }
    dispatch_update_control_listeners(request);
    if (!update_control_operation_status(operation)) start_update_control_workers_004562c0(workers);
}
