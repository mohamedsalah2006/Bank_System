#pragma once
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"
#include "cls_Bank_Users.h"
#include "Util.h"

class clsDelete_User_Screen :protected clsScreen
{
public:

	static void Delete_User_Screen()
	{
		clsScreen::_DrawScreenHeader("Delete Screen");

		string user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		while (clsBank_Client::Is_Client_Exist(user_name))
		{
			clsUtil::reset_screen();
			cout << "\t\t\t\tUser Name [" << user_name << "] Not Fount try again\n";
			user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		}

		cls_Bank_Users user = cls_Bank_Users::Find_User(user_name);
		clsScreen::Print_User(user);




		if (clsInput_Validation<bool>::Are_You_Sure("\t\t\t\tAre You Sure Delete This Client [Y-N] : "))
		{
			user.Delete_User();

			cls_Bank_Users::enSave_Result Save_Result;
			Save_Result = user.Save_User();
			switch (Save_Result)
			{
			case cls_Bank_Users::enSave_Result::svFaild_Empty_Object:
				cout << "\n\t\t\t\tError Account Was Not Saved Because It 's Empty!\n";
				break;
			case cls_Bank_Users::enSave_Result::svSucceeded:
				cout << "\n\t\t\t\tAccount Added Succesful :-)\n";
				Print_User(user);
				break;
			default:
				break;
			}

		}
		else
		{
			cout << "\t\t\t\tDeleted Not Completed!\n";
		}
		clsScreen::Print_User(user);
	}

};

