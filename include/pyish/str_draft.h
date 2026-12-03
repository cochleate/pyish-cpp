#pragma once
// DRAFT (not included anywhere): compact PEP 393-style str layout. Needs str.tpp rewritten against it.

#ifndef PYISH_STR_DRAFT_H
#define PYISH_STR_DRAFT_H

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace pyish {

using code_point = char32_t;

struct ValueError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct UnicodeError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

class str {
public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    str() noexcept;
    str(const char* s);
    str(std::string_view utf8);
    str(const std::string& utf8);
    str(std::string&& utf8);
    explicit str(code_point cp);
    explicit str(const std::vector<code_point>& cps);

    str(const str& other) noexcept;
    str(str&& other) noexcept;
    str& operator=(const str& other) noexcept;
    str& operator=(str&& other) noexcept;
    ~str();

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t length() const noexcept;
    [[nodiscard]] code_point char_at(std::size_t i) const;
    [[nodiscard]] std::string utf8() const;
    explicit operator std::string() const;

    [[nodiscard]] str substring(std::size_t start, std::size_t end) const;
    [[nodiscard]] str operator+(const str& other) const;

    [[nodiscard]] bool operator==(const str& other) const noexcept;
    [[nodiscard]] bool operator!=(const str& other) const noexcept;
    [[nodiscard]] bool operator<(const str& other) const noexcept;

    [[nodiscard]] std::size_t hash() const noexcept;

private:
    enum class kind : std::uint8_t {
        latin1 = 1,
        u16    = 2,
        u32    = 4,
    };

    static constexpr std::size_t small_bytes = 22;
    static constexpr std::size_t hash_uncomputed = static_cast<std::size_t>(-1);

    struct large_rep {
        std::atomic<std::size_t> refcount{1};
        kind k{kind::latin1};
        bool ascii{true};
        std::size_t len{0};
        mutable std::size_t hash{hash_uncomputed};

        union storage_union {
            std::uint8_t* p8;
            char16_t* p16;
            char32_t* p32;

            storage_union() : p8(nullptr) {}
        } storage;

        explicit large_rep(kind kk, bool is_ascii, std::size_t n);
    };

    struct small_rep {
        std::uint8_t meta{0};
        std::uint8_t len{0};
        std::array<std::uint8_t, small_bytes> data{};

        [[nodiscard]] bool is_small() const noexcept;
        [[nodiscard]] kind storage_kind() const noexcept;
        void set_kind(kind k) noexcept;
    };

    union rep_union {
        small_rep small;
        large_rep* large;

        rep_union();
        ~rep_union();
    } rep_;

    [[nodiscard]] bool is_small() const noexcept;
    [[nodiscard]] kind storage_kind() const noexcept;
    [[nodiscard]] bool is_ascii() const noexcept;

    void destroy() noexcept;
    void copy_from(const str& other) noexcept;
    void move_from(str&& other) noexcept;

    void init_small(kind k, bool ascii, std::size_t len) noexcept;
    void assign_from_utf8(std::string_view utf8);
    void assign_from_code_points(const code_point* cps, std::size_t n);

    [[nodiscard]] static kind max_kind(kind a, kind b) noexcept;
    [[nodiscard]] static std::size_t unit_size(kind k) noexcept;
    [[nodiscard]] static bool all_ascii(const code_point* cps, std::size_t n) noexcept;

    template<class Unit>
    void store_small_unit(std::size_t i, Unit value) noexcept;

    [[nodiscard]] std::uint8_t load_unit8(std::size_t i) const noexcept;
    [[nodiscard]] char16_t load_unit16(std::size_t i) const noexcept;
    [[nodiscard]] char32_t load_unit32(std::size_t i) const noexcept;

    [[nodiscard]] const std::uint8_t* slice_ptr8() const noexcept;
    [[nodiscard]] const char16_t* slice_ptr16() const noexcept;
    [[nodiscard]] const char32_t* slice_ptr32() const noexcept;

    [[nodiscard]] bool all_small_ascii() const noexcept;

    template<class F>
    void for_each_code_point(F&& f) const;

    static void append_utf8(code_point cp, std::string& out);
    static std::vector<code_point> decode_utf8(std::string_view utf8);
    static void incref(large_rep* p) noexcept;
    static void decref(large_rep* p) noexcept;
    static void destroy_large(large_rep* p) noexcept;

    [[nodiscard]] std::size_t hash_bytes_small() const noexcept;
    [[nodiscard]] std::size_t hash_large() const noexcept;
    [[nodiscard]] int compare_three_way(const str& other) const noexcept;

    template<class Unit>
    static str from_units(kind k, const Unit* src, std::size_t n, bool ascii);

    template<class Unit>
    static large_rep* make_large(kind k, const Unit* src, std::size_t n, bool ascii);

    template<class OutUnit>
    static void copy_as(const str& s, OutUnit* out);
};

} // namespace pyish



#endif // PYISH_STR_H
