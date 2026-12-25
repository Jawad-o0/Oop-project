#ifndef PEOPLE_VIEW_H
#define PEOPLE_VIEW_H

#include <iostream>
#include <vector>
#include "../Models/Person.h"
using namespace std;

class PeopleView {
public:
    void show(const vector<const Person*>& people) const {
        if (people.empty()) cout << "No people found.\n";
        for (const Person* person : people) {
            cout << person->getRole() << " | ID: " << person->getId()
                 << " | Name: " << person->getName() << endl;
        }
    }
};

#endif
