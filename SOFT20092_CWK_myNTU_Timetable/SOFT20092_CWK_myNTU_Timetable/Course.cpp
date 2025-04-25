#include "Course.h"
#include "database.h"

#include <iostream>

using namespace std;

Course::Course() {
}
Course::~Course() {
}

void Course::createCourse(string modules[6], string courseCode, string name, string courseLeader) {
	Database database;

	if (database.createCourse(modules, courseCode, name, courseLeader))
		cout << "[successfully created course]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}
