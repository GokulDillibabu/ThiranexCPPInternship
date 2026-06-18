#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Account {
public:
    int accountNo;
    string name;
    string phone;
    double balance;

    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        getline(cin, phone);

        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void displayAccount() const {
        cout << left
             << setw(12) << accountNo
             << setw(25) << name
             << setw(15) << phone
             << setw(12) << fixed << setprecision(2)
             << balance << endl;
    }
};

const string FILE_NAME = "accounts.txt";

vector<Account> loadAccounts() {

    vector<Account> accounts;

    ifstream file(FILE_NAME);

    if (!file)
        return accounts;

    string line;

    while (getline(file, line)) {

        if (line.empty())
            continue;

        Account acc;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos)
            continue;

        acc.accountNo = stoi(line.substr(0, p1));
        acc.name = line.substr(p1 + 1, p2 - p1 - 1);
        acc.phone = line.substr(p2 + 1, p3 - p2 - 1);
        acc.balance = stod(line.substr(p3 + 1));

        accounts.push_back(acc);
    }

    file.close();

    return accounts;
}

void saveAccounts(const vector<Account>& accounts) {

    ofstream file(FILE_NAME);

    for (const auto& acc : accounts) {

        file << acc.accountNo << "|"
             << acc.name << "|"
             << acc.phone << "|"
             << acc.balance << endl;
    }

    file.close();
}

void createAccount() {

    Account acc;

    acc.createAccount();

    ofstream file(FILE_NAME, ios::app);

    file << acc.accountNo << "|"
         << acc.name << "|"
         << acc.phone << "|"
         << acc.balance << endl;

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAccounts() {

    vector<Account> accounts = loadAccounts();

    if (accounts.empty()) {

        cout << "\nNo Accounts Found.\n";

        return;
    }

    cout << "\n========================================================\n";

    cout << left
         << setw(12) << "Acc No"
         << setw(25) << "Name"
         << setw(15) << "Phone"
         << setw(12) << "Balance" << endl;

    cout << "========================================================\n";

    for (const auto& acc : accounts) {

        acc.displayAccount();
    }
}

void searchAccount() {

    int accNo;

    cout << "\nEnter Account Number: ";

    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for (const auto& acc : accounts) {

        if (acc.accountNo == accNo) {

            cout << "\nAccount Found\n";

            cout << "Account Number : " << acc.accountNo << endl;
            cout << "Name           : " << acc.name << endl;
            cout << "Phone          : " << acc.phone << endl;
            cout << "Balance        : " << acc.balance << endl;

            return;
        }
    }

    cout << "\nAccount Not Found.\n";
}

void depositMoney() {

    int accNo;

    double amount;

    cout << "\nEnter Account Number: ";

    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for (auto& acc : accounts) {

        if (acc.accountNo == accNo) {

            cout << "Enter Amount: ";

            cin >> amount;

            acc.balance += amount;

            saveAccounts(accounts);

            cout << "\nDeposit Successful!\n";

            return;
        }
    }

    cout << "\nAccount Not Found.\n";
}

void withdrawMoney() {

    int accNo;

    double amount;

    cout << "\nEnter Account Number: ";

    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for (auto& acc : accounts) {

        if (acc.accountNo == accNo) {

            cout << "Enter Amount: ";

            cin >> amount;

            if (amount > acc.balance) {

                cout << "\nInsufficient Balance!\n";

                return;
            }

            acc.balance -= amount;

            saveAccounts(accounts);

            cout << "\nWithdrawal Successful!\n";

            return;
        }
    }

    cout << "\nAccount Not Found.\n";
}

void checkBalance() {

    int accNo;

    cout << "\nEnter Account Number: ";

    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for (const auto& acc : accounts) {

        if (acc.accountNo == accNo) {

            cout << "\nCurrent Balance: "
                 << acc.balance << endl;

            return;
        }
    }

    cout << "\nAccount Not Found.\n";
}

void deleteAccount() {

    int accNo;

    cout << "\nEnter Account Number To Delete: ";

    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    vector<Account> updatedAccounts;

    bool found = false;

    for (const auto& acc : accounts) {

        if (acc.accountNo == accNo) {

            found = true;
        }

        else {

            updatedAccounts.push_back(acc);
        }
    }

    if (!found) {

        cout << "\nAccount Not Found.\n";

        return;
    }

    saveAccounts(updatedAccounts);

    cout << "\nAccount Deleted Successfully!\n";
}

int main() {

    int choice;

    do {

        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Search Account\n";
        cout << "7. Delete Account\n";
        cout << "8. Exit\n";

        cout << "\nEnter Your Choice: ";

        cin >> choice;

        switch (choice) {

        case 1:
            createAccount();
            break;

        case 2:
            depositMoney();
            break;

        case 3:
            withdrawMoney();
            break;

        case 4:
            checkBalance();
            break;

        case 5:
            displayAccounts();
            break;

        case 6:
            searchAccount();
            break;

        case 7:
            deleteAccount();
            break;

        case 8:
            cout << "\nThank You For Using Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}