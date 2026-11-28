#include "paintkit_play50_resources.h"
#include "paintkit_play50_range.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <list>
#include <new>
#include <optional>
#include <string>
#include <vector>
#include <windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86) || !defined(__clang__)
#error Compile the Play50 resource vtables with Clang for the Win32 Microsoft ABI.
#endif

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word archiveTag = 0x4352424c; // LBRC
constexpr Word subcatalogType = 0x434f5453; // STOC
constexpr Word animationType = 0x4d494e41; // ANIM
constexpr Word borrowPacket = 0x89f9;
constexpr Word releasePacket = 0x89fa;
constexpr Word loadedPacket = 0x15;
constexpr Word unloadedPacket = 0x16;
constexpr Word readyPacket = 3;
constexpr Word outerHeaderBytes = 0x10;
constexpr Word directoryHeaderBytes = 0x10;
constexpr Word diskGroupBytes = 8;
constexpr Word diskRecordBytes = 0x14;
constexpr std::int32_t maxDeferredOptions = 4;
constexpr std::uint16_t modeMask = 3;
constexpr std::uint16_t fileReadMode = 2;
constexpr std::uint16_t heapPayload = 0x20;
constexpr std::uint16_t releasedPayload = 0x40;
constexpr std::uint16_t wholeSegmentRelease = 0x80;

template<class T>
T load(const std::byte* bytes) {
    T result;
    std::memcpy(&result, bytes, sizeof(result));
    return result;
}

template<std::size_t N>
void send(Dispatch* parent, Word id, const Word (&arguments)[N]) {
    if (!parent) return;
    struct {
        Packet header;
        Word words[N];
    } packet{{static_cast<Word>(sizeof(Packet) + sizeof(arguments)), id, static_cast<Word>(N)}, {}};
    std::memcpy(packet.words, arguments, sizeof(arguments));
    parent->vtable->send(parent, &packet.header);
}

HANDLE openArchive(const char* path) {
    return CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
}

class ArchiveMap {
public:
    ArchiveMap() = default;
    ~ArchiveMap() {
        if (bytes) UnmapViewOfFile(bytes);
    }
    ArchiveMap(const ArchiveMap&) = delete;
    ArchiveMap& operator=(const ArchiveMap&) = delete;

    bool open(const char* path) {
        const auto file = openArchive(path);
        if (file == INVALID_HANDLE_VALUE) return false;
        LARGE_INTEGER length;
        if (GetFileSizeEx(file, &length) && length.QuadPart >= outerHeaderBytes &&
            length.QuadPart <= (std::numeric_limits<Word>::max)()) {
            size = static_cast<Word>(length.QuadPart);
            const auto mapping = CreateFileMappingA(file, nullptr, PAGE_WRITECOPY, 0, 0, nullptr);
            if (mapping) {
                bytes = static_cast<const std::byte*>(MapViewOfFile(mapping, FILE_MAP_COPY, 0, 0, 0));
                CloseHandle(mapping);
            }
        }
        CloseHandle(file);
        return bytes != nullptr;
    }

    const std::byte* bytes = nullptr;
    Word size = 0;
};

struct Record {
    Word offset;
    Word size;
    std::uint16_t id;
    std::uint16_t flags;
    bool notifyAfterRetire = false;
    std::uint16_t uses = 0;
    const std::byte* data = nullptr;
    std::unique_ptr<std::byte[]> owned{};

    const std::byte* retain() {
        ++uses;
        return data;
    }
};

struct Group {
    Word type;
    std::vector<Record> records;

    std::size_t match(Word id, std::size_t first = 0) const {
        while (first < records.size() && records[first].id != id) ++first;
        return first;
    }
};

class Library;

struct RangeQueue {
    Library* newest = nullptr;
    Library* previous = nullptr;
    std::uint64_t nextOrder = 0;
    std::uint64_t removals = 0;
};

struct ArchiveReader final : ResourceReader {
    ArchiveReader(Library& library, Group& group, std::size_t first);

    static const std::byte* __thiscall read(ResourceReader*, Word first, Word end);
    static void __thiscall releaseRange(ResourceReader*, Word first, Word end);
    static Word __thiscall size(ResourceReader*);
    static Word __thiscall segmented(ResourceReader*);
    static ResourceReader* __thiscall destroy(ResourceReader*, Word flags);

    static const ResourceReaderVtable slots;
    Library& library;
    Group& group;
    const std::size_t first;
    const Word id;
    std::unique_ptr<std::byte[]> joined;
};

class Library {
public:
    Library(Word id, const char* path, Dispatch* parent, Word options, RangeQueue& queue)
        : id(id), queue_(queue), order_(++queue.nextOrder), priority_(options), path_(path), parent_(parent) {}
    Library(Word id, const ArchiveMap& view, Word origin, Dispatch* parent, RangeQueue& queue)
        : id(id), queue_(queue), order_(++queue.nextOrder), priority_(1),
          parent_(parent), view_(&view), origin_(origin), nested_(true) {}
    ~Library() { unlinkRange(); }

    bool open();
    void preload() { advanceOwn(limit); }

    static void readScheduled(RangeQueue& queue, Word budgetMilliseconds);
    const std::byte* borrow(Word id, Word type);
    ResourceReader* openReader(Word id, Word type);
    Word size(Word id, Word type);
    void release(Word id, Word type);
    void unload();
    bool setEnabled(bool enabled, DispatchOwner::LibraryPathResolver resolve, void* context);
    const std::byte* borrowSegment(Record& record);
    void releaseSegment(Record& record);
    bool retireSubcatalogRange(const std::byte* token);

    const Word id;

private:
    struct Resource {
        Library* leaf;
        Group* group;
        std::size_t index;
        explicit operator bool() const noexcept { return leaf != nullptr; }
        Record& row() const { return group->records[index]; }
    };
    bool readDirectory(Word payloadSize);
    Resource findLocal(Word identifier, Word type, bool checkEnabled = true);
    Resource findResource(Word identifier, Word type);
    const std::byte* borrowChild(const Record& record, Word identifier, Word type);
    const std::byte* borrowSubcatalog(Word identifier);
    bool openChild(Word bytes);
    Word readRemaining() const;
    void advanceOwn(Word bytes);
    void advanceChild(Word bytes);
    void cacheChildRow(Record& record);
    bool copyChildRow(Record& record);
    void retireRange();
    void linkRange();
    void unlinkRange();
    Word readScore() const;
    void notify(Word packet, Word recordId, Word type);
    const std::byte* bytesAt(Word offset) const { return view_->bytes + origin_ + offset; }

    RangeQueue& queue_;
    Library* nextRange_ = nullptr;
    Library** rangeLink_ = nullptr;
    const std::uint64_t order_;
    const Word priority_;
    Word age_ = 0;
    Word limit = 0;
    std::string path_;
    Dispatch* parent_;
    ArchiveMap original_;
    std::list<ArchiveMap> reopened_;
    const ArchiveMap* view_ = &original_;
    std::vector<Group> groups_;
    std::list<Library> children_;
    std::optional<ArchiveRange> range_;
    Word origin_ = outerHeaderBytes;
    bool nested_ = false;
    Word directoryEnd_ = 0;
    Word available_ = 0;
    bool enabled_ = true;
    bool activeRange_ = true;
};

// 0x1000CEC0, 0x1000C370, 0x1000C780. The directory base follows both headers.
bool Library::open() {
    if (!original_.open(path_.c_str()) || original_.size < outerHeaderBytes + directoryHeaderBytes) {
        return false;
    }
    const auto* header = original_.bytes;
    if (load<Word>(header) != archiveTag || load<Word>(header + 12) < 0x201) return false;
    const auto directoryBytes = load<Word>(header + 4);
    const auto dataBytes = load<Word>(header + 8);
    const auto payloadSize = original_.size - outerHeaderBytes;
    if (directoryBytes > payloadSize || dataBytes > payloadSize - directoryBytes) return false;
    limit = directoryBytes + dataBytes;
    if (!readDirectory(payloadSize)) return false;
    linkRange();
    return true;
}

bool Library::readDirectory(Word payloadSize) { // 0x1000C370
    if (payloadSize < directoryHeaderBytes || limit > payloadSize) return false;
    const Word groupCount = load<Word>(bytesAt(0));
    const Word tableBytes = load<Word>(bytesAt(4));
    if (tableBytes > payloadSize - directoryHeaderBytes) return false;
    directoryEnd_ = directoryHeaderBytes + tableBytes;
    if (directoryEnd_ > limit || groupCount > tableBytes / diskGroupBytes) {
        return false;
    }
    const auto* table = bytesAt(directoryHeaderBytes);
    groups_.reserve(groupCount);
    for (Word i = 0; i < groupCount; ++i) {
        const auto* entry = table + i * diskGroupBytes;
        const Word type = load<Word>(entry);
        Word cursor = load<Word>(entry + 4);
        auto& current = groups_.emplace_back(Group{type, {}});
        if (!cursor) continue;
        if (cursor < groupCount * diskGroupBytes || cursor > tableBytes) return false;
        for (;;) {
            if (diskRecordBytes > tableBytes - cursor) return false;
            const auto* row = table + cursor;
            const auto identifier = load<std::uint16_t>(row + 0x0c);
            if (!identifier) break;
            const auto offset = load<Word>(row);
            const auto size = load<Word>(row + 4);
            const auto flags = load<std::uint16_t>(row + 0x0e);
            const Word fileLimit = (flags & modeMask) >= fileReadMode ? view_->size : payloadSize;
            if (offset > fileLimit || size > fileLimit - offset) return false;
            current.records.push_back({offset, size, identifier, flags});
            cursor += diskRecordBytes;
        }
    }
    return true;
}

bool Library::openChild(Word bytes) {
    limit = bytes;
    if (!readDirectory(bytes)) return false;
    Word capacity = 0x50000;
    const auto hint = load<std::uint16_t>(bytesAt(12));
    if (hint > 0x80 && hint < 0x4000 && load<Word>(bytesAt(0)) < 0x20)
        capacity = 0x10000u + 3072u * hint;
    if (directoryEnd_ >= capacity) return false;
    range_.emplace(bytesAt(0), bytes, capacity);
    advanceChild(directoryEnd_);
    return available_ >= directoryEnd_;
}

Library::Resource Library::findLocal(Word identifier, Word type, bool checkEnabled) {
    if ((checkEnabled && !enabled_) || available_ < directoryEnd_) return {};
    for (auto& group : groups_) {
        if (group.type != type) continue;
        const auto index = group.match(identifier);
        if (index != group.records.size()) return {this, &group, index};
        break;
    }
    return {};
}

Library::Resource Library::findResource(Word identifier, Word type) {
    if (!enabled_) return {};
    for (auto& child : children_)
        if (const auto row = child.findLocal(identifier, type)) return row;
    return findLocal(identifier, type);
}

// 0x1000D057. STOC returns the leaf only when its ANIM row has the owned bit.
const std::byte* Library::borrowSubcatalog(Word identifier) {
    const auto match = [identifier](Library& leaf) {
        if (leaf.id != identifier) return false;
        const auto entry = leaf.findLocal(identifier, animationType);
        return entry && (entry.row().flags & heapPayload);
    };
    for (auto& child : children_)
        if (match(child)) return reinterpret_cast<const std::byte*>(&child);
    return match(*this) ? reinterpret_cast<const std::byte*>(this) : nullptr;
}

// 0x1000D104. Nested records use an absolute file offset.
const std::byte* Library::borrowChild(const Record& record, Word identifier, Word type) {
    if (record.offset > view_->size || record.size > view_->size - record.offset) return nullptr;
    auto& child = children_.emplace_front(record.id, *view_, record.offset, parent_, queue_);
    if (!child.openChild(record.size)) {
        children_.pop_front();
        return nullptr;
    }
    child.linkRange();
    auto entry = child.findLocal(identifier, type);
    return entry ? child.borrowSegment(entry.row()) : nullptr;
}

void Library::notify(Word packet, Word recordId, Word type) {
    send(parent_, packet, {recordId, type, reinterpret_cast<Word>(this)});
}

Word Library::readRemaining() const {
    if (nested_) return range_ ? range_->remaining() : 0;
    const auto readable = (std::min)(limit, view_->size - outerHeaderBytes);
    return available_ < readable ? readable - available_ : 0;
}

void Library::linkRange() { // 0x10005BC0
    nextRange_ = queue_.newest;
    rangeLink_ = &queue_.newest;
    if (nextRange_) nextRange_->rangeLink_ = &nextRange_;
    queue_.newest = this;
}

void Library::unlinkRange() {
    if (!rangeLink_) return;
    *rangeLink_ = nextRange_;
    if (nextRange_) nextRange_->rangeLink_ = rangeLink_;
    if (queue_.previous == this) queue_.previous = nullptr;
    rangeLink_ = nullptr;
    ++queue_.removals;
}

Word Library::readScore() const { // 0x10005E70
    return 4u * priority_ + age_;
}

void Library::readScheduled(RangeQueue& queue, Word budget) { // 0x10005D90
    if (budget > 0x40000000u) return;
    for (auto* range = queue.newest; range; range = range->nextRange_) {
        if (!range->activeRange_ || (!range->readRemaining() && (!range->range_ || !range->range_->resident())))
            range->retireRange();
    }

    Library* selected = nullptr;
    for (auto* range = queue.newest; range; range = range->nextRange_) { // 0x10005D40
        if (!range->enabled_) continue;
        if (!selected || range->readScore() > selected->readScore()) selected = range;
        ++range->age_;
    }
    if (!selected) return;

    const auto estimate = 1200u * budget;
    auto amount = selected->readRemaining();
    if (amount >= estimate + 0x800u) amount = estimate;
    if (selected != queue.previous && amount > 0x10u) amount = 0x10u;
    const auto order = selected->order_;
    const auto removals = queue.removals;
    selected->advanceOwn(amount);
    if (removals != queue.removals) {
        selected = queue.newest;
        while (selected && selected->order_ != order) selected = selected->nextRange_;
    }
    if (queue.previous) queue.previous->age_ = 1;
    queue.previous = selected;
    if (selected) selected->age_ = 8;
}

// 0x1000C5D0 and 0x1000CCB0. Announce each row before detaching the range.
void Library::advanceOwn(Word bytes) {
    if (!enabled_ || !activeRange_) return;
    if (nested_) {
        advanceChild(bytes);
        return;
    }
    const Word readable = (std::min)(limit, view_->size - outerHeaderBytes);
    if (available_ >= readable) return;
    available_ += (std::min)(bytes, readable - available_);
    if (available_ < directoryEnd_) return;
    for (auto& group : groups_) {
        for (auto& record : group.records) {
            if (!record.data && record.offset + record.size <= available_) {
                record.data = bytesAt(record.offset);
                notify(loadedPacket, record.id, group.type);
            }
        }
    }
    if (available_ == limit && activeRange_) {
        send(parent_, readyPacket, {id});
        activeRange_ = false;
    }
}

bool Library::copyChildRow(Record& row) {
    auto owned = std::unique_ptr<std::byte[]>(new (std::nothrow) std::byte[row.size]);
    if (!owned) return false;
    range_->copy(owned.get(), row.data, row.size);
    row.data = owned.get();
    row.owned = std::move(owned);
    row.flags |= heapPayload;
    return true;
}

void Library::cacheChildRow(Record& row) { // 0x1000C470
    row.data = range_->at(row.offset);
    if ((row.flags & heapPayload) && !copyChildRow(row)) {
        row.data = nullptr;
    }
}

void Library::advanceChild(Word bytes) {
    if (!range_ || !activeRange_) return;
    range_->advance(bytes);
    available_ = range_->loaded();
    if (available_ < directoryEnd_) return;
    Word keep = available_;
    const auto head = available_ - range_->resident();
    for (auto& group : groups_) {
        for (auto& row : group.records) {
            if (row.flags & releasedPayload) {
                row.data = nullptr;
                continue;
            }
            if (!row.data && row.offset >= head && row.offset <= available_ &&
                row.size <= available_ - row.offset) {
                cacheChildRow(row);
            }
            if (!row.owned)
                keep = (std::min)(keep, row.offset);
        }
    }
    range_->discardBefore(keep);
}

void Library::retireRange() { // 0x10005CD0 / 0x1000CE40
    unlinkRange();
    activeRange_ = false;
    if (!range_) return;
    for (auto& group : groups_) {
        for (auto& row : group.records) {
            if (row.owned) continue;
            row.notifyAfterRetire = row.data != nullptr;
            row.data = nullptr;
        }
    }
    range_.reset();
}

bool Library::retireSubcatalogRange(const std::byte* token) {
    if (token == reinterpret_cast<const std::byte*>(this)) {
        retireRange();
        return true;
    }
    for (auto& child : children_)
        if (child.retireSubcatalogRange(token)) return true;
    return false;
}

// 0x1000C890 and 0x1000C8D0. A reader advances only its own library.
const std::byte* Library::borrowSegment(Record& record) {
    if (!record.data && enabled_ && activeRange_ && record.offset + record.size > available_) {
        advanceOwn(record.offset + record.size - available_);
    }
    if (record.data && range_ && !(record.flags & heapPayload) &&
        record.size > range_->capacity() - record.offset % range_->capacity() &&
        !copyChildRow(record)) return nullptr;
    return record.data ? record.retain() : nullptr;
}

// 0x1000D040. A mode-2 miss reads a separate owned buffer from the same file.
const std::byte* Library::borrow(Word identifier, Word type) {
    if (!enabled_) return nullptr;
    if (type == subcatalogType) return borrowSubcatalog(identifier);
    const auto entry = findResource(identifier, type);
    if (!entry) return nullptr;
    auto& leaf = *entry.leaf;
    auto& record = entry.row();
    if (record.data) return leaf.borrowSegment(record);
    switch (record.flags & modeMask) {
    case 0:
    case 1:
        return leaf.borrowSegment(record);
    case fileReadMode: {
        if (record.offset > view_->size || record.size > view_->size - record.offset) return nullptr;
        auto buffer = std::unique_ptr<std::byte[]>(new (std::nothrow) std::byte[record.size]);
        if (!buffer) return nullptr;
        std::memcpy(buffer.get(), view_->bytes + record.offset, record.size);
        record.data = buffer.get();
        record.owned = std::move(buffer);
        record.flags |= heapPayload;
        record.retain();
        leaf.notify(loadedPacket, record.id, 0);
        return record.data;
    }
    default:
        return borrowChild(record, identifier, type);
    }
}

// 0x1000CFC0. An open reader does not acquire any row yet.
ResourceReader* Library::openReader(Word identifier, Word type) {
    const auto entry = findResource(identifier, type);
    if (!entry) return nullptr;
    const auto flags = entry.row().flags;
    if (!entry.leaf->activeRange_ && flags != 1 && !(flags & heapPayload)) return nullptr;
    return new (std::nothrow) ArchiveReader(*entry.leaf, *entry.group, entry.index);
}

Word Library::size(Word identifier, Word type) { // 0x1000D2F0
    const auto entry = findResource(identifier, type);
    return entry ? entry.row().size : 0;
}

// 0x1000C950. A zero count does not release a row twice.
void Library::releaseSegment(Record& record) {
    if (!record.uses || --record.uses) return;
    if (record.flags & heapPayload) {
        if (record.data) notify(unloadedPacket, record.id, 0);
        record.owned.reset();
        record.data = nullptr;
        record.flags &= ~heapPayload;
        record.flags |= releasedPayload;
    } else if (activeRange_) {
        record.flags |= releasedPayload;
    }
}

void Library::release(Word identifier, Word type) { // 0x1000D340
    for (auto child = children_.begin(); child != children_.end();) {
        const auto entry = child->findLocal(identifier, type, false);
        if (!entry) {
            ++child;
        } else if (child->id == entry.row().id) {
            child->unload();
            child = children_.erase(child);
        } else {
            child->releaseSegment(entry.row());
            ++child;
        }
    }
    if (const auto entry = findLocal(identifier, type, false))
        releaseSegment(entry.row());
}

void Library::unload() { // 0x1000C6C0, 0x1000CA00
    for (auto& child : children_) child.unload();
    children_.clear();
    if (available_ < directoryEnd_) return;
    for (auto& group : groups_) {
        for (auto& record : group.records) {
            if (record.data || record.notifyAfterRetire) notify(unloadedPacket, record.id, group.type);
            record.data = nullptr;
            record.owned.reset();
        }
    }
}

bool Library::setEnabled(bool enabled, DispatchOwner::LibraryPathResolver resolve, void* context) {
    if (enabled && !enabled_) {
        const auto* resolvedPath = resolve ? resolve(context, id) : nullptr;
        auto& fresh = reopened_.emplace_back();
        if (resolvedPath && *resolvedPath && fresh.open(resolvedPath)) {
            path_ = resolvedPath;
        } else if (!fresh.open(path_.c_str())) {
            reopened_.pop_back();
            return false;
        }
        // Old views still back previously published rows.
        view_ = &fresh;
    }
    enabled_ = enabled;
    return true;
}

const ResourceReaderVtable ArchiveReader::slots = {
    read, releaseRange, size, segmented, destroy,
};

ArchiveReader::ArchiveReader(Library& library, Group& group, std::size_t first)
    : ResourceReader{&slots}, library(library), group(group), first(first), id(group.records[first].id) {}

// 0x1000D470. Equality at the first segment's end takes the joined-buffer path.
const std::byte* __thiscall ArchiveReader::read(ResourceReader* reader, Word begin, Word end) {
    auto& self = *static_cast<ArchiveReader*>(reader);
    auto& records = self.group.records;
    Word offset = 0;
    auto index = self.first;
    for (; index < records.size(); index = self.group.match(self.id, index + 1)) {
        if (begin - offset < records[index].size) break;
        offset += records[index].size;
    }
    if (index == records.size() || end < begin) return nullptr;
    if (end - offset < records[index].size) {
        const auto* data = self.library.borrowSegment(records[index]);
        return data ? data + (begin - offset) : nullptr;
    }

    self.joined.reset(new (std::nothrow) std::byte[end - begin]);
    if (!self.joined) return nullptr;
    auto* destination = self.joined.get();
    auto position = begin;
    for (; index < records.size() && position < end; index = self.group.match(self.id, index + 1)) {
        auto& record = records[index];
        const auto start = position - offset;
        const auto count = (std::min)(end - position, record.size - start);
        if (const auto* data = self.library.borrowSegment(record)) {
            std::memcpy(destination, data + start, count);
        } else {
            std::memset(destination, 0, count);
        }
        offset += record.size;
        position += count;
        destination += count;
    }
    std::memset(destination, 0, end - position);
    return self.joined.get();
}

// 0x1000D620. The normal path includes the segment beginning at end.
void __thiscall ArchiveReader::releaseRange(ResourceReader* reader, Word begin, Word end) {
    auto& self = *static_cast<ArchiveReader*>(reader);
    const bool wholeSegments = (self.group.records[self.first].flags & wholeSegmentRelease) != 0;
    Word offset = 0;
    for (auto i = self.first; i < self.group.records.size(); i = self.group.match(self.id, i + 1)) {
        auto& record = self.group.records[i];
        const auto next = offset + record.size;
        if (next > begin) {
            if (offset > end || (wholeSegments && next > end)) break;
            if (wholeSegments) record.uses = 1;
            self.library.releaseSegment(record);
        }
        offset = next;
    }
}

Word __thiscall ArchiveReader::size(ResourceReader* reader) { // 0x1000D5D0
    const auto& self = *static_cast<ArchiveReader*>(reader);
    Word size = 0;
    for (auto i = self.first; i < self.group.records.size(); i = self.group.match(self.id, i + 1)) {
        size += self.group.records[i].size;
    }
    return size;
}

Word __thiscall ArchiveReader::segmented(ResourceReader* reader) { // 0x1000D600
    const auto& self = *static_cast<ArchiveReader*>(reader);
    return self.group.match(self.id, self.first + 1) != self.group.records.size();
}

ResourceReader* __thiscall ArchiveReader::destroy(ResourceReader* reader, Word flags) { // 0x1000CA90
    auto* self = static_cast<ArchiveReader*>(reader);
    if (flags & 1) delete self;
    else self->~ArchiveReader();
    return reader;
}

} // namespace

struct DispatchOwner::State final : Dispatch {
    class CatalogReceiver final : public Subscriber {
    public:
        explicit CatalogReceiver(State& owner) : owner_(owner) {}
        const char* __thiscall name() override { return "PlayDoc"; } // 0x10009550
        bool __thiscall initialize(Dispatch* parent) override {
            parent_ = parent;
            parent->vtable->subscribe(parent, this, borrowPacket, releasePacket);
            return true;
        }
        void __thiscall uninitialize() override {
            if (parent_) {
                parent_->vtable->forget(parent_, this);
                parent_ = nullptr;
            }
        }
        std::int32_t __thiscall receive(Packet* packet, Word* result) override { // 0x10009BC0
            const auto* args = reinterpret_cast<const Word*>(packet + 1);
            if (packet->id == borrowPacket) {
                *result = reinterpret_cast<Word>(borrow(&owner_, args[0], args[1]));
            } else if (packet->id == releasePacket) {
                release(&owner_, args[0], args[1]);
            }
            return 1;
        }
        Dispatch* parent() const { return parent_; }

    private:
        State& owner_;
        Dispatch* parent_ = nullptr;
    };

    State() : Dispatch{&slots}, receiver(*this) {}
    ~State() {
        clear();
    }

    void clear() { // 0x100095E0
        while (!libraries.empty()) {
            libraries.front().unload();
            libraries.pop_front();
        }
    }

    static const std::byte* __thiscall borrow(Dispatch* dispatch, Word id, Word type) { // 0x10009AC0
        for (auto& library : static_cast<State*>(dispatch)->libraries) {
            if (const auto* bytes = library.borrow(id, type)) return bytes;
        }
        return nullptr;
    }
    static ResourceReader* __thiscall open(Dispatch* dispatch, Word id, Word type) { // 0x10009B40
        for (auto& library : static_cast<State*>(dispatch)->libraries) {
            if (auto* reader = library.openReader(id, type)) return reader;
        }
        return nullptr;
    }
    static Word __thiscall release(Dispatch* dispatch, Word id, Word type) { // 0x10009B80
        for (auto& library : static_cast<State*>(dispatch)->libraries) {
            library.release(id, type);
        }
        return 0;
    }
    static Word __thiscall reserved(Dispatch*, Word, Word) { // 0x10006D90
        return 0;
    }
    static Word __thiscall send(Dispatch* dispatch, Packet* packet) {
        return static_cast<State*>(dispatch)->router.send(packet);
    }
    static std::int32_t __thiscall subscribe(Dispatch* dispatch, Subscriber* subscriber, Word first, Word last) {
        return static_cast<State*>(dispatch)->router.subscribe(subscriber, first, last);
    }
    static std::int32_t __thiscall unsubscribe(Dispatch* dispatch, Subscriber* subscriber, Word first, Word last) {
        return static_cast<State*>(dispatch)->router.unsubscribe(subscriber, first, last);
    }
    static void __thiscall forget(Dispatch* dispatch, Subscriber* subscriber) {
        static_cast<State*>(dispatch)->router.forget(subscriber);
    }
    static Word __thiscall size(Dispatch* dispatch, Word id, Word type) { // 0x10009B00
        for (auto& library : static_cast<State*>(dispatch)->libraries) {
            if (const auto size = library.size(id, type)) return size;
        }
        return 0;
    }

    static const DispatchVtable slots;
    Router router;
    CatalogReceiver receiver;
    RangeQueue rangeQueue;
    std::list<Library> libraries;
};

const DispatchVtable DispatchOwner::State::slots = {
    borrow, open, release, reserved, send, subscribe, unsubscribe, forget, size,
};

DispatchOwner::DispatchOwner() : state_(std::make_unique<State>()) {}
DispatchOwner::~DispatchOwner() = default;

Dispatch* DispatchOwner::dispatch() noexcept {
    return state_.get();
}

bool DispatchOwner::initializeResourceSubscriber(Dispatch* parent) {
    return state_->receiver.initialize(parent ? parent : dispatch());
}

void DispatchOwner::uninitializeResourceSubscriber() {
    state_->receiver.uninitialize();
}

Word DispatchOwner::mountLibrary(Word id, const char* path, Word options) { // 0x10009840
    if (!id || !path || !*path || hasLibrary(id)) return 0;
    auto& library = state_->libraries.emplace_back(id, path, state_->receiver.parent(), options,
                                                  state_->rangeQueue);
    if (!library.open()) {
        state_->libraries.pop_back();
        return 0;
    }
    if (static_cast<std::int32_t>(options) > maxDeferredOptions) library.preload();
    return id;
}

bool DispatchOwner::unmountLibrary(Word id) { // 0x100099A0
    for (auto it = state_->libraries.begin(); it != state_->libraries.end(); ++it) {
        if (it->id != id) continue;
        it->unload();
        state_->libraries.erase(it);
        return true;
    }
    return false;
}

void DispatchOwner::clearLibraries() {
    state_->clear();
}

bool DispatchOwner::hasLibrary(Word id) const {
    return std::any_of(state_->libraries.begin(), state_->libraries.end(),
                       [id](const Library& library) { return library.id == id; });
}

bool DispatchOwner::setLibrariesEnabled(Word id, bool enabled, LibraryPathResolver resolve,
                                        void* context) { // 0x100099F0
    for (auto& library : state_->libraries) {
        if ((!id || library.id == id) && !library.setEnabled(enabled, resolve, context)) return false;
    }
    return true;
}

void DispatchOwner::scheduleResourceRead(Word budgetMilliseconds) {
    Library::readScheduled(state_->rangeQueue, budgetMilliseconds);
}

void DispatchOwner::retireSubcatalogRange(const std::byte* token) {
    if (!token) return;
    for (auto& library : state_->libraries)
        if (library.retireSubcatalogRange(token)) return;
}

} // namespace nr2003::paintkit::play50
