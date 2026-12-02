#include <iostream>
#include <string>
#include <exception>
using namespace std;

// Custom exception classes

class NegativeBalanceException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Balance cannot be negative!";
    }
};

class InsufficientFundsException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Insufficient funds for withdrawal!";
    }
};

class InvalidAmountException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Amount must be positive!";
    }
};

class DivideByZeroException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Division by zero is not allowed!";
    }
};


// Bank Account class with exception handling

class BankAccount {
private:
    string accountHolder;
    int accountNumber;
    double balance;

public:
    // Constructor
    BankAccount(string holder, int number, double initialBalance) {
        accountHolder = holder;
        accountNumber = number;

        if (initialBalance < 0) {
            throw NegativeBalanceException();
        }

        balance = initialBalance;
    }

    // Deposit function
    void deposit(double amount) {
        if (amount <= 0) {
            throw InvalidAmountException();
        }

        balance += amount;

        cout << "Deposited: " << amount
             << "\nNew Balance: " << balance << endl;
    }

    // Withdrawal function
    void withdraw(double amount) {
        if (amount <= 0) {
            throw InvalidAmountException();
        }

        if (amount > balance) {
            throw InsufficientFundsException();
        }

        balance -= amount;

        cout << "Withdrawn: " << amount
             << "\nRemaining Balance: " << balance << endl;
    }

    // Get balance
    double getBalance() {
        return balance;
    }

    // Display account details
    void displayAccount() {
        cout << "\n----- Account Details -----" << endl;
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
    }
};


// Function to demonstrate division with exception handling

double divisionNumbers(double numerator, double denominator) {
    if (denominator == 0) {
        throw DivideByZeroException();
    }

    return numerator / denominator;
}


// Function to demonstrate multiple exception handling

void processBankTransaction(BankAccount &account,
                            double amount,
                            int transactionType) {
    try {
        if (transactionType == 1) {
            cout << "\nProcessing Deposit..." << endl;
            account.deposit(amount);
        }
        else if (transactionType == 2) {
            cout << "\nProcessing Withdrawal..." << endl;
            account.withdraw(amount);
        }
        else {
            cout << "\nInvalid transaction type!" << endl;
        }
    }

    catch (const InvalidAmountException &e) {
        cerr << "Amount Error: " << e.what() << endl;
    }

    catch (const InsufficientFundsException &e) {
        cerr << "Funds Error: " << e.what() << endl;
    }

    catch (const NegativeBalanceException &e) {
        cerr << "Balance Error: " << e.what() << endl;
    }

    catch (const exception &e) {
        cerr << "General Error: " << e.what() << endl;
    }
}


// Main function

int main() {
    string holder;
    int accountNo;
    double initialBalance;

    cout << "Enter Account Holder Name: ";
    getline(cin, holder);

    cout << "Enter Account Number: ";
    cin >> accountNo;

    cout << "Enter Initial Balance: ";
    cin >> initialBalance;

    try {
        // Creating bank account
        BankAccount account(holder, accountNo, initialBalance);

        int choice;
        double amount;

        do {
            cout << "\n===== BANK MANAGEMENT SYSTEM =====" << endl;
            cout << "1. Deposit Money" << endl;
            cout << "2. Withdraw Money" << endl;
            cout << "3. Display Account Details" << endl;
            cout << "4. Division Operation" << endl;
            cout << "5. Exit" << endl;

            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {

                case 1:
                    cout << "Enter deposit amount: ";
                    cin >> amount;

                    processBankTransaction(account, amount, 1);
                    break;

                case 2:
                    cout << "Enter withdrawal amount: ";
                    cin >> amount;

                    processBankTransaction(account, amount, 2);
                    break;

                case 3:
                    account.displayAccount();
                    break;

                case 4: {
                    double numerator, denominator;

                    cout << "Enter numerator: ";
                    cin >> numerator;

                    cout << "Enter denominator: ";
                    cin >> denominator;

                    try {
                        double result =
                            divisionNumbers(numerator, denominator);

                        cout << "Division Result: " << result << endl;
                    }

                    catch (const DivideByZeroException &e) {
                        cerr << "Division Error: "
                             << e.what() << endl;
                    }

                    break;
                }

                case 5:
                    cout << "\nThank you for using our Bank System!"
                         << endl;
                    break;

                default:
                    cout << "\nInvalid choice! Please try again."
                         << endl;
            }

        } while (choice != 5);
    }

    catch (const NegativeBalanceException &e) {
        cerr << "\nAccount Creation Error: " << e.what() << endl;
    }

    catch (const exception &e) {
        cerr << "\nUnexpected Error: " << e.what() << endl;
    }

    return 0;
}
