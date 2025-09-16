#pragma once

#include <iostream>
#include "clsScreen_Header.h"
#include "clsFind_Currency_Screen.h"
#include "clsInput_Validation.h"



class clsUpdate_Rate_Screen : clsScreen
{
public :

	static void Show_Update_Rate_Screen()
	{
		clsScreen::_DrawScreenHeader("Update Rate Screen");
		clsCurrency C = clsFind_Currency_Screen::Show_Find_Currency_Screen();

		

		while (C.Code() == "USD"||C.Currency_Name()=="United States")
		{
			cout << "\t\t\t\tYou Are Not Allow Update This Currency! Enter Another Currency\n";
			clsCurrency C = clsFind_Currency_Screen::Show_Find_Currency_Screen();
		}

		if(C.Is_Currency_Exist(C.Code()))
		{
			char ans;
			cout << "\t\t\t\tAre You Sure Want To Update The Rate Of Currency : ";
			cin >> ans;
			if (ans == 'y' || ans == 'Y')
			{
				cout << "\n\n\t\t\t\tUpdate Currency Rate : \n\n";
				cout << "\t\t\t\t---------------------------\n";

				double new_rate = clsInput_Validation<double>::Read_Number("\t\t\t\tEnter New Rate : ", "\t\t\t\tInvalid Number! , Enter New Rate Again : ");

				C.Update_Rate(new_rate);

				cout << "\n\t\t\t\tUpdated Successfully :-)\n\n";

				clsScreen::Print_Currency(C);
			}
		}
		else
		{
			cout << "\t\t\t\tThis Currency Not Exist!\n\n";
		}
		
	}
};

