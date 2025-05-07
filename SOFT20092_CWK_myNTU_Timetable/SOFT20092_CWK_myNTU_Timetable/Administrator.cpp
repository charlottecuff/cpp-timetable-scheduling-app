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

void Administrator::getAllStudents() {
	Database db;
	try {
		db.displayAllStudents();
	}
	catch (exception e) {
		cout << "unable to show all courses: " << e.what() << endl;
	}
}
void Administrator::getAllStaff() {
	Database db;
	try {
		db.displayAllStudents();
	}
	catch (exception e) {
		cout << "unable to show all courses: " << e.what() << endl;
	}
}
void Administrator::getAllCourses() {
	Database db;
	try {
		db.displayCourses();
	}
	catch (exception e) {
		cout << "unable to show all courses: " << e.what() << endl;
	}
}
void Administrator::getAllCampusInfo() {

}

int Administrator::getCourseID(string courseCode) {
	Database db;
	int courseID = db.getCourseID(courseCode);
	return courseID;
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
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	if (database.studentSearch(studentID)) {
		cout << endl;
		SetConsoleTextAttribute(hConsole, 2); // changes text to red
		cout << "[student found]" << endl;
		SetConsoleTextAttribute(hConsole, 7); // changes text to white

	}
	else {
		cout << "[unsuccessful] " << endl;
	}


}
void Administrator::editStudent(string studentID, string firstname, string surname, string DOB, string year, string course) {
	Database database;

	if (database.editStudent(studentID, firstname, surname, DOB, year, course))
		cout << "[successfully edited student]" << endl;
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
	string staffID, randString;

	// Generate a random string of 8 digits
	for (int i = 0; i < 8; ++i) {
		int randNum = rand() % 10; // Generate random number between 0-9 in each iteration
		randString += to_string(randNum);
	}

	// Add the prefix 'S' to the random string
	staffID = "N" + randString;
	return staffID;
}
string Administrator::assignStaffEmail(string firstname, string surname) {
	string email = firstname + "." + surname + "@my.ntu.ac.uk";
	return email;
}

void Administrator::createCourse(string modules[6], string courseCode, string name, string courseLeader) {
	Database database;

	if (database.createCourse(modules, courseCode, name, courseLeader))
		cout << "[student enrollment successful]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}
void Administrator::editCourse(int courseID,string modules[6], string courseCode, string name, string courseLeader) {
	Database database;
	try {
		database.editCourse(courseID, modules, courseCode, name, courseLeader);
	}
	catch (exception e) {
		cerr << "unable to edit course " << e.what();
	}

}
void Administrator::deleteCourse(string courseCode) {
	Database database;
	try {
		database.deleteCourse(courseCode);
	}
	catch (exception e) {
		cerr << " unable to delete course " << e.what();
	}

}

void Administrator::registerLecturer(string staffID, string firstname, string surname, string department, string email) {
	Database database;
	try {
		database.registerLecturer(assignStaffID(), firstname, surname, department, email);
	}
	catch (exception e) {
		cerr << "unable to register staff memember: " << e.what() << endl;
	}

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
void Administrator::deleteStaff(string staffID) {
	Database db;

	try {
		db.deleteStaff(staffID);
	}
	catch (exception e) {
		cerr << "unable to delete staff account" << e.what() << endl;
	}
}
void Administrator::editStaff(string staffID, string newFirstname, string newSurname, string newDepartment, string newEmail) {
	Database db;
	try {
		db.editStaff(staffID,newFirstname, newSurname, newDepartment, newEmail);
	}
	catch (exception e) {
		cerr << "unable to edit staff account" << e.what() << endl;
	}
}

void Administrator::addRoom(string roomNo, string building, string campusName, string roomType) {
	Database db;
	try {
		db.addRoom(roomNo,building, campusName,roomType);
	}
	catch (exception e) {
		cerr << "unable to add room" << e.what() << endl;
		
	}

}
void Administrator::editRoom(string roomNo, string building, string campusName, string roomType) {
	Database db;
	try {
		db.editRoom(db.getRoomID(roomNo), roomNo, building, campusName, roomType);
	}
	catch (exception e) {
		cerr << "unable to edit room" << e.what() << endl;

	}
}
void Administrator::deleteRoom(string roomNo) {
	Database db;
	try {
		db.deleteRoom(roomNo);
	}
	catch (exception e) {
		cerr << "unable to delete room" << e.what() << endl;

	}
}
void Administrator::displayWholeCampus() {
	Database db;
	try {
		db.displayAllCampusInfo();
	}
	catch (exception e) {
		cerr << "unable to display campus info" << e.what() << endl;

	}
}
void Administrator::displayRoomstatus() {
	Database db;
	try {
		db.displayRoomStatus();
	}
	catch (exception e) {
		cerr << "unable to display room status" << e.what() << endl;

	}
}

void Administrator::createStudentGroup(string name) {
	Database db;
	try {
		
	}
	catch (exception e) {
		cerr << "unable to create student group" << e.what() << endl;

	}
}
void Administrator::assignStudentToGroup(string student_id, string firstname, string surname, string course_code) {
	Database db;
	try {

	}
	catch (exception e) {
		cerr << "unable to assign student to group" << e.what() << endl;

	}
}
