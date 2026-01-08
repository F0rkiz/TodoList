#include <iostream>
#include <vector>
#include "task.h"
#include "menu.h"

int main() {

    setlocale(LC_ALL, "RU");

    std::vector<Task> tasks;

    std::cout << "Загружаем задачи из файла..." << std::endl;
    loadTasksFromFile(tasks, "tasks.txt");


    int choice = 0;

    std::cout << "=== ПРОСТОЙ МЕНЕДЖЕР ЗАДАЧ ===" << std::endl;

    do {
        displayMenu();
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: addTask(tasks); break;
        case 2: showAllTasks(tasks); break;
        case 3: markTaskCompleted(tasks);break;
        case 4: removeTask(tasks);break;
        case 5: saveTasksToFile(tasks, "tasks.txt"); break;
        case 6: showCompletedTasks(tasks); break;
        case 7: showPendingTasks(tasks); break;
        case 0: autoSaveOnExit(tasks);  std::cout << "Выход из программы..." << std::endl;break;
        default:std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }

        std::cout << std::endl;

    } while (choice != 0);

    return 0;
}
