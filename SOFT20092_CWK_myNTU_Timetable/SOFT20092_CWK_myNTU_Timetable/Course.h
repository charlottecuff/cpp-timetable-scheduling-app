#pragma once

#include <string>

using namespace std;

class Course {
private:
	string modules[6];
	string courseCode;
	string name, courseLeader;

public:
	Course();
	~Course();

	void createCourse(string modules[6], string courseCode, string name, string courseLeader);
	void createTimetable(string modules[6], string courseCode, string name);
};

