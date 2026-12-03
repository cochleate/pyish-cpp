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
    using storage_item = std::pair<ObjectKey, AnyObject>;
    enum class IndexMode {
        Build,
        Lazy,
    };

    Dict() = default;
    Dict(std::initializer_list<item_type> items);
    explicit Dict(std::vector<storage_item> items);
    Dict(std::vector<storage_item> items, IndexMode mode);

    static Dict fromkeys(const List& keys, AnyObject value = AnyObject(None));
    static Dict fromkeys(const Tuple& keys, AnyObject value = AnyObject(None));

    size_type size() const noexcept { return entries_.size(); }
    bool empty() const noexcept { return entries_.empty(); }

    template<typename K>
    bool contains(K&& key) const {
        return find_position(ObjectKey(std::forward<K>(key))) != not_found_;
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
        ObjectKey boxed_key(std::forward<K>(key));
        const size_type pos = find_position(boxed_key);
        if (pos == not_found_) {
            return default_value;
        }
        return entries_[pos].second;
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
        if (const size_type pos = find_position(boxed_key); pos != not_found_) {
            return entries_[pos].second;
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
    void reserve(size_type size);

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
    using entry_storage = storage_item;

    // Lookup index, modelled on CPython's compact dict: entries_ keeps insertion order and
    // slots_ is an open-addressing table of positions into entries_. Dicts with at most
    // linear_max_ entries have no table and are searched linearly (by cached hash first).
    // Large dicts built with IndexMode::Lazy build the table on their first lookup.
    //
    // Invariant: slots_ is exactly the table produced by inserting entries_[0..n) in order.
    // Appending keeps it; removing the last entry undoes one insertion (its slot goes back
    // to empty, and no other key's probe sequence can pass through it); any other removal
    // rebuilds. So the table never needs deleted-slot markers.
    static constexpr size_type not_found_ = static_cast<size_type>(-1);
    static constexpr size_type empty_slot_ = static_cast<size_type>(-1);
    static constexpr size_type linear_max_ = 8;

    size_type find_position(const ObjectKey& key) const;
    void index_appended_() const;
    void insert_slot_(std::size_t hash, size_type position) const noexcept;
    entry_storage remove_last_entry_();
    const AnyObject& entry_value(const ObjectKey& key) const;
    AnyObject& entry_value(const ObjectKey& key);
    bool erase_key(const ObjectKey& key);
    AnyObject pop_key(const ObjectKey& key);
    AnyObject pop_key(const ObjectKey& key, AnyObject default_value);
    void rebuild_index() const noexcept;

    std::vector<entry_storage> entries_;
    mutable std::vector<size_type> slots_;  // empty when there is no table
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
