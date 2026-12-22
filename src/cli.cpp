#include <iostream>
#include <fstream>
#include <cstdio>
#include <vector>
#include <string>
#include "../include/cli.h"
#include "../include/task.h"
#include "../include/utils.h"
#include "../include/status.h"

void CLI::addTask(const string &description) {
    Task newTask;
    newTask.setId(getLastId("tasks.json") + 1);
    newTask.setDescription(description);
    newTask.setStatus(Status::TODO);
    newTask.setCreatedAt(getCurrentTime());
    newTask.setUpdatedAt(getCurrentTime());

    writeTaskToJson(newTask, "tasks.json");
}

void CLI::listTasks() {
    cout << "List of Task: " << endl;
    vector<Task> tasks = parseJsonFile("tasks.json");

    for(const auto& task : tasks) {
        if(!task.getDescription().empty()) {
            cout << task.getId() << ". " << task.getDescription() << endl;
            cout << "Task status: " << task.getStatus() << endl;
            cout << "Task createdAt: " << task.getCreatedAt() << endl;
            cout << "Task updatedAt: " << task.getUpdatedAt() << endl;
            cout << endl;
        } else {
            cout << "Task has no description" << endl;
        }
    }
}

void CLI::deleteTask(int id) {
    vector<Task> updatedTasks;
    vector<Task> tasks = parseJsonFile("tasks.json");
    
    int newId = 1;
    for(auto& task : tasks) {
        if(task.getId() != id) {
            task.setId(newId++);
            updatedTasks.push_back(task);
        }
    }
    
    if (updatedTasks.empty()) {
        ofstream fileout("tasks.json.tmp", ios::trunc);
        fileout << "[]";
        fileout.close();
    } else {
        for (const auto& task : updatedTasks) {
            writeTaskToJson(task, "tasks.json.tmp");
        }
    }
    
    remove("tasks.json");
    rename("tasks.json.tmp", "tasks.json");
}

void CLI::updateTask(int id, const string &description) {
    vector<Task> updatedTasks;
    vector<Task> tasks = parseJsonFile("tasks.json");
    
    for(auto& task : tasks) {
        if(task.getId() == id) {
            task.setDescription(description);
            task.setUpdatedAt(getCurrentTime()); 
        }  
        updatedTasks.push_back(task);
    }
    
    if (updatedTasks.empty()) {
        ofstream fileout("tasks.json.tmp", ios::trunc);
        fileout << "[]";
        fileout.close();
    } else {
        for (const auto& task : updatedTasks) {
            writeTaskToJson(task, "tasks.json.tmp");
        }
    }
    
    remove("tasks.json");
    rename("tasks.json.tmp", "tasks.json");
}

void CLI::markInProgress(int id) {
    vector<Task> updatedTasks;
    vector<Task> tasks = parseJsonFile("tasks.json");
    
    for(auto& task : tasks) {
        if(task.getId() == id) {
            task.setStatus(Status::INPROGRESS);
            task.setUpdatedAt(getCurrentTime()); 
        }  
        updatedTasks.push_back(task);
    }
    
    if (updatedTasks.empty()) {
        ofstream fileout("tasks.json.tmp", ios::trunc);
        fileout << "[]";
        fileout.close();
    } else {
        for (const auto& task : updatedTasks) {
            writeTaskToJson(task, "tasks.json.tmp");
        }
    }
    
    remove("tasks.json");
    rename("tasks.json.tmp", "tasks.json");
    
}
void CLI::markDone(int id) {
    vector<Task> updatedTasks;
    vector<Task> tasks = parseJsonFile("tasks.json");
    
    for(auto& task : tasks) {
        if(task.getId() == id) {
            task.setStatus(Status::DONE);
            task.setUpdatedAt(getCurrentTime()); 
        }  
        updatedTasks.push_back(task);
    }
    
    if (updatedTasks.empty()) {
        ofstream fileout("tasks.json.tmp", ios::trunc);
        fileout << "[]";
        fileout.close();
    } else {
        for (const auto& task : updatedTasks) {
            writeTaskToJson(task, "tasks.json.tmp");
        }
    }
    
    remove("tasks.json");
    rename("tasks.json.tmp", "tasks.json");
}
void CLI::listTaskByStatus(const string &status) {
    cout << "List Of Tasks " << status << ":" << endl;
    vector<Task> tasks = parseJsonFile("tasks.json");
    for (const auto& task : tasks) {
        if (task.getStatus() == status) {
            cout << task.getId() <<  ". " << task.getDescription() << endl;
            cout << "Task status: " << task.getStatus() << endl;
            cout << "Task createdAt: " << task.getCreatedAt() << endl;
            cout << "Task updatedAt: " << task.getUpdatedAt() << endl;
            cout << endl;
        }
    }
}
