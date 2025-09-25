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

const int kMaxAudit = 255;
class Account {
    private:
        const char* id_;            // Account ID
        AccountSettings settings_;  // Stores (APR, fee policy, type)
        long long balance_cents_;   // Tracks the current balance in cents. 
        TxRecord audit_[kMaxAudit]; // Fixed-capacity 
        int audit_count_;           // Number of valid audit entries stored

        //Private Helper
        void record(TxKind kind, long long amount, long long ts,const char* note);
    
    public:
        /********* Constructor *********/
        Account(const char* id, const AccountSettings& settings,long long opening_balance_cents = 0);

        /********* Getters *********/
        const char* id() const;              // Return Account ID
        AccountType type() const;            // Return Account type 
        double apr() const;                  // Return the APR value
        long long balance_cents() const;     // Return current balance
        int audit_size() const;              // Return number of audit records
        const TxRecord* audit_data() const;  // Return read-only access to audit entries

        /********* Operations *********/
        void deposit(long long amount_cents, long long ts, const char* note = nullptr);
        void withdraw(long long amount_cents, long long ts, const char* note = nullptr);
        void charge_fee(long long fee_cents, long long ts, const char* note = nullptr);
        void post_simple_interest(int days, int basis, long long ts,const char* note = nullptr);
        void apply(const TxRecord& tx);



}


class Account {
public:
    // Operations
    void deposit(long long amount_cents, long long ts, const char* note = nullptr);
    void withdraw(long long amount_cents, long long ts, const char* note = nullptr);
    void charge_fee(long long fee_cents, long long ts, const char* note = nullptr);
    void post_simple_interest(int days, int basis, long long ts, const char* note = nullptr);

    // Apply transaction
    void apply(const TxRecord& tx);
};







#endif /* ACCOUNT_HPP_*/

