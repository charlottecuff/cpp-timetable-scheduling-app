#include "UI.h"
#include "User.h"
#include "Administrator.h"
#include "Student.h"

#include <iostream>
#include <string>
#include <iomanip>  // for std::setw
#include <Windows.h> // needed for console functions

using namespace std;
User currentUser;
Administrator adminUser;
Student studentUser;


UI::UI() :userAccountType() {

}
UI::~UI() {

}

int UI::getUserAccountType() {
    return userAccountType;
}

void UI::loginMenu() {

    int option;
    string userName, password;
    cout << "welcome to myNTU timetable" << endl;
    cout << "[PRESS 1] for student login" << endl;
    cout << "[PRESS 2] for admin login" << endl;
    cin >> userAccountType;
    switch (userAccountType) {
    case 1: {
        cout << "[PRESS 1] to sign:" << endl;
        cout << "[PRESS 2 ] to create an account:" << endl;
        cin >> option;
        switch (option) {
        case 1: {
            while (studentUser.getLoginSuccessResult() == false) {
                string loginStatus;
                cout << "Username: ";
                cin >> userName;
                cout << endl;
                cout << "password: ";
                cin >> password;
                studentUser.login(userName, password);
                loginStatus = studentUser.getLoginSuccessResult();
            }
            break;
        }
        case 2: {
            //TODO:
            /* validate username and then ask to create password and insert into the data base*/

            break;
        }
        }
        break;
    }
    case 2: {
        cout << "ADMIN LOGIN:" << endl;

        while (adminUser.getLoginSuccessResult() == false) {
            string loginStatus;
            cout << "Username: ";
            cin >> userName;
            cout << endl;
            cout << "password: ";
            cin >> password;
            adminUser.login(userName, password);
            loginStatus = adminUser.getLoginSuccessResult();
        }
        break;
    }
    }

}
void UI::logout() {
    system("cls");
    loginMenu();
}

void UI::adminMenu() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); //TODO: EXPLAIN THIS;
    
    int option;
    cout << endl;
    cout << endl;
    cout << "ADMIN MENU SETUP:" << endl;
    cout << "select one of the following:" << endl;
    cout << "[PRESS 1] Student INFO:" << endl;
    cout << "[PRESS 2] Course INFO:" << endl;
    cout << "[PRESS 3] Staff INFO:" << endl;
    cout << "[PRESS 4] Campus INFO:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 5] TO LOGOUT" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;
    switch (option)
    {
    case 1: {
        cout << endl;
        cout << "select one of the following:" << endl;
        cout << "[PRESS 1] student search:" << endl;
        cout << "[PRESS 2] enroll student;" << endl;
        cout << "[PRESS 3] assign student to group:" << endl;
        cout << "[PRESS 4] to delete student account:" << endl;
        cout << endl;
        SetConsoleTextAttribute(hConsole, 12); // changes text to red
        cout << "[PRESS 5] TO LOGOUT" << endl;
        SetConsoleTextAttribute(hConsole, 7); //changes text to white
        cin >> option;
        //student search:
        switch (option) {
        case 1: 
            studentSearchUI();
            break;
        case 2: 
            enrollStudentUI();
            break;
        case 3: 
            assignStudentToGroup();
            break;
        case 4: 
            deleteStudentAccUI();
            break;
        case 5: 
            logout();
            break;
        default:
            cout << "Invalid option. Try again." << endl;
            break;
        }
    }
    case 2: {
        break;
    }
    case 3: {
        break;
    }
    case 4: {
        break;
    }
    case 5: {
        logout();
        break;
    }
    default: {
        cout << "Invalid option. Try again." << endl;
        break;
    }
      
    }
    //TODO:
}
void UI::studentSearchUI() {

}
void UI::enrollStudentUI() {
    bool validInput = false;
    string firstname, surname, course, year;
    int day, month, year;
    char dash;
    cout << endl;
    cout << "enroll student:" << endl;
    while (validInput == false) {

        cout << "please enter firstname: ";
        cin >> firstname;
        cout << "please enter surname: ";
        cin >> surname;
        cout << "please enter course: ";
        cin >> course;
        cout << "please enter date of birth (dd-mm-yyyy):" << endl;
        cin >> day >> dash >> month >> dash >> year;
        cout << "please enter the year of study: (foundation,1,2,3 or Masters)" << endl;
        cin >> year;

        //valid user input checks:
        if (isOnlyLetters(firstname) && isOnlyLetters(surname) && isOnlyLetters(course)) {
            
        }
        else {
            validInput = false;
        }
    }
    //TODO: input into DB
}
void UI::assignStudentToGroup() {

}
void UI::deleteStudentAccUI() {

}


void UI::studentMenu() {
    const int columnWidth = 12;

    std::string daysOfWeek[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };

    std::cout << "+------------+------------+------------+------------+------------+------------+------------+\n";
    for (const std::string& day : daysOfWeek) {
        std::cout << "| " << std::setw(columnWidth - 2) << std::left << day;
    }
    std::cout << "|\n";
    std::cout << "+------------+------------+------------+------------+------------+------------+------------+\n";

}

//valid user input checks:
bool UI::isOnlyLetters(string input) {
    for (char c : input) {
        if (!isalpha(c)) {
            return false;
        }
    }
    return true;
}
bool UI::isValidYr(string input) {

}
bool UI::isValidDOB(string input) {

}