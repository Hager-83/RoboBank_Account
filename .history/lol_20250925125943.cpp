#include "lol.hpp"
#include <iostream>

// Constructor
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}

      // Private record helper
void Account::record(TxKind kind, long long amount, long long ts, const char* note) {
    if (audit_count_ < kMaxAudit) {
        audit_[audit_count_] = {kind, amount, ts, note};
        audit_count_++;
    } else {
        std::cout << "Audit full, ignoring new entry.\n";
    }
}

// Getters
const char* Account::id() const { return id_; }
AccountType Account::type() const { return settings_.type; }
double Account::apr() const { return settings_.apr; }
long long Account::balance_cents() const { return balance_cents_; }
int Account::audit_size() const { return audit_count_; }
const TxRecord* Account::audit_data() const { return audit_; }



// Operations
void Account::deposit(long long amount_cents, long long ts, const char* note) {
    balance_cents_ = apply_deposit(balance_cents_, amount_cents);
    record(TxKind::Deposit, amount_cents, ts, note);
}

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
}
/************************************** 
// دالة داخلية لتسجيل العملية في السجل
void Account::record(TxKind kind, long long amount, long long ts, const char* note) {
    if (audit_count_ < kMaxAudit) {
        audit_[audit_count_].kind = kind;
        audit_[audit_count_].amount_cents = amount;
        audit_[audit_count_].timestamp = ts;
        audit_[audit_count_].note = note;
        audit_count_++;
    }
}

// Constructor
Account::Account(const char* id, const AccountSettings& settings,
                 long long opening_balance_cents)
    : id_(id), settings_(settings),
      balance_cents_(opening_balance_cents), audit_count_(0) {}

// Getters
const char* Account::id() const { return id_; }
AccountType Account::type() const { return settings_.type; }
double Account::apr() const { return settings_.apr; }
long long Account::balance_cents() const { return balance_cents_; }
int Account::audit_size() const { return audit_count_; }
const TxRecord* Account::audit_data() const { return audit_; }

// Operations
void Account::deposit(long long amount_cents, long long ts, const char* note) {
    balance_cents_ += amount_cents;
    record(TxKind::Deposit, amount_cents, ts, note);
}

void Account::withdraw(long long amount_cents, long long ts, const char* note) {
    balance_cents_ -= amount_cents;
    record(TxKind::Withdrawal, amount_cents, ts, note);
}

void Account::charge_fee(long long fee_cents, long long ts, const char* note) {
    balance_cents_ -= fee_cents;
    record(TxKind::Fee, fee_cents, ts, note);
}

void Account::post_simple_interest(int days, int basis, long long ts, const char* note) {
    // استخدام Calculator (من cal.hpp) بدل الحساب المباشر
    long long interest = Calculator::simple_interest(balance_cents_, settings_.apr, days, basis);
    balance_cents_ += interest;
    record(TxKind::Interest, interest, ts, note);
}

// تطبيق عملية خارجية (من Ledger مثلاً)
void Account::apply(const TxRecord& tx) {
    switch (tx.kind) {
    case TxKind::Deposit:
        deposit(tx.amount_cents, tx.timestamp, tx.note);
        break;
    case TxKind::Withdrawal:
        withdraw(tx.amount_cents, tx.timestamp, tx.note);
        break;
    case TxKind::Fee:
        charge_fee(tx.amount_cents, tx.timestamp, tx.note);
        break;
    case TxKind::Interest:
        balance_cents_ += tx.amount_cents;
        record(TxKind::Interest, tx.amount_cents, tx.timestamp, tx.note);
        break;
    }
}
********************************************************************* */