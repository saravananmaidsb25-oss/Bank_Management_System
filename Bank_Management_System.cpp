#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class BankAccount {
public:
    int accountNumber;
    string name;
    double balance;

    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;

        cin.ignore();
        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void displayAccount() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : " << balance << endl;
    }
};

void saveAccount(BankAccount acc) {
    ofstream file("bank.txt", ios::app);
    file << acc.accountNumber << endl;
    file << acc.name << endl;
    file << acc.balance << endl;
    file.close();
}

vector<BankAccount> loadAccounts() {
    vector<BankAccount> accounts;
    ifstream file("bank.txt");

    BankAccount acc;
    while (file >> acc.accountNumber) {
        file.ignore();
        getline(file, acc.name);
        file >> acc.balance;
        accounts.push_back(acc);
    }

    file.close();
    return accounts;
}

void rewriteFile(vector<BankAccount> accounts) {
    ofstream file("bank.txt");

    for (auto acc : accounts) {
        file << acc.accountNumber << endl;
        file << acc.name << endl;
        file << acc.balance << endl;
    }

    file.close();
}

void depositMoney() {
    int accNo;
    double amount;

    cout << "Enter Account Number: ";
    cin >> accNo;

    vector<BankAccount> accounts = loadAccounts();

    for (auto &acc : accounts) {
        if (acc.accountNumber == accNo) {
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            acc.balance += amount;
            rewriteFile(accounts);

            cout << "Deposit Successful!\n";
            return;
        }
    }

    cout << "Account Not Found!\n";
}

void withdrawMoney() {
    int accNo;
    double amount;

    cout << "Enter Account Number: ";
    cin >> accNo;

    vector<BankAccount> accounts = loadAccounts();

    for (auto &acc : accounts) {
        if (acc.accountNumber == accNo) {
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if (amount > acc.balance) {
                cout << "Insufficient Balance!\n";
                return;
            }

            acc.balance -= amount;
            rewriteFile(accounts);

            cout << "Withdrawal Successful!\n";
            return;
        }
    }

    cout << "Account Not Found!\n";
}

void checkBalance() {
    int accNo;

    cout << "Enter Account Number: ";
    cin >> accNo;

    vector<BankAccount> accounts = loadAccounts();

    for (auto acc : accounts) {
        if (acc.accountNumber == accNo) {
            acc.displayAccount();
            return;
        }
    }

    cout << "Account Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                BankAccount acc;
                acc.createAccount();
                saveAccount(acc);
                cout << "Account Created Successfully!\n";
                break;
            }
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
                cout << "Thank You!\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
