#include "pyish/builtins/sequence_iterator.h"

namespace pyish {

template<typename Container>
inline AnyObject SequenceIterator<Container>::__next__() {
    if (!size_ || !access_ || index_ >= size_(container_)) {
        throw StopIteration("iterator exhausted");
    }
    return access_(container_, index_++);
}

template<typename Container>
inline str SequenceIterator<Container>::__repr__() const {
    return str("<" + name_ + " iterator>");
}

template<typename Container>
inline str SequenceIterator<Container>::__str__() const {
    return __repr__();
}

template<typename Container>
inline bool SequenceIterator<Container>::__bool__() const {
    return true;
}

} // namespace pyish
