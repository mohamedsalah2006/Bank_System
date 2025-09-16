#pragma once

#include <iostream>
#include "clsScreen_Header.h"
#include "clsInput_Validation.h"
#include "Util.h"
#include "cls_Show_Find_User_Screen.h"
#include "clsShoe_User_List_Screen.h"
#include "clsAdd_User_Screen.h"
#include "clsDelete_User_Screen.h"
#include "clsUpdade_User.h"

class cls_Show_Manger_Users_Screen : clsScreen
{
private:
	enum EnChoise
	{
		_Users_List = 1,
		_Add_New_User,
		_Delete_User,
		_Update_User,
		_Find_User,
		_Main_Menu,
	};
	static EnChoise _Read_Choise()
	{
		int choise = clsInput_Validation<int>::Read_Number_Between(1, 6, "\t\t\t\tChose what do you want to do ? [1 to 6] : ", "\t\t\t\tInvalid Choise Please Chose what do you want to do ? [1 to 6] : ");
		return (EnChoise)choise;
	}

	static void Users_List()
	{
		clsShow_User_List_Screen::Show_User_List_Screen();
	}
	static void Add_New_User()
	{
		clsAdd_User_Screen::Show_Add_User_Screen();
	}
	static void Delete_User()
	{
		clsDelete_User_Screen::Delete_User_Screen();
	}
	static void Update_User()
	{
		clsUpdate_User::Update_User_Screen();
	}
	static void Find_User()
	{
		cls_Show_Find_User_Screen::Show_Find_Screen();
	}

	static void Go_Back_To_User_Menu_Screen()
	{
		cout << "\n\nPress any key to go to To User Menu Screen...";
		system("pause>0");
		clsUtil::reset_screen();
		Show_Manger_User_Screen();
	}
	static void _Perform_Mean_Menu_Option(EnChoise choise)
	{
		clsUtil::reset_screen();
		switch (choise)
		{
		case cls_Show_Manger_Users_Screen::_Users_List:
			Users_List();
			Go_Back_To_User_Menu_Screen();
			break;
		case cls_Show_Manger_Users_Screen::_Add_New_User:
			Add_New_User();
			Go_Back_To_User_Menu_Screen();
			break;
		case cls_Show_Manger_Users_Screen::_Delete_User:
			Delete_User();
			Go_Back_To_User_Menu_Screen();
			break;
		case cls_Show_Manger_Users_Screen::_Update_User:
			Update_User();
			Go_Back_To_User_Menu_Screen();
			break;
			Go_Back_To_User_Menu_Screen();
		case cls_Show_Manger_Users_Screen::_Find_User:
			Find_User();
			Go_Back_To_User_Menu_Screen();
			break;
		default:
			break;
		}

	}

public:

	static void Show_Manger_User_Screen()

	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::mangerUser))
		{
			cout << "\n\nPress any key to go to manger menu...";
			system("pause>0");
			return;
		}
		clsScreen::_DrawScreenHeader("Manger User Screen");
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t\t\t\tManger User \n";
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t  [1] Show Users List.\n";
		cout << "\t\t\t\t  [2] Add New User.\n";
		cout << "\t\t\t\t  [3] Delete User.\n";
		cout << "\t\t\t\t  [4] Update User.\n";
		cout << "\t\t\t\t  [5] Find User.\n";
		cout << "\t\t\t\t  [6] Main Menu.\n";
		cout << "\t\t\t\t======================================================\n";

		_Perform_Mean_Menu_Option(_Read_Choise());
	}
};

