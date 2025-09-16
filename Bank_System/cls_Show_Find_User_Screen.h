#pragma once

#include "clsScreen_Header.h"
class cls_Show_Find_User_Screen : protected clsScreen
{
	static string Read_User_Name()
	{
		return clsInput_Validation<string>::Read_String("\t\t\t\tEnter User Name : ");
	}
	static string Read_Password()
	{
		return clsInput_Validation<string>::Read_String("\t\t\t\tEnter Password  : ");
	}


public:
	static void Show_Find_Screen()
	{
		clsScreen::_DrawScreenHeader("Find User Screen");
		cls_Bank_Users user = cls_Bank_Users::Find_User(Read_User_Name());
		clsScreen::Print_User(user);
	}

};

