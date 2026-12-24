#ifndef SESSION_MODEL_H
#define SESSION_MODEL_H

#include <fstream>
#include <stdexcept>
#include <vector>
#include "FindById.h"
#include "Session.h"
using namespace std;

class SessionModel {
    vector<Session> sessions;

    void load() {
        ifstream file("Data/sessions.txt");
        int id, memberId, trainerId;
        string day, time;
        while (file >> id >> memberId >> trainerId) {
            file.ignore(1000, '\n');
            if (!getline(file, day) || !getline(file, time)) break;
            sessions.push_back(Session(id, memberId, trainerId, day, time));
        }
    }

    void save() const {
        ofstream file("Data/sessions.txt");
        if (!file) throw runtime_error("Could not save sessions.");
        for (const Session& s : sessions) {
            file << s.getId() << ' ' << s.getMemberId() << ' ' << s.getTrainerId() << endl;
            file << s.getDay() << endl;
            file << s.getTime() << endl;
        }
        if (!file) throw runtime_error("Could not save sessions.");
    }

public:
    SessionModel() { load(); }

    bool hasMember(int id) const {
        for (const Session& s : sessions) if (s.getMemberId() == id) return true;
        return false;
    }

    bool hasTrainer(int id) const {
        for (const Session& s : sessions) if (s.getTrainerId() == id) return true;
        return false;
    }

    bool add(int id, const Member& member, const Trainer& trainer, string day, string time) {
        if (findById(sessions, id) != -1) return false;
        sessions.push_back(Session(id, member, trainer, day, time));
        save();
        return true;
    }

    bool update(int id, string day, string time) {
        int index = findById(sessions, id);
        if (index == -1) return false;
        sessions[index].setTime(day, time);
        save();
        return true;
    }

    bool remove(int id) {
        int index = findById(sessions, id);
        if (index == -1) return false;
        sessions.erase(sessions.begin() + index);
        save();
        return true;
    }

    const vector<Session>& getAll() const { return sessions; }
};

#endif
