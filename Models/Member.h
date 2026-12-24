#ifndef MEMBER_H
#define MEMBER_H

#include "Person.h"
using namespace std;

class Member : public Person {
private:
    string plan;

public:
    Member() : Person(), plan("") {}
    Member(int memberId, string memberName, string memberPlan)
        : Person(memberId, memberName), plan(memberPlan) {}
    Member(const Member& other) : Person(other), plan(other.plan) {}
    ~Member() override {}

    string getPlan() const {
        return plan;
    }

    void setPlan(string newPlan) {
        plan = newPlan;
    }

    string getRole() const override {
        return "Member";
    }
};

#endif
