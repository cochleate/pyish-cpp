#pragma once

#include "pycpp/builtins/any_object.h"
#include "pycpp/builtins/slice.h"
#include "pycpp/collections/abc/mutable_sequence.h"
#include "pycpp/object.h"
#include "pycpp/str.h"
#include <initializer_list>
#include <string>
#include <vector>

namespace pycpp {

class AnyIterator;

class List : public object<List>, public mutable_sequence<List, AnyObject> {
public:
    using value_type = AnyObject;
    using size_type = std::size_t;

    List() = default;
    List(std::initializer_list<AnyObject> items) : items_(items) {}
    explicit List(std::vector<AnyObject> items) : items_(std::move(items)) {}

    size_type size() const noexcept { return items_.size(); }

    const AnyObject& at(size_type index) const { return items_.at(index); }
    AnyObject& at(size_type index) { return items_.at(index); }

    void insert(size_type index, const AnyObject& value);
    void insert(size_type index, AnyObject&& value);
    void insert(const Int& index, const AnyObject& value);
    void insert(const Int& index, AnyObject&& value);
    void erase(size_type index);
    void clear() noexcept { items_.clear(); }
    void reverse() noexcept;
    void sort();
    List copy() const;
    void extend(const List& other);
    void extend(const std::vector<AnyObject>& values);
    size_type count(const AnyObject& value) const;
    size_type index(const AnyObject& value, size_type start = 0) const;

    std::string to_string() const;
    explicit operator std::string() const { return to_string(); }

    List operator+(const List& other) const;
    List __getitem__(const Slice& slice) const;
    AnyObject __getitem__(const Int& index) const;
    void __setitem__(const Int& index, const AnyObject& value);
    void __setitem__(const Slice& slice, const List& values);
    void __delitem__(const Int& index);
    void __delitem__(const Slice& slice);

    bool operator==(const List& other) const;
    bool operator!=(const List& other) const { return !(*this == other); }
    bool operator<(const List& other) const;
    bool operator>(const List& other) const { return other < *this; }
    bool operator<=(const List& other) const { return !(*this > other); }
    bool operator>=(const List& other) const { return !(*this < other); }

    bool __bool__() const;
    std::size_t __hash__() const;

    str __repr__() const;
    str __str__() const;
    AnyIterator __iter__() const;

private:
    std::vector<AnyObject> items_;
};

} // namespace pycpp

#include <pycpp/builtins/impl/list.tpp>
