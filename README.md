# Student Management System (C++)

A console-based Student Management System developed in C++ that efficiently manages student records using **file handling** and **menu-driven operations**.

---

## 📋 Features

- ✅ **Add** new student records
- ✅ **Display** all students in a formatted view
- ✅ **Search** student by ID
- ✅ **Update** existing student details
- ✅ **Delete** student records (with confirmation)
- ✅ **Persistent storage** — data is saved to a file and reloaded on next run
- ✅ **Input validation** for age, GPA, and menu choices

---

## 🗂️ Project Structure

```
student-management-system/
├── student_management.cpp   # Main source file
├── Makefile                 # Build instructions
├── .gitignore               # Files to exclude from Git
└── README.md                # Project documentation
```

---

## ⚙️ How to Compile & Run

### Using Make (recommended)
```bash
make
./sms
```

### Using g++ directly
```bash
g++ -std=c++17 -Wall -Wextra -o sms student_management.cpp
./sms
```

### On Windows (MinGW)
```bash
g++ -std=c++17 -Wall -Wextra -o sms.exe student_management.cpp
sms.exe
```

---

## 🖥️ Menu Options

```
-------------------------------------------------------
  1. Add Student
  2. Display All Students
  3. Search Student by ID
  4. Update Student
  5. Delete Student
  6. Exit
-------------------------------------------------------
```

---

## 💾 Data Storage

All student records are automatically saved to **`students.dat`** in the same directory. The file is loaded on startup so your data persists between sessions.

### Student Record Fields

| Field  | Type   | Description              |
|--------|--------|--------------------------|
| ID     | int    | Auto-assigned unique ID  |
| Name   | string | Full name of the student |
| Age    | int    | Age (must be positive)   |
| Course | string | Enrolled course/major    |
| GPA    | double | GPA value (0.0 – 4.0)    |

---

## 📌 Requirements

- C++17 or later
- GCC / G++ compiler (Linux, macOS, Windows via MinGW)

---

## 🧪 Sample Run

```
=======================================================
       STUDENT MANAGEMENT SYSTEM
=======================================================
  0 record(s) loaded from file.
-------------------------------------------------------
  Enter your choice: 1

  --- Add New Student (ID: 1) ---
  Name   : Alice Johnson
  Age    : 20
  Course : Computer Science
  GPA    : 3.8

  [OK] Student added successfully.
```

---

## 👨‍💻 Author

Developed as part of a C++ console application assignment.
