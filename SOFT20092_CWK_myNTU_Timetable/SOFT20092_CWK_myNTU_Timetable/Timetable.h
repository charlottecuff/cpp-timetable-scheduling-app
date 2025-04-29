#pragma once

#include "Course.h"

#include <string.h>

using namespace std;

class Timetable{
private:
	enum ClassType {
		Lecture,
		Seminar,
		Lab
	};
	char monday[11], tuesday[11], wednesday[11], thursday[11], friday[11];
	
	Timetable();
	~Timetable();

public:


	void createTimetable(Course course, char monday[11], char tuesday[11],char wednesday[11],char thursday[11], char friday[11]);

};