#pragma once

#include "clsScreen_Header.h"
#include "cls_Bank_Users.h"
#include "clsInput_Validation.h"
#include "clsMain_Menu_Screen.h"
#include "Global.h"
#include "clsRegistar_Login.h"



class clsLoginScreen :clsScreen
{

	static bool User_Exist_By_UserName_and_Password()
	{
		int Trials = 3;
		bool Is_Faild = 0;
		do
		{
			if (Trials == 0)
			{
				cout << "\n\n\t\t\t\tYour Are Locked After 3 Trials\n";
				return 0;
			}

			if (Is_Faild)
			{
				cout << "\n\n\t\t\t\tUser Name Or Password Is Wrong Please You Have[" << Trials << "] Trials To Login.\n\n";
			}

			string user_name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Your User Name : ");
			string password = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Your Password : ");

			Current_User = cls_Bank_Users::Find_User(user_name, password);

			Is_Faild = Current_User.Is_Empty();
			Trials--;
		} while (Is_Faild);
		clsRegister_Login::Registar_Login();
		return 1;
	}

public:
	static bool LogIn()
	{

		clsScreen::_DrawScreenHeader("Login Screen");

		if (User_Exist_By_UserName_and_Password())
		{
			clsMain_Menu_Screen::Show_Main_Menu_Screen();
			return 1;
		}
		return 0;
	}


};

