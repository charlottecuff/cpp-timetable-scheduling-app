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
	 
	enum timeOfDay {
		NINE_AM =9,
		TEN_AM =10,
		ELEVEN_AM =11,
		TWELTH_AM =12
	};

	Timetable();
	~Timetable();

public:


	void createTimetable(Course course);

};