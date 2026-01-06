#include "menu.h"
#include "task.h"

#include <iostream>
#include <string>
#include <fstream>

void displayMenu() {
    std::cout << "\n=== МЕНЮ ===" << std::endl;
    std::cout << "1. Добавить задачу" << std::endl;
    std::cout << "2. Показать все задачи" << std::endl;
    std::cout << "3. Отметить задачу как выполненную" << std::endl;
    std::cout << "4. Удалить задачу" << std::endl;
    std::cout << "5. Сохранить задачи в файл" << std::endl;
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

void saveTasksToFile(const std::vector<Task>& tasks, const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cout << "Ошибка: не могу открыть файл для записи!" << std::endl;
        return;
    }

    for (const Task& task : tasks) {
        file << task.getDescription() << "|"
            << task.getPriority() << "|"
            << (task.isCompleted() ? "1" : "0") << std::endl;
    }

    file.close();
    std::cout << "Задачи сохранены в файл: " << filename << std::endl;
}


void loadTasksFromFile(std::vector<Task>& tasks, const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Файл не найден. Начинаем с пустого списка." << std::endl;
        return;
    }

    tasks.clear();

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);

        if (pos1 != std::string::npos && pos2 != std::string::npos) {
            std::string desc = line.substr(0, pos1);
            int priority = std::stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
            bool completed = (line.substr(pos2 + 1) == "1");

            Task task(desc, priority);
            task.setCompleted(completed);
            tasks.push_back(task);
        }
    }

    file.close();
    std::cout << "Загружено задач: " << tasks.size() << std::endl;
}


void autoSaveOnExit(const std::vector<Task>& tasks) {
    char choice;
    std::cout << "Сохранить задачи перед выходом? (y/n): ";
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        saveTasksToFile(tasks, "tasks.txt");
    }
}