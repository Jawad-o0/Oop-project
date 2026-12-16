#ifndef MEMBER_MODEL_H
#define MEMBER_MODEL_H

#include <fstream>
#include <string>
#include <vector>
#include "Member.h"
using namespace std;

class MemberModel {
private:
    vector<Member> members;

    int findIndex(int id) const {
        for (int i = 0; i < (int)members.size(); i++) {
            if (members[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

    void load() {
        ifstream file("Data/members.txt");
        int id;
        string name;
        string plan;

        while (file >> id) {
            file.ignore(1000, '\n');
            if (!getline(file, name) || !getline(file, plan)) {
                break;
            }
            members.push_back(Member(id, name, plan));
        }
    }

    void save() const {
        ofstream file("Data/members.txt");
        for (const Member& member : members) {
            file << member.getId() << endl;
            file << member.getName() << endl;
            file << member.getPlan() << endl;
        }
    }

public:
    MemberModel() {
        load();
    }

    int findMemberIndex(int id) const {
        return findIndex(id);
    }

    bool addMember(int id, string name, string plan) {
        if (findIndex(id) != -1) {
            return false;
        }
        members.push_back(Member(id, name, plan));
        save();
        return true;
    }

    bool updateMember(int id, string name, string plan) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        members[index].setName(name);
        members[index].setPlan(plan);
        save();
        return true;
    }

    bool deleteMember(int id) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        members.erase(members.begin() + index);
        save();
        return true;
    }

    const vector<Member>& getMembers() const {
        return members;
    }
};

#endif
