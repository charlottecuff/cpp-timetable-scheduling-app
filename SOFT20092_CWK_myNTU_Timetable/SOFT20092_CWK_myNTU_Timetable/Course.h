#pragma once

#include <string>

using namespace std;

class Course {
private:
	string modules[6];
	string courseCode, name, courseLeader;

public:
	Course();
	~Course();

};

