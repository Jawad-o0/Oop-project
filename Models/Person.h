#ifndef PERSON_H
#define PERSON_H

#include <string>
using namespace std;

class Person {
private:
    int id;
    string name;

public:
    Person() : id(0), name("") {}
    Person(int personId, string personName) : id(personId), name(personName) {}
    Person(const Person& other) : id(other.id), name(other.name) {}
    virtual ~Person() {}

    int getId() const { return id; }
    string getName() const { return name; }
    void setName(string newName) { name = newName; }

    virtual string getRole() const = 0;
};

#endif
