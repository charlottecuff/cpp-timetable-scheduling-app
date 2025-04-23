#include "Administrator.h"
#include "Student.h"
#include "Database.h"

#include <iostream>
#include <random>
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


void Administrator::enrollStudent( string firstname, string surname, string DOB, string year, string course) {
	Database database;

	if (database.enrollStudent(assignStudentID(), firstname, surname, DOB, year, course))
		cout << "[student enrollment successful]" << endl;
	else 
		cout << "[unsuccessful] " << endl;
}
void Administrator::deleteStudent(string studentID) {
	Database database;

	if (database.deleteStudent(studentID))
		cout << "[successfully deleted student]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}
string Administrator::assignStudentID() {
	string studentID, randString;
	int randNum = rand() % 10; // random number between 0-9

	for (int i = 0; i < 8; ++i) {
		randString += to_string(randNum);
	}
	return studentID = "N" + randString;
}
void Administrator::createCourse() {

}