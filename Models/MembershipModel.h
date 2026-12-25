#ifndef MEMBERSHIP_MODEL_H
#define MEMBERSHIP_MODEL_H

#include <fstream>
#include <stdexcept>
#include <vector>
#include "FindById.h"
#include "Membership.h"
using namespace std;

class MembershipModel {
    vector<Membership> memberships;

    bool validDate(string date) const {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
        for (int i = 0; i < 10; i++) {
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) return false;
        }
        int year = stoi(date.substr(0, 4));
        int month = stoi(date.substr(5, 2));
        int day = stoi(date.substr(8, 2));
        if (year < 1 || month < 1 || month > 12) return false;
        int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) days[1] = 29;
        return day >= 1 && day <= days[month - 1];
    }

    void load() {
        ifstream file("Data/memberships.txt");
        int id;
        string start, end;
        while (file >> id) {
            file.ignore(1000, '\n');
            if (!getline(file, start) || !getline(file, end)) break;
            Membership membership;
            membership.setDetails(id, start, end);
            memberships.push_back(membership);
        }
    }

    void save() const {
        ofstream file("Data/memberships.txt");
        if (!file) throw runtime_error("Could not save memberships.");
        for (const Membership& m : memberships) {
            file << m.getId() << endl;
            file << m.getStartDate() << endl;
            file << m.getEndDate() << endl;
        }
        if (!file) throw runtime_error("Could not save memberships.");
    }

public:
    MembershipModel() { load(); }

    bool hasMember(int id) const {
        return findById(memberships, id) != -1;
    }

    bool add(int id, string start, string end) {
        if (!validDate(start) || !validDate(end) || end < start) {
            throw invalid_argument("Enter dates as YYYY-MM-DD with end after start.");
        }
        if (hasMember(id)) return false;
        memberships.push_back(Membership(id, start, end));
        save();
        return true;
    }

    bool update(int id, string start, string end) {
        if (!validDate(start) || !validDate(end) || end < start) {
            throw invalid_argument("Enter dates as YYYY-MM-DD with end after start.");
        }
        int index = findById(memberships, id);
        if (index == -1) return false;
        memberships[index].setDates(start, end);
        save();
        return true;
    }

    bool remove(int id) {
        int index = findById(memberships, id);
        if (index == -1) return false;
        memberships.erase(memberships.begin() + index);
        save();
        return true;
    }

    const vector<Membership>& getAll() const { return memberships; }
};

#endif
