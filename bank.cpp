#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class Account
{
public:
    int accNo;
    string name;
    double balance;

    void createAccount()
    {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Account Holder Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void display() const
    {
        cout << "Account No: " << accNo
             << " | Name: " << name
             << " | Balance: " << balance << endl;
    }
};

void saveAccount(const Account &acc)
{
    ofstream file("accounts.txt", ios::app);
    file << acc.accNo << " " << acc.name << " " << acc.balance << endl;
    file.close();
}

vector<Account> loadAccounts()
{
    vector<Account> accounts;
    ifstream file("accounts.txt");

    Account acc;
    while(file >> acc.accNo >> acc.name >> acc.balance)
    {
        accounts.push_back(acc);
    }

    file.close();
    return accounts;
}

void updateAccounts(const vector<Account> &accounts)
{
    ofstream file("accounts.txt");
    for(const auto &acc : accounts)
    {
        file << acc.accNo << " " << acc.name << " " << acc.balance << endl;
    }
    file.close();
}

void deposit()
{
    int accNo;
    double amount;

    cout << "Enter Account Number: ";
    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for(auto &acc : accounts)
    {
        if(acc.accNo == accNo)
        {
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            acc.balance += amount;
            updateAccounts(accounts);
            cout << "Deposit Successful\n";
            return;
        }
    }

    cout << "Account not found\n";
}

void withdraw()
{
    int accNo;
    double amount;

    cout << "Enter Account Number: ";
    cin >> accNo;

    vector<Account> accounts = loadAccounts();

    for(auto &acc : accounts)
    {
        if(acc.accNo == accNo)
        {
            cout << "Enter Withdraw Amount: ";
            cin >> amount;

            if(amount > acc.balance)
            {
                cout << "Insufficient Balance\n";
            }
            else
            {
                acc.balance -= amount;
                updateAccounts(accounts);
                cout << "Withdrawal Successful\n";
            }
            return;
        }
    }

    cout << "Account not found\n";
}

void displayAll()
{
    vector<Account> accounts = loadAccounts();

    if(accounts.empty())
    {
        cout << "No accounts available\n";
        return;
    }

    for(const auto &acc : accounts)
        acc.display();
}

int main()
{
    int choice;
    Account acc;

    do
    {
        cout << "\nBanking System\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Display All Accounts\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                acc.createAccount();
                saveAccount(acc);
                cout << "Account Created\n";
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                displayAll();
                break;
            case 5:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice\n";
        }

    } while(choice != 5);

    return 0;
}