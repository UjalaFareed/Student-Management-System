#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    int age;
    string course;
};

void registerStudent(Student students[], int &count) {
    cout << "Enter roll number: ";
    cin >> students[count].rollNo;
    cout << "Enter name: ";
    cin.ignore();  // to clear the input buffer
    getline(cin, students[count].name);
    cout << "Enter age: ";
    cin >> students[count].age;
    cout << "Enter course: ";
    cin.ignore();  // to clear the input buffer
    getline(cin, students[count].course);

    count++;
    cout << "Student registered successfully!" << endl;
}

void displayStudents(const Student students[], int count) {
    if (count == 0) {
        cout << "No students to display!" << endl;
        return;
    }

    cout << "\nStudent Details:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "Roll No: " << students[i].rollNo << ", Name: " << students[i].name
             << ", Age: " << students[i].age << ", Course: " << students[i].course << endl;
    }
}

void searchStudent(const Student students[], int count) {
    int rollNo;
    cout << "Enter roll number to search: ";
    cin >> rollNo;

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == rollNo) {
            cout << "Student found!" << endl;
            cout << "Roll No: " << students[i].rollNo << ", Name: " << students[i].name
                 << ", Age: " << students[i].age << ", Course: " << students[i].course << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student with Roll No " << rollNo << " not found!" << endl;
    }
}

void saveToFile(const Student students[], int count) {
    ofstream outFile("students.txt");
    for (int i = 0; i < count; i++) {
        outFile << students[i].rollNo << "," << students[i].name << "," << students[i].age
                << "," << students[i].course << endl;
    }
    outFile.close();
    cout << "Data saved to file successfully!" << endl;
}

void loadFromFile(Student students[], int &count) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cout << "No saved data found!" << endl;
        return;
    }

    while (inFile) {
        inFile >> students[count].rollNo;
        inFile.ignore();  // ignore the comma
        getline(inFile, students[count].name, ',');
        inFile >> students[count].age;
        inFile.ignore();  // ignore the comma
        getline(inFile, students[count].course);

        count++;
    }
    inFile.close();
}

int main() {
    Student students[100];
    int count = 0;
    int choice;

    loadFromFile(students, count);

    do {
        cout << "\nStudent Management System" << endl;
        cout << "1. Register Student" << endl;
        cout << "2. Display Students" << endl;
        cout << "3. Search Student" << endl;
        cout << "4. Save Data to File" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerStudent(students, count);
                break;
            case 2:
                displayStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                saveToFile(students, count);
                break;
            case 5:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice, please try again!" << endl;
        }
    } while (choice != 5);

    return 0;
}
