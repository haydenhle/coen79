/*
 * Ring Buffer CSEN79
 * Sin-Yaw Wang <swang24@scu.edu>
 * 
 * Iterator implementation
 */

#include <cstddef>
#include "ringbuf.h"
#include "transact.h"

// These are the functions you should change.
// The code here are just to get compiled.  There's no attempt on validity.
namespace csen79ringbuffer {

    // true if not equal
    template <typename T> bool RingBuffer<T>::RBIterator::operator!=(const RBIterator op) 
    { 
        return mark != op.mark;
    }
    // dereference 
    template <typename T> T &RingBuffer<T>::RBIterator::operator*()
        { 
            return *(ptr + mark);
        }

    // prefix
    template <typename T> RingBuffer<T>::RBIterator RingBuffer<T>::RBIterator::operator++() 
    {
        mark = (mark + 1) % BUFFERSIZE;
        if (mark == last) {
            mark = BUFFERSIZE;
        }
        return *this;
    }

    // postfix
    template <typename T> RingBuffer<T>::RBIterator RingBuffer<T>::RBIterator::operator++(int) 
    {
        RBIterator temp = *this;
        ++ptr;
        return temp;
    } 
}

namespace csen79ringbuffer {
    template class RingBuffer<int>;
    template class RingBuffer<csen79concrete::Transaction>;
}