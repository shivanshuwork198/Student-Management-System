#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Student {
    int id;
    string name;
    string course;
    double marks;
};

const string FILE_NAME = "students.txt";

vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(FILE_NAME);
    Student s;
    char separator;

    while (file >> s.id >> separator && separator == '|') {
        getline(file, s.name, '|');
        getline(file, s.course, '|');
        if (file >> s.marks) {
            students.push_back(s);
        }
        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return students;
}

void saveStudents(const vector<Student>& students) {
    ofstream file(FILE_NAME);
    for (const Student& s : students) {
        file << s.id << '|' << s.name << '|'
             << s.course << '|' << s.marks << '\n';
    }
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int findStudentIndex(const vector<Student>& students, int id) {
    for (int i = 0; i < static_cast<int>(students.size()); ++i) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void addStudent() {
    vector<Student> students = loadStudents();
    Student s;

    s.id = readInt("Enter student ID: ");
    if (findStudentIndex(students, s.id) != -1) {
        cout << "A student with this ID already exists.\n";
        return;
    }

    s.name = readText("Enter student name: ");
    s.course = readText("Enter course: ");
    s.marks = readDouble("Enter marks: ");

    if (s.name.empty() || s.course.empty() || s.name.find('|') != string::npos ||
        s.course.find('|') != string::npos) {
        cout << "Name/course cannot be empty or contain the | character.\n";
        return;
    }

    students.push_back(s);
    saveStudents(students);
    cout << "Student added successfully.\n";
}

void displayStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    cout << "\n--------------- STUDENT RECORDS ---------------\n";
    cout << "ID\tName\t\tCourse\t\tMarks\n";
    cout << "------------------------------------------------\n";
    for (const Student& s : students) {
        cout << s.id << '\t' << s.name << "\t\t"
             << s.course << "\t\t" << s.marks << '\n';
    }
}

void searchStudent() {
    vector<Student> students = loadStudents();
    int id = readInt("Enter student ID to search: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    const Student& s = students[index];
    cout << "\nStudent found:\n";
    cout << "ID: " << s.id << "\nName: " << s.name
         << "\nCourse: " << s.course << "\nMarks: " << s.marks << '\n';
}

void updateStudent() {
    vector<Student> students = loadStudents();
    int id = readInt("Enter student ID to update: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    students[index].name = readText("Enter new name: ");
    students[index].course = readText("Enter new course: ");
    students[index].marks = readDouble("Enter new marks: ");

    if (students[index].name.empty() || students[index].course.empty() ||
        students[index].name.find('|') != string::npos ||
        students[index].course.find('|') != string::npos) {
        cout << "Invalid name/course. Update cancelled.\n";
        return;
    }

    saveStudents(students);
    cout << "Student updated successfully.\n";
}

void deleteStudent() {
    vector<Student> students = loadStudents();
    int id = readInt("Enter student ID to delete: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    students.erase(students.begin() + index);
    saveStudents(students);
    cout << "Student deleted successfully.\n";
}

int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: cout << "Thank you for using the system.\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
