#include <iostream>
#include <vector>
#include <string>
#include "../include/cli.h"
#include "../include/json.h"
#include "../include/task.h"
#include "../include/status.h"

using namespace std;
struct CommandLineArgs
{
    string command;
    vector<string> args;
};

CommandLineArgs parseCommandLineInput(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    CommandLineArgs args = parseCommandLineInput(argc, argv);

    if (args.command.empty())
    {
        cout << "Error: No command specified." << endl;
    }
    else
    {
        CLI TaskManager;
        if (args.command == "add")
        {
            if (args.args.empty())
            {
                cout << "Error: Missing task description." << endl;
                return 1;
            }
            TaskManager.addTask(args.args[0]);
        }
        else if (args.command == "list" && args.args.empty())
        {
            TaskManager.listTasks();
        }
        else if (args.command == "delete")
        {
            if (args.args.empty())
            {
                cout << "Error: Missing task id." << endl;
                return 1;
            }
            TaskManager.deleteTask(stoi(args.args[0]));
        }
        else if (args.command == "update")
        {
            if (args.args.size() < 2)
            {
                cout << "Error: Missing task id or description." << endl;
                return 1;
            }
            TaskManager.updateTask(stoi(args.args[0]), args.args[1]);
        }
        else if (args.command == "mark-in-progress")
        {
            if (args.args.empty())
            {
                cout << "Error: Missing task id." << endl;
                return 1;
            }
            TaskManager.markInProgress(stoi(args.args[0]));
        }
        else if (args.command == "mark-done")
        {
            if (args.args.empty())
            {
                cout << "Error: Missing task id." << endl;
                return 1;
            }
            TaskManager.markDone(stoi(args.args[0]));
        }
        else if (args.command == "list" && !args.args.empty())
        {
            TaskManager.listTaskByStatus(args.args[0]);
        }
        else
        {
            cout << "Error: Not find this command. You need to choose one of existing commands." << endl;
            return 1;
        }
    }

    return 0;
}

CommandLineArgs parseCommandLineInput(int argc, char *argv[])
{
    CommandLineArgs args;
    if (argc > 1)
    {
        args.command = argv[1];
        for (int i = 2; i < argc; i++)
        {
            args.args.push_back(argv[i]);
        }
    }
    return args;
}