#ifndef TRAINER_H
#define TRAINER_H

#include "Person.h"
using namespace std;

class Trainer : public Person {
private:
    string specialty;

public:
    Trainer() : Person(), specialty("") {}
    Trainer(int trainerId, string trainerName, string trainerSpecialty)
        : Person(trainerId, trainerName), specialty(trainerSpecialty) {}
    Trainer(const Trainer& other) : Person(other), specialty(other.specialty) {}
    ~Trainer() override {}

    string getSpecialty() const {
        return specialty;
    }

    void setSpecialty(string newSpecialty) {
        specialty = newSpecialty;
    }

    string getRole() const override {
        return "Trainer";
    }
};

#endif
