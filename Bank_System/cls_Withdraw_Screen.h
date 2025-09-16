#pragma once
#include <iostream>
#include "clsBank_Client.h"
#include "clsInput_Validation.h"
#include "clsScreen_Header.h"

class cls_Withdraw_Screen :protected clsScreen
{

public:

	static void Withdraw_Screen()
	{
		clsScreen::_DrawScreenHeader("Withdraw Transaction Screen");
		string account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		while (!clsBank_Client::Is_Client_Exist(account_number))
		{
			account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		}
		clsBank_Client client = clsBank_Client::Find_Client(account_number);
		clsScreen::_Print_Client(client);

		double Amount = clsInput_Validation<double>::Read_Number("\n\t\t\t\tEnter Withdraw Amount : ", "\t\t\t\tInvalid Namber Please Enter Withdray Amount Again : ");
		while (client.Account_Balance < Amount)
		{
			Amount = clsInput_Validation<double>::Read_Number("\n\t\t\t\tInvalid Transaction,Withdraw > Balance! Enter Withdraw Amount Again : ", "\t\t\t\tInvalid Namber Please Enter Withdraw Amount Again : ");

		}


		char ans;
		cout << "\t\t\t\tAre You Sure You Want Withdraw This Amount [" << Amount << "] (Y-N) : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
		{
			client.Withdraw(Amount);
			cout << "\n\n\t\t\t\tSuccessful Transaction Withdraw,New balance = " << client.Account_Balance << endl;
		}
		else
		{
			cout << "\t\t\t\tOperation Was Cancelled.";
		}
	}
};

