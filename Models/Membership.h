#ifndef MEMBERSHIP_H
#define MEMBERSHIP_H

#include <string>
using namespace std;

class Membership {
    int memberId;
    string startDate;
    string endDate;

public:
    Membership() : memberId(0), startDate(""), endDate("") {}
    Membership(int id, string start, string end)
        : memberId(id), startDate(start), endDate(end) {}

    int getId() const { return memberId; }
    string getStartDate() const { return startDate; }
    string getEndDate() const { return endDate; }
    void setDates(string start, string end) {
        startDate = start;
        endDate = end;
    }
    void setDetails(int id, string start, string end) {
        memberId = id;
        setDates(start, end);
    }
};

#endif
