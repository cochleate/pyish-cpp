#include "pycpp/builtins/set.h"
#include "pycpp/exceptions.h"
#include <algorithm>
#include <sstream>

namespace pycpp {

namespace detail {

inline std::size_t unordered_key_hash(const std::vector<ObjectKey>& entries) {
    std::vector<std::size_t> hashes;
    hashes.reserve(entries.size());
    for (const auto& entry : entries) {
        hashes.push_back(entry.hash_value());
    }
    std::sort(hashes.begin(), hashes.end());

    std::size_t seed = 0x345678u ^ hashes.size();
    for (std::size_t hash : hashes) {
        seed ^= hash + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
    }
    return seed;
}

} // namespace detail

inline Set::Set(std::initializer_list<AnyObject> items) {
    for (const auto& item : items) {
        add(item);
    }
}

inline void Set::add(const ObjectKey& value) {
    if (index_.find(value) != index_.end()) {
        return;
    }
    index_.emplace(value, entries_.size());
    entries_.push_back(value);
}

inline bool Set::discard_key(const ObjectKey& value) {
    auto it = index_.find(value);
    if (it == index_.end()) {
        return false;
    }
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuild_index();
    return true;
}

inline AnyObject Set::pop() {
    if (entries_.empty()) {
        throw KeyError("pop from an empty set");
    }
    AnyObject value = entries_.back().value();
    entries_.pop_back();
    rebuild_index();
    return value;
}

inline void Set::clear() noexcept {
    entries_.clear();
    index_.clear();
}

inline void Set::update(const Set& other) {
    for (const auto& entry : other.entries_) {
        add(entry);
    }
}

inline Set Set::union_(const Set& other) const {
    Set result = copy();
    result.update(other);
    return result;
}

inline Set Set::intersection(const Set& other) const {
    Set result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) != other.index_.end()) {
            result.add(entry);
        }
    }
    return result;
}

inline Set Set::difference(const Set& other) const {
    Set result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            result.add(entry);
        }
    }
    return result;
}

inline Set Set::symmetric_difference(const Set& other) const {
    Set result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            result.add(entry);
        }
    }
    for (const auto& entry : other.entries_) {
        if (index_.find(entry) == index_.end()) {
            result.add(entry);
        }
    }
    return result;
}

inline void Set::intersection_update(const Set& other) {
    *this = intersection(other);
}

inline void Set::difference_update(const Set& other) {
    *this = difference(other);
}

inline void Set::symmetric_difference_update(const Set& other) {
    *this = symmetric_difference(other);
}

inline Set Set::copy() const {
    Set result;
    result.entries_ = entries_;
    result.rebuild_index();
    return result;
}

inline FrozenSet Set::freeze() const {
    return FrozenSet(*this);
}

inline void Set::rebuild_index() noexcept {
    index_.clear();
    index_.reserve(entries_.size());
    for (size_type i = 0; i < entries_.size(); ++i) {
        index_.emplace(entries_[i], i);
    }
}

inline std::string Set::to_string() const {
    if (entries_.empty()) {
        return "set()";
    }
    std::ostringstream oss;
    oss << "{";
    for (size_type i = 0; i < entries_.size(); ++i) {
        if (i != 0) {
            oss << ", ";
        }
        oss << entries_[i].value().repr().utf8();
    }
    oss << "}";
    return oss.str();
}

inline bool Set::operator==(const Set& other) const {
    return __eq__(other);
}

inline bool Set::operator<(const Set& other) const {
    return __lt__(other);
}

inline bool Set::operator<=(const Set& other) const {
    return *this == other || *this < other;
}

inline bool Set::operator>(const Set& other) const {
    return other < *this;
}

inline bool Set::operator>=(const Set& other) const {
    return *this == other || other < *this;
}

inline bool Set::__bool__() const {
    return !entries_.empty();
}

inline std::size_t Set::__hash__() const {
    throw TypeError("unhashable type: 'set'");
}

inline bool Set::__eq__(const Set& other) const {
    if (entries_.size() != other.entries_.size()) {
        return false;
    }
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            return false;
        }
    }
    return true;
}

inline bool Set::__lt__(const Set& other) const {
    if (entries_.size() >= other.entries_.size()) {
        return false;
    }
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            return false;
        }
    }
    return true;
}

inline str Set::__repr__() const {
    return str(to_string());
}

inline str Set::__str__() const {
    return str(to_string());
}

inline FrozenSet::FrozenSet(std::initializer_list<AnyObject> items) {
    for (const auto& item : items) {
        add_key_(ObjectKey(item));
    }
}

inline FrozenSet::FrozenSet(const Set& source) {
    for (const auto& entry : source.entries_) {
        add_key_(entry);
    }
}

inline FrozenSet FrozenSet::union_(const FrozenSet& other) const {
    FrozenSet result = *this;
    for (const auto& entry : other.entries_) {
        result.add_key_(entry);
    }
    return result;
}

inline FrozenSet FrozenSet::intersection(const FrozenSet& other) const {
    FrozenSet result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) != other.index_.end()) {
            result.add_key_(entry);
        }
    }
    return result;
}

inline FrozenSet FrozenSet::difference(const FrozenSet& other) const {
    FrozenSet result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            result.add_key_(entry);
        }
    }
    return result;
}

inline FrozenSet FrozenSet::symmetric_difference(const FrozenSet& other) const {
    FrozenSet result;
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            result.add_key_(entry);
        }
    }
    for (const auto& entry : other.entries_) {
        if (index_.find(entry) == index_.end()) {
            result.add_key_(entry);
        }
    }
    return result;
}

inline void FrozenSet::add_key_(const ObjectKey& value) {
    if (index_.find(value) != index_.end()) {
        return;
    }
    index_.emplace(value, entries_.size());
    entries_.push_back(value);
}

inline std::string FrozenSet::to_string() const {
    if (entries_.empty()) {
        return "frozenset()";
    }
    std::ostringstream oss;
    oss << "frozenset({";
    for (size_type i = 0; i < entries_.size(); ++i) {
        if (i != 0) {
            oss << ", ";
        }
        oss << entries_[i].value().repr().utf8();
    }
    oss << "})";
    return oss.str();
}

inline bool FrozenSet::operator==(const FrozenSet& other) const {
    return __eq__(other);
}

inline bool FrozenSet::operator<(const FrozenSet& other) const {
    return __lt__(other);
}

inline bool FrozenSet::operator<=(const FrozenSet& other) const {
    return *this == other || *this < other;
}

inline bool FrozenSet::operator>(const FrozenSet& other) const {
    return other < *this;
}

inline bool FrozenSet::operator>=(const FrozenSet& other) const {
    return *this == other || other < *this;
}

inline bool FrozenSet::__bool__() const {
    return !entries_.empty();
}

inline std::size_t FrozenSet::__hash__() const {
    return detail::unordered_key_hash(entries_);
}

inline bool FrozenSet::__eq__(const FrozenSet& other) const {
    if (entries_.size() != other.entries_.size()) {
        return false;
    }
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            return false;
        }
    }
    return true;
}

inline bool FrozenSet::__lt__(const FrozenSet& other) const {
    if (entries_.size() >= other.entries_.size()) {
        return false;
    }
    for (const auto& entry : entries_) {
        if (other.index_.find(entry) == other.index_.end()) {
            return false;
        }
    }
    return true;
}

inline str FrozenSet::__repr__() const {
    return str(to_string());
}

inline str FrozenSet::__str__() const {
    return str(to_string());
}

} // namespace pycpp
