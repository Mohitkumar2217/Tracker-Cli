#ifndef CLI_H
#define CLI_H

#include <string>
#include <vector>
#include "task.h"

using namespace std;

class CLI
{
public: 
    void addTask(const string &description);
    void updateTask(int id, const string &description);
    void deleteTask(int id);
    void listTasks();
    void markInProgress(int id);
    void markDone(int id);
    void listTaskByStatus(const string &status);

private:
    string jsonfile;
    vector<Task> tasks;
};

#endif