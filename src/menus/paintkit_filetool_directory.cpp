#include "paintkit_filetool_directory.h"

#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <utility>

namespace paintkit_filetool {
namespace {

int compareNames(const char* left, const char* right, int direction) noexcept {
    if (!left || !right) {
        return left ? direction : right ? -direction : 0;
    }

    // CharLowerA edits an ANSI string in place. Keep the stored spelling.
    char lowerLeft[MAX_PATH];
    char lowerRight[MAX_PATH];
    std::strcpy(lowerLeft, left);
    std::strcpy(lowerRight, right);
    CharLowerA(lowerLeft);
    CharLowerA(lowerRight);
    const int order = std::strcmp(lowerLeft, lowerRight);
    return ((order > 0) - (order < 0)) * direction;
}

template<typename Entry>
void sortEntries(Entry* entries, Int low, Int high, int direction) noexcept {
    // Stock CRT qsort moves tied names too. Keep its partition and short sort
    // so names that differ only by case appear in the same order.
    while (high - low >= 8) {
        const Int middle = low + (high - low + 1) / 2;
        std::swap(entries[low], entries[middle]);
        Int left = low;
        Int right = high + 1;
        for (;;) {
            do { ++left; } while (left <= high &&
                compareNames(entries[left].name, entries[low].name, direction) <= 0);
            do { --right; } while (right > low &&
                compareNames(entries[right].name, entries[low].name, direction) >= 0);
            if (right < left) break;
            std::swap(entries[left], entries[right]);
        }
        std::swap(entries[low], entries[right]);

        // Recurse into the smaller range and iterate over the other one.
        if (right - low - 1 < high - left) {
            sortEntries(entries, low, right - 1, direction);
            low = left;
        } else {
            sortEntries(entries, left, high, direction);
            high = right - 1;
        }
    }
    for (; high > low; --high) {
        Int greatest = low;
        for (Int i = low + 1; i <= high; ++i) {
            if (compareNames(entries[i].name, entries[greatest].name, direction) > 0) {
                greatest = i;
            }
        }
        if (greatest != high) std::swap(entries[greatest], entries[high]);
    }
}

} // namespace

DirectoryList::~DirectoryList() { clear(); }

void DirectoryList::build(FileSearch& search, const char* base, const char* masks) noexcept {
    clear();
    if (!masks || !*masks) return;

    const auto baseLength = std::strlen(base);
    const auto maskLength = std::strlen(masks);
    if (maskLength >= (std::numeric_limits<std::size_t>::max)() - baseLength) return;
    const std::unique_ptr<char[]> path(new (std::nothrow) char[baseLength + maskLength + 1]);
    if (!path) return;
    std::memcpy(path.get(), base, baseLength);

    Int hits = 0;
    Int nameCapacity = 32;
    char name[1024];
    for (int pass = 0; pass != 2; ++pass) {
        for (const char* mask = masks;;) {
            const char* comma = std::strchr(mask, ',');
            const auto length = comma ? static_cast<std::size_t>(comma - mask) : std::strlen(mask);
            std::memcpy(path.get() + baseLength, mask, length);
            path[baseLength + length] = '\0';
            search.close();

            FindOutput output{name, pass == 0 ? 1000 : nameCapacity, 0};
            Int found = search.first(path.get(), output);
            const bool productive = found != 0;
            while (found != 0) {
                if (pass == 0) {
                    if (hits == (std::numeric_limits<Int>::max)()) {
                        search.close();
                        return;
                    }
                    ++hits;
                    if (found > nameCapacity) nameCapacity = found;
                } else if (output.name && (output.kind & 1) &&
                           std::strcmp(name, ".") != 0 && std::strcmp(name, "..") != 0) {
                    Int i = 0;
                    if (mask != masks) {
                        while (i < count_ && std::strcmp(entries_[i].name, name) != 0) ++i;
                    }
                    if (mask == masks || i == count_) {
                        // A directory can change between the count and fill passes.
                        if (count_ == hits) {
                            search.close();
                            clear();
                            return;
                        }
                        const auto bytes = static_cast<std::size_t>(found) + 1;
                        char* stored = new (std::nothrow) char[bytes];
                        if (!stored) {
                            search.close();
                            clear();
                            return;
                        }
                        std::memcpy(stored, name, bytes);
                        entries_[count_++] = {stored, output.kind};
                    }
                }
                output.name = name;
                found = search.next(output);
            }
            if (pass == 0) {
                search.close();
                if (productive && nameCapacity < 1000) nameCapacity += 4;
            }
            if (!comma) break;
            mask = comma + 1;
        }
        if (pass == 0 && hits != 0) {
            if (static_cast<std::size_t>(hits) > (std::numeric_limits<std::size_t>::max)() / sizeof(Entry)) return;
            entries_ = new (std::nothrow) Entry[hits];
            if (!entries_) return;
        }
    }
}

void DirectoryList::clear() noexcept {
    for (Int i = 0; i < count_; ++i) delete[] entries_[i].name;
    delete[] entries_;
    entries_ = nullptr;
    count_ = 0;
    cursor_ = 0;
}

Int DirectoryList::size() const noexcept { return count_; }
bool DirectoryList::hasNext() const noexcept { return cursor_ < count_; }
bool DirectoryList::hasPrevious() const noexcept { return cursor_ >= 2 && cursor_ - 2 < count_; }

const char* DirectoryList::next() noexcept {
    if (!hasNext()) return nullptr;
    return entries_[cursor_++].name;
}

const char* DirectoryList::previous() noexcept {
    if (!hasPrevious()) return nullptr;
    --cursor_;
    return entries_[cursor_ - 1].name;
}

const char* DirectoryList::item(Int index) const noexcept {
    return index >= 0 && index < count_ ? entries_[index].name : nullptr;
}

void DirectoryList::sort(Word flags) noexcept {
    if ((flags & 0xff00u) == 0 && count_ > 1) {
        sortEntries(entries_, 0, count_ - 1, (flags & 0xffu) == 1 ? -1 : 1);
    }
    cursor_ = 0;
}

Int DirectoryList::remove(Int index) noexcept {
    if (index < 0 || index >= count_) return 0;
    delete[] entries_[index].name;
    --count_;
    for (Int i = index; i < count_; ++i) entries_[i] = entries_[i + 1];
    // The stock code frees this duplicate pointer and leaves its new owner dangling.
    entries_[count_].name = nullptr;
    if (cursor_ > index) --cursor_;
    return cursor_;
}

} // namespace paintkit_filetool
