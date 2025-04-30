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

void Administrator::getStudents() {

}
void Administrator::getStaff() {

}
void Administrator::getCourses() {

}
void Administrator::getCampusInfo() {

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
void Administrator::searchStudent(string studentID) {
	Database database;

	if (database.studentSearch(studentID))
		cout << "[student found]" << endl;
	else
		cout << "[unsuccessful] " << endl;


}
void Administrator::editStudent(string studentID, string firstname, string surname, string DOB, string year, string course) {
	Database database;

	if (database.editStudent(studentID, firstname, surname, DOB, year, course))
		cout << "[successfully edited student]" << endl;
	else
		cout << "[unsuccessful] " << endl;


}
void Administrator::createStudentGroup(string name) {

}
void Administrator::deleteStudent(string studentID) {
	Database database;

	if (database.deleteStudent(studentID))
		cout << "[successfully deleted student]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}
string Administrator::assignStudentID() {
	string staffID, randString;

	// Generate a random string of 8 digits
	for (int i = 0; i < 8; ++i) {
		int randNum = rand() % 10; // Generate random number between 0-9 in each iteration
		randString += to_string(randNum);
	}

	// Add the prefix 'S' to the random string
	staffID = "S" + randString;
	return staffID;
}
string Administrator::assignStaffEmail(string firstname, string surname) {
	string email = firstname + "." + surname + "@my.ntu.ac.uk";
	return email;
}

void Administrator::createCourse(string modules[6], string courseCode, string name, string courseLeader, string studentGroup) {
	Database database;

	if (database.createCourse(modules, courseCode, name, courseLeader))
		cout << "[student enrollment successful]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}

void Administrator::registerLecturer(string staffID, string firstname, string surname, string department, string email) {
	Database database;

	if (database.registerLecturer(assignStaffID(), firstname, surname, department, email))
		cout << "[successfully registered lecturer]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}
string Administrator::assignStaffID() {
	string staffID, randString;

	// Generate a random string of 8 digits
	for (int i = 0; i < 8; ++i) {
		int randNum = rand() % 10; // Generate random number between 0-9 in each iteration
		randString += to_string(randNum);
	}

	// Add the prefix 'S' to the random string
	return staffID = "S" + randString;
}