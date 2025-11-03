/*
 * Ring Buffer CSEN79
 * Sin-Yaw Wang <swang24@scu.edu>
 *
 * RingBuffer full implemention
 */
#include <cstring>
#include <utility>
#include <cstddef>
#include "ringbuf.h"
#include "transact.h"

using namespace std;

namespace csen79ringbuffer {

    // constructor
    template <typename T> RingBuffer<T>::RingBuffer(): cursor{0}, fill{0} {}
    // destructor
    template <typename T> RingBuffer<T>::~RingBuffer() {}

    // copy constructor
    template <typename T> RingBuffer<T>::RingBuffer(const RingBuffer &rhs) 
    {
        fill = rhs.fill;
        cursor = rhs.cursor;
        memcpy(storage, rhs.storage, sizeof(storage));
    }
    // move: assign one obj to another
    template <typename T> RingBuffer<T> &RingBuffer<T>::operator=(RingBuffer &&rhs)
    { 
        *this = std::move(rhs);
        return *this;
    }
    // copy: assign one obj to another
    template <typename T> RingBuffer<T> &RingBuffer<T>::operator=(const RingBuffer &rhs) 
    { 
        if (this != &rhs)
        {
            fill = rhs.fill;
            cursor = rhs.cursor;
            memcpy(storage, rhs.storage, sizeof(storage));
        }
        return *this;
    }

    // insert data
    template <typename T> void RingBuffer<T>::push_back(const T &data) {
        if (fill < BUFFERSIZE)
            ++fill;
        storage[cursor++] = data;
        cursor &= TRUNCATE; // wrap around
    }

}

namespace csen79ringbuffer {
    template class RingBuffer<int>;
    template class RingBuffer<csen79concrete::Transaction>;
}