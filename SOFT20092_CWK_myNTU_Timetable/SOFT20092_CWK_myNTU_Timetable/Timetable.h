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

	enum daysOfTheWeek {
		monday, 
		tuesday, 
		wedensday,
		thursday,
		friday,
		saturday,
		sunday
	};

	Timetable();
	~Timetable();

public:


	void createTimetable(Course course);

};