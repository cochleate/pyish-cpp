#pragma once

#include "pycpp/builtins/any_object.h"
#include "pycpp/builtins/list.h"
#include "pycpp/builtins/object_key.h"
#include "pycpp/builtins/tuple.h"
#include "pycpp/object.h"
#include "pycpp/str.h"
#include <cstddef>
#include <initializer_list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace pycpp {

class AnyIterator;
class DictKeysView;
class DictValuesView;
class DictItemsView;

class Dict : public object<Dict> {
public:
    using size_type = std::size_t;
    using item_type = std::pair<AnyObject, AnyObject>;

    Dict() = default;
    Dict(std::initializer_list<item_type> items);

    static Dict fromkeys(const List& keys, AnyObject value = AnyObject(None));
    static Dict fromkeys(const Tuple& keys, AnyObject value = AnyObject(None));

    size_type size() const noexcept { return entries_.size(); }
    bool empty() const noexcept { return entries_.empty(); }

    template<typename K>
    bool contains(K&& key) const {
        return index_.find(ObjectKey(std::forward<K>(key))) != index_.end();
    }

    template<typename K>
    bool __contains__(K&& key) const {
        return contains(std::forward<K>(key));
    }

    template<typename K>
    const AnyObject& at(K&& key) const {
        return entry_value(ObjectKey(std::forward<K>(key)));
    }

    template<typename K>
    AnyObject& at(K&& key) {
        return entry_value(ObjectKey(std::forward<K>(key)));
    }

    template<typename K>
    AnyObject get(K&& key) const {
        return get(std::forward<K>(key), AnyObject(None));
    }

    template<typename K>
    AnyObject get(K&& key, AnyObject default_value) const {
        auto it = index_.find(ObjectKey(std::forward<K>(key)));
        if (it == index_.end()) {
            return default_value;
        }
        return entries_[it->second].second;
    }

    void set(const ObjectKey& key, const AnyObject& value);
    void set(const ObjectKey& key, AnyObject&& value);

    template<typename K, typename V,
        typename KeyT = std::remove_cv_t<std::remove_reference_t<K>>,
        typename ValueT = std::remove_cv_t<std::remove_reference_t<V>>,
        typename = std::enable_if_t<
            !(std::is_same_v<KeyT, ObjectKey> && std::is_same_v<ValueT, AnyObject>)
        >>
    void set(K&& key, V&& value) {
        set(ObjectKey(std::forward<K>(key)), AnyObject(std::forward<V>(value)));
    }

    template<typename K>
    AnyObject setdefault(K&& key) {
        return setdefault(std::forward<K>(key), AnyObject(None));
    }

    template<typename K>
    AnyObject setdefault(K&& key, AnyObject default_value) {
        ObjectKey boxed_key(std::forward<K>(key));
        auto it = index_.find(boxed_key);
        if (it != index_.end()) {
            return entries_[it->second].second;
        }
        set(boxed_key, default_value);
        return default_value;
    }

    template<typename K>
    bool erase(K&& key) {
        return erase_key(ObjectKey(std::forward<K>(key)));
    }

    template<typename K>
    AnyObject pop(K&& key) {
        return pop_key(ObjectKey(std::forward<K>(key)));
    }

    template<typename K>
    AnyObject pop(K&& key, AnyObject default_value) {
        return pop_key(ObjectKey(std::forward<K>(key)), std::move(default_value));
    }

    Tuple popitem();

    void clear() noexcept;
    void update(const Dict& other);
    Dict copy() const;

    DictKeysView keys() const;
    DictValuesView values() const;
    DictItemsView items() const;

    const ObjectKey& key_at(size_type index) const { return entries_.at(index).first; }
    const AnyObject& value_at(size_type index) const { return entries_.at(index).second; }

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    bool operator==(const Dict& other) const;
    bool operator!=(const Dict& other) const { return !(*this == other); }
    bool operator<(const Dict& other) const;
    bool operator>(const Dict& other) const { return other < *this; }
    bool operator<=(const Dict& other) const { return !(*this > other); }
    bool operator>=(const Dict& other) const { return !(*this < other); }

    bool __bool__() const;
    std::size_t __hash__() const;
    bool __eq__(const Dict& other) const;
    bool __lt__(const Dict& other) const;

    str __repr__() const;
    str __str__() const;
    AnyIterator __iter__() const;

private:
    using entry_storage = std::pair<ObjectKey, AnyObject>;

    struct ObjectKeyHash {
        std::size_t operator()(const ObjectKey& key) const noexcept {
            return key.hash_value();
        }
    };

    const AnyObject& entry_value(const ObjectKey& key) const;
    AnyObject& entry_value(const ObjectKey& key);
    bool erase_key(const ObjectKey& key);
    AnyObject pop_key(const ObjectKey& key);
    AnyObject pop_key(const ObjectKey& key, AnyObject default_value);
    void rebuild_index() noexcept;

    std::vector<entry_storage> entries_;
    std::unordered_map<ObjectKey, size_type, ObjectKeyHash> index_;
};

class DictKeysView : public object<DictKeysView> {
public:
    using size_type = std::size_t;

    DictKeysView() = default;
    explicit DictKeysView(Dict source) : source_(std::move(source)) {}

    size_type size() const noexcept { return source_.size(); }
    bool empty() const noexcept { return source_.empty(); }
    AnyObject at(size_type index) const { return source_.key_at(index).value(); }
    bool contains(const AnyObject& value) const { return source_.contains(value); }
    bool __contains__(const AnyObject& value) const { return contains(value); }
    std::string to_string() const;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    AnyIterator __iter__() const;

private:
    Dict source_{};
};

class DictValuesView : public object<DictValuesView> {
public:
    using size_type = std::size_t;

    DictValuesView() = default;
    explicit DictValuesView(Dict source) : source_(std::move(source)) {}

    size_type size() const noexcept { return source_.size(); }
    bool empty() const noexcept { return source_.empty(); }
    AnyObject at(size_type index) const { return source_.value_at(index); }
    bool contains(const AnyObject& value) const;
    bool __contains__(const AnyObject& value) const { return contains(value); }
    std::string to_string() const;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    AnyIterator __iter__() const;

private:
    Dict source_{};
};

class DictItemsView : public object<DictItemsView> {
public:
    using size_type = std::size_t;

    DictItemsView() = default;
    explicit DictItemsView(Dict source) : source_(std::move(source)) {}

    size_type size() const noexcept { return source_.size(); }
    bool empty() const noexcept { return source_.empty(); }
    AnyObject at(size_type index) const { return AnyObject(Tuple{source_.key_at(index).value(), source_.value_at(index)}); }
    bool contains(const AnyObject& value) const;
    bool __contains__(const AnyObject& value) const { return contains(value); }
    std::string to_string() const;

    str __repr__() const;
    str __str__() const;
    bool __bool__() const;
    AnyIterator __iter__() const;

private:
    Dict source_{};
};

} // namespace pycpp

#include <pycpp/builtins/impl/dict.tpp>
