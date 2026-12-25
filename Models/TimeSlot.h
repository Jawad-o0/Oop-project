#ifndef TIME_SLOT_H
#define TIME_SLOT_H

#include <string>
using namespace std;

class TimeSlot {
    string day;
    string time;

public:
    TimeSlot() : day(""), time("") {}
    TimeSlot(string sessionDay, string sessionTime) : day(sessionDay), time(sessionTime) {}

    string getDay() const { return day; }
    string getTime() const { return time; }
    void set(string newDay, string newTime) {
        day = newDay;
        time = newTime;
    }
};

#endif
