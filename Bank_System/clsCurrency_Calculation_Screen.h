#pragma once


#include "clsInput_Validation.h"
#include "clsCurrency.h"
#include "clsScreen_Header.h"


class clsCurrency_Calculation_Screen :public clsScreen
{

private:

	static clsCurrency Currency(string massage)
	{
		string Code = clsInput_Validation<string>::Read_String("\t\t\t\t"+massage);
		clsCurrency C = clsCurrency::Find_By_Code(Code);

		while (!clsCurrency::Is_Currency_Exist(Code))
		{
			cout << "\t\t\t\tThis Code Not Exist!\n";
			Code = clsInput_Validation<string>::Read_String("\t\t\t\t" + massage);
			clsCurrency C = clsCurrency::Find_By_Code(Code);
		}
		cout << "\n\n";
		return C;

	}


	static double Currency_Calculator_To_USD(clsCurrency C1, double amount)
	{
		return (amount / C1.Rate());
	}
	static double Currency_Calculator_From_USD(clsCurrency C1, clsCurrency C2, double amount)
	{
		return Currency_Calculator_To_USD(C1, amount) * C2.Rate();
	}

	static void Currency_Calculator()
	{
		char ans = 'y';

		while (ans == 'y' || ans == 'Y')
		{
			clsUtil::reset_screen();
			clsScreen::_DrawScreenHeader("Currency Calculation Screen");

			clsCurrency C1 = Currency("Please Enter Currency1 : ");
			clsCurrency C2 = Currency("Please Enter Currency : ");
			while (C1.Code() == C2.Code())
			{
				cout << "\n\t\t\t\tYou Are Not Make Currency1 = Currency2, try again\n\n";
				clsCurrency C2 = Currency("Currency2");
			}
			double amount = clsInput_Validation<double>::Read_Number("\t\t\t\tPlease Enter Amount To Exchange : ", "\t\t\t\tInvalid Number! , Please Enter Amount To Exchange Again :  ");

			cout << "\n\n\t\t\t\tConverting From:\n\n";

			clsScreen::Print_Currency(C1);
			cout << "\n" << amount << C1.Code() << " = " << Currency_Calculator_To_USD(C1, amount) << " USD\n";

			if (C2.Code() != "USD")
			{
				cout << "\n\t\t\t\tConverting From USD To:\n\n";

				clsScreen::Print_Currency(C2);

				cout << "\n" << amount << " " << C1.Code() << " = " << Currency_Calculator_From_USD(C1, C2, amount) << " " << C2.Code() << "\n\n";

			}
			cout << "\t\t\t\tDo You Want To Perform Another Calculation? Y-N : ";
			cin >> ans;
			
		}
	}


public:


	static void Show_Currency_Calculator_Screen()
	{

		

		
		Currency_Calculator();
	}
};

