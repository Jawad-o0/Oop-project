#ifndef FIND_BY_ID_H
#define FIND_BY_ID_H

#include <vector>
using namespace std;

template <class T>
int findById(const vector<T>& records, int id) {
    for (int i = 0; i < (int)records.size(); i++) {
        if (records[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

#endif
