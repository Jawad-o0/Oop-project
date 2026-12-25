#ifndef MEMBER_CONTROLLER_H
#define MEMBER_CONTROLLER_H

#include "../Models/MemberModel.h"
#include "../Models/MembershipModel.h"
#include "../Models/SessionModel.h"
#include "../Models/PaymentModel.h"
#include "../Views/MemberView.h"

class MemberController {
private:
    MemberModel model;
    MemberView view;

public:
    void run() {
        int choice;
        do {
            view.showMenu();
            choice = view.readNumber("Choose an option: ");
            if (cin.eof()) break;

            if (choice == 1) {
                int id = view.readNumber("Member ID: ");
                if (id <= 0) {
                    view.showMessage("Enter a valid ID.");
                    continue;
                }
                string name = view.readText("Name: ");
                string plan = view.readText("Membership plan: ");
                if (name.empty() || plan.empty()) {
                    view.showMessage("Name and plan cannot be empty.");
                } else if (model.addMember(id, name, plan)) {
                    view.showMessage("Member added.");
                } else {
                    view.showMessage("That ID already exists.");
                }
            } else if (choice == 2) {
                view.showMembers(model.getMembers());
            } else if (choice == 3) {
                int id = view.readNumber("ID to update: ");
                string name = view.readText("New name: ");
                string plan = view.readText("New plan: ");
                if (id <= 0 || name.empty() || plan.empty()) {
                    view.showMessage("Enter a valid ID, name and plan.");
                } else if (model.updateMember(id, name, plan)) {
                    view.showMessage("Member updated.");
                } else {
                    view.showMessage("Member not found.");
                }
            } else if (choice == 4) {
                int id = view.readNumber("ID to delete: ");
                MembershipModel memberships;
                SessionModel sessions;
                PaymentModel payments;
                if (memberships.hasMember(id) || sessions.hasMember(id) || payments.hasMember(id)) {
                    view.showMessage("Delete this member's memberships, sessions and payments first.");
                } else if (model.deleteMember(id)) {
                    view.showMessage("Member deleted.");
                } else {
                    view.showMessage("Member not found.");
                }
            } else if (choice == 5) {
                int id = view.readNumber("ID to find: ");
                int index = model.findMemberIndex(id);
                if (index == -1) {
                    view.showMessage("Member not found.");
                } else {
                    view.showMember(model.getMembers()[index]);
                }
            } else if (choice == 6) {
                string name = view.readText("Name to find: ");
                int index = model.findMemberIndex(name);
                if (index == -1) view.showMessage("Member not found.");
                else view.showMember(model.getMembers()[index]);
            } else if (choice == 7) {
                view.showMembers(model.getMembersSortedByName());
            } else if (choice != 8) {
                view.showMessage("Choose a number from 1 to 8.");
            }
        } while (choice != 8);
    }
};

#endif
