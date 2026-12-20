#ifndef TRAINER_H
#define TRAINER_H

#include <string>
using namespace std;

class Trainer {
private:
    int id;
    string name;
    string specialty;

public:
    Trainer(int trainerId, string trainerName, string trainerSpecialty) {
        id = trainerId;
        name = trainerName;
        specialty = trainerSpecialty;
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getSpecialty() const {
        return specialty;
    }

    void setName(string newName) {
        name = newName;
    }

    void setSpecialty(string newSpecialty) {
        specialty = newSpecialty;
    }
};

#endif
