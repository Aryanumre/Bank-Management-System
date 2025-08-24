#include <iostream>
#include <fstream>
using namespace std;

class Account
{
public:
    int accNo;
    string name;
    double balance;

    void create()
    {
        cout << "Enter Account No: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void display()
    {
        cout << "Account No: " << accNo
             << " | Name: " << name
             << " | Balance: " << balance << endl;
    }
};

void createAccount()
{
    Account a;
    ofstream file("bank.txt", ios::app);
    a.create();
    file << a.accNo << " " << a.name << " " << a.balance << endl;
    file.close();
    cout << "Account created successfully!\n";
}

void displayAll()
{
    Account a;
    ifstream file("bank.txt");
    while (file >> a.accNo >> a.name >> a.balance)
    {
        a.display();
    }
    file.close();
}

void searchAccount(int accNo)
{
    Account a;
    ifstream file("bank.txt");
    bool found = false;
    while (file >> a.accNo >> a.name >> a.balance)
    {
        if (a.accNo == accNo)
        {
            cout << "Account Found:\n";
            a.display();
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Account not found!\n";
    file.close();
}

void depositMoney(int accNo, double amount)
{
    Account a;
    ifstream file("bank.txt");
    ofstream temp("temp.txt");
    bool found = false;

    while (file >> a.accNo >> a.name >> a.balance)
    {
        if (a.accNo == accNo)
        {
            a.balance += amount;
            cout << "Deposited " << amount << " successfully!\n";
            found = true;
        }
        temp << a.accNo << " " << a.name << " " << a.balance << endl;
    }

    file.close();
    temp.close();

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if (!found)
        cout << "Account not found!\n";
}

void withdrawMoney(int accNo, double amount)
{
    Account a;
    ifstream file("bank.txt");
    ofstream temp("temp.txt");
    bool found = false;

    while (file >> a.accNo >> a.name >> a.balance)
    {
        if (a.accNo == accNo)
        {
            if (a.balance >= amount)
            {
                a.balance -= amount;
                cout << "Withdrawn " << amount << " successfully!\n";
            }
            else
            {
                cout << "Insufficient balance!\n";
            }
            found = true;
        }
        temp << a.accNo << " " << a.name << " " << a.balance << endl;
    }

    file.close();
    temp.close();

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if (!found)
        cout << "Account not found!\n";
}

int main()
{
    int choice, accNo;
    double amount;

    do
    {
        cout << "\n===== Bank Management System =====\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createAccount();
            break;
        case 2:
            displayAll();
            break;
        case 3:
            cout << "Enter Account No to search: ";
            cin >> accNo;
            searchAccount(accNo);
            break;
        case 4:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Amount to Deposit: ";
            cin >> amount;
            depositMoney(accNo, amount);
            break;
        case 5:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Amount to Withdraw: ";
            cin >> amount;
            withdrawMoney(accNo, amount);
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}
