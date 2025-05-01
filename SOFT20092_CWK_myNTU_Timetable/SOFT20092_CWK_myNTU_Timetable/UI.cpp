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
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);




UI::UI() :userAccountType() {

}
UI::~UI() {

}

int UI::getUserAccountType() {
    return userAccountType;
}
void UI::setUserAccountType(int newUserAccountType) {
    userAccountType = newUserAccountType;
}

int UI::loginMenu() {
    int option;
    string username, password, confirmedPassword, studentID = "";
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "welcome to myNTU timetable" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] for student/staff login" << endl;
    cout << "[PRESS 2] for admin login" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 3] TO QUIT" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cin >> option;
    return option;
}
void UI::studentStaffLogin() {
    int option;
    string username, password, confirmedPassword, studentID = "";
        cout << "[PRESS 1] to sign:" << endl;
        cout << "[PRESS 2 ] to create an account:" << endl;
        cin >> option;
        switch (option) {
        case 1: {
            SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
            cout << "STUDENT/STAFF LOGIN:" << endl;
            SetConsoleTextAttribute(hConsole, 7); // changes text to light blue
            cout << endl;

            while (studentUser.getLoginSuccessResult() == false) {
                string loginStatus;
                cout << "Username: ";
                cin >> username;
                cout << endl;
                cout << "password: ";
                cin >> password;
                studentUser.login(username, password);
                loginStatus = studentUser.getLoginSuccessResult();
            }
            break;
        }
        case 2: {
            SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
            cout << "STUDENT SIGNUP:" << endl;
            SetConsoleTextAttribute(hConsole, 7); // changes text to light blue
            cout << endl;

            do {
                cout << "StudentID: ";
                cin >> studentID;
            } while (studentUser.isvalidStudentID(studentID) == false);

            SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
            cout << "Your username is [" + studentID + "]" << endl;
            SetConsoleTextAttribute(hConsole, 7); // changes text to light blue

            do {
                cout << "Please decide password: ";
                cin >> password;
                cout << "please confirm password: ";
                cin >> confirmedPassword;

                if (password != confirmedPassword) {
                    SetConsoleTextAttribute(hConsole, 12); // changes text to red
                    cout << "passwords do not match try again!" << endl;
                    SetConsoleTextAttribute(hConsole, 7); // changes text to white
                }


            } while (password != confirmedPassword);
            studentUser.signUp(studentID, password);
            break;
        }
        }
}
void UI::adminLogin() {
    string username, password;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "ADMIN LOGIN:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    while (adminUser.getLoginSuccessResult() == false) {
        string loginStatus;
        cout << "Username: ";
        cin >> username;
        cout << endl;
        cout << "password: ";
        cin >> password;
        adminUser.login(username, password);
        loginStatus = adminUser.getLoginSuccessResult();
    }
}
void UI::logout() {
    system("cls");
    setUserAccountType(0);
    loginMenu();
}

int UI::adminMainMenu() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); //TODO: EXPLAIN THIS;
    char enroll = 'y';
    int option;
    cout << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "ADMIN MENU SETUP:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "select one of the following:" << endl;
    cout << "[PRESS 1] Student INFO:" << endl;
    cout << "[PRESS 2] Course INFO:" << endl;
    cout << "[PRESS 3] Staff INFO:" << endl;
    cout << "[PRESS 4] Campus INFO:" << endl;
    cout << "[PRESS 5] Timetable INFO:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 6] TO LOGOUT" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cin >> option;
    return option;
   
}
void UI::adminStudentMenu() {
    int option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "STUDENT MENU:" << endl;
    cout << "select one of the following:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] student search:" << endl;
    cout << "[PRESS 2] enroll student:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 4] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;

}
void UI::adminCourseMenu() {
    int option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "COURSE MENU:" << endl;
    cout << "select one of the following:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] to display all courses:" << endl;
    cout << "[PRESS 2] to create a course:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 3] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;



}
void UI::adminStaffMenu() {
    int option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "STAFF MENU:" << endl;
    cout << "select one of the following:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] to display all staff members" << endl;
    cout << "[PRESS 2] to register staff member:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 3] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;

}
void UI::adminCampusMenu() {
    int option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "CAMPUS MENU:" << endl;
    cout << "select one of the following:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] edit campus:" << endl;
    cout << "[PRESS 2] display all campus info:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 3] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;
}
void UI::adminTimetableMenu() {
    int option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "TIMETABLE MENU:" << endl;
    cout << "select one of the following:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << endl;
    cout << "[PRESS 1] create timetable:" << endl;
    cout << "[PRESS 2] search timetable:" << endl;
    cout << "[PRESS 3] create student group:" << endl;
    cout << "[PRESS 4] assign students to group:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 5] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;
}

//admin student menu UI features:
void UI::studentSearchUI() {
    
    string studentID, firstname, surname, DOB, yearOfStudy, course;
    int option;
    bool validInput = false;

    system("cls");
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "STUDENT SEARCH:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << "Please enter a studentID:" << endl;
    cin >> studentID;
    adminUser.searchStudent(studentID);

    cout << "Please select one of the following:" << endl;
    cout << "[PRESS 1] to edit:" << endl;
    cout << "[PRESS 2] to delete:" << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 12); // changes text to red
    cout << "[PRESS 4] TO GO BACK" << endl;
    SetConsoleTextAttribute(hConsole, 7); //changes text to white
    cin >> option;
    switch (option) {
        case 1: {
            while (validInput == false) {

                cout << "please enter firstname: ";
                cin >> firstname;
                cout << "please enter surname: ";
                cin >> surname;
                cout << "please enter course: ";
                cin >> course;
                cout << "please enter date of birth (dd-mm-yyyy):";
                cin >> DOB;

                //DOB = year + "-" + month + "-"  + day; // how date types are stored in sql
                //cout << DOB;
                cout << "please enter the year of study: (foundation,1,2,3 or masters)";
                cin >> yearOfStudy;

                //valid user input checks:

                if (isOnlyLetters(firstname) && isOnlyLetters(surname) && isOnlyLetters(course) && isValidYr(yearOfStudy)) {
                    validInput = true;
                    cout << "valid inputs!" << endl;
                }
                else {
                    validInput = false;
                    cout << "invalid input(s). please try again:" << endl;
                    bool isFirstNameValid = isOnlyLetters(firstname);
                    bool isSurnameValid = isOnlyLetters(surname);
                    bool isCourseValid = isOnlyLetters(course);
                    //bool isDOBValid = isValidDOB(day, month, year, dash);
                    bool isYearOfStudyValid = isValidYr(yearOfStudy);

                    cout << "Firstname valid: " << isFirstNameValid << endl;
                    cout << "Surname valid: " << isSurnameValid << endl;
                    cout << "Course valid: " << isCourseValid << endl;
                    // cout << "DOB valid: " << isDOBValid << endl;
                    cout << "Year of study valid: " << isYearOfStudyValid << endl;

                }
            }
            cout << "Editing student..." << endl;
            adminUser.editStudent(studentID,firstname, surname, DOB, yearOfStudy, course);
            adminUser.searchStudent(studentID);
            break;
        }
        case 2: {
            cout << "Deleting student..." << endl;
            adminUser.deleteStudent(studentID);
            break;
        }
    }
}
void UI::enrollStudentUI() {
    bool validInput = false;
    string firstname, surname, course, yearOfStudy, DOB;
    string day, month, year;
    char userDash;
    const char dash='-';
    system("cls");
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "STUDENT ENROLMENT:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    while (validInput == false) {

        cout << "please enter firstname: ";
        cin >> firstname;
        cout << "please enter surname: ";
        cin >> surname;
        cout << "please enter course: ";
        cin >> course;
        cout << "please enter date of birth (dd-mm-yyyy):";
        cin >> DOB;

        //DOB = year + "-" + month + "-"  + day; // how date types are stored in sql
        //cout << DOB;
        cout << "please enter the year of study: (foundation,1,2,3 or masters)";
        cin >> yearOfStudy;

        //valid user input checks:

        if (isOnlyLetters(firstname) && isOnlyLetters(surname) && isOnlyLetters(course)&& isValidYr(yearOfStudy)) {
            validInput = true;
            cout << "valid inputs!" << endl;
        }
        else {
            validInput = false;
               cout << "invalid input(s). please try again:" << endl;
               bool isFirstNameValid = isOnlyLetters(firstname);
               bool isSurnameValid = isOnlyLetters(surname);
               bool isCourseValid = isOnlyLetters(course);
               //bool isDOBValid = isValidDOB(day, month, year, dash);
               bool isYearOfStudyValid = isValidYr(yearOfStudy);

               cout << "Firstname valid: " << isFirstNameValid << endl;
               cout << "Surname valid: " << isSurnameValid << endl;
               cout << "Course valid: " << isCourseValid << endl;
              // cout << "DOB valid: " << isDOBValid << endl;
               cout << "Year of study valid: " << isYearOfStudyValid << endl;

        }
    }
    adminUser.enrollStudent(firstname, surname, DOB, yearOfStudy, course);
}
void UI::deleteStudentAccUI() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    string studentID;

    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "DELETE STUDENT FROM SYSTEM" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white 
    cout << "student ID: ";
    cin >> studentID;
    adminUser.deleteStudent(studentID);
}

// amdin staff UI feature:
void UI::registerLecturer() {
    bool validInput = false;
    string firstname, surname, department;
    system("cls");
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "STUDENT ENROLMENT:" << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    while (validInput == false) {

        cout << "please enter firstname: ";
        cin >> firstname;
        cout << "please enter surname: ";
        cin >> surname;
        cout << "please enter department: ";
        cin >> department;


        //valid user input checks:
        if (isOnlyLetters(firstname) && isOnlyLetters(surname) && isOnlyLetters(department)){
            validInput = true;
            cout << "valid inputs!" << endl;
        }
        else {
            validInput = false;
            cout << "invalid input(s). please try again:" << endl;
            bool isFirstNameValid = isOnlyLetters(firstname);
            bool isSurnameValid = isOnlyLetters(surname);
            bool isDepartmentValid = isOnlyLetters(department);
           
            cout << "Firstname valid: " << isFirstNameValid << endl;
            cout << "Surname valid: " << isSurnameValid << endl;
            cout << "department valid: " << isDepartmentValid << endl;
        }
    }
    string staffID = adminUser.assignStaffID();
    string email = adminUser.assignStaffEmail(firstname, surname);
    adminUser.registerLecturer(staffID, firstname, surname,department, email);

}

//admin course UI feature:
void UI::createCourse() {

}
void UI::createStudentGroup() {
    string name, studentID;
    char option;
    SetConsoleTextAttribute(hConsole, 9); // changes text to light blue
    cout << "CREATE STUDENT GROUP: " << endl;
    SetConsoleTextAttribute(hConsole, 7); // changes text to white
    cout << "Student group name: ";
    cin >> name;
    adminUser.createStudentGroup(name);
    cout << "Would you like to assign students to this group [y/n] :";
    cin >> option;
    while (option == 'y' || option == 'Y') {
        cout << "Please enter a studentID: ";
        cin >> studentID;
        cout << "Would you like to assign students to this group [y/n] :";
        cin >> option;
    }

}
void UI::assignStudentToGroup() {

}


// admin timetable UI feature:
void UI::createTimetable() {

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

        cout << "[PRESS 1] to export timetable:" << endl;
        SetConsoleTextAttribute(hConsole, 12); // changes text to red
        cout << "[PRESS 2] TO LOGOUT" << endl;
        SetConsoleTextAttribute(hConsole, 7); //changes text to white
    
   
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
    if (input == "foundation" || input == "1" || input == "2" || input == "3" || input == "masters") return true;
}
bool UI::isValidDOB(string day, string month, string year, char dash) {
    int dayInt = stoi(day), monthInt = stoi(month), yearInt = stoi(year);

    if (yearInt < 1950 || yearInt > 2025) return true;
    if (monthInt < 1 || monthInt > 12) return true;
    if (dayInt < 1 || dayInt >31) return true;
    if (dash == '-') return true;

}