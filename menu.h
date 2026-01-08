#ifndef MENU_H
#define MENU_H

#include <vector>
#include "task.h"

void displayMenu();
void addTask(std::vector<Task>& tasks);
void showAllTasks(const std::vector<Task>& tasks);
void markTaskCompleted(std::vector<Task>& tasks);
void removeTask(std::vector<Task>& tasks);
void saveTasksToFile(const std::vector<Task>& tasks, const std::string& filename);
void loadTasksFromFile(std::vector<Task>& tasks, const std::string& filename);
void autoSaveOnExit(const std::vector<Task>& tasks);

void showCompletedTasks(const std::vector<Task>& tasks);
void showPendingTasks(const std::vector<Task>& tasks);

#endif