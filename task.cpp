#include "task.h"
#include <iostream>

Task::Task() : description(""), completed(false), priority(3) {}

Task::Task(const std::string& desc) : description(desc), completed(false), priority(3) {}

Task::Task(const std::string& desc, int prio) : description(desc), completed(false), priority(prio) {
    if (prio < 1) priority = 1;
    if (prio > 5) priority = 5;
}

std::string Task::getDescription() const {
    return description;
}

bool Task::isCompleted() const {
    return completed;
}

int Task::getPriority() const {
    return priority;
}

void Task::setDescription(const std::string& desc) {
    description = desc;
}

void Task::setCompleted(bool status) {
    completed = status;
}

void Task::setPriority(int prio) {
    if (prio >= 1 && prio <= 5) {
        priority = prio;
    }
}

void Task::display() const {
    setlocale(LC_ALL, "RU");

    std::cout << "Приоритет: " << priority << " | ";
    std::cout << description;

    if (completed) {
        std::cout << " (ВЫПОЛНЕНО)";
    }
    std::cout << std::endl;
}