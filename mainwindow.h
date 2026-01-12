#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QString>
#include <QVector>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_registerButton_clicked();  // Slot for Register button
    void on_displayButton_clicked();   // Slot for Display button
    void on_searchButton_clicked();    // Slot for Search button
    void on_exitButton_clicked();      // Slot for Exit button

private:
    Ui::MainWindow *ui;

    // Internal data structure to store students
    struct Student {
        int rollNo;
        QString name;
        int age;
        QString course;
    };
    QVector<Student> students;  // QVector to store students
};

#endif // MAINWINDOW_H
