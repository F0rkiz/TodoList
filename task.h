#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    std::string description;
    bool completed;
    int priority;

public:

    Task();
    Task(const std::string& desc);
    Task(const std::string& desc, int prio);

    std::string getDescription() const;
    bool isCompleted() const;
    int getPriority() const;

    void setDescription(const std::string& desc);
    void setCompleted(bool status);
    void setPriority(int prio);

    void display() const;
};

#endif