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
    long long 

}







#endif /* ACCOUNT_HPP_*/

