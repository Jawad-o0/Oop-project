#ifndef PEOPLE_CONTROLLER_H
#define PEOPLE_CONTROLLER_H

#include <vector>
#include "../Models/MemberModel.h"
#include "../Models/TrainerModel.h"
#include "../Views/PeopleView.h"

class PeopleController {
    MemberModel members;
    TrainerModel trainers;
    PeopleView view;

public:
    void showAll() {
        vector<const Person*> people;
        for (const Member& member : members.getMembers()) people.push_back(&member);
        for (const Trainer& trainer : trainers.getTrainers()) people.push_back(&trainer);
        view.show(people);
    }
};

#endif
