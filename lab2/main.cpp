#include <exception>
#include <iostream>
#include <sstream>
#include <string>

#include "LabException.h"
#include "Quotes.h"
#include "Schedule.h"

namespace {

std::string readText(const std::string& prompt) {
    std::cout << prompt << ": ";
    std::string line;
    if (!std::getline(std::cin, line)) throw LabException("Ввод завершён");
    return line;
}

int readInt(const std::string& prompt) {
    std::istringstream input(readText(prompt));
    int value;
    char extra;
    if (!(input >> value) || input >> extra) throw LabException("Ожидалось целое число");
    return value;
}

int readIndex(int count) {
    if (count == 0) throw LabException("Расписание пусто");
    const int position = readInt("Позиция (1–" + std::to_string(count) + ")");
    if (position < 1 || position > count) throw LabException("Позиция вне указанного диапазона");
    return position - 1;
}

void addTrain(Schedule& schedule) {
    const int index = readIndex(schedule.getSize() + 1);
    std::cout << "Введите по одному значению на строку:\n"
              << "  1. Пункт назначения\n  2. Номер поезда\n  3. Время отправления (ЧЧ:ММ)\n";
    TRAIN train;
    if (!(std::cin >> train)) throw LabException("Не удалось прочитать данные поезда");
    schedule.insert(index, train);
    std::cout << "Поезд добавлен. Расписание по времени отправления:\n" << schedule;
}

void editTrain(Schedule& schedule, int index) {
    TRAIN train(schedule[index]);
    std::cout << "Пустая строка оставляет прежнее значение\n";
    std::string value = readText("Пункт назначения [" + train.getDestination() + "]");
    if (!value.empty()) train.setDestination(value);
    value = readText("Номер поезда [" + train.getNumber() + "]");
    if (!value.empty()) train.setNumber(value);
    value = readText("Время отправления [" + train.getDeparture() + "]");
    if (!value.empty()) train.setDeparture(value);
    schedule.replace(index, train);
    std::cout << "Расписание обновлено:\n" << schedule;
}

void printMenu() {
    std::cout << "\n=== Лабораторная работа 2. Вариант 8 ===\n"
              << "1. Добавить поезд\n"
              << "2. Удалить поезд\n"
              << "3. Показать расписание\n"
              << "4. Найти поезда по пункту назначения\n"
              << "5. Изменить поезд\n"
              << "6. Вывести цитаты из файла\n"
              << "0. Выход\n";
}

}

int main() {
    Schedule schedule;
    bool running = true;
    while (running) {
        printMenu();
        try {
            switch (readInt("Выберите пункт")) {
                case 1:
                    addTrain(schedule);
                    break;
                case 2:
                    schedule.remove(readIndex(schedule.getSize()));
                    std::cout << "Поезд удалён\n";
                    break;
                case 3:
                    std::cout << schedule;
                    break;
                case 4:
                    schedule.printDestination(std::cout, readText("Пункт назначения"));
                    break;
                case 5:
                    editTrain(schedule, readIndex(schedule.getSize()));
                    break;
                case 6:
                    printQuotes(std::cout, readText("Путь к текстовому файлу"));
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    throw LabException("В меню нет такого пункта");
            }
        } catch (const std::exception& error) {
            if (!std::cin) break;
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
    return 0;
}
