#pragma once

// 🔒 Safety: Ensure we're included AFTER str.h and none.h
#if !defined(PYISH_STR_H) || !defined(PYISH_NONE_H)
#  error "object_methods.h must be included AFTER str.h and none.h"
#endif

#include "pyish/object.h"
#include "pyish/str.h"
#include "pyish/none.h"
#include "pyish/detail/type_traits.h"

#include <sstream>
#include <stdexcept>

namespace pyish {

namespace detail {

// object<T> is a non-polymorphic CRTP base, so the concrete type behind an object<Base>
// is Base itself. This resolves at compile time what used to be a dynamic_cast.
template<typename Target, typename Base>
const Target* crtp_cast(const object<Base>* p) noexcept {
    if constexpr (std::is_same_v<Base, Target>) {
        return static_cast<const Target*>(p);
    } else {
        (void)p;
        return nullptr;
    }
}

} // namespace detail

// ——— repr() ———
template<typename Derived>
str object<Derived>::repr() const {   
    if constexpr (std::is_same_v<Derived, str>) {
        return static_cast<const str*>(this)->__repr__();
    } else if constexpr (std::is_same_v<Derived, NoneType>) {
        return static_cast<const NoneType*>(this)->__repr__();
    } else if constexpr (detail::has_repr_v<Derived>) {
        try {
            return static_cast<const Derived*>(this)->__repr__();
        } catch (...) {
            throw;
        }
    } else if constexpr (std::is_arithmetic_v<Derived>) {
        return str(std::to_string(*static_cast<const Derived*>(this)));
    } else {
        std::ostringstream oss;
        oss << "<" << detail::get_type_name(typeid(Derived))
            << " at " << static_cast<const void*>(this) << ">";
        return str(oss.str());
    }
}


template<typename Derived>
str object<Derived>::to_str() const {
    if constexpr (std::is_same_v<Derived, str>) {
        return static_cast<const str*>(this)->__str__();
    } else if constexpr (std::is_same_v<Derived, NoneType>) {
        return static_cast<const NoneType*>(this)->__str__();
    } else if constexpr (detail::has_str_v<Derived>) {
        return static_cast<const Derived*>(this)->__str__();
    } else if constexpr (detail::has_repr_v<Derived>) {
        return static_cast<const Derived*>(this)->__repr__(); // fallback
    } else if constexpr (std::is_arithmetic_v<Derived>) {
        return repr();
    } else {
        return repr();
    }
}

template<typename Derived>
bool object<Derived>::is_true() const {
    if constexpr (std::is_same_v<Derived, str>) {
        return static_cast<const str*>(this)->__bool__();
    } else if constexpr (std::is_same_v<Derived, NoneType>) {
        return static_cast<const NoneType*>(this)->__bool__();
    } else if constexpr (detail::has_bool_v<Derived>) {
        return static_cast<const Derived*>(this)->__bool__();
    } else if constexpr (std::is_arithmetic_v<Derived>) {
        return static_cast<bool>(*static_cast<const Derived*>(this));
    } else {
        return true; // assume truthy
    }
}

template<typename Derived>
std::size_t object<Derived>::hash() const {
    if constexpr (std::is_same_v<Derived, str>) {
        return static_cast<const str*>(this)->__hash__();
    } else if constexpr (std::is_same_v<Derived, NoneType>) {
        return static_cast<const NoneType*>(this)->__hash__();
    } else if constexpr (detail::has_hash_v<Derived>) {
        return static_cast<const Derived*>(this)->__hash__();
    } else if constexpr (std::is_arithmetic_v<Derived>) {
        return std::hash<std::decay_t<Derived>>{}(*static_cast<const Derived*>(this));
    } else {
        return std::hash<const void*>{}(static_cast<const void*>(this));
    }
}

// ——— eq() ———
template<typename Derived>
template<typename T>
bool object<Derived>::eq(const object<T>& other) const {
    const NoneType* this_n = detail::crtp_cast<NoneType>(this);
    const NoneType* other_n = detail::crtp_cast<NoneType>(&other);

    if (this_n && other_n) return true;
    if (this_n || other_n) return false;

    if constexpr (detail::has_eq_v<Derived> && std::is_same_v<Derived, T>) {
        return static_cast<const Derived*>(this)->__eq__(static_cast<const Derived&>(other));
    }

    if constexpr (std::is_same_v<Derived, str>) {
        const str* other_str = detail::crtp_cast<str>(&other);
        if (!other_str) return false;
        return static_cast<const str*>(this)->__eq__(*other_str);
    } else if constexpr (std::is_same_v<T, str>) {
        const str* this_str = detail::crtp_cast<str>(this);
        if (!this_str) return false;
        return this_str->__eq__(*static_cast<const str*>(&other));
    }

    return is(other);
}

template<typename Derived>
template<typename T>
bool object<Derived>::ne(const object<T>& other) const {
    return !eq(other);
}

// ——— lt() ———
template<typename Derived>
template<typename T>
bool object<Derived>::lt(const object<T>& other) const {
    const NoneType* n = detail::crtp_cast<NoneType>(&other);
    if (n) {
        throw std::runtime_error(
            std::string("'<' not supported between instances of '") +
            detail::get_type_name(typeid(Derived)) + "' and 'NoneType'");
    }

    if constexpr (std::is_same_v<Derived, NoneType>) {
        throw std::runtime_error(
            std::string("'<' not supported between instances of 'NoneType' and '") +
            detail::get_type_name(typeid(T)) + "'");
    }

    if constexpr (std::is_same_v<Derived, str>) {
        const str* other_str = detail::crtp_cast<str>(&other);
        if (!other_str) {
            throw std::runtime_error(
                std::string("'<' not supported between instances of 'str' and '") +
                detail::get_type_name(typeid(T)) + "'");
        }
        return static_cast<const str*>(this)->__lt__(*other_str);
    } else if constexpr (std::is_same_v<T, str>) {
        const str* this_str = detail::crtp_cast<str>(this);
        if (!this_str) {
            throw std::runtime_error(
                std::string("'<' not supported between instances of '") +
                detail::get_type_name(typeid(Derived)) + "' and 'str'");
        }
        return this_str->__lt__(*static_cast<const str*>(&other));
    }

    if constexpr (detail::has_lt_v<Derived> && std::is_same_v<Derived, T>) {
        return static_cast<const Derived*>(this)->__lt__(static_cast<const Derived&>(other));
    }

    throw std::runtime_error(
        std::string("'<' not supported between instances of '") +
        detail::get_type_name(typeid(Derived)) + "' and '" +
        detail::get_type_name(typeid(T)) + "'");
}

// ——— le() ———
template<typename Derived>
template<typename T>
bool object<Derived>::le(const object<T>& other) const {
    const NoneType* n = detail::crtp_cast<NoneType>(&other);
    if (n) {
        throw std::runtime_error(
            std::string("'<=' not supported between instances of '") +
            detail::get_type_name(typeid(Derived)) + "' and 'NoneType'");
    }

    if constexpr (std::is_same_v<Derived, NoneType>) {
        throw std::runtime_error(
            std::string("'<=' not supported between instances of 'NoneType' and '") +
            detail::get_type_name(typeid(T)) + "'");
    }

    if constexpr (std::is_same_v<Derived, str>) {
        const str* other_str = detail::crtp_cast<str>(&other);
        if (!other_str) {
            throw std::runtime_error(
                std::string("'<=' not supported between instances of 'str' and '") +
                detail::get_type_name(typeid(T)) + "'");
        }
        return static_cast<const str*>(this)->__le__(*other_str);
    } else if constexpr (std::is_same_v<T, str>) {
        const str* this_str = detail::crtp_cast<str>(this);
        if (!this_str) {
            throw std::runtime_error(
                std::string("'<=' not supported between instances of '") +
                detail::get_type_name(typeid(Derived)) + "' and 'str'");
        }
        return this_str->__le__(*static_cast<const str*>(&other));
    }

    if constexpr (detail::has_le_v<Derived> && std::is_same_v<Derived, T>) {
        return static_cast<const Derived*>(this)->__le__(static_cast<const Derived&>(other));
    }

    throw std::runtime_error(
        std::string("'<=' not supported between instances of '") +
        detail::get_type_name(typeid(Derived)) + "' and '" +
        detail::get_type_name(typeid(T)) + "'");
}

// ——— gt() ———
template<typename Derived>
template<typename T>
bool object<Derived>::gt(const object<T>& other) const {
    const NoneType* n = detail::crtp_cast<NoneType>(&other);
    if (n) {
        throw std::runtime_error(
            std::string("'>' not supported between instances of '") +
            detail::get_type_name(typeid(Derived)) + "' and 'NoneType'");
    }

    if constexpr (std::is_same_v<Derived, NoneType>) {
        throw std::runtime_error(
            std::string("'>' not supported between instances of 'NoneType' and '") +
            detail::get_type_name(typeid(T)) + "'");
    }

    if constexpr (std::is_same_v<Derived, str>) {
        const str* other_str = detail::crtp_cast<str>(&other);
        if (!other_str) {
            throw std::runtime_error(
                std::string("'>' not supported between instances of 'str' and '") +
                detail::get_type_name(typeid(T)) + "'");
        }
        return static_cast<const str*>(this)->__gt__(*other_str);
    } else if constexpr (std::is_same_v<T, str>) {
        const str* this_str = detail::crtp_cast<str>(this);
        if (!this_str) {
            throw std::runtime_error(
                std::string("'>' not supported between instances of '") +
                detail::get_type_name(typeid(Derived)) + "' and 'str'");
        }
        return this_str->__gt__(*static_cast<const str*>(&other));
    }

    if constexpr (detail::has_gt_v<Derived> && std::is_same_v<Derived, T>) {
        return static_cast<const Derived*>(this)->__gt__(static_cast<const Derived&>(other));
    }

    throw std::runtime_error(
        std::string("'>' not supported between instances of '") +
        detail::get_type_name(typeid(Derived)) + "' and '" +
        detail::get_type_name(typeid(T)) + "'");
}

// ——— ge() ———
template<typename Derived>
template<typename T>
bool object<Derived>::ge(const object<T>& other) const {
    const NoneType* n = detail::crtp_cast<NoneType>(&other);
    if (n) {
        throw std::runtime_error(
            std::string("'>=' not supported between instances of '") +
            detail::get_type_name(typeid(Derived)) + "' and 'NoneType'");
    }

    if constexpr (std::is_same_v<Derived, NoneType>) {
        throw std::runtime_error(
            std::string("'>=' not supported between instances of 'NoneType' and '") +
            detail::get_type_name(typeid(T)) + "'");
    }

    if constexpr (std::is_same_v<Derived, str>) {
        const str* other_str = detail::crtp_cast<str>(&other);
        if (!other_str) {
            throw std::runtime_error(
                std::string("'>=' not supported between instances of 'str' and '") +
                detail::get_type_name(typeid(T)) + "'");
        }
        return static_cast<const str*>(this)->__ge__(*other_str);
    } else if constexpr (std::is_same_v<T, str>) {
        const str* this_str = detail::crtp_cast<str>(this);
        if (!this_str) {
            throw std::runtime_error(
                std::string("'>=' not supported between instances of '") +
                detail::get_type_name(typeid(Derived)) + "' and 'str'");
        }
        return this_str->__ge__(*static_cast<const str*>(&other));
    }

    if constexpr (detail::has_ge_v<Derived> && std::is_same_v<Derived, T>) {
        return static_cast<const Derived*>(this)->__ge__(static_cast<const Derived&>(other));
    }

    throw std::runtime_error(
        std::string("'>=' not supported between instances of '") +
        detail::get_type_name(typeid(Derived)) + "' and '" +
        detail::get_type_name(typeid(T)) + "'");
}

// ——— is() and is_not() ———
template<typename Derived>
template<typename T>
bool object<Derived>::is(const object<T>& other) const {
    return static_cast<const void*>(this) == static_cast<const void*>(&other);
}

template<typename Derived>
template<typename T>
bool object<Derived>::is_not(const object<T>& other) const {
    return !is(other);
}

// ——— Free operators ———
template<typename T, typename U>
[[nodiscard]] bool operator==(const object<T>& lhs, const object<U>& rhs) {
    return lhs.eq(rhs);
}

template<typename T, typename U>
[[nodiscard]] bool operator!=(const object<T>& lhs, const object<U>& rhs) {
    return lhs.ne(rhs);
}

template<typename T, typename U>
[[nodiscard]] bool operator<(const object<T>& lhs, const object<U>& rhs) {
    return lhs.lt(rhs);
}

template<typename T, typename U>
[[nodiscard]] bool operator<=(const object<T>& lhs, const object<U>& rhs) {
    return lhs.le(rhs);
}

template<typename T, typename U>
[[nodiscard]] bool operator>(const object<T>& lhs, const object<U>& rhs) {
    return lhs.gt(rhs);
}

template<typename T, typename U>
[[nodiscard]] bool operator>=(const object<T>& lhs, const object<U>& rhs) {
    return lhs.ge(rhs);
}

} // namespace pyish
