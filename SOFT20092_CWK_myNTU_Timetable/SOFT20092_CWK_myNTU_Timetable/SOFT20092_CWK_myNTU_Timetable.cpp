// SOFT20092_CWK_myNTU_Timetable.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "Database.h"
#include "UI.h"

#include <iostream>



int main()
{
    Database database;
    database.connectToDatabase();
    int back;
    bool runProgram = true;
    bool logout = false;
    int logoutStatus;
    int adminChoice;


    UI userInterface;
    userInterface.loginMenu();
    while (runProgram == true) {
        switch (userInterface.getUserAccountType()) {
        case 1: {
            system("cls");
            userInterface.studentStaffLogin();
            logout = false;
             while (!logout) {
                userInterface.studentMenu();
                cin >> logoutStatus;
                if (logoutStatus == 2) logout = true;
            }
             userInterface.logout();

            break;
        }
        case 2: {
            system("cls");
            userInterface.adminLogin();
            while (!logout) {
                adminChoice = userInterface.adminMainMenu();
                switch (adminChoice)
                {
                case 1: {
                    system("cls");
                    userInterface.adminStudentMenu();
                    break;
                }
                case 2: {
                    system("cls");
                    userInterface.adminCourseMenu();
                    break;
                }
                case 3: {
                    system("cls");
                    userInterface.adminStaffMenu();
                    break;
                }
                case 4: {
                    system("cls");
                    userInterface.adminCampusMenu();
                    break;
                }
                case 5: {
                    system("cls");
                    userInterface.adminTimetableMenu();
                    break;
                }
                case 6: {
                    logout = true;
                    break;      
                }
                default:
                    cout << "Invalid option. Try again." << endl;
                    break;
                }
            }
            userInterface.logout();            
            break;
        }
        case 3: {
            runProgram = false;
            break;
        }
        default:
            cout << "Invalid option. Try again." << endl;
            break;
        }
    }
    
   
}



