#include <iostream>
#include "cal.hpp"
#include "ledger.hpp"
#include "account.hpp"


using namespace std;

/********* Constructor *********/
Account::Account (const char* id, const AccountSettings& settings,long long opening_balance_cents = 0)
    {
        id_ = id;
        settings_ = settings;
        balance_cents_ = opening_balance_cents;
        audit_count_ = 0;
    }
/********* Private helper (record) *********/
void Account::record(TxKind kind, long long amount, long long ts,const char* note)
{
    if(audit_count_ < kMaxAudit)
    {
        audit_[audit_count_] = {kind, amount, ts, note};
    }
    else
    {
        cout << "Audit full, ignoring new entry."<<endl;
    }
}

             
        double apr() const;                  // Return the APR value
        long long balance_cents() const;     // Return current balance
        int audit_size() const;              // Return number of audit records
        const TxRecord* audit_data() const;  

/********* Getters *********/
const char* Account::id() const 
    { return id_; }
AccountType Account::type() const
    { return settings_.type; }
double Account::apr() const
    {return settings_.apr; }
long long Account::balance_cents() const
    {return balance_cents_;}
int Account::audit_size() const
    { return audit_count_;}






/*
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}
*/