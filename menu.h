#ifndef MENU_H
#define MENU_H

#include <vector>
#include "task.h"

void displayMenu();
void addTask(std::vector<Task>& tasks);
void showAllTasks(const std::vector<Task>& tasks);
void markTaskCompleted(std::vector<Task>& tasks);
void removeTask(std::vector<Task>& tasks);

#endif