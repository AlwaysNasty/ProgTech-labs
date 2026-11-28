#include "Schedule.h"

#include <iostream>
#include <utility>

#include "LabException.h"

Schedule::Schedule() : head(nullptr), size(0) {
    std::cout << "[Schedule] конструктор без параметров\n";
}

Schedule::Schedule(const TRAIN& train) : head(new Node{train, nullptr}), size(1) {
    std::cout << "[Schedule] конструктор с параметрами\n";
}

Schedule::Schedule(const Schedule& other) : Schedule() {
    Node** tail = &head;
    for (const Node* node = other.head; node; node = node->next) {
        *tail = new Node{node->train, nullptr};
        tail = &(*tail)->next;
        ++size;
    }
    std::cout << "[Schedule] конструктор копирования: поездов " << size << '\n';
}

Schedule::~Schedule() {
    std::cout << "[Schedule] деструктор: поездов " << size << '\n';
    while (head) {
        Node* node = head;
        head = head->next;
        delete node;
    }
}

Schedule& Schedule::operator=(const Schedule& other) {
    if (this != &other) {
        Schedule copy(other);
        std::swap(head, copy.head);
        std::swap(size, copy.size);
    }
    return *this;
}

int Schedule::getSize() const { return size; }

void Schedule::checkIndex(int index) const {
    if (index < 0 || index >= size) throw LabException("Нет поезда на указанной позиции");
}

const TRAIN& Schedule::operator[](int index) const {
    checkIndex(index);
    const Node* node = head;
    for (int i = 0; i < index; ++i) node = node->next;
    return node->train;
}

Schedule::Node** Schedule::linkAt(int index) {
    Node** link = &head;
    for (int i = 0; i < index; ++i) link = &(*link)->next;
    return link;
}

void Schedule::insertSorted(Node* node, int index) {
    // При одинаковом времени учитываем выбранную пользователем позицию.
    Node** link = &head;
    for (int i = 0; *link; ++i) {
        const int order = (*link)->train.getDeparture().compare(node->train.getDeparture());
        if (order > 0 || (order == 0 && i >= index)) break;
        link = &(*link)->next;
    }
    node->next = *link;
    *link = node;
}

void Schedule::insert(int index, const TRAIN& train) {
    if (index < 0 || index > size) throw LabException("Нет такой позиции для вставки");
    insertSorted(new Node{train, nullptr}, index);
    ++size;
}

void Schedule::remove(int index) {
    checkIndex(index);
    Node** link = linkAt(index);
    Node* node = *link;
    *link = node->next;
    delete node;
    --size;
}

void Schedule::replace(int index, const TRAIN& train) {
    checkIndex(index);
    Node* replacement = new Node{train, nullptr};
    Node** link = linkAt(index);
    Node* old = *link;
    *link = old->next;
    delete old;
    insertSorted(replacement, index);
}

void Schedule::printDestination(std::ostream& out, const std::string& destination) const {
    bool found = false;
    for (const Node* node = head; node; node = node->next) {
        if (node->train.getDestination() == destination) {
            out << node->train << '\n';
            found = true;
        }
    }
    if (!found) out << "Поездов в пункт «" << destination << "» нет\n";
}

void Schedule::print(std::ostream& out) const {
    if (!head) out << "Расписание пусто\n";
    int position = 1;
    for (const Node* node = head; node; node = node->next) {
        out << position++ << ". " << node->train << '\n';
    }
}

std::ostream& operator<<(std::ostream& out, const Schedule& schedule) {
    schedule.print(out);
    return out;
}
