#pragma once

#include <iostream>
#include "clsCurrency.h"
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"


class clsFind_Currency_Screen:clsScreen
{

public:
	static clsCurrency Show_Find_Currency_Screen()
	{
		

		int choice = clsInput_Validation<int>::Read_Number_Between(1, 2, "\t\t\t\tFind By [1] Code or [2] Country : ", "Find By [1] Code or [2] Country : ");

		if (choice == 1)
		{
			string code = clsInput_Validation<string>::Read_String("\n\t\t\t\tPlease Enter Currency Code  : ");
			clsCurrency C = clsCurrency::Find_By_Code(code);

			clsScreen::Print_Currency(C);

			return C;
		}
		else
		{
			string country = clsInput_Validation<string>::Read_String("\n\t\t\t\tPlease Enter Country Name : ");
			clsCurrency C = clsCurrency::Find_By_Country(country);

			clsScreen::Print_Currency(C);

			return C;
		}

	}
};

