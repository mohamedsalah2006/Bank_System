#pragma once

#include "clsScreen_Header.h"
#include <iostream>
#include "clsBank_Client.h"
#include "clsInput_Validation.h"

class cls_Deposite_Screen : protected clsScreen
{

public:

	static void Deposit_Screen()
	{
		clsScreen::_DrawScreenHeader("Deposite Tansaction Screen");

		string account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		while (!clsBank_Client::Is_Client_Exist(account_number))
		{
			account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		}
		clsBank_Client client = clsBank_Client::Find_Client(account_number);
		clsScreen::_Print_Client(client);
		double Amount = clsInput_Validation<double>::Read_Number("\t\t\t\tEnter Deposite Amount : ", "\t\t\t\tInvalid Namber Please Enter Deposite Amount Again : ");
		string ans;
		cout << "Are You Sure You Want Withdraw This Amount [" << Amount << "] (Y-N) : ";
		cin >> ans;
		if (ans == "y" || ans == "Y")
		{
			client.Deposite(Amount);
			cout << "\n\n\t\t\t\tSuccessful Transaction Deposit,New balance = " << client.Account_Balance << endl;

		}
		else
		{
			cout << "\n\n\t\t\t\tOperation Was Cancelled.\n";
		}
	}

};

