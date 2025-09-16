#pragma once

#include "cls_Bank_Users.h"
#include "clsScreen_Header.h"
#include "clsBank_Client.h"
#include "clsInput_Validation.h"
#include "Util.h"
#include <fstream>
#include "clsDate.h"
#include "Global.h"
#include <vector>



class clsTransfer : clsScreen
{

	static void _Short_Client_Card(clsBank_Client client)
	{
		cout << "\n\t\t\t\t--------------------- Client Card ---------------------\n";
	
		cout << "\t\t\t\tFull Name       : " << client.First_Name << " " << client.Last_Name << endl;
		cout << "\t\t\t\tAccount Number  : " << client.Account_Number() << endl;
		cout << "\t\t\t\tAccount Balance : " << client.Account_Balance << endl;

		cout << "\n\t\t\t\t------------------------------------------------------\n";
	}
	static clsBank_Client _Client_Transfer(string transfer_Tybe,string account_number2="")
	{
		
		

		string account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter The Account Number To Transfer " + transfer_Tybe + " : ");
		
		while (account_number== account_number2)
		{
			cout << "\n\t\t\t\tYou Can Not Transfer From And To The Same Account.try again\n";
			account_number = clsInput_Validation<string>::Read_String("\t\t\t\tEnter The Account Number To Transfer " + transfer_Tybe + " : ");
		}
		
		clsBank_Client client = clsBank_Client::Find_Client(account_number);

		while (client.IsEmpty())
		{
			cout << "\nAccount Number [" << account_number << "] Not Found! Try Again.\n";
			client = clsBank_Client::Find_Client(clsInput_Validation<string>::Read_String("\t\t\t\tEnter The Account Number To Transfer From : "));
		}
		_Short_Client_Card(client);

		return client;
	}
	static void _Transfer_Log(string line)
	{
		fstream File;
		File.open("Transfer_Log.txt", ios::out | ios::app);

		if (File.is_open())
		{
			File << line << endl;
		}
	}
	

	struct stTransfer_Log_Records
	{
		string _Date;
		string _S_Account;
		string D_Account;
		double _Amount;
		double _S_Balance;
		double _D_Balance;
		string _User;
	};
	static stTransfer_Log_Records Convert_Line_To_Record(string line, string sepr)
	{

		vector <string> VSplit;
		VSplit = clsString::Split(line, sepr);

		stTransfer_Log_Records Record;

		Record._Date = VSplit[0];
		Record._S_Account = VSplit[1];
		Record.D_Account = VSplit[2];
		Record._Amount = stod(VSplit[3]);
		Record._S_Balance = stod(VSplit[4]);
		Record._D_Balance = stod(VSplit[5]);
		Record._User = VSplit[6];

		return Record;

	}
	static vector < stTransfer_Log_Records> Fill_Vector_From_File(string file_name, string sepr)
	{
		vector < stTransfer_Log_Records> Info;
		fstream File;
		File.open(file_name, ios::in);
		if (File.is_open())
		{
			string line;
			while (getline(File, line))
			{
				Info.push_back(Convert_Line_To_Record(line, sepr));

			}
			File.close();
		}
		return Info;

	}

	static void Transfer_Login_Header()
	{
		clsScreen::_DrawScreenHeader("Transfer Login Screen");

		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << "Date - Time";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "S Account";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "D Account";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "Amount";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "S Balance";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "D Balance";
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << "User Name";
	
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;

	}
	static void Show_Transfer_Login_Record(stTransfer_Log_Records info)
	{
		cout << setw(16);
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(30) << left << info._Date;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info._S_Account;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info.D_Account;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info._Amount;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info._S_Balance;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info._D_Balance;
		cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << info._User;
		cout << clsUtil::YELLOW << "\n\t-------------------------------------------------------------------------------------------------------\n" << clsUtil::RESET;


	}


public:



	static void Show_Transfer_Screen()
	{
		clsScreen::_DrawScreenHeader("Show Transfer Screen");
		cout << "\t\t\t\t" << clsUtil::YELLOW << "=============================[ Clients After Transfer ]=========================" << clsUtil::RESET << "\n";

		clsBank_Client client1 = _Client_Transfer("From");
		clsBank_Client client2 = _Client_Transfer("To",client1.Account_Number());

		double transfer_amount = clsInput_Validation<double>::Read_Number("\t\t\t\tEnter Transfer Amount : ", "\t\t\t\tThis Is Not Number.\n\t\t\t\tEnter Transfer Amount :  ");

		while (client1.Account_Balance < transfer_amount)
		{
			cout << "\n\t\t\t\tAmount > client balance! try again\n";
			transfer_amount = clsInput_Validation<double>::Read_Number("\t\t\t\tEnter Transfer Amount : ", "\t\t\t\tThis Is Not Number.\n\t\t\t\tEnter Transfer Amount :  ");
		}
		
		char ans;
		cout << "\n\n\t\t\t\tAre You Sure You Want Transfer This Amount [" << transfer_amount << "] From (" << client1.Account_Number() << ") To (" << client2.Account_Number() << ") Y-N : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
		{
			client1.Withdraw(transfer_amount);
			client2.Deposite(transfer_amount);
			cout << "\t\t\t\t" << clsUtil::YELLOW << "=============================[ Clients After Transfer ]=========================" << clsUtil::RESET << "\n";

			cout << "\n\n\t\t\t\tSuccessful Transfer :-)\n\n";

			_Short_Client_Card(client1);
			_Short_Client_Card(client2);

			clsDate date;
			string sepr = "***";
			string line = date.Get_String_Full_System_Time_Date_H_S_M_D_M_Y() + sepr + client1.Account_Number() + sepr + client2.Account_Number() + sepr + to_string(transfer_amount) + sepr + to_string(client1.Account_Balance) + sepr + to_string(client2.Account_Balance) + sepr + Current_User.User_Name();

			_Transfer_Log(line);
			
		}
		else
		{
			cout << "\n\n\t\t\t\tOperation Was Cancelled. :-(\n";
		}

		
	}
	static void Show_Transfer_List()
	{
		Transfer_Login_Header();
		vector < stTransfer_Log_Records> records = Fill_Vector_From_File("Transfer_Log.txt", "***");
		for (stTransfer_Log_Records record : records)
		{
			Show_Transfer_Login_Record(record);
		}
	}
		







};

