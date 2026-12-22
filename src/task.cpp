#include <iostream>
#include <string>
#include <vector>
#include "../include/task.h"
#include "../include/utils.h"

using namespace std;

Task::Task() : id(0) {}
Task::Task(int id, string status, string description, string createdAt, string updatedAt) : id(id), description(description), status(status), createdAt(createdAt), updatedAt(updatedAt) {}
string Task::getDescription() const {
    return description;
}
string Task::getStatus() const {
    return status;
}
string Task::getCreatedAt() const {
    return createdAt;
}
string Task::getUpdatedAt() const {
    return updatedAt;
}
int Task::getId() const {
    return id;
}
void Task::setId(int id) {
    this->id = id;
}
void Task::setDescription(string description) {
    this->description = description;
}
void Task::setStatus(Status status) { 
    this->status = convertStatus(status);
}
void Task::setStatus(const string& status) {
    this->status = status;
}
void Task::setCreatedAt(string createdAt) {
    this->createdAt = createdAt;
}
void Task::setUpdatedAt(string updatedAt) { 
    this->updatedAt = updatedAt;
}
