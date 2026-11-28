#pragma once

#include <windows.h>

#include <cstdint>

namespace paintkit_filetool {

using Word = std::uint32_t;
using Int = std::int32_t;

struct FindOutput {
    char* name;
    Int capacity;
    Word kind;
};

class FileSearch {
public:
    FileSearch() = default;
    FileSearch(const FileSearch&) = delete;
    FileSearch& operator=(const FileSearch&) = delete;
    ~FileSearch();

    void close() noexcept;
    Int first(const char* path, FindOutput& output) noexcept;
    Int next(FindOutput& output) noexcept;
    bool isDirectory(const char* path) noexcept;

private:
    Int copyEntry(FindOutput& output) const noexcept;

    HANDLE handle_ = nullptr;
    WIN32_FIND_DATAA entry_;
};

class DirectoryList {
public:
    DirectoryList() = default;
    DirectoryList(const DirectoryList&) = delete;
    DirectoryList& operator=(const DirectoryList&) = delete;
    ~DirectoryList();

    void build(FileSearch& search, const char* base, const char* masks) noexcept;
    void clear() noexcept;
    Int size() const noexcept;
    bool hasNext() const noexcept;
    bool hasPrevious() const noexcept;
    const char* next() noexcept;
    const char* previous() noexcept;
    const char* item(Int index) const noexcept;
    void sort(Word flags) noexcept;
    Int remove(Int index) noexcept;

private:
    struct Entry {
        char* name;
        Word kind;
    };
    Entry* entries_ = nullptr;
    Int count_ = 0;
    Int cursor_ = 0;
};

} // namespace paintkit_filetool
