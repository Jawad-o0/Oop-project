# Gym and Fitness Management System

**Group:** Jawad Ali (2522-4CS-015) and Absar Ahmed Khan (2522-4CS-002)

## Objective

This C++ program helps gym staff keep simple records of members, trainers, memberships, training sessions and payments. It uses a terminal menu and saves records in text files so they remain available when the program is opened again.

## What the program does

- Add, show, update and delete members and trainers. Members can also be found by ID or name and shown in name order.
- Record a member's membership start and end dates.
- Schedule a training session for an existing member and trainer.
- Record a member's payment amount and mark it Paid or Pending.
- Show all members and trainers together.
- Stop a member or trainer from being deleted while linked records still exist.

## How the code is arranged

- `Models/` contains the record classes and the functions that load, change and save data.
- `Views/` prints menus and results and reads input.
- `Controllers/` handles menu choices and connects the views to the models.
- `Data/` holds the text files created when records are saved. Run the program from the project folder so it can find this directory. Personal test records stay on the computer and are not part of the source code submission.
- `main.cpp` shows the main menu.

## Run the program

From the project folder, compile `main.cpp` with a C++17 compiler and run the program:

```sh
clang++ -std=c++17 main.cpp -o gym
./gym
```

## OOP concepts used

| Concept | Where it appears |
| --- | --- |
| Classes and objects | `Member`, `Trainer`, `Membership`, `Session`, `Payment` and their models |
| Encapsulation | Private fields and public getters/setters in the record classes |
| Inheritance | `Member` and `Trainer` inherit from `Person` |
| Abstraction | `Person` is abstract because `getRole()` is pure virtual |
| Polymorphism | `PeopleView` calls `getRole()` through `Person` pointers |
| Function overloading | `MemberModel::findMemberIndex()` accepts an ID or a name |
| Function overriding | `Member` and `Trainer` each provide their own `getRole()` |
| Constructors and destructors | `Person`, `Member` and `Trainer` have constructors and virtual destructors; a default `Membership` is used while loading data; copying members for sorting uses the copy constructor |
| Composition | Each `Session` contains a `TimeSlot` object |
| Association | A session is created using existing `Member` and `Trainer` objects |
| Exception handling | Invalid payment amounts and file save errors are thrown and caught |
| File handling | The models read and write files in `Data/` |
| STL | `vector` stores records; `sort()` orders members by name |
| Template | `findById()` searches different record types using one function template |
| MVC | The `Models`, `Views` and `Controllers` folders separate their responsibilities |

## Basic testing

We tested adding records, closing and reopening the program, and checking that the records were still there. We also tested an invalid payment amount, a missing member or trainer ID, a duplicate ID and deleting a member who still has linked records.

The `ui-preview.html` file shows a possible visual interface. It uses sample data and is separate from the terminal program.
