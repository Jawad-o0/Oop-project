#ifndef TRAINER_MODEL_H
#define TRAINER_MODEL_H

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Trainer.h"
#include "FindById.h"
using namespace std;

class TrainerModel {
private:
    vector<Trainer> trainers;

    int findIndex(int id) const {
        return findById(trainers, id);
    }

    void load() {
        ifstream file("Data/trainers.txt");
        int id;
        string name;
        string specialty;

        while (file >> id) {
            file.ignore(1000, '\n');
            if (!getline(file, name) || !getline(file, specialty)) {
                break;
            }
            trainers.push_back(Trainer(id, name, specialty));
        }
    }

    void save() const {
        ofstream file("Data/trainers.txt");
        if (!file) throw runtime_error("Could not save trainers.");
        for (const Trainer& trainer : trainers) {
            file << trainer.getId() << endl;
            file << trainer.getName() << endl;
            file << trainer.getSpecialty() << endl;
        }
        if (!file) throw runtime_error("Could not save trainers.");
    }

public:
    TrainerModel() {
        load();
    }

    bool addTrainer(int id, string name, string specialty) {
        if (findIndex(id) != -1) {
            return false;
        }
        trainers.push_back(Trainer(id, name, specialty));
        save();
        return true;
    }

    bool updateTrainer(int id, string name, string specialty) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        trainers[index].setName(name);
        trainers[index].setSpecialty(specialty);
        save();
        return true;
    }

    bool deleteTrainer(int id) {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        trainers.erase(trainers.begin() + index);
        save();
        return true;
    }

    const vector<Trainer>& getTrainers() const {
        return trainers;
    }
};

#endif
