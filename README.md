# Hostel Management Console

A console-based hostel management application written in C++. This is a first-semester academic project that demonstrates introductory programming concepts through a small, menu-driven system.

## Features

- Add, view, search, update, and delete student records
- View room occupancy and available beds, and transfer students between rooms
- Record hostel fee payments and view fee records and statistics
- Save student data to `students.txt` and load it when the application starts

## Language and concepts

- **Language:** C++ (C++11 or later)
- **Concepts:** functions and procedural programming, structures, arrays, loops, conditional statements, input validation, console menus, and file handling with text files

## Build and run

The application is intended to run in a Windows console. Install a C++ compiler such as MinGW-w64 and open a terminal in the project folder.

```powershell
g++ -std=c++11 main.cpp -o hostel-management.exe
.\hostel-management.exe
```

The program creates or updates `students.txt` in the current working directory to store student records between runs.
