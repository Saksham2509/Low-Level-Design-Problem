#include <iostream>
using namespace std;

class CashHandler {
protected:
    CashHandler* next = nullptr;

public:
    virtual ~CashHandler() = default;

    void setNext(CashHandler* handler) {
        next = handler;
    }

    virtual void dispense(int amount) = 0;
};

class ThousandHandler : public CashHandler {
private:
    int availableNotes;

public:
    ThousandHandler(int count) {
        availableNotes=count;
    }
    
    

    void dispense(int amount) override {

        int notesToDispense = min(amount / 1000, availableNotes);

        availableNotes -= notesToDispense;
        amount -= notesToDispense * 1000;

        if (notesToDispense)
            cout << "Dispensed "<< notesToDispense<< " x ₹1000\n";

        if (amount > 0) {
            if (next)
                next->dispense(amount);
            else
                cout << "Unable to dispense remaining ₹"<< amount << endl;
        }
    }
};

class FiveHundredHandler : public CashHandler {
private:
    int availableNotes;

public:
    FiveHundredHandler(int count) {
        availableNotes=count;
    }

    void dispense(int amount) override {

        int notesToDispense = min(amount / 500, availableNotes);

        availableNotes -= notesToDispense;
        amount -= notesToDispense * 500;

        if (notesToDispense)
            cout << "Dispensed "<< notesToDispense<< " x ₹500\n";

        if (amount > 0) {
            if (next)
                next->dispense(amount);
            else
                cout << "Unable to dispense remaining ₹" << amount << endl;
        }
    }
};

class ATM {
private:
    CashHandler* dispenser;

public:
    ATM(CashHandler* handler){
        dispenser=handler;
    }

    void withdraw(int amount) {
        dispenser->dispense(amount);
    }
};

int main() {

    CashHandler* thousand = new ThousandHandler(4);
    CashHandler* fiveHundred = new FiveHundredHandler(6);

    thousand->setNext(fiveHundred);

    ATM atm(thousand);

    atm.withdraw(4500);
    cout << "-----------------\n";
    atm.withdraw(1100);
}