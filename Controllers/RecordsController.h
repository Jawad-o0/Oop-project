#ifndef RECORDS_CONTROLLER_H
#define RECORDS_CONTROLLER_H

#include <exception>
#include "../Models/MemberModel.h"
#include "../Models/TrainerModel.h"
#include "../Models/MembershipModel.h"
#include "../Models/SessionModel.h"
#include "../Models/PaymentModel.h"
#include "../Views/RecordsView.h"

class RecordsController {
    MemberModel members;
    TrainerModel trainers;
    MembershipModel memberships;
    SessionModel sessions;
    PaymentModel payments;
    RecordsView view;

public:
    void runMemberships() {
        int choice;
        do {
            view.membershipMenu();
            choice = view.readNumber("Choose an option: ");
            if (cin.eof()) break;
            try {
                if (choice == 1 || choice == 3) {
                    int id = view.readNumber("Member ID: ");
                    string start = view.readText("Start date (YYYY-MM-DD): ");
                    string end = view.readText("End date (YYYY-MM-DD): ");
                    if (id <= 0) {
                        view.showMessage("Enter a valid member ID.");
                    } else if (choice == 1 && members.findMemberIndex(id) == -1) {
                        view.showMessage("Add the member first.");
                    } else if (choice == 1) {
                        view.showMessage(memberships.add(id, start, end) ? "Membership added." : "Membership already exists.");
                    } else {
                        view.showMessage(memberships.update(id, start, end) ? "Membership updated." : "Membership not found.");
                    }
                } else if (choice == 2) {
                    view.showMemberships(memberships.getAll());
                } else if (choice == 4) {
                    int id = view.readNumber("Member ID: ");
                    view.showMessage(memberships.remove(id) ? "Membership deleted." : "Membership not found.");
                } else if (choice != 5) {
                    view.showMessage("Choose a number from 1 to 5.");
                }
            } catch (const exception& error) {
                view.showMessage(error.what());
            }
        } while (choice != 5);
    }

    void runSessions() {
        int choice;
        do {
            view.sessionMenu();
            choice = view.readNumber("Choose an option: ");
            if (cin.eof()) break;
            try {
                if (choice == 1) {
                    int id = view.readNumber("Session ID: ");
                    int memberId = view.readNumber("Member ID: ");
                    int trainerId = view.readNumber("Trainer ID: ");
                    string day = view.readText("Day: ");
                    string time = view.readText("Time: ");
                    if (id <= 0 || memberId <= 0 || trainerId <= 0 || day.empty() || time.empty()) {
                        view.showMessage("Enter valid session details.");
                    } else if (members.findMemberIndex(memberId) == -1 ||
                               findById(trainers.getTrainers(), trainerId) == -1) {
                        view.showMessage("Member or trainer not found.");
                    } else {
                        const Member& member = members.getMembers()[members.findMemberIndex(memberId)];
                        const Trainer& trainer = trainers.getTrainers()[findById(trainers.getTrainers(), trainerId)];
                        view.showMessage(sessions.add(id, member, trainer, day, time) ? "Session added." : "Session ID already exists.");
                    }
                } else if (choice == 2) {
                    view.showSessions(sessions.getAll());
                } else if (choice == 3) {
                    int id = view.readNumber("Session ID: ");
                    string day = view.readText("New day: ");
                    string time = view.readText("New time: ");
                    if (day.empty() || time.empty()) view.showMessage("Day and time cannot be empty.");
                    else view.showMessage(sessions.update(id, day, time) ? "Session updated." : "Session not found.");
                } else if (choice == 4) {
                    int id = view.readNumber("Session ID: ");
                    view.showMessage(sessions.remove(id) ? "Session deleted." : "Session not found.");
                } else if (choice != 5) {
                    view.showMessage("Choose a number from 1 to 5.");
                }
            } catch (const exception& error) {
                view.showMessage(error.what());
            }
        } while (choice != 5);
    }

    void runPayments() {
        int choice;
        do {
            view.paymentMenu();
            choice = view.readNumber("Choose an option: ");
            if (cin.eof()) break;
            try {
                if (choice == 1) {
                    int id = view.readNumber("Payment ID: ");
                    int memberId = view.readNumber("Member ID: ");
                    double amount = view.readAmount("Amount: ");
                    int statusChoice = view.readNumber("1. Paid  2. Pending: ");
                    if (id <= 0 || memberId <= 0 || statusChoice < 1 || statusChoice > 2) {
                        view.showMessage("Enter valid payment details.");
                    } else if (members.findMemberIndex(memberId) == -1) {
                        view.showMessage("Member not found.");
                    } else {
                        string status = statusChoice == 1 ? "Paid" : "Pending";
                        view.showMessage(payments.add(id, memberId, amount, status) ? "Payment added." : "Payment ID already exists.");
                    }
                } else if (choice == 2) {
                    view.showPayments(payments.getAll());
                } else if (choice == 3) {
                    int id = view.readNumber("Payment ID: ");
                    int statusChoice = view.readNumber("1. Paid  2. Pending: ");
                    if (statusChoice < 1 || statusChoice > 2) view.showMessage("Choose 1 or 2.");
                    else view.showMessage(payments.updateStatus(id, statusChoice == 1 ? "Paid" : "Pending") ? "Payment updated." : "Payment not found.");
                } else if (choice == 4) {
                    int id = view.readNumber("Payment ID: ");
                    view.showMessage(payments.remove(id) ? "Payment deleted." : "Payment not found.");
                } else if (choice != 5) {
                    view.showMessage("Choose a number from 1 to 5.");
                }
            } catch (const exception& error) {
                view.showMessage(error.what());
            }
        } while (choice != 5);
    }
};

#endif
