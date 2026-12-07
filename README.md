# Student Management System (C++)

A console-based Student Management System developed in C++. It uses a menu-driven interface and file handling to store student records persistently.

## Features
- Add a student record
- Display all student records
- Search for a student by ID
- Update student details
- Delete a student record
- Save records in `students.txt`, so they remain available after the program closes

## Student information
Each record stores:
- Student ID
- Student name
- Course
- Marks

## Requirements
- A C++ compiler (such as g++, MinGW, or the compiler included with Code::Blocks)
- C++11 or later

## How to compile and run

### Windows (with g++)
```bash
g++ main.cpp -o student_management
student_management.exe
```

### Linux / macOS
```bash
g++ main.cpp -o student_management
./student_management
```

The program creates `students.txt` in the working directory when records are saved.

## Project structure
```text
Student-Management-System/
├── main.cpp
├── README.md
└── .gitignore
```

## Concepts used
- Structures
- Vectors
- Functions
- Loops and conditional statements
- File handling (`ifstream` and `ofstream`)
- Menu-driven programming

## Note
This is an educational console application. It is intended for learning basic C++ programming and file handling.
