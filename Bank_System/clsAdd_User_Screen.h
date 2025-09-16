#pragma once
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"
#include "cls_Bank_Users.h"
#include "Util.h"

class clsAdd_User_Screen : protected clsScreen
{
private:

	static void Add_User_Screen()
	{
		clsScreen::_DrawScreenHeader("Add User Screen");

		string user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter User Name : ");


		while (cls_Bank_Users::Is_User_Exist(user_name))
		{

			cout << "\n\t\t\t\tUser Name Was Used!\n";
			user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter User Name : ");
		}


		cls_Bank_Users user = cls_Bank_Users::Add_New_User(user_name);
		Read_User_Info(user);



		if (clsInput_Validation<bool>::Are_You_Sure("\t\t\t\tAre You Sure Add This User [Y-N] : "))
		{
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
			cout << "\t\t\t\tAdded User Not Completed!\n";
		}



	}

public:

	static void Show_Add_User_Screen()
	{
		char ans;
		do
		{

			Add_User_Screen();

			cout << "\t\t\t\tDo you want add more User [Y-N] : ";
			cin >> ans;
			clsUtil::reset_screen();
		} while (ans == 'y' || ans == 'Y');

	}
};

