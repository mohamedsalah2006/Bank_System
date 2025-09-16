#pragma once

#include "cls_Bank_Users.h"
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"
#include "iomanip"
#include <vector>
class clsShow_User_List_Screen : protected clsScreen
{
	static void Head_User_List()
	{
		clsScreen::_DrawScreenHeader("User List Screen");

		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Client Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << "Phone";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Email";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << "User Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(5) << left << "Password";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(3) << left << "Permission";
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;

	}
	static void Record_User_List(cls_Bank_Users user)
	{
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << user.First_Name + " " + user.Last_Name;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << user.Phone;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << user.Email;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << user.User_Name();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(8) << left << user.Password;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(3) << left << user.Permission;
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;

	}

public:
	static void Show_User_List_Screen()
	{
		vector <cls_Bank_Users> users = cls_Bank_Users::Get_Users_From_File();
		Head_User_List();
		for (cls_Bank_Users user : users)
		{
			Record_User_List(user);
		}

	}


};

