#pragma once
#include<iostream>

#include <fstream>
class clsBackUp_Deleted_Clients
{
	static string _Client_Objects_To_Line(clsBank_Client info, string sepr)
	{
		string line = "";

		line = line + info.First_Name + sepr;
		line = line + info.Last_Name + sepr;
		line = line + info.Email + sepr;
		line = line + info.Phone + sepr;
		line = line + info.Account_Number() + sepr;
		line = line + info.PIN_Code + sepr;
		line = line + to_string(info.Account_Balance);

		return line;
	}
	static void _Add_Data_Line_To_File(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("PackUp_Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

public:

	static void Uploud_Client_To_BackUP_File(clsBank_Client client)
	{

		_Add_Data_Line_To_File(_Client_Objects_To_Line(client, "***"));
	}


};

