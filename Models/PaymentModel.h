#ifndef PAYMENT_MODEL_H
#define PAYMENT_MODEL_H

#include <fstream>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include "FindById.h"
#include "Payment.h"
using namespace std;

class PaymentModel {
    vector<Payment> payments;

    void load() {
        ifstream file("Data/payments.txt");
        int id, memberId;
        double amount;
        string status;
        while (file >> id >> memberId >> amount) {
            file.ignore(1000, '\n');
            if (!getline(file, status)) break;
            payments.push_back(Payment(id, memberId, amount, status));
        }
    }

    void save() const {
        ofstream file("Data/payments.txt");
        if (!file) throw runtime_error("Could not save payments.");
        file << fixed << setprecision(2);
        for (const Payment& p : payments) {
            file << p.getId() << ' ' << p.getMemberId() << ' ' << p.getAmount() << endl;
            file << p.getStatus() << endl;
        }
        if (!file) throw runtime_error("Could not save payments.");
    }

public:
    PaymentModel() { load(); }

    bool hasMember(int id) const {
        for (const Payment& p : payments) if (p.getMemberId() == id) return true;
        return false;
    }

    bool add(int id, int memberId, double amount, string status) {
        if (!isfinite(amount) || amount <= 0) throw invalid_argument("Amount must be greater than zero.");
        if (findById(payments, id) != -1) return false;
        payments.push_back(Payment(id, memberId, amount, status));
        save();
        return true;
    }

    bool updateStatus(int id, string status) {
        int index = findById(payments, id);
        if (index == -1) return false;
        payments[index].setStatus(status);
        save();
        return true;
    }

    bool remove(int id) {
        int index = findById(payments, id);
        if (index == -1) return false;
        payments.erase(payments.begin() + index);
        save();
        return true;
    }

    const vector<Payment>& getAll() const { return payments; }
};

#endif
