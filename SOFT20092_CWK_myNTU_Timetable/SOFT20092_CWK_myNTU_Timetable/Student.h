#pragma once
#include "User.h"

#include <string>
#include <ctime>

using namespace std;
class Student :
    public User
{
private:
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

    string getUsername();
    string getPassword();
    string getSurname();
    string getDOB();

    void setDOB(int day, int month, int year);
    void setStudentID(string strudentID);

    void ShowTimeTable(string course, string studentID);
};

