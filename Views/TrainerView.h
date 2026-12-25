#ifndef TRAINER_VIEW_H
#define TRAINER_VIEW_H

#include <iostream>
#include <string>
#include <vector>
#include "../Models/Trainer.h"
using namespace std;

class TrainerView {
public:
    void showMenu() const {
        cout << "\nGym Trainer Records\n";
        cout << "1. Add trainer\n";
        cout << "2. Show trainers\n";
        cout << "3. Update trainer\n";
        cout << "4. Delete trainer\n";
        cout << "5. Exit\n";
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

    void showTrainers(const vector<Trainer>& trainers) const {
        if (trainers.empty()) {
            cout << "No trainers found.\n";
            return;
        }

        for (const Trainer& trainer : trainers) {
            cout << "ID: " << trainer.getId()
                 << " | Name: " << trainer.getName()
                 << " | Specialty: " << trainer.getSpecialty() << endl;
        }
    }

    void showMessage(string message) const {
        cout << message << endl;
    }
};

#endif
