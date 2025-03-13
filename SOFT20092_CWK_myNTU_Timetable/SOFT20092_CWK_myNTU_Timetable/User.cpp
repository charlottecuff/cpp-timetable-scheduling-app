#include <iostream>

#include "User.h"
#include "Database.h"

using namespace std;

User::User() :loginSuccess(false) {

};
User::~User() {

}

//getters:
bool User::getLoginSuccessResult() {
	return loginSuccess;
}



void User::login(string username, string password) {
	Database database;
	if (database.userLogin(username, password)) {
		cout << "login successfull" << endl;
		loginSuccess = true;
	}
	else {
		cout << "login error " << endl;
		loginSuccess = false;
	}
}

void User::logout() {

}