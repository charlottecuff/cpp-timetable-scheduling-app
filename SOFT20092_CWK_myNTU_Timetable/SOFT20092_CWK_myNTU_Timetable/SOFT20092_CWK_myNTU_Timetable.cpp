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

    UI userInterface;
    userInterface.loginMenu();
    if (userInterface.getUserAccountType() == 2) {  
        system("cls");
        userInterface.adminMenu();
    }
    else if (userInterface.getUserAccountType() == 1) {
        userInterface.studentMenu();
    }
    
   
}



