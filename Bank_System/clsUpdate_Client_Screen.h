#pragma once

#include<iostream>
#include"clsBank_Client.h"
#include"clsInput_Validation.h"
#include "Util.h"
#include<iomanip>
#include "clsScreen_Header.h"

class clsUpdate_Client_Screen : protected clsScreen
{
private:


public:
	static void Update_Client()
	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::updateClient))
		{
			return;
		}

		clsScreen::_DrawScreenHeader("Update Client Screen");

		string account_number = "";
		account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number To Update : ");

		while (!clsBank_Client::Is_Client_Exist(account_number))
		{
			cout << "\n\t\t\t\tThis Account Number [" << account_number << "] Not found\n\n";
			account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number To Update : ");
		}

		clsBank_Client client = clsBank_Client::Find_Client(account_number);
		_Print_Client(client);



		Read_Client_Info(client);

		clsBank_Client::enSave_Result Save_Result;

		if (clsInput_Validation<bool>::Are_You_Sure("\t\t\t\tAre You Sure Update Client [Y-N] : "))
		{


			Save_Result = client.Save_Client();

			switch (Save_Result)
			{
			case clsBank_Client::enSave_Result::svFaild_Empty_Object:
				cout << "\n\t\t\t\tError Account Was Not Saved Because It 's Empty!\n";
				break;
			case clsBank_Client::enSave_Result::svSucceeded:
				cout << "\n\t\t\t\tAccount Update Succesful :-)\n";
				_Print_Client(client);
				break;
			default:
				break;
			}
		}
		else
		{
			cout << "\n\t\t\t\tAccount Not Updated \n";
		}


	}

};

