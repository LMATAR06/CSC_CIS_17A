#ifndef HISTORY_H
#define HISTORY_H

#include <vector>
#include <stdexcept>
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

    T getItem(int index) const {
        if (index < 0 || index >= getSize())
            throw out_of_range("Invalid history index.");

        return items[index];
    }

    int getSize() const {
        return items.size();
    }

    bool isEmpty() const {
        return items.empty();
    }

    void clear() {
        items.clear();
    }
};

#endif