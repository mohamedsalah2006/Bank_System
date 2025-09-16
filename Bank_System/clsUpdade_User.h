#pragma once
#include "clsScreen_Header.h"
#include "cls_Bank_Users.h"
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"


class clsUpdate_User : clsScreen
{
public:
	static void Update_User_Screen()
	{
		clsScreen::_DrawScreenHeader("Update Screen");

		string user_name;
		user_name = clsInput_Validation<string > ::Read_String("\t\t\t\tEnter User Name : ");

		while (!cls_Bank_Users::Is_User_Exist(user_name))
		{
			cout << "\t\t\t\tUser Name Not Found Try Again\n";
			user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter User Name : ");
		}
		cls_Bank_Users user = cls_Bank_Users::Find_User(user_name);
		Print_User(user);
		Read_User_Info(user);

		char ans;
		cout << "\t\t\t\tAre You Sure Update This Client [Y-N] : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
		{
			cls_Bank_Users::enSave_Result save_result;
			save_result = user.Save_User();
			switch (save_result)
			{
			case cls_Bank_Users::enSave_Result::svFaild_Empty_Object:
				cout << "\nError Account Was Not Saved Because It 's Empty!\n";
				break;
			case cls_Bank_Users::enSave_Result::svSucceeded:
				cout << "\nAccount Update Succesful :-)\n";
				Print_User(user);
				break;
			default:
				break;
			}
		}
		else
		{
			cout << "\t\t\t\tUpdating User Not Complated\n";
		}



	}

};

