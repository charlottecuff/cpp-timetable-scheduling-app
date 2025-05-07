#pragma once

#include <string>

using namespace std;
class UI
{
	int userAccountType;
public:
	UI();
	~UI();
	//getters:
	int getUserAccountType();
	void setUserAccountType(int newUserAccountType);


	void loginMenu();
	void studentStaffLogin();
	void adminLogin();
	void logout();

	//admin UI
	int adminMainMenu();
	void adminStudentMenu();
	void adminCourseMenu();
	void adminStaffMenu();
	void adminCampusMenu();
	void adminTimetableMenu();


	// admin student UI features:
	void studentSearchUI();
	void enrollStudentUI();
	void createStudentGroup(); //TODO:
	void assignStudentToGroup(); //TODO:
	void deleteStudentAccUI();  
	void editStudentAccUI();
	void displayAllStudentsUI();

	// admin lecturer UI features:
	void registerLecturerUI();
	void displayAllStaffUI();
	void editStaffUI();
	void deleteStaffUI();
	
	//admin course UI
	void createCourseUI(); 
	void displayAllCoursesUI();
	void deleteCourseUI();
	void editCourseUI();

	// admin campus info UI
	void addRoomUI();
	void editRoomUI();
	void deleteRoomUI();
	void displayWholeCampusUI();
	void displayRoomStatusUI();
	
	// admin timetable UI
	void createTimetableUI(); //TODO:
	void editTimetableUI();
	void deleteTimetableUI();
	void createStudentGroupUI();
	void deleteStudentGroupUI();
	void editStudentGroupUI();


	//studentUI
	void studentMenu();

	//user input checks
	bool isOnlyLetters(string input);
	bool isValidYr(string intput);
	bool isValidDOB(string day, string month, string year, char dash);
	bool isValidCourse(string input); //TODO: check against the uni course table DB
};

