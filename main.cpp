#include <iostream>
#include <exception>
#include "Controllers/MemberController.h"
#include "Controllers/TrainerController.h"
#include "Controllers/RecordsController.h"
#include "Controllers/PeopleController.h"
using namespace std;

int main() {
    int choice = 0;

    do {
        cout << "\nGym Management\n";
        cout << "1. Member records\n";
        cout << "2. Trainer records\n";
        cout << "3. Memberships\n";
        cout << "4. Training sessions\n";
        cout << "5. Payments\n";
        cout << "6. Show all people\n";
        cout << "7. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        try {
            if (choice == 1) {
                MemberController controller;
                controller.run();
            } else if (choice == 2) {
                TrainerController controller;
                controller.run();
            } else if (choice == 3) {
                RecordsController controller;
                controller.runMemberships();
            } else if (choice == 4) {
                RecordsController controller;
                controller.runSessions();
            } else if (choice == 5) {
                RecordsController controller;
                controller.runPayments();
            } else if (choice == 6) {
                PeopleController controller;
                controller.showAll();
            } else if (choice != 7) {
                cout << "Choose a number from 1 to 7.\n";
            }
        } catch (const exception& error) {
            cout << error.what() << endl;
        }
    } while (choice != 7);

    return 0;
}
