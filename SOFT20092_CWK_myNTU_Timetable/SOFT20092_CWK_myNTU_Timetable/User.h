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
};

