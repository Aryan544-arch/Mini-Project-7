// Modular design for Student Record System
// Function declarations and structure definition

#ifndef FILE_H
#define FILE_H
struct Student
{
    char name[100];
    int roll;
    float marks;
    int isDeleted;
};

void addStudent();
void viewDetails();
void searchStudent();
void updateMarks();
void deleteStudent();
void activeStudents();
void displayTopper();
void deletedStudent();
#endif