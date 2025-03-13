#include "UI.h"
#include "User.h"
#include "Administrator.h"
#include "Student.h"

#include <iostream>
#include <string>

using namespace std;
User currentUser;
Administrator adminUser;


UI::UI() :userAccountType() {

}
UI::~UI() {

}

int UI::getUserAccountType() {
    return userAccountType;
}

void UI::loginMenu() {

    string userName, password;
    cout << "welcome to myNTU timetable" << endl;
    cout << "[PRESS 1] for student login" << endl;
    cout << "[PRESS 2] for admin login" << endl;
    cin >> userAccountType;
    switch (userAccountType) {
    case 1:
        cout << "student login" << endl;
        break;
    case 2:
        cout << "ADMIN LOGIN" << endl;

        while (adminUser.getLoginSuccessResult() == false) {
            cout << "Username: ";
            cin >> userName;
            cout << endl;
            cout << "password: ";
            cin >> password;
            adminUser.login(userName, password);
        }
        break;
    }

}
void UI::adminMenu() {
    int option;
    cout << endl;
    cout << endl;
    cout << "ADMIN MENU SETUP:" << endl;
    cout << "select one of the following:" << endl;
    cout << "[PRESS 1] Student INFO:" << endl;
    cout << "[PRESS 2] Course INFO:" << endl;
    cout << "[PRESS 3] Staff INFO:" << endl;
    cout << "[PRESS 4] Campus INFO:" << endl;
    cin >> option;
    switch (option)
    {
    case 1:
        cout << endl;
        cout << "select one of the following:" << endl;
        cout << "[PRESS 1] student search:" << endl;
        cout << "[PRESS 2] enroll student;" << endl;
        cout << "[PRESS 3] assign student to group:" << endl;
        cout << "[PRESS 4] to delete student account:" << endl;
        cin >> option;
        switch (option) {
        case 1:

            break;
        case 2:
            string firstname, surname, course;
            int day, month, year;
            char dash;
            cout << endl;
            cout << "enroll student:" << endl;
            cout << "please enter firstname: ";
            cin >> firstname;
            cout << "please enter surname: ";
            cin >> surname;
            cout << "please enter course: ";
            cin >> course;
            cout << "please enter date of birth (dd-mm-yyyy):" << endl;
            cin >> day >> dash >> month >> dash >> year;
            //TODO::
               /* complete valid checks for user input logic: */
            adminUser.enrollStudent(firstname, surname, course, day, month, year);
            break;
        }

        break;
    }
    //TODO:
}
