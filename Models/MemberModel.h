#ifndef MEMBER_MODEL_H
#define MEMBER_MODEL_H

#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>
#include "Member.h"
#include "FindById.h"
using namespace std;

class MemberModel {
private:
    vector<Member> members;

    int findIndex(int id) const {
        return findById(members, id);
    }

    static bool nameBefore(const Member& first, const Member& second) {
        return first.getName() < second.getName();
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
        if (!file) throw runtime_error("Could not save members.");
        for (const Member& member : members) {
            file << member.getId() << endl;
            file << member.getName() << endl;
            file << member.getPlan() << endl;
        }
        if (!file) throw runtime_error("Could not save members.");
    }

public:
    MemberModel() {
        load();
    }

    int findMemberIndex(int id) const {
        return findIndex(id);
    }

    int findMemberIndex(string name) const {
        for (int i = 0; i < (int)members.size(); i++) {
            if (members[i].getName() == name) return i;
        }
        return -1;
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

    vector<Member> getMembersSortedByName() const {
        vector<Member> sorted = members;
        sort(sorted.begin(), sorted.end(), nameBefore);
        return sorted;
    }
};

#endif
