#pragma once

#include<iostream>
#include "clsScreen_Header.h"
#include "clsClients_List_Screen.h"
#include "clsAdd_New_Clients_Screen.h"
#include "clsDelete_client_Screen.h"
#include "clsUpdate_Client_Screen.h"
#include "clsFind_Client_Screen.h"
#include "cls_Transaction_Menu_Screen.h"
#include "cls_Show_Manger_Users_Screen.h"
#include "Global.h"
#include "clsCheck_Permissions.h"
#include "clsRegistar_Login.h"
#include "clsMain_Menu_Currency.h"



class clsMain_Menu_Screen : protected clsScreen
{
private:
	enum EnChoise
	{
		ShowList = 1,
		Add_Client = 2,
		Delete_Client = 3,
		Update_Client = 4,
		Find_Client = 5,
		Transaction = 6,
		MangerUser = 7,
		Login_Register=8,
		Currency_Exhange=9,
		LogOut = 10,
	};
	static EnChoise _Read_Main_Choice()
	{
		int choice = clsInput_Validation<short>::Read_Number_Between(1, 10, "\t\t\t\tChoose What do you want to do? [1->10] : ", "\t\t\t\tInvalid Choice Please Choose What do you want to do? [1->10] : ");

		return (EnChoise)choice;
	}

	

	static void _Show_List()
	{
		
		clsClients_List_Screen::Show_Clients_List();
	}
	static void _Add_Client()
	{
		
		clsAdd_New_Clients_Screen::Add_New_Clients();
	}
	static void _Delete_Client()
	{
		
		clsDelete_client_Screen::Delete_Client();
	}
	static void _Update_Client()
	{
		clsUpdate_Client_Screen::Update_Client();

	}
	static void _Find_Client()
	{
		
		clsFind_Client_Screen::Find_Client();
	}
	static void _Transaction()
	{
		
		cls_Transaction_Menu_Screen::Show_Transaction_Menu();
	}
	static void _MangerUser()
	{
		
		cls_Show_Manger_Users_Screen::Show_Manger_User_Screen();
	}
	static void _Logout()
	{
		 Current_User = cls_Bank_Users::Find_User("", "");
	}
	static void _Login_Register()
	{
		clsRegister_Login::Show_Register_Login_Screen();
	}
	static void _Currency_Exhange()
	{
		clsMain_Menu_Currency::Show_Currency_List();
	}
	static void _Go_Back_To_Manger_Menu()
	{
		cout << "\n\nPress any key to go to manger menu...";
		system("pause>0");
		clsUtil::reset_screen();
		Show_Main_Menu_Screen();
	}


	static void Perform_Mean_Menu_Option(EnChoise choice)
	{
		clsUtil::reset_screen();
		switch (choice)
		{
		case clsMain_Menu_Screen::ShowList:

			_Show_List();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Add_Client:

			_Add_Client();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Delete_Client:

			_Delete_Client();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Update_Client:

			_Update_Client();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Find_Client:

			_Find_Client();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Transaction:

			_Transaction();
			Show_Main_Menu_Screen();
			break;
		case clsMain_Menu_Screen::MangerUser:

			_MangerUser();
			Show_Main_Menu_Screen();
			break;
		case clsMain_Menu_Screen::Login_Register:

			_Login_Register();
			_Go_Back_To_Manger_Menu();
			break;
		case clsMain_Menu_Screen::Currency_Exhange:

			_Currency_Exhange();
			Show_Main_Menu_Screen();
			break;
		case clsMain_Menu_Screen::LogOut:
			_Logout();
			
			break;
		default:
			break;
		}
	}













public:
	static void Show_Main_Menu_Screen()
	{
		clsUtil::reset_screen();
		clsScreen::_DrawScreenHeader("Main Screen");

		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t\t\t\tMain Menu \n";
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t  [1] Show Client List.\n";
		cout << "\t\t\t\t  [2] Add New Client.\n";
		cout << "\t\t\t\t  [3] Delete Client.\n";
		cout << "\t\t\t\t  [4] Update Client.\n";
		cout << "\t\t\t\t  [5] Find Client.\n";
		cout << "\t\t\t\t  [6] Transaction.\n";
		cout << "\t\t\t\t  [7] Manger User.\n";
		cout << "\t\t\t\t  [8] Login Register.\n";
		cout << "\t\t\t\t  [9] Currency Exhange.\n";
		cout << "\t\t\t\t  [10] LogOut.\n";
		cout << "\t\t\t\t======================================================\n";


		Perform_Mean_Menu_Option(_Read_Main_Choice());
	}
};

