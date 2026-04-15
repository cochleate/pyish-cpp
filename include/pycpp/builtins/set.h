#pragma once

#include "pycpp/builtins/object_key.h"
#include "pycpp/object.h"
#include "pycpp/str.h"
#include <initializer_list>
#include <unordered_map>
#include <vector>

namespace pycpp {

class AnyIterator;
class FrozenSet;

class Set : public object<Set> {
public:
    using size_type = std::size_t;

    Set() = default;
    Set(std::initializer_list<AnyObject> items);

    size_type size() const noexcept { return entries_.size(); }
    bool empty() const noexcept { return entries_.empty(); }

    template<typename T>
    bool contains(T&& value) const {
        return index_.find(ObjectKey(std::forward<T>(value))) != index_.end();
    }

    template<typename T>
    bool __contains__(T&& value) const {
        return contains(std::forward<T>(value));
    }

    void add(const ObjectKey& value);

    template<typename T,
        typename U = std::remove_cv_t<std::remove_reference_t<T>>,
        typename = std::enable_if_t<!std::is_same_v<U, ObjectKey>>>
    void add(T&& value) {
        add(ObjectKey(std::forward<T>(value)));
    }

    template<typename T>
    void remove(T&& value) {
        if (!discard(std::forward<T>(value))) {
            throw KeyError(AnyObject(std::forward<T>(value)).repr().utf8());
        }
    }

    template<typename T>
    bool discard(T&& value) {
        return discard_key(ObjectKey(std::forward<T>(value)));
    }

    AnyObject pop();
    void clear() noexcept;
    void update(const Set& other);
    Set union_(const Set& other) const;
    Set intersection(const Set& other) const;
    Set difference(const Set& other) const;
    Set symmetric_difference(const Set& other) const;
    void intersection_update(const Set& other);
    void difference_update(const Set& other);
    void symmetric_difference_update(const Set& other);
    Set copy() const;
    FrozenSet freeze() const;

    const AnyObject& at(size_type index) const { return entries_.at(index).value(); }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    bool operator==(const Set& other) const;
    bool operator!=(const Set& other) const { return !(*this == other); }
    bool operator<(const Set& other) const;
    bool operator<=(const Set& other) const;
    bool operator>(const Set& other) const;
    bool operator>=(const Set& other) const;

    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const Set& other) const;
    bool __lt__(const Set& other) const;
    AnyIterator __iter__() const;
    str __repr__() const;
    str __str__() const;

private:
    friend class FrozenSet;

    struct ObjectKeyHash {
        std::size_t operator()(const ObjectKey& key) const noexcept {
            return key.hash_value();
        }
    };

    bool discard_key(const ObjectKey& value);
    void rebuild_index() noexcept;

    std::vector<ObjectKey> entries_;
    std::unordered_map<ObjectKey, size_type, ObjectKeyHash> index_;
};

class FrozenSet : public object<FrozenSet> {
public:
    using size_type = std::size_t;

    FrozenSet() = default;
    FrozenSet(std::initializer_list<AnyObject> items);
    explicit FrozenSet(const Set& source);

    size_type size() const noexcept { return entries_.size(); }
    bool empty() const noexcept { return entries_.empty(); }

    template<typename T>
    bool contains(T&& value) const {
        return index_.find(ObjectKey(std::forward<T>(value))) != index_.end();
    }

    template<typename T>
    bool __contains__(T&& value) const {
        return contains(std::forward<T>(value));
    }

    FrozenSet copy() const { return *this; }
    FrozenSet union_(const FrozenSet& other) const;
    FrozenSet intersection(const FrozenSet& other) const;
    FrozenSet difference(const FrozenSet& other) const;
    FrozenSet symmetric_difference(const FrozenSet& other) const;

    const AnyObject& at(size_type index) const { return entries_.at(index).value(); }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    bool operator==(const FrozenSet& other) const;
    bool operator!=(const FrozenSet& other) const { return !(*this == other); }
    bool operator<(const FrozenSet& other) const;
    bool operator<=(const FrozenSet& other) const;
    bool operator>(const FrozenSet& other) const;
    bool operator>=(const FrozenSet& other) const;

    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const FrozenSet& other) const;
    bool __lt__(const FrozenSet& other) const;
    AnyIterator __iter__() const;
    str __repr__() const;
    str __str__() const;

private:
    friend class Set;

    struct ObjectKeyHash {
        std::size_t operator()(const ObjectKey& key) const noexcept {
            return key.hash_value();
        }
    };

    void add_key_(const ObjectKey& value);

    std::vector<ObjectKey> entries_;
    std::unordered_map<ObjectKey, size_type, ObjectKeyHash> index_;
};

} // namespace pycpp

#include "pycpp/builtins/impl/set.tpp"
