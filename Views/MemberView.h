#ifndef MEMBER_VIEW_H
#define MEMBER_VIEW_H

#include <iostream>
#include <string>
#include <vector>
#include "../Models/Member.h"
using namespace std;

class MemberView {
public:
    void showMenu() const {
        cout << "\nGym Member Records\n";
        cout << "1. Add member\n";
        cout << "2. Show members\n";
        cout << "3. Update member\n";
        cout << "4. Delete member\n";
        cout << "5. Find member by ID\n";
        cout << "6. Find member by name\n";
        cout << "7. Show members by name\n";
        cout << "8. Back\n";
    }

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

    string readText(string prompt) const {
        string text;
        cout << prompt;
        getline(cin, text);
        return text;
    }

    void showMember(const Member& member) const {
        cout << "ID: " << member.getId()
             << " | Name: " << member.getName()
             << " | Plan: " << member.getPlan() << endl;
    }

    void showMembers(const vector<Member>& members) const {
        if (members.empty()) {
            cout << "No members found.\n";
            return;
        }

        for (const Member& member : members) {
            showMember(member);
        }
    }

    void showMessage(string message) const {
        cout << message << endl;
    }
};

#endif
