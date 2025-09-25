
#include <iostream>
#include "account.hpp"
using namespace std;

int main() {
    cout << "========== Checking Account with Fee =========="<<endl;
    AccountSettings chk_settings = {AccountType::checking, 0.00, 150};
    Account A("CHK-001", chk_settings, 0);  // start balance = 0

    A.deposit(100000, 20250101100000,   "initial deposit");   // +1000.00
    A.withdrawal(25000, 20250102120000, "ATM withdrawal");    // -250.00
    A.charge_fee(1500, 20250104180000,  "monthly fee");      // -15.00

    cout << "Balance (expected 73500): " << A.balance_cents() << "\n";
    cout << "Audit size (expected 3): " << A.audit_size() << "\n\n";


    cout << "========== Savings with Interest =========="<<endl;;
    AccountSettings sav_settings = {AccountType::savings, 0.05, 0};
    Account S("SAV-010", sav_settings, 500000); // start balance = 5000.00

    S.post_simple_interest(31, 365, 20250131235959, "monthly interest");
    cout << "Balance (expected  502123): " << S.balance_cents() << "\n";
    cout << "Last audit entry should be Interest.\n\n";


    cout << "==========  Apply prebuilt records =========="<<endl;
    TxRecord t1 = { TxKind::deposit,    100000, 20250101100000, "payroll" };
    TxRecord t2 = { TxKind::withdrawal, 25000,  20250102120000, "atm" };
    TxRecord t3 = { TxKind::fee,        1500,   20250104180000, "monthly" };

    Account A2("CHK-002", chk_settings, 0);
    A2.apply(t1);
    A2.apply(t2);
    A2.apply(t3);

    cout << "Balance (expected 73500): " << A2.balance_cents() << "\n";
    cout << "Audit size (expected 3): " << A2.audit_size() << "\n\n";


    cout << "========== Audit Capacity ==========\n";
    Account B("CHK-003", chk_settings, 0);
    for (int i = 0; i < 260; i++) {
        B.deposit(100, 20250101000000 + i, "spam");
    }

    cout << "Audit size (expected <= 256): " << B.audit_size() << "\n";
    cout << "Overflow policy depends on implementation "
         << "(either ignore new or drop oldest).\n";

    return 0;
}
