#pragma once

#include <iostream>
#include "clsScreen_Header.h"
#include "Util.h"
#include "clsInput_Validation.h"
#include "clsCurrency_List_Screen.h"
#include "clsFind_Currency_Screen.h"
#include "clsUpdate_Rate_Screen.h"
#include "clsCurrency_Calculation_Screen.h"

class clsMain_Menu_Currency : clsScreen
{
	enum EnChoice
	{
		_List_Currency=1,
		_Find_Currency,
		_Update_Rate,
		_Currency_Calculator,

	};

	static EnChoice Read_Choice()
	{
		int choice = clsInput_Validation<short>::Read_Number_Between(1, 5, "\t\t\t\tChoose What do you want to do? [1->5] : ", "\t\t\t\tInvalid Choise Plaese Choose What do you want to do? [1->5] : ");

		return (EnChoice)choice;
	}

	static void List_Currency()
	{
		clsCurrency_List_Screen::Show_Currency_List();
	}
	static void Find_Currency()
	{
		clsScreen::_DrawScreenHeader("Find Currency Screen");
		clsFind_Currency_Screen::Show_Find_Currency_Screen();
	}
	static void Update_Rate()
	{
		clsUpdate_Rate_Screen::Show_Update_Rate_Screen();
	}
	static void Currency_Calculator()
	{
		clsCurrency_Calculation_Screen::Show_Currency_Calculator_Screen();
	}

	static void Go_Back_To_Currency_Menu()
	{
		cout << "\n\nPress any key to go to currency menu...";
		system("pause>0");
		clsUtil::reset_screen();
		Show_Currency_List();
	}

	static void Perform_Transaction_Menu_Option(EnChoice choice)
	{
		clsUtil::reset_screen();


		switch (choice)
		{
		case clsMain_Menu_Currency::_List_Currency:
			List_Currency();
			Go_Back_To_Currency_Menu();
			break;
		case clsMain_Menu_Currency::_Find_Currency:
			Find_Currency();
			Go_Back_To_Currency_Menu();
			break;
		case clsMain_Menu_Currency::_Update_Rate:
			Update_Rate();
			Go_Back_To_Currency_Menu();
			break;
		case clsMain_Menu_Currency::_Currency_Calculator:
			Currency_Calculator();
			Go_Back_To_Currency_Menu();
			break;
		default:
			break;
		}
		
	}

public:

	static void Show_Currency_List()
	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::Currancey))
		{
			cout << "\n\nPress any key to go to manger menu...";
			system("pause>0");
			return;
		}



		clsScreen::_DrawScreenHeader("Currency Exhange Main Menu Screen");
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t\t\t\tCurrency Exhange Menu \n";
		cout << "\t\t\t\t======================================================\n";
		cout << "\t\t\t\t  [1] List Currency.\n";
		cout << "\t\t\t\t  [2] Find Currency.\n";
		cout << "\t\t\t\t  [3] Update Rate.\n";
		cout << "\t\t\t\t  [4] Currency Calculator.\n";
		cout << "\t\t\t\t  [5] Main Menu.\n";
		cout << "\t\t\t\t======================================================\n";

		Perform_Transaction_Menu_Option(Read_Choice());
	}
};

