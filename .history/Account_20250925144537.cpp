#include <iostream>
#include "cal.hpp"
#include "ledger.hpp"
#include "account.hpp"


using namespace std;

/********* Constructor *********/
/*Account::Account (const char* id, const AccountSettings& settings,long long opening_balance_cents = 0)
    {
        id_ = id;
        settings_ = settings;
        balance_cents_ = opening_balance_cents;
        audit_count_ = 0;
    }*/
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}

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
const TxRecord* Account::audit_data() const
    { return audit_;}

/********* Operations *********/
void Account::deposit(long long amount_cents, long long ts, const char* note)
{
    balance_cents_ = apply_deposit(balance_cents_, amount_cents);
    Account::record(TxKind::deposit, amount_cents, ts, note);
}

void Account::withdraw(long long amount_cents, long long ts, const char* note)
{
    balance_cents_ = apply_withdrawal(balance_cents_,amount_cents);
    record(TxKind::withdrawal, amount_cents, ts, note);
}

void Account::charge_fee(long long fee_cents, long long ts, const char* note = nullptr)
{
    balance_cents_ = apply_fee(balance_cents_, fee);
    record(TxKind::fee, settings_.fee_flat_cents, ts, note);
}

void Account::post_simple_interest(int days, int basis, long long ts,const char* note = nullptr)
{

}
void Account::apply(const TxRecord& tx)
{

}


/*
// Operations

void Account::withdraw(long long amount_cents, long long ts, const char* note) {
    balance_cents_ = apply_withdrawal(balance_cents_, amount_cents);
    record(TxKind::Withdrawal, amount_cents, ts, note);
}

void Account::charge_fee(long long fee_cents, long long ts, const char* note) {
    balance_cents_ = apply_fee(balance_cents_, fee_cents);
    record(TxKind::Fee, fee_cents, ts, note);
}

void Account::post_simple_interest(int days, int basis, long long ts, const char* note) {
    int interest = simple_interest(balance_cents_, settings_.apr, days, basis, 'U');
    balance_cents_ += interest;
    record(TxKind::Interest, interest, ts, note);
}

// Apply transaction
void Account::apply(const TxRecord& tx) {
    switch (tx.kind) {
        case TxKind::Deposit: deposit(tx.amount_cents, tx.timestamp, tx.note); break;
        case TxKind::Withdrawal: withdraw(tx.amount_cents, tx.timestamp, tx.note); break;
        case TxKind::Fee: charge_fee(tx.amount_cents, tx.timestamp, tx.note); break;
        case TxKind::Interest: post_simple_interest(30, 365, tx.timestamp, tx.note); break;
    }






////////////////////////////
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}
*/