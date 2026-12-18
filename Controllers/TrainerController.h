#ifndef TRAINER_CONTROLLER_H
#define TRAINER_CONTROLLER_H

#include "../Models/TrainerModel.h"
#include "../Views/TrainerView.h"

class TrainerController {
private:
    TrainerModel model;
    TrainerView view;

public:
    void run() {
        int choice;
        do {
            view.showMenu();
            choice = view.readNumber("Choose an option: ");

            if (choice == 1) {
                int id = view.readNumber("Trainer ID: ");
                if (id <= 0) {
                    view.showMessage("Enter a valid ID.");
                    continue;
                }
                string name = view.readText("Name: ");
                string specialty = view.readText("Specialty: ");
                if (name.empty() || specialty.empty()) {
                    view.showMessage("Name and specialty cannot be empty.");
                } else if (model.addTrainer(id, name, specialty)) {
                    view.showMessage("Trainer added.");
                } else {
                    view.showMessage("That ID already exists.");
                }
            } else if (choice == 2) {
                view.showTrainers(model.getTrainers());
            } else if (choice != 3) {
                view.showMessage("Choose a number from 1 to 3.");
            }
        } while (choice != 3);
    }
};

#endif
