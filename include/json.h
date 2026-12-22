#ifndef JSON_H
#define JSON_H

#include <iostream>
#include "task.h"
#include <string>
#include <vector>

using namespace std;

void writeTaskToJson(const Task& task, const char* filename);
vector<Task> parseJsonFile(const string& filename);

#endif