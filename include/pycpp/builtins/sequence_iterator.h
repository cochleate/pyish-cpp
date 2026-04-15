#pragma once

#include "pycpp/builtins/any_object.h"
#include "pycpp/exceptions.h"
#include "pycpp/iterator.h"
#include "pycpp/str.h"
#include <cstddef>
#include <string>

namespace pycpp {

template<typename Container>
class SequenceIterator : public iterator<SequenceIterator<Container>> {
public:
    using size_fn = std::size_t(*)(const Container&);
    using access_fn = AnyObject(*)(const Container&, std::size_t);

    SequenceIterator() = default;
    SequenceIterator(Container container, size_fn size, access_fn access, std::string name)
        : container_(std::move(container)), size_(size), access_(access), name_(std::move(name)) {}

    AnyObject __next__();
    str __repr__() const;
    str __str__() const;
    bool __bool__() const;

private:
    Container container_{};
    size_fn size_ = nullptr;
    access_fn access_ = nullptr;
    std::size_t index_ = 0;
    std::string name_ = "iterator";
};

} // namespace pycpp

#include <pycpp/builtins/impl/sequence_iterator.tpp>
