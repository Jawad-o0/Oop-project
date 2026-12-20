#include <iostream>
#include "Controllers/MemberController.h"
#include "Controllers/TrainerController.h"
using namespace std;

int main() {
    int choice = 0;

    do {
        cout << "\nGym Management\n";
        cout << "1. Member records\n";
        cout << "2. Trainer records\n";
        cout << "3. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1) {
            MemberController controller;
            controller.run();
        } else if (choice == 2) {
            TrainerController controller;
            controller.run();
        } else if (choice != 3) {
            cout << "Choose a number from 1 to 3.\n";
        }
    } while (choice != 3);

    return 0;
}
