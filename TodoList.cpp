#include <iostream>
#include <vector>
#include "task.h"

void displayMenu();
void addTask(std::vector<Task>& tasks);
void showAllTasks(const std::vector<Task>& tasks);
void markTaskCompleted(std::vector<Task>& tasks);
void removeTask(std::vector<Task>& tasks);

int main() {

    setlocale(LC_ALL, "RU");

    std::vector<Task> tasks;
    int choice = 0;

    std::cout << "=== ПРОСТОЙ МЕНЕДЖЕР ЗАДАЧ ===" << std::endl;

    do {
        displayMenu();
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1:
            addTask(tasks);
            break;
        case 2:
            showAllTasks(tasks);
            break;
        case 3:
            markTaskCompleted(tasks);
            break;
        case 4:
            removeTask(tasks);
            break;
        case 0:
            std::cout << "Выход из программы..." << std::endl;
            break;
        default:
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }

        std::cout << std::endl;

    } while (choice != 0);

    return 0;
}

void displayMenu() {
    std::cout << "\n=== МЕНЮ ===" << std::endl;
    std::cout << "1. Добавить задачу" << std::endl;
    std::cout << "2. Показать все задачи" << std::endl;
    std::cout << "3. Отметить задачу как выполненную" << std::endl;
    std::cout << "4. Удалить задачу" << std::endl;
    std::cout << "0. Выход" << std::endl;
}

void addTask(std::vector<Task>& tasks) {
    std::string desc;
    int priority;

    std::cout << "Введите описание задачи: ";
    std::getline(std::cin, desc);

    std::cout << "Введите приоритет (1-5, где 1 - наивысший): ";
    std::cin >> priority;
    std::cin.ignore();

    Task newTask(desc, priority);
    tasks.push_back(newTask);

    std::cout << "Задача добавлена!" << std::endl;
}

void showAllTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "Список задач пуст." << std::endl;
        return;
    }

    std::cout << "\n=== ВАШИ ЗАДАЧИ ===" << std::endl;
    for (size_t i = 0; i < tasks.size(); i++) {
        std::cout << i + 1 << ". ";
        tasks[i].display();
    }
}

void markTaskCompleted(std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "Список задач пуст." << std::endl;
        return;
    }

    showAllTasks(tasks);

    int taskNumber;
    std::cout << "Введите номер задачи для отметки: ";
    std::cin >> taskNumber;
    std::cin.ignore();

    if (taskNumber >= 1 && taskNumber <= static_cast<int>(tasks.size())) {
        tasks[taskNumber - 1].setCompleted(true);
        std::cout << "Задача отмечена как выполненная!" << std::endl;
    }
    else {
        std::cout << "Неверный номер задачи!" << std::endl;
    }
}

void removeTask(std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "Список задач пуст." << std::endl;
        return;
    }

    showAllTasks(tasks);

    int taskNumber;
    std::cout << "Введите номер задачи для удаления: ";
    std::cin >> taskNumber;
    std::cin.ignore();

    if (taskNumber >= 1 && taskNumber <= static_cast<int>(tasks.size())) {
        tasks.erase(tasks.begin() + (taskNumber - 1));
        std::cout << "Задача удалена!" << std::endl;
    }
    else {
        std::cout << "Неверный номер задачи!" << std::endl;
    }
}