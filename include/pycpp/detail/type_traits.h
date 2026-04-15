#pragma once

#include <string>
#include <type_traits>
#include <typeinfo>

#if defined(__GNUG__) && defined(__GLIBCXX__)
#  include <cxxabi.h>
#  include <memory>
#endif

namespace pycpp::detail {

// ——— Get human-readable type name (demangled on GCC/Clang) ———
inline std::string get_type_name(const std::type_info& ti) {
#if defined(__GNUG__) && defined(__GLIBCXX__)
    int status = 0;
    std::unique_ptr<char, void(*)(void*)> res {
        abi::__cxa_demangle(ti.name(), nullptr, nullptr, &status),
        std::free
    };
    return status == 0 ? std::string(res.get()) : ti.name();
#else
    return ti.name();
#endif
}

// ——— CRTP method detection helpers (C++17 `std::void_t`) ———
template<typename T, typename = void>
struct has_repr : std::false_type {};

template<typename T>
struct has_repr<T, std::void_t<decltype(std::declval<const T>().__repr__())>> : std::true_type {};

template<typename T, typename = void>
struct has_str : std::false_type {};

template<typename T>
struct has_str<T, std::void_t<decltype(std::declval<const T>().__str__())>> : std::true_type {};

template<typename T, typename = void>
struct has_bool : std::false_type {};

template<typename T>
struct has_bool<T, std::void_t<decltype(std::declval<const T>().__bool__())>> : std::true_type {};

template<typename T, typename = void>
struct has_hash : std::false_type {};

template<typename T>
struct has_hash<T, std::void_t<decltype(std::declval<const T>().__hash__())>> : std::true_type {};

template<typename T, typename = void>
struct has_eq : std::false_type {};

template<typename T>
struct has_eq<T, std::void_t<decltype(std::declval<const T>().__eq__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_ne : std::false_type {};

template<typename T>
struct has_ne<T, std::void_t<decltype(std::declval<const T>().__ne__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_lt : std::false_type {};

template<typename T>
struct has_lt<T, std::void_t<decltype(std::declval<const T>().__lt__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_le : std::false_type {};

template<typename T>
struct has_le<T, std::void_t<decltype(std::declval<const T>().__le__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_gt : std::false_type {};

template<typename T>
struct has_gt<T, std::void_t<decltype(std::declval<const T>().__gt__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_ge : std::false_type {};

template<typename T>
struct has_ge<T, std::void_t<decltype(std::declval<const T>().__ge__(std::declval<const T&>()))>> : std::true_type {};

template<typename T, typename = void>
struct has_call : std::false_type {};

template<typename T>
struct has_call<T, std::void_t<decltype(std::declval<const T>().__call__())>> : std::true_type {};

// ——— Convenience type aliases (C++17) ———
template<typename T>
inline constexpr bool has_repr_v = has_repr<T>::value;

template<typename T>
inline constexpr bool has_str_v = has_str<T>::value;

template<typename T>
inline constexpr bool has_bool_v = has_bool<T>::value;

template<typename T>
inline constexpr bool has_hash_v = has_hash<T>::value;

template<typename T>
inline constexpr bool has_eq_v = has_eq<T>::value;

template<typename T>
inline constexpr bool has_ne_v = has_ne<T>::value;

template<typename T>
inline constexpr bool has_lt_v = has_lt<T>::value;

template<typename T>
inline constexpr bool has_le_v = has_le<T>::value;

template<typename T>
inline constexpr bool has_gt_v = has_gt<T>::value;

template<typename T>
inline constexpr bool has_ge_v = has_ge<T>::value;

template<typename T>
inline constexpr bool has_call_v = has_call<T>::value;

} // namespace pycpp::detail
