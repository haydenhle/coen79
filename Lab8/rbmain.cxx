/*
 * Ring Buffer CSEN79
 * Sin-Yaw Wang <swang24@scu.edu>
 */
#include <iomanip>
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include "ringbuf.h"
#include "transact.h"

using namespace std;
using namespace csen79ringbuffer;
using namespace csen79concrete;

// simple test function to exercise templates
template <typename T> void testRB(std::string fn);

int main(void) {
    // specify type parameter
    testRB<int>("intdata2.txt");
    testRB<Transaction>("transactions.txt");
    return EXIT_SUCCESS;
}

template <typename T>
void testRB(std::string fn) {
    fstream ifs(fn);
    if (ifs.is_open()) {
		// change this to RingBuffer<T> rb; when you're ready.
        RingBuffer<T> rb;
        T record;
        
        // ring buffer only contains the last n records
        // regardless of how many were added
        while (ifs >> record)
            rb.push_back(record);
        
        for (auto ib = rb.begin(); ib != rb.end(); ++ib)
            cout << *ib << endl;
        ifs.close();
    }
}
