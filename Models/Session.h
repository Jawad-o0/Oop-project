#ifndef SESSION_H
#define SESSION_H

#include <string>
#include "Member.h"
#include "Trainer.h"
#include "TimeSlot.h"
using namespace std;

class Session {
    int id;
    int memberId;
    int trainerId;
    TimeSlot slot;

public:
    Session(int sessionId, int member, int trainer, string sessionDay, string sessionTime)
        : id(sessionId), memberId(member), trainerId(trainer), slot(sessionDay, sessionTime) {}

    Session(int sessionId, const Member& member, const Trainer& trainer, string sessionDay, string sessionTime)
        : id(sessionId), memberId(member.getId()), trainerId(trainer.getId()), slot(sessionDay, sessionTime) {}

    int getId() const { return id; }
    int getMemberId() const { return memberId; }
    int getTrainerId() const { return trainerId; }
    string getDay() const { return slot.getDay(); }
    string getTime() const { return slot.getTime(); }
    void setTime(string newDay, string newTime) {
        slot.set(newDay, newTime);
    }
};

#endif
