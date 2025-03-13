#include "Administrator.h"
#include "Student.h"
#include "Database.h"

#include <iostream>
#include <string>

using namespace std;

//default contructor that access private initialised varibles 
Administrator::Administrator() {

}
Administrator::~Administrator() {

}

void Administrator::login(string username, string password) {
	Database database;
	if (database.userLogin(username, password)&& database.isAdmin(username, password)) {
		cout << "login successfull" << endl;
		User::loginSuccess = true;
	}
	else {
		cout << "login error " << endl;
		User::loginSuccess = false;
	}
}
void Administrator::logout() {

}


void Administrator::enrollStudent(string firstName, string surName, string course, int day , int month, int year) {
	Student studentUser(firstName, surName, course, day, month, year);
	string studentID = assignStudentID();
	studentUser.setDOB(day, month, year);
	studentUser.setStudentID(studentID);
}
string Administrator::assignStudentID() {
	return "";
}
void Administrator::createCourse() {

}