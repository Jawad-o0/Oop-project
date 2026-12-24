#ifndef RECORDS_VIEW_H
#define RECORDS_VIEW_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "../Models/Membership.h"
#include "../Models/Session.h"
#include "../Models/Payment.h"
using namespace std;

class RecordsView {
public:
    int readNumber(string prompt) const {
        int number;
        cout << prompt;
        if (!(cin >> number)) {
            if (cin.eof()) return -1;
            cin.clear();
            cin.ignore(1000, '\n');
            return -1;
        }
        cin.ignore(1000, '\n');
        return number;
    }

    double readAmount(string prompt) const {
        double amount;
        cout << prompt;
        if (!(cin >> amount)) {
            if (cin.eof()) return -1;
            cin.clear();
            cin.ignore(1000, '\n');
            return -1;
        }
        cin.ignore(1000, '\n');
        return amount;
    }

    string readText(string prompt) const {
        string text;
        cout << prompt;
        getline(cin, text);
        return text;
    }

    void showMessage(string text) const { cout << text << endl; }

    void membershipMenu() const {
        cout << "\nMemberships\n1. Add\n2. Show\n3. Change dates\n4. Delete\n5. Back\n";
    }

    void sessionMenu() const {
        cout << "\nTraining sessions\n1. Add\n2. Show\n3. Change day and time\n4. Delete\n5. Back\n";
    }

    void paymentMenu() const {
        cout << "\nPayments\n1. Add\n2. Show\n3. Change status\n4. Delete\n5. Back\n";
    }

    void showMemberships(const vector<Membership>& memberships) const {
        if (memberships.empty()) cout << "No memberships found.\n";
        for (const Membership& m : memberships) {
            cout << "Member ID: " << m.getId() << " | Start: " << m.getStartDate()
                 << " | End: " << m.getEndDate() << endl;
        }
    }

    void showSessions(const vector<Session>& sessions) const {
        if (sessions.empty()) cout << "No sessions found.\n";
        for (const Session& s : sessions) {
            cout << "Session ID: " << s.getId() << " | Member: " << s.getMemberId()
                 << " | Trainer: " << s.getTrainerId() << " | " << s.getDay()
                 << " at " << s.getTime() << endl;
        }
    }

    void showPayments(const vector<Payment>& payments) const {
        if (payments.empty()) cout << "No payments found.\n";
        cout << fixed << setprecision(2);
        for (const Payment& p : payments) {
            cout << "Payment ID: " << p.getId() << " | Member: " << p.getMemberId()
                 << " | Amount: " << p.getAmount() << " | " << p.getStatus() << endl;
        }
    }
};

#endif
