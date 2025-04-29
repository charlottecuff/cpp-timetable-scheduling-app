#include "Timetable.h"
#include "Database.h"

#include <string>
 
using namespace std;

Timetable::Timetable() {

}
Timetable::~Timetable() {

}

void Timetable::createTimetable(Course course, char monday[11], char tuesday[11], char wednesday[11], char thursday[11], char friday[11]) {
	Database database;

	if (database.createTimetable())
		cout << "[successfully signed in]" << endl;
	else
		cout << "[unsuccessful] " << endl;

}