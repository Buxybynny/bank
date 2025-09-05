#include <iostream>
#include <string>
using namespace std;

// Base Class
class BankAccount {
private:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    // Constructor
    BankAccount(int accNo, string name, double bal = 0.0) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    // Encapsulation - Accessors
    int getAccountNumber() { return accountNumber; }
    string getAccountHolderName() { return accountHolderName; }
    double getBalance() { return balance; }

    // Deposit Method
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << endl;
        } else {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    // Withdraw Method
    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        } else {
            cout << "Insufficient funds!" << endl;
        }
    }

    // Display Info
    virtual void displayAccountInfo() {
        cout << "\nAccount Number: " << accountNumber
             << "\nHolder Name: " << accountHolderName
             << "\nBalance: " << balance << endl;
    }

    // Virtual function for Polymorphism
    virtual void calculateInterest() {
        cout << "Interest calculation not available for base account." << endl;
    }

    virtual ~BankAccount() {}
};

// Derived Class: SavingsAccount
class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal), interestRate(rate) {}

    void calculateInterest() override {
        double interest = getBalance() * interestRate / 100;
        cout << "Savings Account Interest: " << interest << endl;
    }
};

// Derived Class: CheckingAccount
class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal), overdraftLimit(limit) {}

    void withdraw(double amount) override {
        if (getBalance() + overdraftLimit >= amount) {
            // temporarily access balance through deposit(-amount)
            deposit(-amount);
            cout << "Withdrawn: " << amount << " (Checking with overdraft)" << endl;
        } else {
            cout << "Overdraft limit exceeded!" << endl;
        }
    }

    void checkOverdraft(double amount) {
        if (amount > getBalance() + overdraftLimit)
            cout << "Overdraft Exceeded!" << endl;
        else
            cout << "Within overdraft limit." << endl;
    }
};

// Derived Class: FixedDepositAccount
class FixedDepositAccount : public BankAccount {
private:
    int term; // in months
    double interestRate;

public:
    FixedDepositAccount(int accNo, string name, double bal, int t, double rate)
        : BankAccount(accNo, name, bal), term(t), interestRate(rate) {}

    void calculateInterest() override {
        double interest = (getBalance() * interestRate * term) / (12 * 100);
        cout << "Fixed Deposit Interest for " << term << " months: " << interest << endl;
    }
};

// Menu-driven program
int main() {
    BankAccount *account = nullptr;
    int choice;

    do {
        cout << "\n--- Bank Menu ---\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Display Account Info\n";
        cout << "7. Calculate Interest\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int accNo; string name; double bal, rate;
            cout << "Enter Account No, Name, Balance, Interest Rate: ";
            cin >> accNo >> name >> bal >> rate;
            account = new SavingsAccount(accNo, name, bal, rate);
            break;
        }
        case 2: {
            int accNo; string name; double bal, limit;
            cout << "Enter Account No, Name, Balance, Overdraft Limit: ";
            cin >> accNo >> name >> bal >> limit;
            account = new CheckingAccount(accNo, name, bal, limit);
            break;
        }
        case 3: {
            int accNo, term; string name; double bal, rate;
            cout << "Enter Account No, Name, Balance, Term(in months), Interest Rate: ";
            cin >> accNo >> name >> bal >> term >> rate;
            account = new FixedDepositAccount(accNo, name, bal, term, rate);
            break;
        }
        case 4: {
            if (account) {
                double amt;
                cout << "Enter deposit amount: ";
                cin >> amt;
                account->deposit(amt);
            } else cout << "No account exists!" << endl;
            break;
        }
        case 5: {
            if (account) {
                double amt;
                cout << "Enter withdraw amount: ";
                cin >> amt;
                account->withdraw(amt);
            } else cout << "No account exists!" << endl;
            break;
        }
        case 6:
            if (account) account->displayAccountInfo();
            else cout << "No account exists!" << endl;
            break;
        case 7:
            if (account) account->calculateInterest();
            else cout << "No account exists!" << endl;
            break;
        case 0:
            cout << "Exiting program..." << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    delete account;
    return 0;
}
