#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class BankAccount {
private:
    string name;
    double balance;

public:
    BankAccount(const string& accName, double initialBalance) : name(accName) {
        cout << "Constructor called for " << name << endl;
        if (initialBalance < 0) {
            throw invalid_argument("Error: Initial balance cannot be negative!");
        }
        balance = initialBalance;
    }

    ~BankAccount() {
        cout << "Destructor called for " << name << endl;
    }

    void withdraw(double amount) {
        if (amount > balance) {
            throw runtime_error("Error: Withdrawal amount exceeds available balance!");
        }
        balance -= amount;
        cout << "Withdrawal successful! New balance: " << balance << endl;
    }

    void display() {
        cout << "Account holder: " << name << ", Balance: " << balance << endl;
    }
};

int main() {
    BankAccount* account1 = nullptr;

    try {
        account1 = new BankAccount("Awais", 5000);
        account1->display();
        account1->withdraw(2000);
        account1->withdraw(4000);
    }
    catch (const invalid_argument& e) {
        cout << e.what() << endl;
    }
    catch (const runtime_error& e) {
        cout << e.what() << endl;
    }
    catch (...) {
        cout << "Some unexpected error occurred!" << endl;
    }

    delete account1;
    account1 = nullptr;

    cout << "Program finished successfully." << endl;
    return 0;
}