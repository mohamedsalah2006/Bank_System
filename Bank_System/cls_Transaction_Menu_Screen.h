#pragma once

#include "clsScreen_Header.h"
#include <iostream>
#include "clsMain_Menu_Screen.h"
#include "cls_Total_Balance_Screen.h"
#include "cls_Deposite_Screen.h"
#include "cls_Withdraw_Screen.h"
#include "clsTransfer.h"



class cls_Transaction_Menu_Screen :protected clsScreen
{
private:

	enum _EnChoise
	{
		_Deposite = 1,
		_Withdraw,
		_Total_Balance,
		_Transfer,
		_Login_Transfer,
		_Main_Menu,
		
	};
	static _EnChoise _Read_Transaction_Choice()
	{
		int choice = clsInput_Validation<char>::Read_Number_Between(1, 6, "\t\t\t\tChoose What do you want to do? [1->6] : ", "\t\t\t\tInvalid Choice Please Choose What do you want to do? [1->6] : ");

		return (_EnChoise)choice;
	}

	static void Deposite()
	{
		cls_Deposite_Screen::Deposit_Screen();
	}
	static void Withdraw()
	{
		cls_Withdraw_Screen::Withdraw_Screen();
	}
	static void Total_Balance()
	{
		cls_Total_Balance_Screen::Show_Balance_List();
	}
	static void Transfer()
	{
		clsTransfer::Show_Transfer_Screen();
	}
	static void Login_Transfer()
	{
		clsTransfer::Show_Transfer_List();
	}



	static void Perform_Transaction_Menu_Option(_EnChoise choise)
	{
		clsUtil::reset_screen();
		switch (choise)
		{
		case cls_Transaction_Menu_Screen::_Deposite:

			Deposite();
			_Go_Back_To_Transaction_Menu();

			break;
		case cls_Transaction_Menu_Screen::_Withdraw:

			Withdraw();
			_Go_Back_To_Transaction_Menu();
			break;
		case cls_Transaction_Menu_Screen::_Total_Balance:

			Total_Balance();
			_Go_Back_To_Transaction_Menu();
			break;
		case cls_Transaction_Menu_Screen::_Transfer:

			Transfer();
			_Go_Back_To_Transaction_Menu();
			break;
		case cls_Transaction_Menu_Screen::_Login_Transfer:

			Login_Transfer();
			_Go_Back_To_Transaction_Menu();
			break;
		case cls_Transaction_Menu_Screen::_Main_Menu:


			break;
		default:
			break;
		}

	}

	static void _Go_Back_To_Transaction_Menu()
	{
		cout << "\n\nPress any key to go to Transaction menu...";
		system("pause>0");
		clsUtil::reset_screen();
		Show_Transaction_Menu();
	}


public:

	static void Show_Transaction_Menu()
	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::transaction))
		{
			cout << "\n\nPress any key to go to manger menu...";
			system("pause>0");
			return;
		}
		clsScreen::_DrawScreenHeader("Transaction Screen");
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t\t\t\tTransaction Menu Screen\n";
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t  [1] Deposit.\n";
		cout << "\t\t\t\t  [2] Withdraw.\n";
		cout << "\t\t\t\t  [3] Total Balance.\n";
		cout << "\t\t\t\t  [4] Transfer.\n";
		cout << "\t\t\t\t  [5] Login Transfer.\n";
		cout << "\t\t\t\t  [6] Main Menu.\n";
		cout << "\t\t\t\t======================================================\n";
		Perform_Transaction_Menu_Option(_Read_Transaction_Choice());
	}


};
