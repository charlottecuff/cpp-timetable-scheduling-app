#pragma once
class UI
{
	int userAccountType;
public:
	UI();
	~UI();
	//getters:
	int getUserAccountType();

	void loginMenu();
	void adminMenu();
};

