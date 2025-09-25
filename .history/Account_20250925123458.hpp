#ifndef ACCOUNT_HPP_
#define ACCOUNT_HPP_

#include "cal.hpp"

/**************** Enums ****************/

enum AccountType{
    checking,
    savings
};

enum TxKind{
    deposit,
    withdrawal,
    fee,
    interest
};

/**************** Structs ****************/

struct AccountSettings{
    AccountType type;
    double apr;
    long long fee_flat_cents;
};

struct TxRecord{
    TxKind kind;
    long long amount_cents;
    long long timestamp;
    const char* note; 

};

class Account {
    private:
        const char* id_;
}







#endif /* ACCOUNT_HPP_*/

