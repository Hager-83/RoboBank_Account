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
const Account::TxRecord* audit_data() const
    { return audit_;}

/********* Operations *********/
void deposit(long long amount_cents, long long ts, const char* note = nullptr)
{
    int balance = apply_deposit(ts, amount_cents)
}
void withdraw(long long amount_cents, long long ts, const char* note = nullptr);
void charge_fee(long long fee_cents, long long ts, const char* note = nullptr);
void post_simple_interest(int days, int basis, long long ts,const char* note = nullptr);
void apply(const TxRecord& tx);






/*
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}
*/