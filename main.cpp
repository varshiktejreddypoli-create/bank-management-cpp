#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;

    Account(int a = 0, string n = "", double b = 0.0) : accNo(a), name(n), balance(b) {}

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << " | New Balance: " << balance << "\n";
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | Remaining Balance: " << balance << "\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
    }

    void display() const {
        cout << "Account No: " << accNo << " | Holder: " << name << " | Balance: " << balance << "\n";
    }
};

void saveAccounts(const vector<Account>& accounts) {
    ofstream out("accounts.txt");
    for (const auto& acc : accounts) {
        out << acc.accNo << "\n" << acc.name << "\n" << acc.balance << "\n";
    }
}

vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream in("accounts.txt");
    int accNo;
    string name;
    double balance;
    while (in >> accNo) {
        in.ignore();
        getline(in, name);
        in >> balance;
        accounts.emplace_back(accNo, name, balance);
    }
    return accounts;
}

int main() {
    vector<Account> accounts = loadAccounts();
    int choice;

    while (true) {
        cout << "\n--- Bank Management System ---\n";
        cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Check Balance\n5. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int no;
            string name;
            double bal;
            cout << "Enter Account Number: ";
            cin >> no;
            cin.ignore();
            cout << "Enter Account Holder Name: ";
            getline(cin, name);
            cout << "Enter Initial Balance: ";
            cin >> bal;
            accounts.emplace_back(no, name, bal);
            saveAccounts(accounts);
            cout << "Account created successfully.\n";
        } else if (choice >= 2 && choice <= 4) {
            int no;
            cout << "Enter Account Number: ";
            cin >> no;
            bool found = false;
            for (auto& acc : accounts) {
                if (acc.accNo == no) {
                    found = true;
                    if (choice == 2) {
                        double amt;
                        cout << "Enter Deposit Amount: ";
                        cin >> amt;
                        acc.deposit(amt);
                        saveAccounts(accounts);
                    } else if (choice == 3) {
                        double amt;
                        cout << "Enter Withdrawal Amount: ";
                        cin >> amt;
                        acc.withdraw(amt);
                        saveAccounts(accounts);
                    } else {
                        acc.display();
                    }
                    break;
                }
            }
            if (!found) cout << "Account not found.\n";
        } else if (choice == 5) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
