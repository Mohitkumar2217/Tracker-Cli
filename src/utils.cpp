#include <iostream>
#include <vector>
#include <string>  
#include <ctime>
#include <chrono> 
#include <iomanip>
#include <sstream>
#include "../include/task.h"
#include "../include/json.h"
#include "../include/status.h"
#include "../include/utils.h"

using namespace std;

// Returns the current time as string in the ormat "YYYY-MM-DD HH:MM:SS".
string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t nowTimeT = chrono::system_clock::to_time_t(now);
    tm tm = *localtime(&nowTimeT);

    ostringstream oss;
    oss << put_time(&tm, "%Y-%m-%d %H:%M:%S");
    string currTime = oss.str();
    return currTime;
}

// Returns the lats id from the JSON file
int getLastId(const string& filename) {
    int maxId = 0;
    vector<Task> tasks = parseJsonFile(filename);
    for(const auto& task : tasks) {
        if(task.getId() > maxId) {
            maxId = task.getId();
        }
    }
    return maxId;
}

// Convert the Status
string convertStatus(const Status& status) {
    string s = "";
    if(status == Status::DONE) {
        s = "Done";
    } else if(status == Status::INPROGRESS) {
        s = "InProgress";
    } else if(status == Status::TODO) {
        s = "ToDo";
    } else {
        s = "Invalid";
    }

    return s;
}
