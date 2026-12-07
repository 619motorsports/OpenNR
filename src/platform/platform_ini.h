#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace nr::platform {

namespace ini_detail {

inline std::string trim_whitespace(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start])) != 0) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(start, end - start);
}

inline bool iequals(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

inline std::string unquote_value(const std::string& value) {
    if (value.size() >= 2) {
        const char first = value.front();
        const char last = value.back();
        if ((first == '"' && last == '"') || (first == '\'' && last == '\'')) {
            return value.substr(1, value.size() - 2);
        }
    }
    return value;
}

} // namespace ini_detail

// Portable .ini file reader/writer with Win32 GetPrivateProfile*/WritePrivateProfile*
// semantics (case-insensitive section/key lookup, comment/layout preservation).
class IniFile {
public:
    bool load(const std::string& path) {
        lines_.clear();
        std::ifstream input(path, std::ios::in | std::ios::binary);
        if (!input.is_open()) {
            return false;
        }

        std::string current_section;
        std::string raw_line;
        while (std::getline(input, raw_line)) {
            if (!raw_line.empty() && raw_line.back() == '\r') {
                raw_line.pop_back();
            }

            LineEntry entry{};
            entry.raw = raw_line;

            const std::string trimmed = ini_detail::trim_whitespace(raw_line);
            if (trimmed.empty() || trimmed[0] == ';' || trimmed[0] == '#') {
                entry.kind = LineKind::Other;
                entry.section = current_section;
            } else if (trimmed.front() == '[' && trimmed.back() == ']' && trimmed.size() >= 2) {
                current_section = ini_detail::trim_whitespace(trimmed.substr(1, trimmed.size() - 2));
                entry.kind = LineKind::Section;
                entry.section = current_section;
            } else {
                const std::size_t eq = raw_line.find('=');
                if (eq != std::string::npos) {
                    entry.kind = LineKind::KeyValue;
                    entry.section = current_section;
                    entry.key = ini_detail::trim_whitespace(raw_line.substr(0, eq));
                    entry.value = ini_detail::unquote_value(
                        ini_detail::trim_whitespace(raw_line.substr(eq + 1)));
                } else {
                    entry.kind = LineKind::Other;
                    entry.section = current_section;
                }
            }
            lines_.push_back(std::move(entry));
        }
        return true;
    }

    bool save(const std::string& path) const {
        std::ofstream output(path, std::ios::out | std::ios::trunc | std::ios::binary);
        if (!output.is_open()) {
            return false;
        }
        for (const auto& entry : lines_) {
            output << entry.raw << '\n';
        }
        output.flush();
        return output.good();
    }

    bool has_section(const std::string& section) const {
        for (const auto& entry : lines_) {
            if (entry.kind == LineKind::Section && ini_detail::iequals(entry.section, section)) {
                return true;
            }
        }
        return false;
    }

    bool has_key(const std::string& section, const std::string& key) const {
        return find_key_index(section, key) != npos;
    }

    std::string get_string(const std::string& section,
                           const std::string& key,
                           const std::string& default_value = {}) const {
        const std::size_t idx = find_key_index(section, key);
        if (idx == npos) {
            return default_value;
        }
        return lines_[idx].value;
    }

    int get_int(const std::string& section,
                const std::string& key,
                int default_value = 0) const {
        const std::size_t idx = find_key_index(section, key);
        if (idx == npos || lines_[idx].value.empty()) {
            return default_value;
        }
        char* end_ptr = nullptr;
        const long parsed = std::strtol(lines_[idx].value.c_str(), &end_ptr, 0);
        if (end_ptr == lines_[idx].value.c_str()) {
            return default_value;
        }
        return static_cast<int>(parsed);
    }

    bool get_bool(const std::string& section,
                  const std::string& key,
                  bool default_value = false) const {
        const std::size_t idx = find_key_index(section, key);
        if (idx == npos || lines_[idx].value.empty()) {
            return default_value;
        }
        const std::string& val = lines_[idx].value;
        if (ini_detail::iequals(val, "true") || ini_detail::iequals(val, "yes") ||
            ini_detail::iequals(val, "on")) {
            return true;
        }
        if (ini_detail::iequals(val, "false") || ini_detail::iequals(val, "no") ||
            ini_detail::iequals(val, "off")) {
            return false;
        }
        return get_int(section, key, default_value ? 1 : 0) != 0;
    }

    void set_string(const std::string& section,
                    const std::string& key,
                    const std::string& value) {
        const std::size_t existing = find_key_index(section, key);
        if (existing != npos) {
            lines_[existing].value = value;
            lines_[existing].raw = lines_[existing].key + "=" + value;
            return;
        }

        const std::size_t sec_idx = find_section_index(section);
        LineEntry new_entry{};
        new_entry.kind = LineKind::KeyValue;
        new_entry.section = section;
        new_entry.key = key;
        new_entry.value = value;
        new_entry.raw = key + "=" + value;

        if (sec_idx != npos) {
            // Insert after the last non-blank line belonging to this section.
            std::size_t insert_pos = sec_idx + 1;
            std::size_t scan = sec_idx + 1;
            while (scan < lines_.size() && lines_[scan].kind != LineKind::Section) {
                if (!ini_detail::trim_whitespace(lines_[scan].raw).empty()) {
                    insert_pos = scan + 1;
                }
                ++scan;
            }
            lines_.insert(lines_.begin() + static_cast<std::ptrdiff_t>(insert_pos),
                          std::move(new_entry));
            return;
        }

        // Section does not exist yet: append a blank separator line if needed.
        if (!lines_.empty() && !ini_detail::trim_whitespace(lines_.back().raw).empty()) {
            LineEntry blank{};
            blank.kind = LineKind::Other;
            lines_.push_back(std::move(blank));
        }

        LineEntry sec_entry{};
        sec_entry.kind = LineKind::Section;
        sec_entry.section = section;
        sec_entry.raw = "[" + section + "]";
        lines_.push_back(std::move(sec_entry));
        lines_.push_back(std::move(new_entry));
    }

    void set_int(const std::string& section, const std::string& key, int value) {
        set_string(section, key, std::to_string(value));
    }

    void set_bool(const std::string& section, const std::string& key, bool value) {
        set_string(section, key, value ? "1" : "0");
    }

    bool remove_key(const std::string& section, const std::string& key) {
        const std::size_t idx = find_key_index(section, key);
        if (idx == npos) {
            return false;
        }
        lines_.erase(lines_.begin() + static_cast<std::ptrdiff_t>(idx));
        return true;
    }

    std::vector<std::string> sections() const {
        std::vector<std::string> result;
        for (const auto& entry : lines_) {
            if (entry.kind == LineKind::Section) {
                result.push_back(entry.section);
            }
        }
        return result;
    }

private:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    enum class LineKind {
        Other,
        Section,
        KeyValue
    };

    struct LineEntry {
        LineKind kind = LineKind::Other;
        std::string section;
        std::string key;
        std::string value;
        std::string raw;
    };

    std::size_t find_section_index(const std::string& section) const {
        for (std::size_t i = 0; i < lines_.size(); ++i) {
            if (lines_[i].kind == LineKind::Section &&
                ini_detail::iequals(lines_[i].section, section)) {
                return i;
            }
        }
        return npos;
    }

    std::size_t find_key_index(const std::string& section, const std::string& key) const {
        for (std::size_t i = 0; i < lines_.size(); ++i) {
            if (lines_[i].kind == LineKind::KeyValue &&
                ini_detail::iequals(lines_[i].section, section) &&
                ini_detail::iequals(lines_[i].key, key)) {
                return i;
            }
        }
        return npos;
    }

    std::vector<LineEntry> lines_;
};

// Stateless Win32 GetPrivateProfile*/WritePrivateProfile* equivalents.

inline int ini_get_int(const char* section,
                       const char* key,
                       int default_value,
                       const char* file_path) {
    if (!section || !key || !file_path || file_path[0] == '\0') {
        return default_value;
    }
    IniFile ini;
    if (!ini.load(file_path)) {
        return default_value;
    }
    return ini.get_int(section, key, default_value);
}

inline std::size_t ini_get_string(const char* section,
                                  const char* key,
                                  const char* default_value,
                                  char* out_buf,
                                  std::size_t out_buf_size,
                                  const char* file_path) {
    if (!out_buf || out_buf_size == 0) {
        return 0;
    }
    const std::string fallback = default_value ? default_value : "";
    std::string value = fallback;
    if (section && key && file_path && file_path[0] != '\0') {
        IniFile ini;
        if (ini.load(file_path)) {
            value = ini.get_string(section, key, fallback);
        }
    }
    const std::size_t copy_len = std::min(value.size(), out_buf_size - 1);
    if (copy_len > 0) {
        std::memcpy(out_buf, value.data(), copy_len);
    }
    out_buf[copy_len] = '\0';
    return copy_len;
}

inline bool ini_write_string(const char* section,
                             const char* key,
                             const char* value,
                             const char* file_path) {
    if (!section || !key || !file_path || file_path[0] == '\0') {
        return false;
    }
    IniFile ini;
    ini.load(file_path);
    if (value == nullptr) {
        ini.remove_key(section, key);
    } else {
        ini.set_string(section, key, value);
    }
    return ini.save(file_path);
}

inline bool ini_write_int(const char* section,
                          const char* key,
                          int value,
                          const char* file_path) {
    const std::string text = std::to_string(value);
    return ini_write_string(section, key, text.c_str(), file_path);
}

} // namespace nr::platform
