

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
