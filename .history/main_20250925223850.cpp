
#include <iostream>
#include "account.hpp"
using namespace std;

int main() {
    cout << "========== TEST 1: Checking Account with Fee ==========\n";
    AccountSettings chk_settings(0.00,  AccountType::kChecking,FeePolicy::kStandard);
    Account A("CHK-001", chk_settings, 0);  // start balance = 0

    A.deposit(100000, 20250101100000, "initial deposit");   // +1000.00
    A.withdrawal(25000, 20250102120000, "ATM withdrawal");    // -250.00
    A.charge_fee(1500, 20250104180000, "monthly fee");      // -15.00

    cout << "Balance (expected 73500): " << A.balance_cents() << "\n";
    cout << "Audit size (expected 3): " << A.audit_size() << "\n\n";


    cout << "========== TEST 2: Savings with Interest ==========\n";
    AccountSettings sav_settings(0.05, FeePolicy::kNone, AccountType::kSavings);
    Account S("SAV-010", sav_settings, 500000); // start balance = 5000.00

    S.post_simple_interest(31, 365, 20250131235959, "monthly interest");
    cout << "Balance (expected ≈ 502123): " << S.balance_cents() << "\n";
    cout << "Last audit entry should be Interest.\n\n";


    cout << "========== TEST 3: Apply Prebuilt Records ==========\n";
    TxRecord t1 = { TxKind::deposit,    100000, 20250101100000, "payroll" };
    TxRecord t2 = { TxKind::withdrawal, 25000,  20250102120000, "atm" };
    TxRecord t3 = { TxKind::fee,        1500,   20250104180000, "monthly" };

    Account A2("CHK-002", chk_settings, 0);
    A2.apply(t1);
    A2.apply(t2);
    A2.apply(t3);

    cout << "Balance (expected 73500): " << A2.balance_cents() << "\n";
    cout << "Audit size (expected 3): " << A2.audit_size() << "\n\n";


    cout << "========== TEST 4: Audit Capacity ==========\n";
    Account B("CHK-003", chk_settings, 0);
    for (int i = 0; i < 260; i++) {
        B.deposit(100, 20250101000000 + i, "spam");
    }

    cout << "Audit size (expected <= 256): " << B.audit_size() << "\n";
    cout << "Overflow policy depends on implementation "
         << "(either ignore new or drop oldest).\n";

    return 0;
}

/*
#include <iostream>
#include <string>
#include "cal.hpp"
#include "ledger.hpp"
using namespace std;

int main() {
    const int MAX_ACCOUNTS = 5;   // Max accounts capacity
    int ac_count = 0;             // How many accounts we currently have
    string ac_account_id[MAX_ACCOUNTS];
    int ac_balance[MAX_ACCOUNTS];

    // 1. Create some accounts
    cout << "=== Creating Accounts ===\n";
    get_or_create_account(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC001");
    get_or_create_account(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC002");
    get_or_create_account(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC003");

    // 2. Apply some transactions
    cout << "\n=== Applying Transactions ===\n";
    apply_one(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC001", 0, 10000); // deposit $100
    apply_one(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC001", 1, 2000);  // withdraw $20
    apply_one(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC002", 0, 5000);  // deposit $50
    apply_one(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, "ACC003", 2, 300);   // fee 3$

    // 3. Balance check
    cout << "\n=== Balance Checks ===\n";
    cout << "Balance ACC001 = " << balance_of(ac_account_id, ac_balance, ac_count, "ACC001") << " cents\n";
    cout << "Balance ACC002 = " << balance_of(ac_account_id, ac_balance, ac_count, "ACC002") << " cents\n";
    cout << "Balance ACC003 = " << balance_of(ac_account_id, ac_balance, ac_count, "ACC003") << " cents\n";

    // 4. Bank summary
    cout << "\n=== Bank Summary ===\n";
    bank_summary(ac_count, ac_balance);

    return 0;
}
    */
