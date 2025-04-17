#include "Student.h"

#include <iostream>

using namespace std;

Student::Student() {

}
Student::Student(string firstname, string surname, string course, int day, int month, int year) :studentID(), username(), password() {
	this->firstName = firstname;
	this->surname = surname;
	this->course = course;
	this->day = day;
	this->month = month;
	this->year = year;
}
Student::~Student() {

}

//getters:
string Student::getUsername() {
	return username;
}
string Student::getPassword() {
	return password;
}
string Student::getSurname() {
	return surname;
}
string Student::getDOB() {
	return dob;
}

//setters:
void Student::setDOB(int day, int month, int year) {
	dob = to_string(day) + '-' + to_string(month) + '-' + to_string(year);
}
void Student::setStudentID(string ID) {
	studentID = ID;
}

void Student::ShowTimeTable(string studentID, string course) {
	//TODO::
}