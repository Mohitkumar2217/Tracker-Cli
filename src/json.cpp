#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "../include/json.h"
#include "../include/task.h"

using namespace std;

//write the task object in the json file
void writeTaskToJson(const Task& task, const char* filename) {
    ifstream file(filename);
    string jsonContent((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    
    size_t openBracket = jsonContent.find('[');
    size_t endPos = jsonContent.find_last_of(']');
    
    string newTaskJson = 
    "\n    {\n"
    "         \"id\": " + to_string(task.getId()) + ",\n"
    "         \"description\": \"" + task.getDescription() + "\",\n"
    "         \"status\": \"" + task.getStatus() + "\",\n"
    "         \"createdAt\": \"" + task.getCreatedAt() + "\",\n"
    "         \"updatedAt\": \"" + task.getUpdatedAt() + "\"\n"
    "    }\n";
    
    if(openBracket != string::npos && endPos != string::npos && endPos > openBracket) {
        size_t lastObjEnd = jsonContent.rfind('}', endPos);
        if(lastObjEnd != string::npos && lastObjEnd > openBracket) {
            jsonContent.insert(endPos, "," + newTaskJson);
        } else {
            jsonContent.insert(endPos, newTaskJson);
        }
    } else {
        jsonContent = "[" + newTaskJson + "]";
    }
    
    ofstream fileout(filename, ios::trunc);
    fileout << jsonContent;
    fileout.close();
} 


// Parses a json file and returns a vector of task objects
vector<Task> parseJsonFile(const string& filename) {
    vector<Task> tasks;
    
    ifstream file(filename);
    if(!file.is_open()) {
        return tasks;
    }
    string jsonContent((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    
    size_t openBracket = jsonContent.find('[');
    size_t endPos = jsonContent.find_last_of(']');

    if(openBracket != string::npos && endPos != string::npos && endPos > openBracket) {
        string tasksJson = jsonContent.substr(openBracket + 1, endPos - openBracket - 1);

        size_t taskStartPos = 0;
        size_t taskEndPos = tasksJson.find('}');

        while(taskEndPos != string::npos) {
            string taskObj = tasksJson.substr(taskStartPos, taskEndPos - taskStartPos + 1);

            Task task;
            size_t idKey = taskObj.find("\"id\": ");
            size_t descKey = taskObj.find("\"description\": \"");
            size_t statusKey = taskObj.find("\"status\": \"");
            size_t createdKey = taskObj.find("\"createdAt\": \"");
            size_t updatedKey = taskObj.find("\"updatedAt\": \"");

            if(idKey != string::npos && descKey != string::npos && statusKey != string::npos &&
               createdKey != string::npos && updatedKey != string::npos) {
                size_t idStartPos = idKey + 6;
                size_t idEndPos = taskObj.find(",", idStartPos);
                task.setId(stoi(taskObj.substr(idStartPos, idEndPos - idStartPos)));

                size_t descStartPos = descKey + 16;
                size_t descEndPos = taskObj.find('\"', descStartPos);
                task.setDescription(taskObj.substr(descStartPos, descEndPos - descStartPos));

                size_t statusStartPos = statusKey + 11;
                size_t statusEndPos = taskObj.find('\"', statusStartPos);
                task.setStatus(taskObj.substr(statusStartPos, statusEndPos - statusStartPos));

                size_t createdAtStartPos = createdKey + 14;
                size_t createdAtEndPos = taskObj.find('\"', createdAtStartPos);
                task.setCreatedAt(taskObj.substr(createdAtStartPos, createdAtEndPos - createdAtStartPos));

                size_t updatedAtStartPos = updatedKey + 14;
                size_t updatedAtEndPos = taskObj.find('\"', updatedAtStartPos);
                task.setUpdatedAt(taskObj.substr(updatedAtStartPos, updatedAtEndPos - updatedAtStartPos));

                tasks.push_back(task);
            }

            taskStartPos = taskEndPos + 1;
            taskEndPos = tasksJson.find('}', taskStartPos);
        }
    }
    return tasks;
}
