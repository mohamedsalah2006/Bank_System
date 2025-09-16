#pragma once

#include<iostream>
#include"clsBank_Client.h"
#include"clsInput_Validation.h"
#include "Util.h"
#include<iomanip>
#include "clsScreen_Header.h"

class cls_Total_Balance_Screen :clsScreen
{
	static void Head_Total_Balance_List(int clients_num)
	{
		clsScreen::_DrawScreenHeader("Clients_List_Header", "(" + to_string(clients_num) + ") " + "Client (s)");

		cout << clsUtil::YELLOW << "\n\t------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(17);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(3) << left << "X";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << "Account Number";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << "Client Name";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << "Balance";
		cout << clsUtil::YELLOW << "\n\t------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
	}
	static void Print_Balance_Record(clsBank_Client client)
	{

		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << client.Account_Number();
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << client.First_Name + " " + client.Last_Name;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << client.Account_Balance << endl;

	}

public:
	static void Show_Balance_List()
	{
		vector <clsBank_Client> Clients = clsBank_Client::Get_Clients_Data_From_File();
		Head_Total_Balance_List(Clients.size());
		int i = 1;
		for (clsBank_Client client : Clients)
		{
			cout << "\t   " << clsUtil::RED << " | " << clsUtil::RESET << setw(3) << left << i;
			Print_Balance_Record(client);
			i++;
		}
		cout << clsUtil::YELLOW << "\n\t   ------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		double Total_Balances = clsBank_Client::Get_Total_Balances();
		cout << "\t\tTotal Balances = " << Total_Balances << endl;
		cout << "\t\t(" << clsUtil::Print_Text_Double_Number(Total_Balances) << ")" << endl;

	}

};



