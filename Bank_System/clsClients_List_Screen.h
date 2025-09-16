#pragma once

#include<iostream>
#include"clsBank_Client.h"

#include "Util.h"
#include<iomanip>
#include "clsScreen_Header.h"

class clsClients_List_Screen : protected clsScreen
{
private:

	static void Head_Clients_List(int clients_num)
	{
		clsScreen::_DrawScreenHeader("Clients_List_Header", "(" + to_string(clients_num) + ") " + "Client (s)");

		cout << clsUtil::YELLOW << "\n\t------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << "Account Number";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Client Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << "Phone";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Email";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "PIN Code";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << "Balance";
		cout << clsUtil::YELLOW << "\n\t------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
	}
	static void Print_Client_Record(clsBank_Client client)
	{

		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << client.Account_Number();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << client.First_Name + " " + client.Last_Name;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << client.Phone;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << client.Email;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << client.PIN_Code;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << client.Account_Balance << endl;

	}
public:
	static void Show_Clients_List()
	{
		if (!Check_Access_Right(cls_Bank_Users::EnPermission::showList))
		{
			return;
		}

		vector <clsBank_Client> Clients = clsBank_Client::Get_Clients_Data_From_File();
		Head_Clients_List(Clients.size());

		for (clsBank_Client client : Clients)
		{
			cout << setw(16);
			Print_Client_Record(client);
		}
		cout << clsUtil::YELLOW << "\n\t------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
	}

};

