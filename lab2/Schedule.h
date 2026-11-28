#ifndef SCHEDULE_H
#define SCHEDULE_H

#include "Train.h"

// Расписание хранит поезда в односвязном списке по времени отправления.
class Schedule {
public:
    Schedule();
    explicit Schedule(const TRAIN& train);
    Schedule(const Schedule& other);
    ~Schedule();

    Schedule& operator=(const Schedule& other);
    const TRAIN& operator[](int index) const;
    int getSize() const;

    void insert(int index, const TRAIN& train);
    void remove(int index);
    void replace(int index, const TRAIN& train);
    void printDestination(std::ostream& out, const std::string& destination) const;
    void print(std::ostream& out) const;

private:
    struct Node {
        TRAIN train;
        Node* next;
    };

    Node* head;
    int size;

    Node** linkAt(int index);
    void checkIndex(int index) const;
    void insertSorted(Node* node, int index);
};

std::ostream& operator<<(std::ostream& out, const Schedule& schedule);

#endif
