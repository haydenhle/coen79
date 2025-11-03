/*
 * Sin-Yaw Wang <swang24@scu.edu>
 * Transaction Record, simulating a retail transaction
 */
#include <ctime>
#include <iostream>

#ifndef TRANSACT_H
#define TRANSACT_H

namespace csen79concrete {

class Transaction {
public:
    using TXID = unsigned int;
    // note optime was initialized with its own constructor
    Transaction(): txID{0}, optime(), price{0.0} {}
	const TXID getID() const {return txID;}

private:
    TXID txID;      // transaction ID
    std::tm optime;   // time of the transaction
    double price;       // transacted amount
friend std::istream & operator>>(std::istream &, Transaction &);    // formatted input
friend std::ostream & operator<<(std::ostream &, const Transaction &);  // formatted output
};

}
#endif  // TRANSACT_H
