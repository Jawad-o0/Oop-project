#ifndef MEMBER_H
#define MEMBER_H

#include <string>
using namespace std;

class Member {
private:
    int id;
    string name;
    string plan;

public:
    Member(int memberId, string memberName, string memberPlan) {
        id = memberId;
        name = memberName;
        plan = memberPlan;
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getPlan() const {
        return plan;
    }

    void setName(string newName) {
        name = newName;
    }

    void setPlan(string newPlan) {
        plan = newPlan;
    }
};

#endif
