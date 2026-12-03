#pragma once

#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace pycpp {

template<typename Derived, typename Value>
class immutable_sequence {
public:
    using value_type = Value;
    using size_type = std::size_t;

    [[nodiscard]] bool empty() const noexcept {
        return derived_().size() == 0;
    }

    [[nodiscard]] size_type length() const noexcept {
        return derived_().size();
    }

    // These return whatever Derived::at() returns: a reference for containers that store
    // their elements, a value for computed sequences such as Range.
    [[nodiscard]] decltype(auto) operator[](size_type index) const {
        return derived_().at(index);
    }

    [[nodiscard]] decltype(auto) front() const {
        if (empty()) {
            throw std::out_of_range("immutable_sequence::front(): empty sequence");
        }
        return (*this)[0];
    }

    [[nodiscard]] decltype(auto) back() const {
        if (empty()) {
            throw std::out_of_range("immutable_sequence::back(): empty sequence");
        }
        return (*this)[length() - 1];
    }

    [[nodiscard]] bool contains(const value_type& value) const {
        for (size_type i = 0; i < length(); ++i) {
            if ((*this)[i] == value) {
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] bool __contains__(const value_type& value) const {
        return contains(value);
    }

    [[nodiscard]] size_type count(const value_type& value) const {
        size_type matches = 0;
        for (size_type i = 0; i < length(); ++i) {
            if ((*this)[i] == value) {
                ++matches;
            }
        }
        return matches;
    }

    [[nodiscard]] size_type index(const value_type& value, size_type start = 0) const {
        for (size_type i = start; i < length(); ++i) {
            if ((*this)[i] == value) {
                return i;
            }
        }
        throw std::out_of_range("immutable_sequence::index(): value not found");
    }

    [[nodiscard]] std::vector<value_type> to_vector() const {
        std::vector<value_type> result;
        result.reserve(length());
        for (size_type i = 0; i < length(); ++i) {
            result.push_back((*this)[i]);
        }
        return result;
    }

    [[nodiscard]] std::vector<value_type> reversed() const {
        std::vector<value_type> result;
        result.reserve(length());
        for (size_type i = length(); i > 0; --i) {
            result.push_back((*this)[i - 1]);
        }
        return result;
    }

protected:
    immutable_sequence() = default;
    ~immutable_sequence() = default;

private:
    const Derived& derived_() const noexcept {
        return static_cast<const Derived&>(*this);
    }
};

} // namespace pycpp
