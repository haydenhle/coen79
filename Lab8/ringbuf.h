/*
 * Ring Buffer CSEN79
 * Sin-Yaw Wang <swang24@scu.edu>
 * 
 * RingBuffer full implemention with iterator and templatized
 */
#ifndef RINGBUF_H
#define RINGBUF_H
namespace csen79ringbuffer {

using RingData = int;

template <typename T>
class RingBuffer {
    /*
     * Ring buffer size is set to be 2's exponential for efficient truncation.
     * To change the size, change only "TWOEXPONETIAL" (less than 32).  The actual buffer size
     * is BUFFERSIZE.
     * TRUNCATE is use in the code for circularity of ringbuffer.
     * 
     * Note static members are instantiated per class.  Class name would have changed
     * by template parameters.  These are therefore, not duplicative.
     */
    static constexpr size_t TWOEXPONENTIAL = 5;     // this is intentionally kept small to trigger circularity
public:
    static constexpr size_t BUFFERSIZE = (1 << TWOEXPONENTIAL);
    static constexpr unsigned long TRUNCATE = BUFFERSIZE - 1;
    RingBuffer();
    RingBuffer(const RingBuffer &);     // copy
    ~RingBuffer();
    RingBuffer &operator=(const RingBuffer &);  // assignment
    RingBuffer &operator=(RingBuffer &&);   // move

    void push_back(const T &);


    // Iterator as an embedded class
    class RBIterator {
    public:
        RBIterator(int m, T *p, int last): mark(m), ptr(p), last(last) {};
        T &operator*();
        RBIterator operator++();
        RBIterator operator++(int); // did not really use this one
        bool operator!=(const RBIterator op);
    private:
        T *ptr;
        int mark;
        size_t last;
    };

    RBIterator begin() 
    {
        // full
        if (fill >= BUFFERSIZE)
        {
            return RBIterator((cursor + 1) & TRUNCATE, storage, cursor);
        }
        return RBIterator(cursor - fill + BUFFERSIZE & TRUNCATE, storage, cursor);
    }
    RBIterator end() 
    {  
        return RBIterator(BUFFERSIZE, nullptr, 0); 
    }

private:
    T storage[BUFFERSIZE];
    int fill;
    int cursor;     // next slot to put data in

// Just in case we need to access private members
friend class RBIterator;
};

}   // namespace

#endif // RINGBUF_H