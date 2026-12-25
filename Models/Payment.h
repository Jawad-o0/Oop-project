#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
using namespace std;

class Payment {
    int id;
    int memberId;
    double amount;
    string status;

public:
    Payment(int paymentId, int member, double money, string paymentStatus)
        : id(paymentId), memberId(member), amount(money), status(paymentStatus) {}

    int getId() const { return id; }
    int getMemberId() const { return memberId; }
    double getAmount() const { return amount; }
    string getStatus() const { return status; }
    void setStatus(string newStatus) { status = newStatus; }
};

#endif
