#include "pyish/builtins/any_iterator.h"

namespace pyish {

inline AnyIterator::AnyIterator(const AnyIterator& other)
    : self_(other.self_ ? other.self_->clone() : nullptr) {}

inline AnyIterator& AnyIterator::operator=(const AnyIterator& other) {
    if (this != &other) {
        self_ = other.self_ ? other.self_->clone() : nullptr;
    }
    return *this;
}

inline AnyObject AnyIterator::__next__() {
    if (!self_) {
        throw StopIteration("iterator exhausted");
    }
    return self_->next();
}

inline str AnyIterator::__repr__() const {
    if (!self_) {
        return str("<iterator exhausted>");
    }
    return self_->repr();
}

inline str AnyIterator::__str__() const {
    if (!self_) {
        return str("<iterator exhausted>");
    }
    return self_->str_();
}

inline bool AnyIterator::__bool__() const {
    return true;
}

} // namespace pyish
