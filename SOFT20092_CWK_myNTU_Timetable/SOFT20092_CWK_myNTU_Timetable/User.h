#pragma once

#include <string>

using namespace std;
class User
{
private:
	string username;
	int accountID;
protected:
	bool loginSuccess;
public:
	User();		//constructor
	~User();	//destructor
	//getter:
	bool getLoginSuccessResult();
	//void adminLogin(string userName, string password);
	void login(string userName, string password);
	void logout();
	void signUp(string userName, string password); //now i have to edit the database class to search the correct table
};

