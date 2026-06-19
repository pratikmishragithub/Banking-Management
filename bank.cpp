#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

class Account {
public:
    int accountNo;
    string name;
    double balance;

    Account() {}

    Account(int accNo, string name, double bal) {
        accountNo = accNo;
        this->name = name;
        balance = bal;
    }
};

class Bank {
private:
    vector<Account> accounts;
    string filename = "accounts.txt";

public:

    Bank() {
        loadData();
    }

    void createAccount() {

        int accNo;
        string name;
        double balance;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        accounts.push_back(Account(accNo, name, balance));

        saveData();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccounts() {

        if(accounts.empty()) {
            cout << "\nNo Accounts Found.\n";
            return;
        }

        cout << "\n===== ACCOUNT LIST =====\n";

        for(auto &acc : accounts) {

            cout << "\nAccount No : " << acc.accountNo;
            cout << "\nName       : " << acc.name;
            cout << "\nBalance    : Rs." << acc.balance;
            cout << "\n-----------------------";
        }
    }

    void searchAccount() {

        int accNo;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for(auto &acc : accounts) {

            if(acc.accountNo == accNo) {

                cout << "\nAccount Found!";
                cout << "\nName    : " << acc.name;
                cout << "\nBalance : Rs." << acc.balance;
                return;
            }
        }

        cout << "\nAccount Not Found!\n";
    }

    void depositMoney() {

        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for(auto &acc : accounts) {

            if(acc.accountNo == accNo) {

                cout << "Enter Deposit Amount: ";
                cin >> amount;

                acc.balance += amount;

                saveData();

                cout << "\nDeposit Successful!";
                cout << "\nCurrent Balance: Rs."
                     << acc.balance;

                return;
            }
        }

        cout << "\nAccount Not Found!\n";
    }

    void withdrawMoney() {

        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for(auto &acc : accounts) {

            if(acc.accountNo == accNo) {

                cout << "Enter Withdrawal Amount: ";
                cin >> amount;

                if(amount > acc.balance) {
                    cout << "\nInsufficient Balance!\n";
                    return;
                }

                acc.balance -= amount;

                saveData();

                cout << "\nWithdrawal Successful!";
                cout << "\nRemaining Balance: Rs."
                     << acc.balance;

                return;
            }
        }

        cout << "\nAccount Not Found!\n";
    }

    void saveData() {

        ofstream file(filename);

        for(auto &acc : accounts) {

            file << acc.accountNo << ","
                 << acc.name << ","
                 << acc.balance << endl;
        }

        file.close();
    }

    void loadData() {

        ifstream file(filename);

        if(!file)
            return;

        string line;

        while(getline(file, line)) {

            stringstream ss(line);

            string accNo, name, balance;

            getline(ss, accNo, ',');
            getline(ss, name, ',');
            getline(ss, balance, ',');

            accounts.push_back(
                Account(
                    stoi(accNo),
                    name,
                    stod(balance)
                )
            );
        }

        file.close();
    }
};

int main() {

    Bank bank;

    int choice;

    do {

        cout << "\n\n====== BANK MANAGEMENT SYSTEM ======\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.displayAccounts();
            break;

        case 3:
            bank.searchAccount();
            break;

        case 4:
            bank.depositMoney();
            break;

        case 5:
            bank.withdrawMoney();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}