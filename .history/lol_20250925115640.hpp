#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include "cal.hpp"

// أنواع الحسابات
enum class AccountType { Checking, Savings };

// أنواع العمليات
enum class TxKind { Deposit, Withdrawal, Fee, Interest };

// إعدادات الحساب
struct AccountSettings {
    AccountType type;
    double apr;              // annual percentage rate
    long long fee_flat_cents;
};

// سجل عملية
struct TxRecord {
    TxKind kind;
    long long amount_cents;
    long long timestamp;
    const char* note;
};

// ثابت لحجم سجل العمليات
const int kMaxAudit = 256;

class Account {
private:
    const char* id_;
    AccountSettings settings_;
    long long balance_cents_;
    TxRecord audit_[kMaxAudit];
    int audit_count_;

    void record(TxKind kind, long long amount, long long ts, const char* note);

public:
    // Constructor
    Account(const char* id, const AccountSettings& settings,
            long long opening_balance_cents = 0);

    // Getters
    const char* id() const;
    AccountType type() const;
    double apr() const;
    long long balance_cents() const;
    int audit_size() const;
    const TxRecord* audit_data() const;

    // Operations
    void deposit(long long amount_cents, long long ts, const char* note = nullptr);
    void withdraw(long long amount_cents, long long ts, const char* note = nullptr);
    void charge_fee(long long fee_cents, long long ts, const char* note = nullptr);
    void post_simple_interest(int days, int basis, long long ts, const char* note = nullptr);

    // Apply transaction
    void apply(const TxRecord& tx);
};

#endif
