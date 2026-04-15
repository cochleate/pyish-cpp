#pragma once

#include "pycpp/builtins/any_object.h"
#include "pycpp/iterator.h"
#include <memory>
#include <type_traits>
#include <utility>

namespace pycpp {

class AnyIterator : public iterator<AnyIterator> {
public:
    AnyIterator() = default;
    AnyIterator(const AnyIterator& other);
    AnyIterator(AnyIterator&& other) noexcept = default;
    AnyIterator& operator=(const AnyIterator& other);
    AnyIterator& operator=(AnyIterator&& other) noexcept = default;
    ~AnyIterator() = default;

    template<typename T,
        typename U = std::remove_cv_t<std::remove_reference_t<T>>,
        typename = std::enable_if_t<!std::is_same_v<U, AnyIterator>>>
    AnyIterator(T&& value)
        : self_(std::make_unique<model<U>>(std::forward<T>(value))) {}

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    struct concept_t {
        virtual ~concept_t() = default;
        virtual std::unique_ptr<concept_t> clone() const = 0;
        virtual AnyObject next() = 0;
        virtual str repr() const = 0;
        virtual str str_() const = 0;
    };

    template<typename T>
    struct model final : concept_t {
        T value;

        explicit model(T v) : value(std::move(v)) {}

        std::unique_ptr<concept_t> clone() const override {
            return std::make_unique<model<T>>(value);
        }

        AnyObject next() override {
            return AnyObject(value.__next__());
        }

        str repr() const override { return value.repr(); }
        str str_() const override { return value.to_str(); }
    };

    std::unique_ptr<concept_t> self_;
};

} // namespace pycpp

#include <pycpp/builtins/impl/any_iterator.tpp>
