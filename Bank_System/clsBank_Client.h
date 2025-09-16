#pragma once
#include<iostream>
#include"clsString.h"
#include"clsPerson.h"
#include<vector>
#include<fstream>
#include <string>
#include "Util.h"



using namespace std;


class clsBank_Client : public clsPerson
{
private:


	enum enMode
	{
		Empty_Mode,
		Update_Mode,
		Add_Mode,
		Delete_Mode,

	};

	enMode _Mode;
	string _Account_Number;
	string _PIN_Code;
	double _Account_Balance;
	bool _Mark = false;//To Dellete



	static clsBank_Client _Get_Empty_Client_Object()
	{
		return clsBank_Client(enMode::Empty_Mode, "", "", "", "", "", "", 0.0);
	}
	static clsBank_Client _Line_To_Client_Object(string line, string sepr)
	{
		vector <string> VSplit;
		VSplit = clsString::Split(line, sepr);

		return clsBank_Client(enMode::Update_Mode, VSplit[0], VSplit[1], VSplit[2], VSplit[3], VSplit[4],clsUtil::Decryption( VSplit[5],2), stod(VSplit[6]));

	}
	static vector <clsBank_Client>  _Fill_Vector_From_Client_File(string filename, string sepr)   // <------------
	{
		vector <clsBank_Client> info;
		fstream File;
		File.open(filename, ios::in);                       //Read Mode

		if (File.is_open())
		{
			string line;
			while (getline(File, line))
			{
				clsBank_Client client = _Line_To_Client_Object(line, sepr);
				info.push_back(client);
			}
			File.close();
		}

		return info;
	}


	static string _Client_Objects_To_Line(clsBank_Client info, string sepr)
	{

		string line = "";

		line = line + info.First_Name + sepr;
		line = line + info.Last_Name + sepr;
		line = line + info.Email + sepr;
		line = line + info.Phone + sepr;
		line = line + info.Account_Number() + sepr;
		line = line + clsUtil::Encryption(info.PIN_Code,2) + sepr;
		line = line + to_string(info.Account_Balance);

		return line;
	}
	void _Add_Data_Line_To_File(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}
	static void _Save_Clients_Data_To_File(string filename, vector <clsBank_Client> Clients)
	{

		fstream MyFile;
		MyFile.open(filename, ios::out);
		string dataline;
		if (MyFile.is_open())
		{
			for (clsBank_Client& client : Clients)
			{
				if (client._Mark == false)
				{
					dataline = _Client_Objects_To_Line(client, "***");
					MyFile << dataline << endl;
				}
			}
		}
		MyFile.close();
	}

	void _Update_Client()
	{
		vector <clsBank_Client> All_Clients;
		All_Clients = _Fill_Vector_From_Client_File("Clients.txt", "***");

		for (clsBank_Client& client : All_Clients)
		{
			if (client.Account_Number() == Account_Number())
			{
				client = *this;
				break;
			}
		}
		_Save_Clients_Data_To_File("Clients.txt", All_Clients);
	}
	void _Add_Client()
	{
		_Add_Data_Line_To_File(_Client_Objects_To_Line(*this, "***"));

	}
	bool _Delete_Client()
	{
		vector <clsBank_Client> Clients = _Fill_Vector_From_Client_File("Clients.txt", "***");
		for (clsBank_Client& client : Clients)
		{
			if (client.Account_Number() == _Account_Number)
			{
				client._Mark = true;
			}
		}
		_Save_Clients_Data_To_File("Clients.txt", Clients);
		*this = _Get_Empty_Client_Object();

		return 1;
	}




public:


	//Constructor
	clsBank_Client(enMode Mode, string First_Name, string Last_Name, string Email, string Phone, string Accout_Number, string PIN_Code, double Account_Balance)
		:clsPerson(First_Name, Last_Name, Email, Phone)
	{
		_Mode = Mode;
		_Account_Balance = Account_Balance;
		_Account_Number = Accout_Number;
		_PIN_Code = PIN_Code;
	}


	//================================================================================================================================================================

	//Probaprities




	void Set_PIN_Code(string PIN_Code)
	{
		_PIN_Code = PIN_Code;
	}
	string Get_PIN_Code()
	{
		return _PIN_Code;
	}
	__declspec(property(get = Get_PIN_Code, put = Set_PIN_Code))string PIN_Code;

	void Set_Account_Balance(double Account_Balance)
	{
		_Account_Balance = Account_Balance;
	}
	double Get_Account_Balance()
	{
		return _Account_Balance;
	}
	__declspec(property(get = Get_Account_Balance, put = Set_Account_Balance))double Account_Balance;


	//================================================================================================================================================================

	//Methods

	bool IsEmpty()
	{
		return(_Mode == enMode::Empty_Mode);
	}

	string Account_Number()
	{
		return _Account_Number;
	}

	//Find Client
	static clsBank_Client Find_Client(string account_number)
	{

		vector <clsBank_Client> clients;
		clients = _Fill_Vector_From_Client_File("Clients.txt", "***");

		for (clsBank_Client client : clients)
		{
			if (client.Account_Number() == account_number)
			{
				return client;
			}

		}
		return _Get_Empty_Client_Object();
	}
	static clsBank_Client Find_Client(string account_number, string PIN)
	{

		vector <clsBank_Client> clients = _Fill_Vector_From_Client_File("Clients.txt", "***");
		for (clsBank_Client client : clients)
		{
			if ((client._Account_Number == account_number) && (client.PIN_Code == PIN))
			{
				return client;
			}
		}
		return _Get_Empty_Client_Object();
	}
	static bool Is_Client_Exist(string account_number)
	{
		clsBank_Client client = clsBank_Client::Find_Client(account_number);
		return (client._Account_Number == account_number);

	}


	static clsBank_Client Add_New_Client(string account_number)
	{
		return clsBank_Client(enMode::Add_Mode, "", "", "", "", account_number, "", 0.0);
	}
	void Delete_Client()
	{
		this->_Mode = enMode::Delete_Mode;
	}





	enum enSave_Result
	{
		svFaild_Empty_Object, svSucceeded,
	};
	enSave_Result Save_Client()
	{
		switch (_Mode)
		{
		case clsBank_Client::Empty_Mode:
			return enSave_Result::svFaild_Empty_Object;
			break;

		case clsBank_Client::Update_Mode:
			_Update_Client();
			return enSave_Result::svSucceeded;
			break;

		case clsBank_Client::Add_Mode:
			if (clsBank_Client::Is_Client_Exist(_Account_Number))
			{
				return enSave_Result::svFaild_Empty_Object;
			}
			else
			{
				_Add_Client();
				return enSave_Result::svSucceeded;
			}
			break;
		case clsBank_Client::Delete_Mode:
			_Delete_Client();
			return enSave_Result::svSucceeded;
			break;
		default:
			break;
		}
	}



	static vector <clsBank_Client> Get_Clients_Data_From_File()
	{
		return _Fill_Vector_From_Client_File("Clients.txt", "***");
	}

	static double Get_Total_Balances()
	{
		double Total_Balances = 0;
		vector <clsBank_Client> Clients = _Fill_Vector_From_Client_File("Clients.txt", "***");

		for (clsBank_Client& Client : Clients)
		{
			Total_Balances += Client.Account_Balance;
		}
		return Total_Balances;
	}
	void Deposite(double amount)
	{
		Account_Balance += amount;
		Save_Client();
	}
	void Withdraw(double amount)
	{
		Account_Balance -= amount;
		Save_Client();
	}



};

