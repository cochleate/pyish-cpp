#pragma once

#include "pycpp/builtins/bool.h"
#include "pycpp/builtins/float.h"
#include "pycpp/builtins/int.h"
#include "pycpp/exceptions.h"
#include "pycpp/none.h"
#include "pycpp/object.h"
#include "pycpp/str.h"
#include <memory>
#include <string>
#include <type_traits>
#include <typeindex>
#include <utility>

namespace pycpp {

class AnyObject : public object<AnyObject> {
public:
    AnyObject();
    AnyObject(const AnyObject& other);
    AnyObject(AnyObject&& other) noexcept = default;
    AnyObject& operator=(const AnyObject& other);
    AnyObject& operator=(AnyObject&& other) noexcept = default;
    ~AnyObject() = default;

    AnyObject(const NoneType& value);
    AnyObject(const Bool& value);
    AnyObject(const Int& value);
    AnyObject(const Float& value);
    AnyObject(const str& value);

    AnyObject(bool value);

    template<typename T,
        typename U = std::remove_cv_t<std::remove_reference_t<T>>,
        typename = std::enable_if_t<
            std::is_integral_v<U> &&
            !std::is_same_v<U, bool>
        >>
    AnyObject(T value) : AnyObject(Int(static_cast<long long>(value))) {}

    template<typename T,
        typename U = std::remove_cv_t<std::remove_reference_t<T>>,
        typename = std::enable_if_t<std::is_floating_point_v<U>>,
        typename = void>
    AnyObject(T value) : AnyObject(Float(static_cast<double>(value))) {}

    AnyObject(const char* value);
    AnyObject(const std::string& value);
    AnyObject(std::string_view value);

    template<typename T,
        typename U = std::remove_cv_t<std::remove_reference_t<T>>,
        typename = std::enable_if_t<
            std::is_base_of_v<object<U>, U> &&
            !std::is_same_v<U, AnyObject> &&
            !std::is_same_v<U, NoneType> &&
            !std::is_same_v<U, Bool> &&
            !std::is_same_v<U, Int> &&
            !std::is_same_v<U, Float> &&
            !std::is_same_v<U, str>
        >,
        typename = void,
        typename = void>
    AnyObject(T&& value)
        : self_(std::make_unique<model<U>>(std::forward<T>(value))) {}

    template<typename T>
    bool is() const;

    template<typename T>
    const T& as() const;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const AnyObject& other) const;
    bool __lt__(const AnyObject& other) const;
    std::type_index type_index() const;
    std::string type_name() const;
    bool callable() const;

private:
    struct concept_t {
        virtual ~concept_t() = default;
        virtual std::unique_ptr<concept_t> clone() const = 0;
        virtual str repr() const = 0;
        virtual str str_() const = 0;
        virtual bool truthy() const = 0;
        virtual std::size_t hash() const = 0;
        virtual bool equals(const concept_t& other) const = 0;
        virtual bool less(const concept_t& other) const = 0;
        virtual std::type_index type() const = 0;
        virtual std::string type_name() const = 0;
        virtual bool callable() const = 0;
    };

    template<typename T>
    struct model final : concept_t {
        T value;

        explicit model(T v) : value(std::move(v)) {}

        std::unique_ptr<concept_t> clone() const override {
            return std::make_unique<model<T>>(value);
        }

        str repr() const override { return value.repr(); }
        str str_() const override { return value.to_str(); }
        bool truthy() const override { return value.is_true(); }
        std::size_t hash() const override { return value.hash(); }

        bool equals(const concept_t& other) const override {
            if (auto rhs = dynamic_cast<const model<T>*>(&other)) {
                return value == rhs->value;
            }
            return false;
        }

        bool less(const concept_t& other) const override {
            if (auto rhs = dynamic_cast<const model<T>*>(&other)) {
                return value < rhs->value;
            }
            return type() < other.type();
        }

        std::type_index type() const override {
            return std::type_index(typeid(T));
        }

        std::string type_name() const override {
            return detail::get_type_name(typeid(T));
        }

        bool callable() const override {
            return detail::has_call_v<T>;
        }
    };

    std::unique_ptr<concept_t> self_;
};

} // namespace pycpp

#include <pycpp/builtins/impl/any_object.tpp>
