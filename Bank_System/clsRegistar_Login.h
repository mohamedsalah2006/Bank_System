#pragma once


#include "cls_Bank_Users.h"
#include "clsString.h"
#include <iostream>
#include <vector>
#include "Global.h"

class clsRegister_Login : clsScreen
{
	string _Date;
	string _Full_Name;
	string _User_Name;
	string _Permissions;


	static clsRegister_Login Convert_Line_To_Record(string line,string sepr)
	{
		vector <string> VSplit;
		VSplit = clsString::Split(line, sepr);

		return clsRegister_Login(VSplit[0], VSplit[1], VSplit[2], VSplit[3]);
	}
	static vector < clsRegister_Login> Fill_Vector_From_File(string file_name, string sepr)
	{
		vector < clsRegister_Login> Users;
		fstream File;
		File.open(file_name, ios::in);
		if (File.is_open())
		{
			string line;
			while (getline(File, line))
			{
				Users.push_back(Convert_Line_To_Record(line, sepr));

			}
			File.close();
		}
		return Users;

	}



	static void Register_Login_Header()
	{
		clsScreen::_DrawScreenHeader("Register Login Screen");

		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << "Date - Time";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Full Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << "User Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(3) << left << "Permission";
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;

	}
	static void Show_Register_Login_Record(clsRegister_Login user)
	{
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << user._Date;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << user._Full_Name;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << user._User_Name;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(3) << left << user._Permissions;
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;


	}

public :

	/*void Set_Date(string Date)
	{
		_Date = Date;
	}
	string Get_Date()
	{
		return _Date;
	}
	__declspec(property(get = Get_Date, put = Set_Date))string Date;

	void Set_Full_Name(string Full_Name)
	{
		_Full_Name = Full_Name;
	}
	string Get_Full_Name()
	{
		return _Full_Name;
	}
	__declspec(property(get = Get_Full_Name, put = Set_Full_Name))string Full_Name;

	void Set_User_Name(string User_Name)
	{
		_User_Name = User_Name;
	}
	string Get_User_Name()
	{
		return _User_Name;
	}
	__declspec(property(get = Get_User_Name, put = Set_User_Name))string User_Name;

	void Set_Permissions(string Permissions)
	{
		_Permissions = Permissions;
	}
	string Get_Permissions()
	{
		return _Permissions;
	}
	__declspec(property(get = Get_Permissions, put = Set_Permissions))string Permissions;*/

	clsRegister_Login(string Date, string Full_Name, string User_Name, string Permissions)
	{
		_Date = Date;
		_Full_Name = Full_Name;
		_User_Name = User_Name;
		_Permissions = Permissions;
	}

	static void Registar_Login()
	{
		clsDate date;

		string full_name =Current_User. First_Name + " " + Current_User.Last_Name;

		fstream File;
		File.open("Registar_Login.txt", ios::out | ios::app);
		if (File.is_open())
		{
			File << date.Get_String_Full_System_Time_Date_H_S_M_D_M_Y() + " *** " + full_name + " *** " + Current_User.User_Name() + " *** " + to_string(Current_User.Permission) + "\n";
		}

	}

	static void Show_Register_Login_Screen()
	{
		
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::RegisterLogin))
		{
			return;
		}

		vector < clsRegister_Login> Users = Fill_Vector_From_File("Register_Login.txt", "***");

		Register_Login_Header();

		for (clsRegister_Login user : Users)
		{
			Show_Register_Login_Record(user);
		}

	}
	
};