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

	void studentMenu();


	//user input checks
	bool isOnlyLetters(string input);
	bool isValidYr(string intput);
	bool isValidDOB(string input);
};

