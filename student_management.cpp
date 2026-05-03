#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ─────────────────────────────────────────
//  Data Model
// ─────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    double gpa;
};

// ─────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────
const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────
//  File Handling
// ─────────────────────────────────────────
void saveToFile(const vector<Student>& students) {
    ofstream out(FILE_NAME);
    if (!out) {
        cerr << "  [ERROR] Could not open file for writing.\n";
        return;
    }
    for (const auto& s : students) {
        out << s.id   << "\n"
            << s.name << "\n"
            << s.age  << "\n"
            << s.course << "\n"
            << s.gpa  << "\n";
    }
    out.close();
}

vector<Student> loadFromFile() {
    vector<Student> students;
    ifstream in(FILE_NAME);
    if (!in) return students;   // file doesn't exist yet – that's fine

    Student s;
    while (in >> s.id) {
        in.ignore();
        getline(in, s.name);
        in >> s.age;
        in.ignore();
        getline(in, s.course);
        in >> s.gpa;
        in.ignore();
        students.push_back(s);
    }
    in.close();
    return students;
}

// ─────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printLine(char c = '-', int w = 55) {
    cout << string(w, c) << "\n";
}

void printHeader() {
    cout << "\n";
    printLine('=');
    cout << "       STUDENT MANAGEMENT SYSTEM\n";
    printLine('=');
}

void printMenu() {
    printLine();
    cout << "  1. Add Student\n"
         << "  2. Display All Students\n"
         << "  3. Search Student by ID\n"
         << "  4. Update Student\n"
         << "  5. Delete Student\n"
         << "  6. Exit\n";
    printLine();
    cout << "  Enter your choice: ";
}

void printStudent(const Student& s) {
    printLine('-', 45);
    cout << "  ID     : " << s.id      << "\n"
         << "  Name   : " << s.name    << "\n"
         << "  Age    : " << s.age     << "\n"
         << "  Course : " << s.course  << "\n"
         << "  GPA    : " << fixed << setprecision(2) << s.gpa << "\n";
}

int nextId(const vector<Student>& students) {
    int maxId = 0;
    for (const auto& s : students)
        maxId = max(maxId, s.id);
    return maxId + 1;
}

Student* findById(vector<Student>& students, int id) {
    for (auto& s : students)
        if (s.id == id) return &s;
    return nullptr;
}

// ─────────────────────────────────────────
//  CRUD Operations
// ─────────────────────────────────────────
void addStudent(vector<Student>& students) {
    Student s;
    s.id = nextId(students);

    cout << "\n  --- Add New Student (ID: " << s.id << ") ---\n";

    cout << "  Name   : ";
    clearInput();
    getline(cin, s.name);

    cout << "  Age    : ";
    while (!(cin >> s.age) || s.age <= 0) {
        cout << "  [!] Invalid age. Try again: ";
        clearInput();
    }

    cout << "  Course : ";
    clearInput();
    getline(cin, s.course);

    cout << "  GPA    : ";
    while (!(cin >> s.gpa) || s.gpa < 0.0 || s.gpa > 4.0) {
        cout << "  [!] GPA must be 0.0–4.0. Try again: ";
        clearInput();
    }

    students.push_back(s);
    saveToFile(students);
    cout << "\n  [OK] Student added successfully.\n";
}

void displayAll(const vector<Student>& students) {
    cout << "\n  --- All Students (" << students.size() << " records) ---\n";
    if (students.empty()) {
        cout << "  No records found.\n";
        return;
    }
    for (const auto& s : students)
        printStudent(s);
    printLine('-', 45);
}

void searchStudent(vector<Student>& students) {
    int id;
    cout << "\n  Enter Student ID to search: ";
    cin  >> id;

    Student* s = findById(students, id);
    if (!s) {
        cout << "  [!] Student with ID " << id << " not found.\n";
        return;
    }
    cout << "\n  --- Student Found ---\n";
    printStudent(*s);
    printLine('-', 45);
}

void updateStudent(vector<Student>& students) {
    int id;
    cout << "\n  Enter Student ID to update: ";
    cin  >> id;

    Student* s = findById(students, id);
    if (!s) {
        cout << "  [!] Student with ID " << id << " not found.\n";
        return;
    }

    cout << "  Current record:\n";
    printStudent(*s);
    printLine('-', 45);

    cout << "\n  Enter new details (press Enter to keep current value):\n";

    clearInput();
    cout << "  Name [" << s->name << "]: ";
    string tmp;
    getline(cin, tmp);
    if (!tmp.empty()) s->name = tmp;

    cout << "  Age [" << s->age << "]: ";
    getline(cin, tmp);
    if (!tmp.empty()) {
        try { s->age = stoi(tmp); } catch (...) { cout << "  [!] Invalid – kept old value.\n"; }
    }

    cout << "  Course [" << s->course << "]: ";
    getline(cin, tmp);
    if (!tmp.empty()) s->course = tmp;

    cout << "  GPA [" << fixed << setprecision(2) << s->gpa << "]: ";
    getline(cin, tmp);
    if (!tmp.empty()) {
        try {
            double g = stod(tmp);
            if (g >= 0.0 && g <= 4.0) s->gpa = g;
            else cout << "  [!] GPA out of range – kept old value.\n";
        } catch (...) { cout << "  [!] Invalid – kept old value.\n"; }
    }

    saveToFile(students);
    cout << "\n  [OK] Student updated successfully.\n";
}

void deleteStudent(vector<Student>& students) {
    int id;
    cout << "\n  Enter Student ID to delete: ";
    cin  >> id;

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student with ID " << id << " not found.\n";
        return;
    }

    cout << "  Deleting: " << it->name << " (ID " << id << ")\n";
    cout << "  Confirm? (y/n): ";
    char confirm;
    cin >> confirm;
    if (tolower(confirm) == 'y') {
        students.erase(it);
        saveToFile(students);
        cout << "  [OK] Student deleted successfully.\n";
    } else {
        cout << "  Deletion cancelled.\n";
    }
}

// ─────────────────────────────────────────
//  Main
// ─────────────────────────────────────────
int main() {
    vector<Student> students = loadFromFile();
    printHeader();
    cout << "  " << students.size() << " record(s) loaded from file.\n";

    int choice;
    do {
        printMenu();
        while (!(cin >> choice)) {
            cout << "  [!] Please enter a number: ";
            clearInput();
        }

        switch (choice) {
            case 1: addStudent(students);    break;
            case 2: displayAll(students);    break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6:
                cout << "\n  Goodbye!\n\n";
                break;
            default:
                cout << "  [!] Invalid option. Choose 1–6.\n";
        }
    } while (choice != 6);

    return 0;
}
