#pragma once
#include "User.h"

#include <string>
#include <ctime>
#include <Windows.h>

using namespace std;
class Student :
    public User
{
private:
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    string studentID;
    string firstName;
    string surname;
    string course;
    int day, month, year;
    string dob;

    string username;
    string password;
public:
    Student(); // defualt constructor
    Student(string firstname, string surname, string course, int day, int month, int year);
    ~Student();

    string getStudentID();
    string getUsername();
    string getPassword();
    string getSurname();
    string getDOB();

    void setDOB(int day, int month, int year);
    void setStudentID(string strudentID);

    void signUp(string username, string password);

    void ShowTimeTable(string course, string studentID);

    bool isvalidStudentID(string studentID);
};

