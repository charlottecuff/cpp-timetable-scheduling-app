#pragma once
#include "User.h"

#include <string>

using namespace std;
class Administrator :
    public User
{
private:
    string userNameAd;
    string passwordAd;
public:
    Administrator();    //constructor
    ~Administrator();   //destructor

    void getStudents();
    void getStaff();
    void getCourses();
    void getCampusInfo();

    void login(string username, string password);   //an example of polymorphism
    void logout();

    void enrollStudent( string firstname, string surname, string DOB, string year, string course);
    string assignStudentID();
    void searchStudent(string studentID);
    void deleteStudent(string studentID);
    void editStudent(string studentID, string firstname, string surname, string DOB, string year, string course);
    void createStudentGroup(string name);
    void assignStudentToGroup();

    void registerLecturer(string staffID, string firstname, string surname, string department, string email);
    string assignStaffID();
    string assignStaffEmail(string firstname, string surname);

    void createCourse(string modules[6], string courseCode, string name, string courseLeader, string studentGroup);


};


