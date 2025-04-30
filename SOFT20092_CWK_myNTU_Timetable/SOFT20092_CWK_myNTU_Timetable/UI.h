#pragma once

#include <string>

using namespace std;
class UI
{
	int userAccountType;
public:
	UI();
	~UI();
	//getters:
	int getUserAccountType();
	void setUserAccountType(int newUserAccountType);


	void loginMenu();
	void studentStaffLogin();
	void adminLogin();
	void logout();

	//admin UI
	int adminMainMenu();
	void adminStudentMenu();
	void adminCourseMenu();
	void adminStaffMenu();
	void adminCampusMenu();
	void adminTimetableMenu();


	// admin student UI features:
	void studentSearchUI();
	void enrollStudentUI();
	void createStudentGroup(); //TODO:
	void assignStudentToGroup(); //TODO:
	void deleteStudentAccUI();  //TODO:

	// admin lecturer UI features:
	void registerLecturer();
	
	//admin course UI
	void createCourse(); //TODO:
	
	// admin timetable UI
	void createTimetable(); //TODO:


	//studentUI
	void studentMenu();

	//user input checks
	bool isOnlyLetters(string input);
	bool isValidYr(string intput);
	bool isValidDOB(string day, string month, string year, char dash);
	bool isValidCourse(string input); //TODO: check against the uni course table DB
};

