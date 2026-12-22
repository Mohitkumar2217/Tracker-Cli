#ifndef UTILS_H
#define UTILS_H

#include <string>  
#include <vector>
#include "task.h"
#include "json.h"
#include "status.h"

using namespace std;

string getCurrentTime();
int getLastId(const string& filename);
string convertStatus(const Status& status);

#endif