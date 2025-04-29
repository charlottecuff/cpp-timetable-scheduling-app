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


	// admin student UI features:
	void studentSearchUI();
	void enrollStudentUI();
	void createStudentGroup();
	void assignStudentToGroup();
	void deleteStudentAccUI();
	// admin lecturer UI features:
	void registerLecturer(string staffID, string firstname, string surname, string	department, string email);
	//admin course UI
	void createCourse();
	// admin timetable UI
	void createTimetable();


	//studentUI
	void studentMenu();

	//user input checks
	bool isOnlyLetters(string input);
	bool isValidYr(string intput);
	bool isValidDOB(string day, string month, string year, char dash);
	bool isValidCourse(string input); //TODO: check against the uni course table DB
};

