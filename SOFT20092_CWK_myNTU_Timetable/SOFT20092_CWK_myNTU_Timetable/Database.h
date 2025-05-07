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
	int getListOfCourses();
	int getCourseID(string courseCode);


	bool isValidStudentID(string studentID);

	bool isAdmin(string user, string pass);
	bool enrollStudent(string studentID, string firstname, string surname, string DOB, string year, string course);
	bool deleteStudent(string StudentID);
	bool editStudent(string studentID, string newFirstname, string newSurname, string newDOB, string newYear, string newCourse);
	bool studentSearch(string StudentID);
	bool displayAllStudents();

	bool registerLecturer(string staffID, string newFirstname, string newSurname, string newDepartment, string newEmail);
	bool displayAllStaff();
	bool deleteStaff(string staffID);
	bool editStaff(string staffID, string firstname, string surname, string department, string email);

	bool displayCourses();
	bool createCourse(string modules[6], string courseCode, string name, string courseLeader);
	bool editCourse(int courseID, string newModules[6], string newCourseCode, string newName, string newCourseLeader);
	bool deleteCourse(string courseCode);

	bool addRoom(string roomNo, string building,string campusName, string roomType);
	bool getRoomID(string roomNo);
	bool editRoom(int roomID,string newRoomNo, string newBuilding, string newCampusName, string newRoomType);
	bool deleteRoom(string roomNo);
	bool displayAllCampusInfo();
	bool displayRoomStatus();

	bool createStudentGroup(string letter);
	bool assignStudentToGroup(string tableName,string studentID, string firstname, string surname, string courseCode, string studentGroup);

	bool createTimetable(string studentGroup, string classType, string moduleName, string lecturer, string campus, string building, string roomCode, string roomType, string timeSlot, string day);
	bool editTimetable();
	bool deleteTimetable();
	bool displayTimetable();
	
	bool searchTimetable();
};



