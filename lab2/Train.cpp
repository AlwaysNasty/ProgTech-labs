#include "Train.h"

#include <iostream>

#include "LabException.h"

namespace {

bool isDigit(char value) {
    return value >= '0' && value <= '9';
}

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

}

TRAIN::TRAIN() : departure("00:00") {
    std::cout << "[TRAIN] конструктор без параметров\n";
}

TRAIN::TRAIN(const std::string& destination, const std::string& number,
             const std::string& departure) {
    setDestination(destination);
    setNumber(number);
    setDeparture(departure);
    std::cout << "[TRAIN] конструктор с параметрами: " << this->number << '\n';
}

TRAIN::TRAIN(const TRAIN& other)
    : destination(other.destination), number(other.number), departure(other.departure) {
    std::cout << "[TRAIN] конструктор копирования: " << number << '\n';
}

TRAIN::~TRAIN() {
    std::cout << "[TRAIN] деструктор: " << number << '\n';
}

const std::string& TRAIN::getDestination() const { return destination; }
const std::string& TRAIN::getNumber() const { return number; }
const std::string& TRAIN::getDeparture() const { return departure; }

void TRAIN::setDestination(const std::string& value) {
    const std::string name = trim(value);
    if (name.empty()) throw LabException("Введите название пункта назначения");
    destination = name;
}

void TRAIN::setNumber(const std::string& value) {
    const std::string code = trim(value);
    if (code.empty()) throw LabException("Введите номер поезда");
    number = code;
}

void TRAIN::setDeparture(const std::string& value) {
    const std::string time = trim(value);
    if (time.size() != 5 || time[2] != ':' || !isDigit(time[0]) || !isDigit(time[1])
        || !isDigit(time[3]) || !isDigit(time[4]) || time.substr(0, 2) > "23" || time[3] > '5') {
        throw LabException("Введите время от 00:00 до 23:59 в формате ЧЧ:ММ");
    }
    departure = time;
}

std::istream& operator>>(std::istream& in, TRAIN& train) {
    std::string destination, number, departure;
    if (std::getline(in, destination) && std::getline(in, number) && std::getline(in, departure)) {
        train = TRAIN(destination, number, departure);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const TRAIN& train) {
    return out << "Поезд №" << train.getNumber() << ", пункт назначения: " << train.getDestination()
               << ", отправление: " << train.getDeparture();
}
