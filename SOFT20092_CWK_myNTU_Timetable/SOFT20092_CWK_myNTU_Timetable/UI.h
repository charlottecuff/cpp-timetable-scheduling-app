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


	void loginMenu();
	void logout();

	//admin UI
	void adminMenu();
	void studentSearchUI();
	void enrollStudentUI();
	void assignStudentToGroup();
	void deleteStudentAccUI();
	//studentUI
	void studentMenu();

	//user input checks
	bool isOnlyLetters(string input);
	bool isValidYr(string intput);
	bool isValidDOB(string day, string month, string year, char dash);
	bool isValidCourse(string input); //TODO: check against the uni course table DB
};

