#pragma once

#include "pycpp/builtins/any_iterator.h"
#include "pycpp/builtins/bytes.h"
#include "pycpp/builtins/dict.h"
#include "pycpp/builtins/list.h"
#include "pycpp/builtins/sequence_iterator.h"
#include "pycpp/builtins/set.h"
#include "pycpp/builtins/tuple.h"
#include "pycpp/str.h"

namespace pycpp {

inline AnyIterator List::__iter__() const {
    return AnyIterator(SequenceIterator<List>(
        *this,
        [](const List& list) -> std::size_t { return list.size(); },
        [](const List& list, std::size_t index) -> AnyObject { return list.at(index); },
        "list"));
}

inline AnyIterator Tuple::__iter__() const {
    return AnyIterator(SequenceIterator<Tuple>(
        *this,
        [](const Tuple& tuple) -> std::size_t { return tuple.size(); },
        [](const Tuple& tuple, std::size_t index) -> AnyObject { return tuple.at(index); },
        "tuple"));
}

inline AnyIterator Dict::__iter__() const {
    return AnyIterator(SequenceIterator<Dict>(
        *this,
        [](const Dict& dict) -> std::size_t { return dict.size(); },
        [](const Dict& dict, std::size_t index) -> AnyObject { return dict.key_at(index).value(); },
        "dict_key_iterator"));
}

inline AnyIterator DictKeysView::__iter__() const {
    return AnyIterator(SequenceIterator<DictKeysView>(
        *this,
        [](const DictKeysView& view) -> std::size_t { return view.size(); },
        [](const DictKeysView& view, std::size_t index) -> AnyObject { return view.at(index); },
        "dict_keys"));
}

inline AnyIterator DictValuesView::__iter__() const {
    return AnyIterator(SequenceIterator<DictValuesView>(
        *this,
        [](const DictValuesView& view) -> std::size_t { return view.size(); },
        [](const DictValuesView& view, std::size_t index) -> AnyObject { return view.at(index); },
        "dict_values"));
}

inline AnyIterator DictItemsView::__iter__() const {
    return AnyIterator(SequenceIterator<DictItemsView>(
        *this,
        [](const DictItemsView& view) -> std::size_t { return view.size(); },
        [](const DictItemsView& view, std::size_t index) -> AnyObject { return view.at(index); },
        "dict_items"));
}

inline AnyIterator Set::__iter__() const {
    return AnyIterator(SequenceIterator<Set>(
        *this,
        [](const Set& value) -> std::size_t { return value.size(); },
        [](const Set& value, std::size_t index) -> AnyObject { return value.at(index); },
        "set"));
}

inline AnyIterator FrozenSet::__iter__() const {
    return AnyIterator(SequenceIterator<FrozenSet>(
        *this,
        [](const FrozenSet& value) -> std::size_t { return value.size(); },
        [](const FrozenSet& value, std::size_t index) -> AnyObject { return value.at(index); },
        "frozenset"));
}

inline AnyIterator Bytes::__iter__() const {
    return AnyIterator(SequenceIterator<Bytes>(
        *this,
        [](const Bytes& value) -> std::size_t { return value.size(); },
        [](const Bytes& value, std::size_t index) -> AnyObject {
            return AnyObject(value.__getitem__(Int(static_cast<long long>(index))));
        },
        "bytes"));
}

inline AnyIterator ByteArray::__iter__() const {
    return AnyIterator(SequenceIterator<ByteArray>(
        *this,
        [](const ByteArray& value) -> std::size_t { return value.size(); },
        [](const ByteArray& value, std::size_t index) -> AnyObject {
            return AnyObject(value.__getitem__(Int(static_cast<long long>(index))));
        },
        "bytearray"));
}

inline AnyIterator str::__iter__() const {
    return AnyIterator(SequenceIterator<str>(
        *this,
        [](const str& value) -> std::size_t { return value.length(); },
        [](const str& value, std::size_t index) -> AnyObject {
            return AnyObject(str(std::vector<code_point>{value.char_at(index)}));
        },
        "str"));
}

} // namespace pycpp
