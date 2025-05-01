#pragma once
#include <iostream>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/prepared_statement.h>

using namespace std;
using namespace sql;

class Database {
public:
	Database();
	~Database();
	int connectToDatabase();

	bool userLogin(string user, string pass);
	bool userLogout();
	bool signUp(string user, string pass);

	bool isValidStudentID(string studentID);

	bool isAdmin(string user, string pass);
	bool enrollStudent(string studentID, string firstname, string surname, string DOB, string year, string course);
	bool deleteStudent(string StudentID);
	bool editStudent(string studentID, string newFirstname, string newSurname, string newDOB, string newYear, string newCourse);
	bool studentSearch(string StudentID);

	bool registerLecturer(string staffID, string firstname, string surname, string department, string email);

	bool getListOfCourse();
	bool createCourse(string modules[6], string courseCode, string name, string courseLeader);

	bool createTimetable();
};



