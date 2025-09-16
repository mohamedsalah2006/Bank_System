#pragma once

#include<iostream>
#include"clsBank_Client.h"
#include"clsInput_Validation.h"
#include "Util.h"
#include<iomanip>
#include "clsScreen_Header.h"
#include "clsBackUp_Deleted_Clients.h"
#include "Util.h"


class clsDelete_client_Screen : protected clsScreen
{

private:





public:

	static void Delete_Client()
	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::deletClient))
		{
			return;
		}

		clsScreen::_DrawScreenHeader("Delete Client Screen");

		string account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		while (!clsBank_Client::Is_Client_Exist(account_number))
		{
			clsUtil::reset_screen();
			cout << "\n\t\t\t\tThis Account Number [" << account_number << "] Not found\n\n";
			account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Account Number : ");
		}
		clsBank_Client client = clsBank_Client::Find_Client(account_number);
		_Print_Client(client);



		if (clsInput_Validation<string>::Are_You_Sure("\t\t\t\tDo you want to save a backup of the current account [Y-N] : "))
		{
			clsBackUp_Deleted_Clients::Uploud_Client_To_BackUP_File(client);

		}

		clsBank_Client::enSave_Result Save_Result;


		if (clsInput_Validation<string>::Are_You_Sure("\t\t\t\tAre You Sure Update Client [Y-N] : "))
		{

			client.Delete_Client();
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

