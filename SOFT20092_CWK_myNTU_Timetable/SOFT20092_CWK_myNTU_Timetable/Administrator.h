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

 
    void login(string username, string password);   //an example of polymorphism
    void logout();

    void enrollStudent( string firstname, string surname, string DOB, string year, string course);
    string assignStudentID();
    void searchStudent(string studentID);
    void deleteStudent(string studentID);

    void createCourse();


};


