# Tracker CLI

A lightweight C++ command-line task tracker that stores tasks in a local `tasks.json` file.

<<<<<<< HEAD
Inspired by the [https://roadmap.sh/projects/task-tracker](https://roadmap.sh/projects/expense-tracker).
=======
```
https://github.com/Mohitkumar2217/Tracker-Cli
```
>>>>>>> 9b1759a0aa4f909d74916a3833ccaedc64800354

## Features

- Add new tasks
- Update task descriptions
- Delete tasks (automatically renumbers remaining task IDs)
- Mark tasks as `InProgress` or `Done`
- List all tasks or filter by status (`ToDo`, `InProgress`, `Done`)
- Automatic `createdAt` and `updatedAt` timestamps (`YYYY-MM-DD HH:MM:SS`)

## Project Structure

```text
Tracker-Cli/
├── include/
│   ├── cli.h
│   ├── json.h
│   ├── status.h
│   ├── task.h
│   └── utils.h
├── src/
│   ├── cli.cpp
│   ├── json.cpp
│   ├── main.cpp
│   ├── task.cpp
│   └── utils.cpp
├── object/            # Generated object (.o) files
├── Makefile
├── tracker-cli.exe    # Generated executable
└── tasks.json         # Created automatically when adding tasks
```

## Build

Requires `g++` and `mingw32-make` (e.g., via MSYS2/MinGW):

```powershell
mingw32-make        # Build tracker-cli.exe (stores .o files in object/)
mingw32-make clean  # Remove object/ and tracker-cli.exe
```

## Run from Anywhere (Windows)

To run `tracker-cli` without `.\`, add the project folder to your User `PATH` once in PowerShell, then restart your terminal:

```powershell
[Environment]::SetEnvironmentVariable(
    "Path",
    [Environment]::GetEnvironmentVariable("Path", "User") + ";D:\20. CPP\CppProject\Tracker-Cli",
    "User"
)
```

To refresh `PATH` in an already-open PowerShell window:

```powershell
$env:Path = [Environment]::GetEnvironmentVariable("Path", "Machine") + ";" + [Environment]::GetEnvironmentVariable("Path", "User")
```

## Usage

*(If the folder is not in your `PATH`, prefix commands with `.\`.)*

```powershell
# Add a task
tracker-cli add "Buy groceries"

# List all tasks
tracker-cli list

# List tasks by status (exact case: ToDo, InProgress, Done)
tracker-cli list ToDo
tracker-cli list InProgress
tracker-cli list Done

# Update a task description
tracker-cli update 1 "Buy groceries and milk"

# Change task status
tracker-cli mark-in-progress 1
tracker-cli mark-done 1

# Delete a task
tracker-cli delete 1
```
