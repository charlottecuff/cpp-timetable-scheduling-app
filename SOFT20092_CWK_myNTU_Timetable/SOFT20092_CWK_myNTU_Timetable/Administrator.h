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

    void getAllStudents();
    void getAllStaff();
    void getAllCourses();
    void getAllCampusInfo();

    int getCourseID(string courseCode);

    void login(string username, string password);   //an example of polymorphism
    void logout();

    void enrollStudent( string firstname, string surname, string DOB, string year, string course);
    string assignStudentID();
    void searchStudent(string studentID);
    void deleteStudent(string studentID);
    void editStudent(string studentID, string firstname, string surname, string DOB, string year, string course);
    void createStudentGroup(string name); //creates a student_group_(insert letter)
    void assignStudentToGroup(string student_id, string firstname, string surname, string course_code);

    void registerLecturer(string staffID, string firstname, string surname, string department, string email);
    string assignStaffID();
    string assignStaffEmail(string firstname, string surname);
    void deleteStaff(string staffID);
    void editStaff(string staffID, string newFirstname, string newSurname, string newDepartment, string newEmail);

    void createCourse(string modules[6], string courseCode, string name, string courseLeader);
    void editCourse(int courseID ,string modules[6], string courseCode, string name, string courseLeader);
    void deleteCourse(string courseCode);

    void addRoom(string roomNo, string building, string campusName, string roomType);
    void deleteRoom(string roomNo);
    void editRoom(string roomNo, string building, string campusName, string roomType);
    void displayWholeCampus();
    void displayRoomstatus();


};


