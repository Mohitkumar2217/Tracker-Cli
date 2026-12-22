#ifndef TASK_H
#define TASK_H

#include <string>
#include "status.h"

using namespace std;

class Task
{
public:
    Task();
    Task(int id, string status, string description, string createdAt, string updatedAt);
    string getDescription() const;
    string getStatus() const;
    string getCreatedAt() const;
    string getUpdatedAt() const;
    int getId() const;
    void setId(int id);
    void setDescription(string description);
    void setStatus(Status status);
    void setStatus(const string& status);
    void setCreatedAt(string createdAt);
    void setUpdatedAt(string updatedAt);

private:
    int id;
    string description;
    string status;
    string createdAt;
    string updatedAt;
};

#endif