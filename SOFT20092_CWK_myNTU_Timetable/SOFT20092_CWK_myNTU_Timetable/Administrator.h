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
    bool loginSuccess;
public:
    Administrator();    //constructor
    ~Administrator();   //destructor

    void login(string username, string password);   //an example of polymorphism
    void logout();

    void enrollStudent(string firstname, string surname, string course, int day, int month, int year);
    string assignStudentID();
    void createCourse();


};


