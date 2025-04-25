#pragma once
#include  "User.h"

#include <string.h>

using namespace std;

class Lecturer :
	public User 
{
private:
	string staffID, firstname, surname, department, email;

public:
	Lecturer();
	~Lecturer();

	string assignStaffID();
};