#pragma once

#include "pycpp/detail/type_traits.h"
#include <string>
#include <type_traits>
#include <typeinfo>
#include <stdexcept>

namespace pycpp {

// ——— Forward declarations ———
class str;
class NoneType;

// ——— CRTP Base Class (declarations only) ———
template<typename Derived>
class object {
public:

    str repr() const;
    str to_str() const;
    bool is_true() const;
    std::size_t hash() const;

    template<typename T>
    [[nodiscard]] bool eq(const object<T>& other) const;

    template<typename T>
    [[nodiscard]] bool ne(const object<T>& other) const;

    template<typename T>
    [[nodiscard]] bool lt(const object<T>& other) const;

    template<typename T>
    [[nodiscard]] bool le(const object<T>& other) const;

    template<typename T>
    [[nodiscard]] bool gt(const object<T>& other) const;

    template<typename T>
    [[nodiscard]] bool ge(const object<T>& other) const;

    template<typename T>
    bool is(const object<T>& other) const;

    template<typename T>
    bool is_not(const object<T>& other) const;

    // No virtual destructor: object<T> is a CRTP base and is never used polymorphically,
    // so derived values carry no vtable pointer. Do not delete a value through object<T>*.
};

// ——— Free comparison operators (declarations only) ———
template<typename T, typename U>
[[nodiscard]] bool operator==(const object<T>& lhs, const object<U>& rhs);

template<typename T, typename U>
[[nodiscard]] bool operator!=(const object<T>& lhs, const object<U>& rhs);

template<typename T, typename U>
[[nodiscard]] bool operator<(const object<T>& lhs, const object<U>& rhs);

template<typename T, typename U>
[[nodiscard]] bool operator<=(const object<T>& lhs, const object<U>& rhs);

template<typename T, typename U>
[[nodiscard]] bool operator>(const object<T>& lhs, const object<U>& rhs);

template<typename T, typename U>
[[nodiscard]] bool operator>=(const object<T>& lhs, const object<U>& rhs);

} // namespace pycpp

// ——— NOW: Include str and NoneType *definitions* ———
// They include object.h at the top, but that's safe because object.h
// only declares the class and defers to object_methods.h for implementations.
#include "pycpp/str.h"
#include "pycpp/none.h"

// ——— NOW: Include *implementations* ———
// Safe because str and NoneType are now fully defined.
#include "pycpp/object.tpp"

/* for future reference...
class any_object {  // like std::any, but with pycpp protocol
    struct concept {
        virtual ~concept() = default;
        virtual str repr() const = 0;
        virtual bool eq(const concept&) const = 0;
    };

    template<typename T>
    struct model : concept {
        T value;
        model(T v) : value(std::move(v)) {}
        str repr() const override { return value.repr(); }
        bool eq(const concept& other) const override {
            if (const model* p = dynamic_cast<const model*>(&other))
                return value.eq(p->value);
            return false;
        }
    };

    std::unique_ptr<concept> ptr_;
public:
    template<typename T>
    any_object(T&& x) : ptr_(std::make_unique<model<std::decay_t<T>>>(std::forward<T>(x))) {}

    str repr() const { return ptr_->repr(); }
    bool eq(const any_object& other) const { return ptr_->eq(*other.ptr_); }
};

*/
