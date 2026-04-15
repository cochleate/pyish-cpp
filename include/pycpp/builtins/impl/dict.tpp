#include "pycpp/builtins/dict.h"
#include "pycpp/exceptions.h"
#include <sstream>

namespace pycpp {

namespace detail {

inline std::string join_repr_list(const std::vector<AnyObject>& values) {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i != 0) {
            oss << ", ";
        }
        oss << values[i].repr().utf8();
    }
    oss << "]";
    return oss.str();
}

} // namespace detail

inline Dict::Dict(std::initializer_list<item_type> items) {
    for (const auto& item : items) {
        set(ObjectKey(item.first), item.second);
    }
}

inline Dict Dict::fromkeys(const List& keys, AnyObject value) {
    Dict result;
    for (size_type i = 0; i < keys.size(); ++i) {
        result.set(keys.at(i), value);
    }
    return result;
}

inline Dict Dict::fromkeys(const Tuple& keys, AnyObject value) {
    Dict result;
    for (size_type i = 0; i < keys.size(); ++i) {
        result.set(keys.at(i), value);
    }
    return result;
}

inline const AnyObject& Dict::entry_value(const ObjectKey& key) const {
    auto it = index_.find(key);
    if (it == index_.end()) {
        throw KeyError(key.value().repr().utf8());
    }
    return entries_[it->second].second;
}

inline AnyObject& Dict::entry_value(const ObjectKey& key) {
    auto it = index_.find(key);
    if (it == index_.end()) {
        throw KeyError(key.value().repr().utf8());
    }
    return entries_[it->second].second;
}

inline void Dict::set(const ObjectKey& key, const AnyObject& value) {
    auto it = index_.find(key);
    if (it != index_.end()) {
        entries_[it->second].second = value;
        return;
    }
    index_.emplace(key, entries_.size());
    entries_.emplace_back(key, value);
}

inline void Dict::set(const ObjectKey& key, AnyObject&& value) {
    auto it = index_.find(key);
    if (it != index_.end()) {
        entries_[it->second].second = std::move(value);
        return;
    }
    index_.emplace(key, entries_.size());
    entries_.emplace_back(key, std::move(value));
}

inline bool Dict::erase_key(const ObjectKey& key) {
    auto it = index_.find(key);
    if (it == index_.end()) {
        return false;
    }
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuild_index();
    return true;
}

inline AnyObject Dict::pop_key(const ObjectKey& key) {
    auto it = index_.find(key);
    if (it == index_.end()) {
        throw KeyError(key.value().repr().utf8());
    }
    AnyObject value = entries_[it->second].second;
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuild_index();
    return value;
}

inline AnyObject Dict::pop_key(const ObjectKey& key, AnyObject default_value) {
    auto it = index_.find(key);
    if (it == index_.end()) {
        return default_value;
    }
    AnyObject value = entries_[it->second].second;
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuild_index();
    return value;
}

inline Tuple Dict::popitem() {
    if (entries_.empty()) {
        throw KeyError("popitem(): dictionary is empty");
    }
    auto entry = entries_.back();
    entries_.pop_back();
    rebuild_index();
    return Tuple{entry.first.value(), entry.second};
}

inline void Dict::clear() noexcept {
    entries_.clear();
    index_.clear();
}

inline void Dict::update(const Dict& other) {
    for (size_type i = 0; i < other.size(); ++i) {
        set(other.key_at(i), other.value_at(i));
    }
}

inline Dict Dict::copy() const {
    Dict result;
    result.entries_ = entries_;
    result.rebuild_index();
    return result;
}

inline DictKeysView Dict::keys() const {
    return DictKeysView(*this);
}

inline DictValuesView Dict::values() const {
    return DictValuesView(*this);
}

inline DictItemsView Dict::items() const {
    return DictItemsView(*this);
}

inline void Dict::rebuild_index() noexcept {
    index_.clear();
    index_.reserve(entries_.size());
    for (size_type i = 0; i < entries_.size(); ++i) {
        index_.emplace(entries_[i].first, i);
    }
}

inline std::string Dict::to_string() const {
    std::ostringstream oss;
    oss << "{";
    for (size_type i = 0; i < entries_.size(); ++i) {
        if (i != 0) {
            oss << ", ";
        }
        oss << entries_[i].first.value().repr().utf8()
            << ": "
            << entries_[i].second.repr().utf8();
    }
    oss << "}";
    return oss.str();
}

inline bool Dict::operator==(const Dict& other) const {
    return __eq__(other);
}

inline bool Dict::operator<(const Dict& other) const {
    return __lt__(other);
}

inline bool Dict::__bool__() const {
    return !entries_.empty();
}

inline std::size_t Dict::__hash__() const {
    throw TypeError("unhashable type: 'dict'");
}

inline bool Dict::__eq__(const Dict& other) const {
    if (entries_.size() != other.entries_.size()) {
        return false;
    }
    for (const auto& entry : entries_) {
        auto it = other.index_.find(entry.first);
        if (it == other.index_.end()) {
            return false;
        }
        if (!(entry.second == other.entries_[it->second].second)) {
            return false;
        }
    }
    return true;
}

inline bool Dict::__lt__(const Dict&) const {
    throw TypeError("'<' not supported between instances of 'dict' and 'dict'");
}

inline str Dict::__repr__() const {
    return str(to_string());
}

inline str Dict::__str__() const {
    return str(to_string());
}

inline std::string DictKeysView::to_string() const {
    std::vector<AnyObject> values;
    values.reserve(size());
    for (size_type i = 0; i < size(); ++i) {
        values.push_back(at(i));
    }
    return "dict_keys(" + detail::join_repr_list(values) + ")";
}

inline str DictKeysView::__repr__() const {
    return str(to_string());
}

inline str DictKeysView::__str__() const {
    return str(to_string());
}

inline bool DictKeysView::__bool__() const {
    return !empty();
}

inline bool DictValuesView::contains(const AnyObject& value) const {
    for (size_type i = 0; i < size(); ++i) {
        if (at(i) == value) {
            return true;
        }
    }
    return false;
}

inline std::string DictValuesView::to_string() const {
    std::vector<AnyObject> values;
    values.reserve(size());
    for (size_type i = 0; i < size(); ++i) {
        values.push_back(at(i));
    }
    return "dict_values(" + detail::join_repr_list(values) + ")";
}

inline str DictValuesView::__repr__() const {
    return str(to_string());
}

inline str DictValuesView::__str__() const {
    return str(to_string());
}

inline bool DictValuesView::__bool__() const {
    return !empty();
}

inline bool DictItemsView::contains(const AnyObject& value) const {
    for (size_type i = 0; i < size(); ++i) {
        if (at(i) == value) {
            return true;
        }
    }
    return false;
}

inline std::string DictItemsView::to_string() const {
    std::vector<AnyObject> values;
    values.reserve(size());
    for (size_type i = 0; i < size(); ++i) {
        values.push_back(at(i));
    }
    return "dict_items(" + detail::join_repr_list(values) + ")";
}

inline str DictItemsView::__repr__() const {
    return str(to_string());
}

inline str DictItemsView::__str__() const {
    return str(to_string());
}

inline bool DictItemsView::__bool__() const {
    return !empty();
}

} // namespace pycpp
