#include "account.hpp"

Account::Account (const char* id, const AccountSettings& settings,long long opening_balance_cents = 0)
    {
                /********* Constructor *********/

        id_ = id;
        settings_ = settings;
        balance_cents_ = opening_balance_cents;
        audit_count_ = 0;
    }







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