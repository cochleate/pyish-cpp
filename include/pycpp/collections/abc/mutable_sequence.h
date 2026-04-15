#pragma once

#include "pycpp/collections/abc/immutable_sequence.h"
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace pycpp {

template<typename Derived, typename Value>
class mutable_sequence : public immutable_sequence<Derived, Value> {
public:
    using typename immutable_sequence<Derived, Value>::size_type;
    using typename immutable_sequence<Derived, Value>::value_type;

    [[nodiscard]] value_type& operator[](size_type index) {
        return derived_().at(index);
    }

    [[nodiscard]] value_type& front() {
        if (this->empty()) {
            throw std::out_of_range("mutable_sequence::front(): empty sequence");
        }
        return (*this)[0];
    }

    [[nodiscard]] value_type& back() {
        if (this->empty()) {
            throw std::out_of_range("mutable_sequence::back(): empty sequence");
        }
        return (*this)[this->length() - 1];
    }

    void append(const value_type& value) {
        derived_().insert(this->length(), value);
    }

    void append(value_type&& value) {
        derived_().insert(this->length(), std::move(value));
    }

    void extend(const std::vector<value_type>& values) {
        for (const auto& value : values) {
            append(value);
        }
    }

    void insert(size_type index, const value_type& value) {
        derived_().insert(index, value);
    }

    void insert(size_type index, value_type&& value) {
        derived_().insert(index, std::move(value));
    }

    value_type pop() {
        if (this->empty()) {
            throw std::out_of_range("mutable_sequence::pop(): empty sequence");
        }
        return pop(this->length() - 1);
    }

    value_type pop(size_type index) {
        value_type value = this->operator[](index);
        derived_().erase(index);
        return value;
    }

    void remove(const value_type& value) {
        derived_().erase(this->index(value));
    }

    void clear() noexcept {
        derived_().clear();
    }

protected:
    mutable_sequence() = default;
    ~mutable_sequence() = default;

private:
    Derived& derived_() noexcept {
        return static_cast<Derived&>(*this);
    }
};

} // namespace pycpp
