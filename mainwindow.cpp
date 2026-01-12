#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)  // Initialize UI components
{
    ui->setupUi(this);  // Set up the UI from MainWindow.ui

    // Connect buttons to their respective slots
    connect(ui->registerButton, SIGNAL(clicked()), this, SLOT(on_registerButton_clicked()));
    connect(ui->displayButton, SIGNAL(clicked()), this, SLOT(on_displayButton_clicked()));
    connect(ui->searchButton, SIGNAL(clicked()), this, SLOT(on_searchButton_clicked()));
    connect(ui->exitButton, SIGNAL(clicked()), this, SLOT(close()));  // Exit button closes the app
}

MainWindow::~MainWindow()
{
    delete ui;  // Free memory used by the UI
}

// Register a new student
void MainWindow::on_registerButton_clicked()
{
    // Create a new Student object
    Student newStudent;

    // Get data from the QLineEdits (input fields)
    newStudent.rollNo = ui->rollNoEdit->text().toInt();   // Get roll number
    newStudent.name = ui->nameEdit->text();                 // Get name
    newStudent.age = ui->ageEdit->text().toInt();           // Get age
    newStudent.course = ui->courseEdit->text();             // Get course

    // Add the new student to the internal list (QVector)
    students.push_back(newStudent);

    // Show a success message
    QMessageBox::information(this, "Success", "Student Registered Successfully!");
}

// Display all students in the table
void MainWindow::on_displayButton_clicked()
{
    // Clear any existing rows in the table
    ui->studentTable->setRowCount(0);

    // Set column headers (Only 4 columns, no duplicates)
    ui->studentTable->setHorizontalHeaderLabels({"Roll No", "Name", "Age", "Course"});

    // Iterate through the students and add them to the table
    for (const Student &student : students) {
        int row = ui->studentTable->rowCount();  // Get the current number of rows
        ui->studentTable->insertRow(row);        // Insert a new row

        // Set the data for each column in the table
        ui->studentTable->setItem(row, 0, new QTableWidgetItem(QString::number(student.rollNo)));
        ui->studentTable->setItem(row, 1, new QTableWidgetItem(student.name));
        ui->studentTable->setItem(row, 2, new QTableWidgetItem(QString::number(student.age)));
        ui->studentTable->setItem(row, 3, new QTableWidgetItem(student.course));

        // Set alignment for each column
        ui->studentTable->item(row, 0)->setTextAlignment(Qt::AlignCenter); // Roll No
        ui->studentTable->item(row, 2)->setTextAlignment(Qt::AlignCenter); // Age
        ui->studentTable->item(row, 1)->setTextAlignment(Qt::AlignLeft);   // Name
        ui->studentTable->item(row, 3)->setTextAlignment(Qt::AlignLeft);   // Course
    }

    // Automatically resize columns based on content
    ui->studentTable->resizeColumnsToContents();
}

// Search for a student by roll number
void MainWindow::on_searchButton_clicked()
{
    int searchRollNo = ui->rollNoEdit->text().toInt();  // Get roll number to search
    bool found = false;

    // Loop through the list of students to find a match
    for (const Student &student : students) {
        if (student.rollNo == searchRollNo) {
            // If found, show student details in a message box
            QMessageBox::information(this, "Student Found",
                                     "Roll No: " + QString::number(student.rollNo) +
                                         "\nName: " + student.name +
                                         "\nAge: " + QString::number(student.age) +
                                         "\nCourse: " + student.course);
            found = true;
            break;  // Exit the loop once the student is found
        }
    }

    // If no student is found, show a warning
    if (!found) {
        QMessageBox::warning(this, "Not Found", "Student with Roll No " + QString::number(searchRollNo) + " not found.");
    }
}

// Exit the application
void MainWindow::on_exitButton_clicked()
{
    close();  // Close the application
}
