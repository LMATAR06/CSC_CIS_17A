#ifndef HISTORY_H
#define HISTORY_H

#include <vector>
using namespace std;

template <class T>
class History {
private:
    vector<T> items;

public:
    void add(const T &item) {
        items.push_back(item);
    }

    bool contains(const T &item) const {
        for (int i = 0; i < items.size(); i++) {
            if (items[i] == item)
                return true;
        }

        return false;
    }

    int getSize() const {
        return items.size();
    }

    void clear() {
        items.clear();
    }
};

#endif