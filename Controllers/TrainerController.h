#ifndef TRAINER_CONTROLLER_H
#define TRAINER_CONTROLLER_H

#include "../Models/TrainerModel.h"
#include "../Models/SessionModel.h"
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
            if (cin.eof()) break;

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
            } else if (choice == 3) {
                int id = view.readNumber("ID to update: ");
                string name = view.readText("New name: ");
                string specialty = view.readText("New specialty: ");
                if (id <= 0 || name.empty() || specialty.empty()) {
                    view.showMessage("Enter a valid ID, name and specialty.");
                } else if (model.updateTrainer(id, name, specialty)) {
                    view.showMessage("Trainer updated.");
                } else {
                    view.showMessage("Trainer not found.");
                }
            } else if (choice == 4) {
                int id = view.readNumber("ID to delete: ");
                SessionModel sessions;
                if (sessions.hasTrainer(id)) {
                    view.showMessage("Delete this trainer's sessions first.");
                } else if (model.deleteTrainer(id)) {
                    view.showMessage("Trainer deleted.");
                } else {
                    view.showMessage("Trainer not found.");
                }
            } else if (choice != 5) {
                view.showMessage("Choose a number from 1 to 5.");
            }
        } while (choice != 5);
    }
};

#endif
