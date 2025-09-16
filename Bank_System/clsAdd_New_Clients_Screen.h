#pragma once

#include<iostream>
#include"clsBank_Client.h"
#include"clsInput_Validation.h"
#include "Util.h"
#include<iomanip>
#include "clsScreen_Header.h"

class clsAdd_New_Clients_Screen : protected clsScreen
{
private:


	static void Add_New_Client()
	{
		string account_number;

		account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		while (clsBank_Client::Is_Client_Exist(account_number))
		{
			cout << "\nThis Account Number [" << account_number << "] is found\n\n";

			account_number = clsInput_Validation<string>::Read_String("Enter Account Number : ");
		}

		clsBank_Client client = clsBank_Client::Add_New_Client(account_number);
		Read_Client_Info(client);


		clsBank_Client::enSave_Result Save_Result;

		Save_Result = client.Save_Client();

		switch (Save_Result)
		{
		case clsBank_Client::enSave_Result::svFaild_Empty_Object:
			cout << "\n\t\t\t\tError Account Was Not Saved Because It 's Empty!\n";
			break;
		case clsBank_Client::enSave_Result::svSucceeded:
			cout << "\n\t\t\t\tAccount Added Succesful :-)\n";
			_Print_Client(client);
			break;
		default:
			break;
		}

	}
public:


	static void Add_New_Clients()
	{

		if (!Check_Access_Right(cls_Bank_Users::EnPermission::addClient))
		{
			return;
		}

		char ans;
		do
		{
			clsUtil::reset_screen();
			clsScreen::_DrawScreenHeader("Add New Clients");
			Add_New_Client();


			cout << "\n\t\t\t\tDo You Want Add More Clients [Y-N] : ";
			cin >> ans;

		} while (ans == 'y' || ans == 'Y');
	}
};

