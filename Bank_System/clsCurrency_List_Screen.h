#pragma once
#include <iostream>
#include "Util.h"
#include "clsCurrency.h"
#include "clsScreen_Header.h"
#include <iomanip>

class clsCurrency_List_Screen:clsScreen
{

private:
	static void Print_Screen_Header()
	{
		clsScreen::_DrawScreenHeader("Currencies List Screen");
		cout << clsUtil::YELLOW << "\n\t   -------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << "Country Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "Code";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(40) << left << "Currency Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(14) << left << "Rate (1$)" << clsUtil::RED << "| " << clsUtil::RESET;
		cout << clsUtil::YELLOW << "\n\t   =======================================================================================================\n" << clsUtil::RESET;
		                                   
	}
	static void Print_Currency_Record(clsCurrency C)
	{
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << C.Country_Name();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << C.Code();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(40) << left << C.Currency_Name();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(14) << left << C.Rate() << clsUtil::RED << "| " << clsUtil::RESET;
		cout << clsUtil::YELLOW << "\n\t   -------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
	}

public:

	static void Show_Currency_List()
	{
		vector <clsCurrency> C = clsCurrency::Get_Currency_From_File();

		Print_Screen_Header();

		for (clsCurrency c : C)
		{
			Print_Currency_Record(c);
		}
	}
};

