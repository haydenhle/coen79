/*
 * Sin-Yaw Wang <swang24@scu.edu>
 * Transaction Record
 * Formatted input/output
 */
#include <iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <sstream>
#include "transact.h"

namespace csen79concrete {

using namespace std;

// How the transaction timestamp was recorded
// See https://en.cppreference.com/w/cpp/chrono/c/strftime
static const string transfmt("%Y/%b/%d %I:%M:%S%p");

// parse a string into a transaction record
// using stringstream
istream&  operator>>(istream &is, Transaction &p) {
    const string space(" ");
    string instr;
    getline(is, instr);
    stringstream sio(instr);

    string datestr, timestr;
    double price;
    sio >> p.txID >> datestr >> timestr >> p.price;  // separate the time string and the price
    strptime((datestr+space+timestr).c_str(), transfmt.c_str(), &p.optime);    // old way to convert string to struct tm
    return is;
}

// output transaction record to stream
ostream&  operator<<(ostream &os, const Transaction &p) {
    // standard idiom to convert tm to string
    char fmt[std::size("YYYY/MMM/dd HH:MM:SSpp")];
    strftime(fmt, std::size(fmt),transfmt.c_str(), &p.optime);
    os << "TX #: " << p.txID << " " << fmt << " $" << fixed << setprecision(2) << p.price;
    return os;
}

}
