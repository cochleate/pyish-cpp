#pragma once

#if !defined(PYISH_STR_H)
#  error "str.tpp must be included AFTER str.h"
#endif

#include "pyish/str.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <unordered_set>
#include <unicode/uchar.h>
#include <unicode/unistr.h>

namespace pyish {

namespace {

inline bool is_splitline_break(code_point cp) {
    return cp == '\n' || cp == '\r' || cp == '\v' || cp == '\f' ||
        cp == 0x1C || cp == 0x1D || cp == 0x1E || cp == 0x85 ||
        cp == 0x2028 || cp == 0x2029;
}

inline std::size_t splitline_break_length(const std::vector<code_point>& cps, std::size_t index) {
    if (index >= cps.size()) {
        return 0;
    }
    if (cps[index] == '\r' && index + 1 < cps.size() && cps[index + 1] == '\n') {
        return 2;
    }
    return is_splitline_break(cps[index]) ? 1u : 0u;
}

inline bool is_identifier_start(code_point cp) {
    return cp == '_' || u_hasBinaryProperty(cp, UCHAR_XID_START);
}

inline bool is_identifier_continue(code_point cp) {
    return cp == '_' || u_hasBinaryProperty(cp, UCHAR_XID_CONTINUE);
}

inline bool is_decimal_digits(const std::string& text) {
    return !text.empty() && std::all_of(text.begin(), text.end(), [](unsigned char ch) {
        return std::isdigit(ch) != 0;
    });
}

template<typename T>
using remove_cvref_t = std::remove_cv_t<std::remove_reference_t<T>>;

template<typename T>
inline constexpr bool is_object_like_v =
    std::is_base_of_v<object<remove_cvref_t<T>>, remove_cvref_t<T>>;

inline str format_value_to_str(const str& value) {
    return value;
}

inline str format_value_to_str(const char* value) {
    return str(value);
}

inline str format_value_to_str(const std::string& value) {
    return str(value);
}

inline str format_value_to_str(std::string_view value) {
    return str(value);
}

template<typename T>
inline str format_value_to_str(T&& value) {
    using U = remove_cvref_t<T>;
    if constexpr (is_object_like_v<U>) {
        return value.to_str();
    } else if constexpr (std::is_same_v<U, bool>) {
        return value ? str("True") : str("False");
    } else if constexpr (std::is_integral_v<U>) {
        return str(std::to_string(static_cast<long long>(value)));
    } else if constexpr (std::is_floating_point_v<U>) {
        std::ostringstream oss;
        oss << value;
        return str(oss.str());
    } else {
        static_assert(std::is_same_v<U, void>,
            "str::format only supports object-derived values and basic scalar/string types");
    }
}

inline std::string render_format_field(const std::string& field_name,
    const std::vector<str>& args,
    const std::unordered_map<std::string, str>& kwargs,
    std::size_t& next_auto_index,
    bool& used_auto,
    bool& used_manual,
    bool mapping_only) {
    if (field_name.empty()) {
        if (mapping_only) {
            throw ValueError("Format string contains positional fields");
        }
        if (used_manual) {
            throw ValueError("cannot switch from manual field specification to automatic field numbering");
        }
        used_auto = true;
        if (next_auto_index >= args.size()) {
            throw IndexError("Replacement index out of range");
        }
        return args[next_auto_index++].utf8();
    }

    if (field_name.find('!') != std::string::npos || field_name.find(':') != std::string::npos) {
        throw NotImplementedError("format conversions and format specifiers are not supported");
    }

    if (is_decimal_digits(field_name)) {
        if (mapping_only) {
            throw ValueError("Format string contains positional fields");
        }
        if (used_auto) {
            throw ValueError("cannot switch from automatic field numbering to manual field specification");
        }
        used_manual = true;
        const std::size_t index = static_cast<std::size_t>(std::stoull(field_name));
        if (index >= args.size()) {
            throw IndexError("Replacement index out of range");
        }
        return args[index].utf8();
    }

    used_manual = true;
    auto it = kwargs.find(field_name);
    if (it == kwargs.end()) {
        throw KeyError(field_name);
    }
    return it->second.utf8();
}

inline std::string format_impl(const std::string& pattern,
    const std::vector<str>& args,
    const std::unordered_map<std::string, str>& kwargs,
    bool mapping_only) {
    std::string result;
    result.reserve(pattern.size());

    std::size_t next_auto_index = 0;
    bool used_auto = false;
    bool used_manual = false;

    for (std::size_t i = 0; i < pattern.size(); ++i) {
        const char ch = pattern[i];
        if (ch == '{') {
            if (i + 1 < pattern.size() && pattern[i + 1] == '{') {
                result.push_back('{');
                ++i;
                continue;
            }

            const std::size_t close = pattern.find('}', i + 1);
            if (close == std::string::npos) {
                throw ValueError("Single '{' encountered in format string");
            }

            const std::string field_name = pattern.substr(i + 1, close - (i + 1));
            result += render_format_field(field_name, args, kwargs, next_auto_index, used_auto, used_manual, mapping_only);
            i = close;
            continue;
        }

        if (ch == '}') {
            if (i + 1 < pattern.size() && pattern[i + 1] == '}') {
                result.push_back('}');
                ++i;
                continue;
            }
            throw ValueError("Single '}' encountered in format string");
        }

        result.push_back(ch);
    }

    return result;
}

} // namespace

// ===== Constructors ====
// std::string_view constructor
inline str::str(std::string_view utf8_str) : utf8_data_(utf8_str) {}

inline str::str(const char* utf8_str, std::size_t length)
    : utf8_data_(utf8_str ? std::string(utf8_str, length) : std::string()) {}

// const char* constructor (explicit, null-safe)
inline str::str(const char* utf8_str) {
    utf8_data_ = utf8_str ? utf8_str : "";
}

// std::string copy constructor
inline str::str(const std::string& utf8_str) : utf8_data_(utf8_str) {}

// std::string move constructor
inline str::str(std::string&& utf8_str) noexcept : utf8_data_(std::move(utf8_str)) {}

// code_points constructor (ICU-based)
inline str::str(const std::vector<code_point>& code_points) {
    if (code_points.empty()) return;  // avoid ICU overhead for empty string

    std::vector<UChar32> u32(code_points.size());
    for (size_t i = 0; i < code_points.size(); ++i) {
        if (code_points[i] > 0x10FFFF) {
            throw UnicodeError("Invalid code point: " + std::to_string(code_points[i]));
        }
        u32[i] = static_cast<UChar32>(code_points[i]);
    }

    icu::UnicodeString us = icu::UnicodeString::fromUTF32(
        u32.data(), static_cast<int32_t>(u32.size()));

    us.toUTF8String(utf8_data_);
}

// ===== Core Interface =====
inline std::string str::utf8() const {
    return utf8_data_;
}

inline std::size_t str::length() const {
    return get_code_points().size();
}

inline code_point str::char_at(std::size_t index) const {
    const auto& cps = get_code_points();
    if (index >= cps.size()) {
        throw std::out_of_range("str index out of range");
    }
    return cps[index];
}

inline str::operator std::string() const {
    return utf8_data_;
}

// ===== Basic Operations =====
inline str str::operator+(const str& other) const {
    return str(utf8_data_ + other.utf8_data_);
}

inline bool str::operator==(const str& other) const {
    return utf8_data_ == other.utf8_data_;
}

inline bool str::operator!=(const str& other) const {
    return utf8_data_ != other.utf8_data_;
}

inline bool str::operator<(const str& other) const {
    return utf8_data_ < other.utf8_data_;
}

// ===== Substring & Slicing =====
inline str str::substring(std::size_t start, std::size_t end) const {
    const auto& cps = get_code_points();
    if (start > cps.size()) start = cps.size();
    if (end > cps.size()) end = cps.size();
    if (start > end) return str("");

    std::vector<code_point> sub(cps.begin() + start, cps.begin() + end);
    return str(sub);
}

inline str str::slice(int start, int stop, int step) const {
    const auto& cps = get_code_points();
    const int len = static_cast<int>(cps.size());

    if (step == 0) throw ValueError("slice step cannot be zero");

    std::vector<code_point> result;
    if (step > 0) {
        if (start < 0) start += len;
        if (stop < 0) stop += len;

        if (start < 0) start = 0;
        if (start > len) start = len;
        if (stop < 0) stop = 0;
        if (stop > len) stop = len;

        for (int i = start; i < stop; i += step) {
            result.push_back(cps[i]);
        }
    } else {
        if (start < 0) start += len;
        if (stop < 0) stop += len;

        if (start >= len) start = len - 1;
        if (start < 0) start = len - 1;
        if (stop >= len) stop = len - 1;
        if (stop < -1) stop = -1;

        for (int i = start; i > stop; i += step) {
            result.push_back(cps[i]);
        }
    }

    return str(result);
}

inline str str::reverse() const {
    const auto& cps = get_code_points();
    std::vector<code_point> rev(cps.rbegin(), cps.rend());
    return str(rev);
}

// ===== Case Transformations =====
inline str str::upper() const {
    icu::UnicodeString us = icu::UnicodeString::fromUTF8(utf8_data_);
    us.toUpper();
    std::string result;
    us.toUTF8String(result);
    return str(result);
}

inline str str::lower() const {
    icu::UnicodeString us = icu::UnicodeString::fromUTF8(utf8_data_);
    us.toLower();
    std::string result;
    us.toUTF8String(result);
    return str(result);
}

inline str str::casefold() const {
    icu::UnicodeString us = icu::UnicodeString::fromUTF8(utf8_data_);
    us.foldCase();
    std::string result;
    us.toUTF8String(result);
    return str(result);
}

inline str str::capitalize() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return str("");

    std::vector<code_point> result = cps;

    // Lowercase all except first
    for (size_t i = 1; i < result.size(); ++i) {
        UChar32 u32 = static_cast<UChar32>(result[i]);
        icu::UnicodeString us = icu::UnicodeString::fromUTF32(&u32, 1);
        us.toLower();
        UErrorCode status = U_ZERO_ERROR;
        us.toUTF32(&u32, 1, status);
        if (U_FAILURE(status)) {
            throw UnicodeError("Failed to convert to UTF-32 in capitalize");
        }
        result[i] = static_cast<code_point>(u32);
    }

    // Uppercase first char
    if (!cps.empty()) {
        UChar32 u32 = static_cast<UChar32>(cps[0]);
        icu::UnicodeString us = icu::UnicodeString::fromUTF32(&u32, 1);
        us.toTitle(nullptr);
        UErrorCode status = U_ZERO_ERROR;
        us.toUTF32(&u32, 1, status);
        if (U_FAILURE(status)) {
            throw UnicodeError("Failed to convert to UTF-32 in capitalize");
        }
        result[0] = static_cast<code_point>(u32);
    }

    return str(result);
}

inline str str::title() const {
    icu::UnicodeString us = icu::UnicodeString::fromUTF8(utf8_data_);
    us.toTitle(nullptr);
    std::string result;
    us.toUTF8String(result);
    return str(result);
}

inline str str::swapcase() const {
    const auto& cps = get_code_points();
    std::vector<code_point> result;
    for (code_point cp : cps) {
        UChar32 u32 = static_cast<UChar32>(cp);
        if (u_islower(cp)) {
            icu::UnicodeString us = icu::UnicodeString::fromUTF32(&u32, 1);
            us.toUpper();
            UErrorCode status = U_ZERO_ERROR;
            us.toUTF32(&u32, 1, status);
            if (U_FAILURE(status)) {
                throw UnicodeError("Failed to convert to UTF-32 in swapcase");
            }
        } else if (u_isupper(cp)) {
            icu::UnicodeString us = icu::UnicodeString::fromUTF32(&u32, 1);
            us.toLower();
            UErrorCode status = U_ZERO_ERROR;
            us.toUTF32(&u32, 1, status);
            if (U_FAILURE(status)) {
                throw UnicodeError("Failed to convert to UTF-32 in swapcase");
            }
        }
        result.push_back(static_cast<code_point>(u32));
    }
    return str(result);
}

// ===== Search =====
inline std::size_t str::find(const str& sub, std::size_t start, std::size_t end) const {
    const auto& main_cps = get_code_points();
    const auto& sub_cps = sub.get_code_points();

    if (end == npos) end = main_cps.size();
    if (start > main_cps.size()) start = main_cps.size();
    if (end > main_cps.size()) end = main_cps.size();
    if (start > end) return npos;

    if (sub_cps.empty()) return start;
    if (sub_cps.size() > end - start) return npos;

    for (std::size_t i = start; i <= end - sub_cps.size(); ++i) {
        bool match = true;
        for (std::size_t j = 0; j < sub_cps.size(); ++j) {
            if (main_cps[i + j] != sub_cps[j]) {
                match = false;
                break;
            }
        }
        if (match) return i;
    }
    return npos;
}

inline std::size_t str::rfind(const str& sub, std::size_t start, std::size_t end) const {
    const auto& main_cps = get_code_points();
    const auto& sub_cps = sub.get_code_points();

    if (end == npos) end = main_cps.size();
    if (start > main_cps.size()) start = main_cps.size();
    if (end > main_cps.size()) end = main_cps.size();
    if (start > end) return npos;

    if (sub_cps.empty()) return end;
    if (sub_cps.size() > end - start) return npos;

    for (std::size_t i = end - sub_cps.size() + 1; i-- > start; ) {
        bool match = true;
        for (std::size_t j = 0; j < sub_cps.size(); ++j) {
            if (main_cps[i + j] != sub_cps[j]) {
                match = false;
                break;
            }
        }
        if (match) return i;
    }
    return npos;
}

inline std::size_t str::index(const str& sub, std::size_t start, std::size_t end) const {
    const std::size_t position = find(sub, start, end);
    if (position == npos) {
        throw ValueError("substring not found");
    }
    return position;
}

inline std::size_t str::rindex(const str& sub, std::size_t start, std::size_t end) const {
    const std::size_t position = rfind(sub, start, end);
    if (position == npos) {
        throw ValueError("substring not found");
    }
    return position;
}

inline std::size_t str::count(const str& sub, std::size_t start, std::size_t end) const {
    const auto& main_cps = get_code_points();
    const auto& sub_cps = sub.get_code_points();

    if (end == npos) end = main_cps.size();
    if (start > main_cps.size()) return 0;
    if (end > main_cps.size()) end = main_cps.size();
    if (start > end) return 0;

    // Python counts an empty substring at every position, including the end.
    if (sub_cps.empty()) return end - start + 1;
    if (start == end) return 0;
    if (sub_cps.size() > end - start) return 0;

    std::size_t count = 0;
    for (std::size_t i = start; i <= end - sub_cps.size(); ++i) {
        bool match = true;
        for (std::size_t j = 0; j < sub_cps.size(); ++j) {
            if (main_cps[i + j] != sub_cps[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            count++;
            i += sub_cps.size() - 1;
        }
    }
    return count;
}

inline str str::replace(const str& old_sub, const str& new_sub, std::size_t max_repl) const {
    const auto& main_cps = get_code_points();
    const auto& old_cps = old_sub.get_code_points();
    const auto& new_cps = new_sub.get_code_points();

    std::size_t repl_count = 0;
    std::vector<code_point> result;

    // Python inserts new_sub before every character and at the end.
    if (old_cps.empty()) {
        for (std::size_t i = 0; i <= main_cps.size(); ++i) {
            if (repl_count < max_repl) {
                result.insert(result.end(), new_cps.begin(), new_cps.end());
                ++repl_count;
            }
            if (i < main_cps.size()) {
                result.push_back(main_cps[i]);
            }
        }
        return str(result);
    }

    for (std::size_t i = 0; i < main_cps.size(); ) {
        // Only a full occurrence that fits before the end can match.
        bool match = i + old_cps.size() <= main_cps.size();
        for (std::size_t j = 0; match && j < old_cps.size(); ++j) {
            if (main_cps[i + j] != old_cps[j]) {
                match = false;
            }
        }

        if (match && repl_count < max_repl) {
            result.insert(result.end(), new_cps.begin(), new_cps.end());
            i += old_cps.size();
            repl_count++;
        } else {
            result.push_back(main_cps[i]);
            ++i;
        }
    }

    return str(result);
}

inline std::vector<str> str::partition(const str& sep) const {
    if (!sep.__bool__()) {
        throw ValueError("empty separator");
    }

    const std::size_t pos = find(sep);
    if (pos == npos) {
        return {*this, str(), str()};
    }

    return {
        substring(0, pos),
        sep,
        substring(pos + sep.length(), length())
    };
}

inline std::vector<str> str::rpartition(const str& sep) const {
    if (!sep.__bool__()) {
        throw ValueError("empty separator");
    }

    const std::size_t pos = rfind(sep);
    if (pos == npos) {
        return {str(), str(), *this};
    }

    return {
        substring(0, pos),
        sep,
        substring(pos + sep.length(), length())
    };
}

inline str str::format(const std::vector<str>& args,
    const std::unordered_map<std::string, str>& kwargs) const {
    return str(format_impl(utf8_data_, args, kwargs, false));
}

template<typename... Args, typename>
inline str str::format(Args&&... args) const {
    return format(std::vector<str>{format_value_to_str(std::forward<Args>(args))...}, {});
}

inline str str::format_map(const std::unordered_map<std::string, str>& mapping) const {
    return str(format_impl(utf8_data_, {}, mapping, true));
}

template<typename T>
inline str str::format_map(const std::unordered_map<std::string, T>& mapping) const {
    std::unordered_map<std::string, str> rendered;
    rendered.reserve(mapping.size());
    for (const auto& [key, value] : mapping) {
        rendered.emplace(key, format_value_to_str(value));
    }
    return format_map(rendered);
}

// ===== Split/Join =====
inline std::vector<str> str::split(const str& sep, std::size_t maxsplit) const {
    const auto& main_cps = get_code_points();

    if (sep.utf8().empty()) {
        std::vector<str> result;
        std::size_t i = 0;
        std::size_t splits = 0;
        while (i < main_cps.size()) {
            while (i < main_cps.size() && u_isspace(main_cps[i])) ++i;
            if (i >= main_cps.size()) break;

            std::size_t start = i;
            if (maxsplit != npos && splits == maxsplit) {
                result.push_back(str(std::vector<code_point>(main_cps.begin() + start, main_cps.end())));
                return result;
            }

            while (i < main_cps.size() && !u_isspace(main_cps[i])) ++i;
            result.push_back(str(std::vector<code_point>(main_cps.begin() + start, main_cps.begin() + i)));
            ++splits;
        }
        return result;
    }

    const auto& sep_cps = sep.get_code_points();
    if (sep_cps.empty()) throw ValueError("empty separator");

    std::vector<str> result;
    std::size_t splits = 0;
    std::size_t start = 0;

    while (maxsplit == npos || splits < maxsplit) {
        std::size_t pos = find(sep, start);
        if (pos == npos) break;

        result.push_back(substring(start, pos));
        start = pos + sep_cps.size();
        ++splits;
    }

    result.push_back(substring(start, main_cps.size()));

    return result;
}

inline std::vector<str> str::rsplit(const str& sep, std::size_t maxsplit) const {
    const auto& main_cps = get_code_points();

    if (sep.utf8().empty()) {
        if (maxsplit == npos) {
            return split(sep, maxsplit);
        }

        std::vector<str> reversed_parts;
        std::size_t right = main_cps.size();

        while (right > 0 && u_isspace(main_cps[right - 1])) {
            --right;
        }

        for (std::size_t splits = 0; right > 0 && splits < maxsplit; ++splits) {
            std::size_t end = right;
            while (right > 0 && !u_isspace(main_cps[right - 1])) {
                --right;
            }
            reversed_parts.push_back(substring(right, end));

            while (right > 0 && u_isspace(main_cps[right - 1])) {
                --right;
            }
        }

        if (right > 0) {
            std::size_t left = 0;
            while (left < right && u_isspace(main_cps[left])) {
                ++left;
            }
            reversed_parts.push_back(substring(left, right));
        }

        std::reverse(reversed_parts.begin(), reversed_parts.end());
        return reversed_parts;
    }

    const auto& sep_cps = sep.get_code_points();
    if (sep_cps.empty()) {
        throw ValueError("empty separator");
    }

    if (maxsplit == npos) {
        return split(sep, maxsplit);
    }

    std::vector<str> reversed_parts;
    std::size_t end = main_cps.size();
    std::size_t splits = 0;

    while (splits < maxsplit) {
        std::size_t pos = rfind(sep, 0, end);
        if (pos == npos) {
            break;
        }

        reversed_parts.push_back(substring(pos + sep_cps.size(), end));
        end = pos;
        ++splits;
    }

    reversed_parts.push_back(substring(0, end));
    std::reverse(reversed_parts.begin(), reversed_parts.end());
    return reversed_parts;
}

inline std::vector<str> str::splitlines(bool keepends) const {
    const auto& cps = get_code_points();
    std::vector<str> result;

    std::size_t start = 0;
    std::size_t i = 0;
    while (i < cps.size()) {
        const std::size_t break_len = splitline_break_length(cps, i);
        if (break_len == 0) {
            ++i;
            continue;
        }

        const std::size_t line_end = keepends ? i + break_len : i;
        result.push_back(substring(start, line_end));
        i += break_len;
        start = i;
    }

    if (start < cps.size()) {
        result.push_back(substring(start, cps.size()));
    }

    return result;
}

inline str str::join(const std::vector<str>& parts, const str& sep) {
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) result += sep.utf8();
        result += parts[i].utf8();
    }
    return str(result);
}

// ===== Stripping =====
inline str str::strip(const str& chars) const {
    return lstrip(chars).rstrip(chars);
}

inline str str::lstrip(const str& chars) const {
    const auto& main_cps = get_code_points();

    if (chars.utf8().empty()) {
        std::size_t i = 0;
        while (i < main_cps.size() && u_isspace(main_cps[i])) ++i;
        return substring(i, main_cps.size());
    }

    const auto& chars_cps = chars.get_code_points();
    std::unordered_set<code_point> char_set(chars_cps.begin(), chars_cps.end());

    std::size_t i = 0;
    while (i < main_cps.size() && char_set.count(main_cps[i])) ++i;
    return substring(i, main_cps.size());
}

inline str str::rstrip(const str& chars) const {
    const auto& main_cps = get_code_points();

    if (chars.utf8().empty()) {
        std::size_t i = main_cps.size();
        while (i > 0 && u_isspace(main_cps[i - 1])) --i;
        return substring(0, i);
    }

    const auto& chars_cps = chars.get_code_points();
    std::unordered_set<code_point> char_set(chars_cps.begin(), chars_cps.end());

    std::size_t i = main_cps.size();
    while (i > 0 && char_set.count(main_cps[i - 1])) --i;
    return substring(0, i);
}

// ===== Alignment =====
inline str str::center(std::size_t width, code_point fillchar) const {
    if (fillchar == 0 || fillchar > 0x10FFFF) throw UnicodeError("Invalid fill character");
    if (length() >= width) return *this;

    std::size_t pad = width - length();
    std::size_t left = pad / 2;
    std::size_t right = pad - left;

    std::vector<code_point> result(left, fillchar);
    const auto& cps = get_code_points();
    result.insert(result.end(), cps.begin(), cps.end());
    result.insert(result.end(), right, fillchar);

    return str(result);
}

inline str str::ljust(std::size_t width, code_point fillchar) const {
    if (fillchar == 0 || fillchar > 0x10FFFF) throw UnicodeError("Invalid fill character");
    if (length() >= width) return *this;

    std::vector<code_point> result = get_code_points();
    result.insert(result.end(), width - result.size(), fillchar);
    return str(result);
}

inline str str::rjust(std::size_t width, code_point fillchar) const {
    if (fillchar == 0 || fillchar > 0x10FFFF) throw UnicodeError("Invalid fill character");
    if (length() >= width) return *this;

    std::vector<code_point> result(width - length(), fillchar);
    const auto& cps = get_code_points();
    result.insert(result.end(), cps.begin(), cps.end());
    return str(result);
}

inline str str::zfill(std::size_t width) const {
    if (length() >= width) return *this;

    const auto& cps = get_code_points();
    const std::size_t pad_len = width - length();
    std::vector<code_point> result;
    result.reserve(width);

    if (!cps.empty() && (cps[0] == '+' || cps[0] == '-')) {
        result.push_back(cps[0]);
        result.insert(result.end(), pad_len, '0');
        std::copy(cps.begin() + 1, cps.end(), std::back_inserter(result));
    } else {
        result.insert(result.end(), pad_len, '0');
        std::copy(cps.begin(), cps.end(), std::back_inserter(result));
    }

    return str(result);
}

// ===== String Properties =====
inline bool str::isalpha() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    for (code_point cp : cps) {
        // Letter categories Lu, Ll, Lt, Lm, Lo are contiguous, starting at Lu.
        int8_t cat = u_charType(cp);
        if (cat < U_UPPERCASE_LETTER || cat > U_OTHER_LETTER) return false;
    }
    return true;
}

inline bool str::isalnum() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    for (code_point cp : cps) {
        if (!u_isalnum(cp)) return false;
    }
    return true;
}

inline bool str::isdigit() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    for (code_point cp : cps) {
        if (!u_isdigit(cp)) return false;
    }
    return true;
}

inline bool str::isdecimal() const {
    const auto& cps = get_code_points();
    if (cps.empty()) {
        return false;
    }
    for (code_point cp : cps) {
        if (u_charType(cp) != U_DECIMAL_DIGIT_NUMBER) {
            return false;
        }
    }
    return true;
}

inline bool str::isnumeric() const {
    const auto& cps = get_code_points();
    if (cps.empty()) {
        return false;
    }
    for (code_point cp : cps) {
        if (u_getNumericValue(cp) == U_NO_NUMERIC_VALUE) {
            return false;
        }
    }
    return true;
}

inline bool str::islower() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    bool has_cased = false;
    for (code_point cp : cps) {
        if (u_isupper(cp) || u_istitle(cp)) return false;
        if (u_islower(cp)) has_cased = true;
    }
    return has_cased;
}

inline bool str::isupper() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    bool has_cased = false;
    for (code_point cp : cps) {
        if (u_islower(cp) || u_istitle(cp)) return false;
        if (u_isupper(cp)) has_cased = true;
    }
    return has_cased;
}

inline bool str::istitle() const {
    const auto& cps = get_code_points();
    if (cps.empty()) {
        return false;
    }

    bool has_cased = false;
    bool next_cased_should_be_title = true;
    for (code_point cp : cps) {
        const bool is_upper = u_isupper(cp) || u_istitle(cp);
        const bool is_lower = u_islower(cp);
        const bool is_cased = is_upper || is_lower;

        if (!is_cased) {
            next_cased_should_be_title = true;
            continue;
        }

        has_cased = true;
        if (next_cased_should_be_title) {
            if (!is_upper) {
                return false;
            }
            next_cased_should_be_title = false;
        } else if (!is_lower) {
            return false;
        }
    }

    return has_cased;
}

inline bool str::isspace() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return false;
    for (code_point cp : cps) {
        if (!u_isspace(cp)) return false;
    }
    return true;
}

inline bool str::isprintable() const {
    const auto& cps = get_code_points();
    if (cps.empty()) return true;

    for (code_point cp : cps) {
        if (cp == 0x2028 || cp == 0x2029) return false;
        int8_t cat = u_charType(cp);
        if (cat == U_GENERAL_OTHER_TYPES ||
            cat == U_CONTROL_CHAR ||
            cat == U_FORMAT_CHAR ||
            cat == U_UNASSIGNED ||
            cat == U_PRIVATE_USE_CHAR ||
            cat == U_SURROGATE) {
            return false;
        }
        if (u_hasBinaryProperty(cp, UCHAR_DEFAULT_IGNORABLE_CODE_POINT)) {
            return false;
        }
    }
    return true;
}

inline bool str::isidentifier() const {
    const auto& cps = get_code_points();
    if (cps.empty()) {
        return false;
    }
    if (!is_identifier_start(cps[0])) {
        return false;
    }
    for (std::size_t i = 1; i < cps.size(); ++i) {
        if (!is_identifier_continue(cps[i])) {
            return false;
        }
    }
    return true;
}

// ===== Start/End =====
inline bool str::startswith(const str& prefix, std::size_t start, std::size_t end) const {
    const auto& main_cps = get_code_points();
    const auto& prefix_cps = prefix.get_code_points();

    if (prefix_cps.empty()) return true;
    if (end == npos) end = main_cps.size();
    if (start + prefix_cps.size() > end) return false;

    for (std::size_t i = 0; i < prefix_cps.size(); ++i) {
        if (main_cps[start + i] != prefix_cps[i]) return false;
    }
    return true;
}

inline bool str::endswith(const str& suffix, std::size_t start, std::size_t end) const {
    const auto& main_cps = get_code_points();
    const auto& suffix_cps = suffix.get_code_points();

    if (end == npos) end = main_cps.size();
    if (start > main_cps.size()) start = main_cps.size();
    if (end > main_cps.size()) end = main_cps.size();
    if (start > end) return false;

    if (suffix_cps.empty()) return true;
    std::size_t required = suffix_cps.size();
    if (end - start < required) return false;

    std::size_t pos = end - required;
    if (pos < start) return false;
    for (std::size_t i = 0; i < required; ++i) {
        if (main_cps[pos + i] != suffix_cps[i]) return false;
    }
    return true;
}

inline str str::removeprefix(const str& prefix) const {
    if (startswith(prefix)) {
        return substring(prefix.length(), length());
    }
    return *this;
}

inline str str::removesuffix(const str& suffix) const {
    if (!suffix.__bool__()) {
        return *this;
    }
    if (endswith(suffix)) {
        return substring(0, length() - suffix.length());
    }
    return *this;
}

// ===== Translation =====
inline str str::translate(const std::unordered_map<code_point, std::optional<code_point>>& table) const {
    const auto& cps = get_code_points();
    std::vector<code_point> result;
    result.reserve(cps.size());

    for (code_point cp : cps) {
        auto it = table.find(cp);
        if (it != table.end()) {
            if (it->second) {
                result.push_back(*it->second);
            }
            // else: delete character (optional{} → skip)
        } else {
            result.push_back(cp);
        }
    }

    return str(result);
}

inline std::unordered_map<code_point, std::optional<code_point>> str::maketrans(
    const std::vector<std::pair<code_point, std::optional<code_point>>>& table) {
    std::unordered_map<code_point, std::optional<code_point>> result;
    for (const auto& [from, to] : table) {
        result[from] = to;
    }
    return result;
}

// ===== Encoding =====
inline std::string str::encode(const std::string& encoding, const std::string& errors) const {
    if (encoding != "utf-8") {
        throw UnicodeError("Unsupported encoding: " + encoding);
    }
    return utf8_data_;
}

inline str str::decode(const std::string& bytes, const std::string& encoding, const std::string& errors) {
    if (encoding != "utf-8") {
        throw UnicodeError("Unsupported encoding: " + encoding);
    }
    // Validate UTF-8 using ICU (safe)
    try {
        icu::UnicodeString::fromUTF8(bytes);
        return str(bytes);
    } catch (...) {
        throw UnicodeError("Invalid UTF-8 bytes in decode()");
    }
}

inline str str::expandtabs(std::size_t tabsize) const {
    const auto& cps = get_code_points();
    std::vector<code_point> result;
    std::size_t column = 0;

    for (code_point cp : cps) {
        if (cp == '\t') {
            const std::size_t spaces = tabsize == 0 ? 0 : (tabsize - (column % tabsize));
            result.insert(result.end(), spaces, static_cast<code_point>(' '));
            column += spaces;
            continue;
        }

        result.push_back(cp);
        if (cp == '\n' || cp == '\r') {
            column = 0;
        } else {
            ++column;
        }
    }

    return str(result);
}

// ——— CRTP special methods (Python-style __*__) ———
inline str str::__repr__() const {
    // Add double quotes around the string, with proper escaping for quotes and backslashes
    std::string result = "\"";
    for (char c : utf8_data_) {
        if (c == '"') {
            result += "\\\"";
        } else if (c == '\\') {
            result += "\\\\";
        } else if (c == '\n') {
            result += "\\n";
        } else if (c == '\r') {
            result += "\\r";
        } else if (c == '\t') {
            result += "\\t";
        } else {
            result += c;
        }
    }
    result += "\"";
    return str(result);
}


inline str str::__str__() const {
    return str(utf8_data_);
}

inline bool str::__bool__() const {
    return !utf8_data_.empty();
}

inline std::size_t str::__hash__() const {
    return std::hash<std::string>{}(utf8_data_);
}

inline bool str::__eq__(const str& other) const {
    return utf8_data_ == other.utf8_data_;
}

inline bool str::__ne__(const str& other) const {
    return utf8_data_ != other.utf8_data_;
}

inline bool str::__lt__(const str& other) const {
    return utf8_data_ < other.utf8_data_;
}

inline bool str::__le__(const str& other) const {
    return utf8_data_ <= other.utf8_data_;
}

inline bool str::__gt__(const str& other) const {
    return utf8_data_ > other.utf8_data_;
}

inline bool str::__ge__(const str& other) const {
    return utf8_data_ >= other.utf8_data_;
}

inline const std::vector<code_point>& str::get_code_points() const {
    if (!cached_code_points.has_value()) {
        // Convert UTF-8 string → UTF-32 code points
        icu::UnicodeString us = icu::UnicodeString::fromUTF8(utf8_data_);

        std::vector<code_point>& cps = cached_code_points.emplace();
        cps.reserve(us.length());

        for (int32_t i = 0; i < us.length(); ) {
            UChar32 cp;
            U16_GET(us.getBuffer(), 0, i, us.length(), cp);
            cps.push_back(static_cast<code_point>(cp));
            i += U16_LENGTH(cp);
        }
    }
    return *cached_code_points;
}


} // end namespace pyish
